#!/usr/bin/env python3
"""Makes the pictures of the effects: explosions, flames, smoke, splashes, blood and the river's ripples.

    python scripts/testdata/blender/effects/build.py [name ...] [--sheet file.png]

Without names every picture is made again (about four minutes on four cores). They go to ``assets/effects/``,
which ``scripts/testdata/effects.py`` turns into the game's files; making DATA never runs this. Needs numpy, scipy
and Pillow, the same environment as the scripts that model in Blender next to it, but not ``bpy``: the fire is
simulated here (``gas.py``) and the spray is drawn drop by drop. ``--sheet`` also writes every picture over a grey
background, to look at.
"""
import math
import os
import struct
import sys
import zlib
from concurrent.futures import ProcessPoolExecutor

import numpy as np
from scipy.cluster.vq import kmeans2
from scipy.ndimage import distance_transform_edt, gaussian_filter, map_coordinates, zoom
from scipy.spatial import cKDTree

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.dirname(os.path.dirname(HERE))]

import effects  # noqa: E402
import gas  # noqa: E402

# Steps per channel of the game's pictures with an opacity (ARGB4444) and of solid ones (RGB565).
ARGB4444, RGB565 = (16, 16, 16), (32, 64, 32)


# --- pictures ---------------------------------------------------------------

def srgb(hex_colour):
    """0xRRGGBB as seen on a screen -> linear RGB."""
    c = np.array([(hex_colour >> s) & 0xFF for s in (16, 8, 0)], float) / 255
    return np.where(c <= 0.04045, c / 12.92, ((c + 0.055) / 1.055) ** 2.4)


def to_srgb(lin):
    lin = np.clip(lin, 0, 1)
    return np.where(lin <= 0.0031308, lin * 12.92, 1.055 * np.maximum(lin, 1e-9) ** (1 / 2.4) - 0.055)


def film(lin):
    """Linear light -> 0..1, with a shoulder, so bright fire keeps its colour a while before it turns white."""
    lin = np.maximum(lin, 0)
    return np.where(lin < 0.6, lin, 0.6 + 0.4 * (1 - np.exp(-(lin - 0.6) / 0.6)))


def smoothstep(a, b, x):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def shrink(rgb, alpha, size):
    """Average a picture down to ``size`` (w, h), weighting colours by their opacity."""
    w, h = size
    fy, fx = alpha.shape[0] / h, alpha.shape[1] / w
    if fy == int(fy) and fx == int(fx):
        def small(a):
            return a.reshape(h, int(fy), w, int(fx), -1).mean((1, 3))
    else:
        def small(a):
            a = a.reshape(alpha.shape + (-1,))
            soft = gaussian_filter(a, (max(fy - 1, 0) * 0.5, max(fx - 1, 0) * 0.5, 0))
            ys, xs = (np.arange(h) + 0.5) * fy - 0.5, (np.arange(w) + 0.5) * fx - 0.5
            at = np.meshgrid(ys, xs, indexing="ij")
            return np.stack([map_coordinates(soft[..., i], at, order=1, mode="nearest") for i in range(a.shape[-1])], -1)
    a = small(alpha)[..., 0]
    return small(rgb * alpha[..., None]) / np.maximum(a, 1e-4)[..., None], a


def _png(path, idx, pal, alphas):
    """A palette PNG with unfiltered rows, the only kind that ``lakeside.assets.read_png`` reads."""
    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data))
    h, w = idx.shape
    out = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 3, 0, 0, 0))
    out += chunk(b"PLTE", pal.astype(np.uint8).tobytes())
    if alphas is not None:
        out += chunk(b"tRNS", alphas.astype(np.uint8).tobytes())
    out += chunk(b"IDAT", zlib.compress(b"".join(b"\0" + r.tobytes() for r in idx.astype(np.uint8)), 9))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(out + chunk(b"IEND", b""))


def save(name, rgb, alpha=None, edge=True):
    """Write linear ``rgb`` and ``alpha`` as ``assets/effects/<name>.png``: 256 colours that the game has exactly.

    With ``alpha``, both are dithered to 16 steps. ``edge`` clears the outermost pixels, or the renderers' filter
    draws the frame of the sprite as a line. Black is kept off: the renderers leave out black texels.
    """
    img = to_srgb(rgb)
    h, w = img.shape[:2]
    # Blue-noise-like threshold: an ordered pattern would show in a slow fade.
    r = np.random.default_rng(zlib.crc32(name.encode()))
    white = r.random((h, w))
    noise = white - gaussian_filter(white, 1.0, mode="wrap")
    order = np.argsort(np.argsort(noise.ravel())).reshape(h, w) / (h * w) - 0.5
    levels = np.array(RGB565 if alpha is None else ARGB4444) - 1.0
    if alpha is None:
        px = img
    else:
        if edge:
            alpha = alpha.copy()
            alpha[0] = alpha[-1] = 0
            alpha[:, 0] = alpha[:, -1] = 0
        # A clear pixel takes the colour of the nearest visible one, for the filter.
        _, near = distance_transform_edt(alpha < 0.04, return_indices=True)
        img = img[near[0], near[1]]
        px = np.concatenate([img, np.clip(alpha, 0, 1)[..., None]], -1)
        levels = np.append(levels, 15.0)
    snapped = np.clip(np.round(px * levels + order[..., None] * 0.9), 0, levels)
    if alpha is not None:
        snapped[..., 3] = np.where(alpha < 0.02, 0, snapped[..., 3])
    snapped[..., 0] = np.where((snapped[..., :3] == 0).all(-1), 1, snapped[..., 0])
    flat = snapped.reshape(-1, snapped.shape[-1])
    colours, idx = np.unique(flat, axis=0, return_inverse=True)
    if len(colours) > 256:
        weight = np.ones(flat.shape[1])
        if alpha is not None:
            weight[3] = 1.5
        centres, _ = kmeans2(flat * weight / levels, 255, minit="++", seed=1, iter=12)
        centres = np.unique(np.round(centres / weight * levels), axis=0)
        if alpha is not None:
            centres = np.unique(np.concatenate([centres, [[1, 1, 1, 0]]]), axis=0)[:256]
        d, idx = cKDTree(centres * weight / levels).query(flat * weight / levels)
        if alpha is not None:
            # What is clear stays clear.
            clear = centres[:, 3] == 0
            hole = flat[:, 3] == 0
            idx[hole] = np.flatnonzero(clear)[cKDTree(centres[clear][:, :3]).query(flat[hole][:, :3])[1]]
        colours = centres
    colours[(colours[:, :3] == 0).all(1), 0] = 1
    pal = np.round(colours / levels * 255)
    path = effects.picture_path(name)
    _png(path, idx.reshape(h, w), pal[:, :3], None if alpha is None else pal[:, 3])
    print("made", name, "%dx%d" % (w, h), os.path.getsize(path), "bytes", flush=True)


# --- fire and smoke ---------------------------------------------------------

SOOT = (0.085, 0.078, 0.072)
# The steps at which the ten pictures of an explosion are taken: quick at first, then slower.
BOOM_STEPS = (1, 3, 6, 10, 16, 24, 34, 46, 60, 76)


def boom(name, seed):
    """A fireball: burning vapour that shoots out, rolls up and turns into a dark cloud."""
    shape = (128, 128, 112)
    g = gas.Gas(shape)
    z, x, y = g.grid
    big, small = gas.noise3(shape, seed, 2, 7), gas.noise3(shape, seed + 50, 5, 26)
    r = np.sqrt(((z - 47) * 1.08) ** 2 + (x - 64) ** 2 + (y - 56) ** 2)
    ball = np.clip((19 + 2.6 * big + 1.5 * small - r) / 2.5, 0, 1)
    ball *= r < 30
    g.heat = (ball * (0.98 + 0.30 * small + 0.16 * big)).clip(0, 1.7).astype(np.float32)
    g.soot = (ball * 1.3 * smoothstep(-0.3, 1.6, -small)).astype(np.float32)
    g.vel = np.stack([gas.noise3(shape, seed + 60 + i, 4, 20) for i in range(3)]).astype(np.float32) * 1.5 * ball
    for i in range(BOOM_STEPS[-1] + 1):
        push = 0.68 * math.exp(-i / 5.6) * np.clip(g.heat, 0, 1)
        g.step(lift=0.034, swirl=0.42, cool=0.007, burn=0.030, expansion=push.astype(np.float32), drag=0.02,
               thin=0.003 if i < 40 else 0.03)
        if i in BOOM_STEPS:
            k = BOOM_STEPS.index(i)
            rgb, alpha = gas.picture(g, SOOT)
            if k < 2:
                rgb = rgb * (2.2 - 0.6 * k)
            save("%s%02d" % (name, k), film(rgb), alpha)


def smoke_puffs(name, seed):
    """What an explosion leaves: a brown-grey cloud that grows, rises and thins out."""
    shape = (128, 128, 80)
    g = gas.Gas(shape)
    z, x, y = g.grid
    n = gas.noise3(shape, seed, 2, 12)
    r = np.sqrt((z - 44) ** 2 + (x - 64) ** 2 + (y - 40) ** 2)
    ball = np.clip((21 + 4 * n - r) / 4, 0, 1)
    g.soot = (ball * 1.3).astype(np.float32)
    g.heat = (ball * 0.20).astype(np.float32)
    g.vel = np.stack([gas.noise3(shape, seed + 9 + i, 2, 12) for i in range(3)]).astype(np.float32) * 1.0 * ball
    for i in range(10 * 8):
        push = 0.16 * math.exp(-i / 14.0) * np.clip(g.soot, 0, 1)
        g.step(lift=0.16, swirl=0.28, cool=0.001, burn=0.0, expansion=push.astype(np.float32), drag=0.015, thin=0.010)
        if i % 8 == 7:
            k = i // 8
            still = gas.Gas.__new__(gas.Gas)
            still.soot, still.heat = g.soot, g.heat * 0
            rgb, alpha = gas.picture(still, (0.23, 0.215, 0.20), dense=0.11)
            save("%s%02d" % (name, k), film(rgb), gaussian_filter(alpha, 0.7) * min(1, (10 - k) / 6) * 0.92)


def flames(name="flame"):
    """The fire on a burning car: twenty pictures that flare up and die down, in the sizes the game draws."""
    shape = (160, 80, 56)
    g = gas.Gas(shape)
    z, x, y = g.grid
    seeds = [gas.noise3(shape, 300 + i, 2, 12) for i in range(3)]
    warm, frame = 50, 4
    steps = warm + frame * len(effects.FLAME_SIZES)
    for i in range(steps):
        k = max(0, min(len(effects.FLAME_SIZES) - 1, (i - warm) // frame + 1))
        tall = effects.FLAME_SIZES[k][1] / 74.0
        n = np.roll(seeds[0], -2 * i, 0) * 0.6 + np.roll(seeds[1], 3 * i, 1) * 0.5
        wide = (0.55 + 0.45 * tall) * 13
        bed = np.sqrt(((x - 40) / wide) ** 2 + ((y - 28) / 9) ** 2)
        fuel = np.clip((1 + 0.45 * n - bed) * 2, 0, 1) * np.clip((z - 7) / 2, 0, 1) * np.clip((15 - z) / 4, 0, 1)
        g.heat = np.maximum(g.heat, (fuel * (0.95 + 0.25 * n)).astype(np.float32))
        g.vel[0] += (0.5 * fuel * tall).astype(np.float32)
        g.step(lift=0.075, swirl=0.32, cool=0.011 + 0.012 * (1 - tall), burn=0.028, thin=0.10, drag=0.01)
        if i >= warm and (i - warm) % frame == frame - 1:
            j = (i - warm) // frame
            w, h = effects.FLAME_SIZES[j]
            rgb, alpha = gas.picture(g, SOOT, dense=0.02, fire_dense=0.17, glow=0.2)
            # Two cells per pixel, with the bed of the fire on the picture's lower edge.
            rows = alpha.shape[0]
            low, half = rows - 8, w
            cut = slice(max(0, low - 2 * h), low), slice(40 - half, 40 + half)
            rgb, alpha = rgb[cut], alpha[cut]
            if alpha.shape[0] < 2 * h:
                more = 2 * h - alpha.shape[0]
                rgb = np.pad(rgb, ((more, 0), (0, 0), (0, 0)))
                alpha = np.pad(alpha, ((more, 0), (0, 0)))
            # Clear towards the top and the sides: a flame that is cut off straight shows the sprite.
            v = (np.arange(2 * h) + 0.5)[:, None] / (2 * h)
            u = np.abs((np.arange(2 * w) + 0.5)[None] / w - 1)
            alpha = alpha * smoothstep(0, 0.16, v) * smoothstep(1.0, 0.72, u)
            rgb, alpha = shrink(rgb * 1.35, alpha, (w, h))
            alpha[-1] = alpha[-2]
            save("%s%02d" % (name, j), film(rgb), alpha, edge=False)


def smoke(name="smoke"):
    """One puff of plain smoke. Almost white: the game multiplies it with the colour of dust, tyres or soot."""
    shape = (128, 128, 96)
    g = gas.Gas(shape)
    z, x, y = g.grid
    n = gas.noise3(shape, 71, 2, 10)
    r = np.sqrt((z - 60) ** 2 + (x - 64) ** 2 + (y - 48) ** 2)
    ball = np.clip((37 + 5 * n - r) / 16, 0, 1)
    g.soot = ball.astype(np.float32)
    g.vel = np.stack([gas.noise3(shape, 72 + i, 2, 9) for i in range(3)]).astype(np.float32) * 1.0 * ball
    for i in range(16):
        g.step(lift=0, swirl=0.3, cool=0, burn=0, drag=0.01)
    _, thick = gas.picture(g, (1, 1, 1), dense=0.055)
    light, _ = gas.picture(g, (0.95, 0.95, 0.95), dense=0.11, sun=0.85, sky=0.4)
    yy, xx = np.mgrid[0:128, 0:128]
    d = np.hypot(yy - 63.5, xx - 63.5) / 64
    alpha = gaussian_filter(thick, 1.2) * smoothstep(0.98, 0.35, d)
    grey = np.clip(light.mean(-1), 0, 1)
    # Keep the shadows weak: many puffs lie on top of each other.
    grey = 0.52 + 0.46 * (grey - grey[alpha > 0.3].min()) / np.ptp(grey[alpha > 0.3])
    rgb = np.repeat(np.clip(grey, 0.45, 1)[..., None], 3, -1)
    rgb, alpha = shrink(rgb, alpha, (64, 64))
    save(name, rgb, alpha)


def fire_ball(name="burning"):
    """The fire around a burning pedestrian: one round flame."""
    shape = (128, 96, 72)
    g = gas.Gas(shape)
    z, x, y = g.grid
    n = gas.noise3(shape, 91, 2, 14)
    for i in range(46):
        r = np.sqrt(((z - 42) / 1.3) ** 2 + (x - 48) ** 2 + (y - 36) ** 2)
        fuel = np.clip((19 + 8 * np.roll(n, -2 * i, 0) - r) / 4, 0, 1)
        g.heat = np.maximum(g.heat, (fuel * (0.62 + 0.2 * n)).astype(np.float32))
        g.step(lift=0.05, swirl=0.4, cool=0.022, burn=0.04, thin=0.1, drag=0.02)
    rgb, alpha = gas.picture(g, SOOT, dense=0.02, fire_dense=0.11, glow=0.2)
    rgb, alpha = rgb[24:120], alpha[24:120]
    yy, xx = np.mgrid[0:96, 0:96]
    alpha = alpha * smoothstep(1.0, 0.7, np.hypot(yy - 47.5, xx - 47.5) / 48)
    rgb, alpha = shrink(rgb * 1.2, alpha, (64, 64))
    save(name, film(rgb), alpha)


# --- drops ------------------------------------------------------------------

def drops(size, pos, vel, radius, opacity, blur):
    """Coverage [size, size] of drops: ``pos`` in pixels, each drawn as a streak of ``vel`` * ``blur``."""
    cover = np.zeros((size, size))
    for (px, py), (vx, vy), r, a in zip(pos, vel, radius, opacity):
        reach = r * 2.2 + 0.5 * blur * math.hypot(vx, vy) + 1
        x0, x1 = int(max(px - reach, 0)), int(min(px + reach + 1, size))
        y0, y1 = int(max(py - reach, 0)), int(min(py + reach + 1, size))
        if x1 <= x0 or y1 <= y0:
            continue
        yy, xx = np.mgrid[y0:y1, x0:x1]
        one = np.zeros(yy.shape)
        steps = np.linspace(-0.5, 0.5, max(3, int(blur * math.hypot(vx, vy) / max(r, 0.7)) + 2))
        for s in steps:
            # A streak gets thinner towards its tail.
            rr = r * (1 - 0.5 * abs(s))
            d = np.hypot(xx - px - vx * blur * s, yy - py - vy * blur * s)
            one = np.maximum(one, np.clip(rr - d + 0.7, 0, 1))
        cover[y0:y1, x0:x1] = 1 - (1 - cover[y0:y1, x0:x1]) * (1 - a * one)
    return cover


def splash(name, seed):
    """Water thrown up by a car: a torn sheet of foam, mist and drops, standing on the picture's lower edge."""
    r = np.random.default_rng(seed)
    shape = (128, 128, 48)
    g = gas.Gas(shape)
    z, x, y = g.grid
    n = gas.noise3(shape, seed, 3, 22)
    lean = r.uniform(-0.35, 0.35)
    jets = [(64 + r.uniform(-26, 26), 24 + r.uniform(-7, 7), r.uniform(4, 8), r.uniform(1.6, 3.3)) for _ in range(7)]
    source = np.zeros(shape, np.float32)
    up = np.zeros(shape, np.float32)
    side = np.zeros(shape, np.float32)
    for jx, jy, jr, jv in jets:
        jet = np.clip((jr + 1.5 * n - np.hypot(x - jx, y - jy)) / 2, 0, 1) * (z > 6) * (z < 15)
        source = np.maximum(source, jet)
        up += jet * jv
        side += jet * jv * (lean + (jx - 64) / 48)
    for i in range(22):
        if i < 12:
            g.soot = np.maximum(g.soot, source * (1.0 + 0.4 * n))
            g.vel[0] = np.where(source > 0.1, up * (1 - i / 16), g.vel[0])
            g.vel[1] = np.where(source > 0.1, side * (1 - i / 16), g.vel[1])
        g.step(lift=0, weight=0.05, swirl=0.42, cool=0, burn=0, thin=0.035, drag=0.02)
    foam, mist = gas.picture(g, (0.92, 0.97, 1.0), dense=0.14, sun=0.75, sky=0.45)
    foam, mist = zoom(foam, (2, 2, 1), order=1), zoom(mist, 2, order=1)
    # Drops on ballistic paths out of the same jets; pictures are 256 wide here and halved in the end.
    count = 520
    jet = [jets[i] for i in r.integers(0, len(jets), count)]
    v0 = np.array([j[3] for j in jet]) * r.uniform(1.6, 3.6, count)
    ang = np.array([lean + (j[0] - 64) / 44 for j in jet]) + r.normal(0, 0.28, count)
    age = r.uniform(5, 26, count)
    vx, vy = v0 * np.sin(ang), v0 * np.cos(ang)
    px = np.array([j[0] for j in jet]) * 2 + vx * age * 0.95
    py = 256 - 14 - (vy * age - 0.16 * age ** 2)
    size = r.gamma(2.2, 0.75, count).clip(0.6, 4.2)
    cover = drops(256, np.stack([px, py], -1), np.stack([vx, -(vy - 0.32 * age)], -1), size,
                  r.uniform(0.45, 1.0, count), 2.6)
    shade = np.clip(0.80 + 0.35 * (gaussian_filter(cover, 1.5) - gaussian_filter(np.roll(cover, 2, 0), 1.5)) * 3, 0.5, 1)
    drop_rgb = srgb(0xD6E8F2) * shade[..., None]
    alpha = 1 - (1 - cover) * (1 - np.clip(mist * 1.05, 0, 1))
    rgb = (drop_rgb * cover[..., None] + foam * (mist * (1 - cover))[..., None]) / np.maximum(alpha, 1e-3)[..., None]
    # The gas floats six cells above the ground. The foot of the splash fades into the water.
    down = 12
    rgb, alpha = np.roll(rgb, down, 0), np.roll(alpha, down, 0)
    alpha[:down] = 0
    v = (np.arange(256) + 0.5)[:, None] / 256
    alpha = alpha * smoothstep(1.0, 0.90, v) * smoothstep(0, 0.12, v)
    u = np.abs((np.arange(256) + 0.5)[None] / 128 - 1)
    alpha = alpha * smoothstep(1.0, 0.8, u)
    rgb, alpha = shrink(rgb, alpha, (128, 128))
    save(name, rgb, alpha)


def blood(name, seed, frames=6):
    """A burst of blood: drops that fly apart and fall, in a red mist that thins out."""
    r = np.random.default_rng(seed)
    shape = (96, 96, 64)
    g = gas.Gas(shape)
    z, x, y = g.grid
    n = gas.noise3(shape, seed, 2, 14)
    d = np.sqrt((z - 50) ** 2 + (x - 48) ** 2 + (y - 32) ** 2)
    ball = np.clip((9 + 3.5 * n - d) / 3, 0, 1).astype(np.float32)
    g.soot = ball * 1.6
    g.vel = np.stack([gas.noise3(shape, seed + 3 + i, 2, 10) for i in range(3)]).astype(np.float32) * 1.2 * ball
    count = 260
    ang, speed = r.uniform(0, 2 * math.pi, count), r.gamma(2.0, 0.55, count)
    flat = r.uniform(0.35, 1, count)
    vx, vy = np.cos(ang) * speed * flat, np.sin(ang) * speed * flat - 0.35
    size = r.gamma(2.0, 0.65, count).clip(0.6, 3.6)
    for k in range(frames):
        for _ in range(4):
            push = 0.5 * math.exp(-k / 0.9) * np.clip(g.soot, 0, 1)
            g.step(lift=0, weight=0.012, swirl=0.35, cool=0, burn=0, expansion=push.astype(np.float32),
                   drag=0.03, thin=0.05)
        _, mist = gas.picture(g, (1, 1, 1), dense=0.10)
        light, _ = gas.picture(g, (1, 1, 1), dense=0.10, sun=0.8, sky=0.4)
        mist = zoom(mist, 128 / 96, order=1)
        light = zoom(light.mean(-1), 128 / 96, order=1)
        t = 6.0 + 6.0 * k
        px, py = 64 + vx * t, 58 + vy * t + 0.022 * t * t
        cover = drops(128, np.stack([px, py], -1), np.stack([vx, vy + 0.044 * t], -1), size,
                      np.full(count, 0.95), 3.0)
        cover = cover * smoothstep(frames + 0.5, frames - 3, k)
        mist = np.clip(mist * 0.85, 0, 1) * smoothstep(frames + 0.5, 1, k)
        alpha = 1 - (1 - cover) * (1 - mist)
        fog = np.array([0.30, 0.010, 0.008]) * (0.45 + 0.9 * light[..., None])
        wet = np.array([0.23, 0.004, 0.004])
        rgb = (wet * cover[..., None] + fog * (mist * (1 - cover))[..., None]) / np.maximum(alpha, 1e-3)[..., None]
        away = np.hypot(*(np.mgrid[0:128, 0:128] - 63.5)) / 64
        rgb, alpha = shrink(rgb, alpha * smoothstep(1.0, 0.82, away), (64, 64))
        save("%s%02d" % (name, k), rgb, alpha)


def sparks(name="spark", frames=8):
    """Glowing scraps that an explosion throws out in an arc, with a short trail each."""
    r = np.random.default_rng(12)
    count = 90
    ang, speed = r.uniform(0, 2 * math.pi, count), r.gamma(3.0, 0.55, count).clip(0.4, 4.0)
    vx, vy = np.cos(ang) * speed * 1.6, np.sin(ang) * speed * 1.4 - 0.9
    size, life = r.uniform(0.9, 2.3, count), r.uniform(0.45, 1.0, count)
    for k in range(frames):
        t = 4.0 + 5.0 * k
        px, py = 128 + 2 * vx * t * (1 - 0.006 * t), 118 + 2 * vy * t * (1 - 0.006 * t) + 0.05 * t * t
        age = (k + 0.5) / frames
        a = np.clip((life - age) * 5, 0, 1)
        now = np.stack([2 * vx, 2 * vy + 0.1 * t], -1)
        core = drops(256, np.stack([px, py], -1), now, size, a, 3.2)
        halo = gaussian_filter(core, 2.4) * 1.5
        alpha = np.clip(np.maximum(core, halo * 0.8), 0, 1)
        hot = np.clip(1.15 - age, 0, 1)
        rgb = core[..., None] * np.array([2.2, 1.35 * hot + 0.15, 0.55 * hot]) + np.array([0.9, 0.20, 0.02]) * (1 - core[..., None])
        rgb, alpha = shrink(rgb, alpha, (128, 128))
        save("%s%02d" % (name, k), film(rgb), alpha)


# --- surfaces ---------------------------------------------------------------

def fft_noise(n, seed, beta, low, high):
    """Tileable 2D noise; mean 0, std 1."""
    f = np.hypot(np.fft.fftfreq(n)[:, None] * n, np.fft.rfftfreq(n)[None] * n)
    amp = np.where((f >= low) & (f <= high), np.maximum(f, 1) ** (-beta / 2), 0)
    out = np.fft.irfft2(amp * np.exp(2j * np.pi * np.random.default_rng(seed).random(f.shape)), s=(n, n))
    return out / out.std()


def water(name="water"):
    """The river's surface, 10 m a side: wind waves with the sky on their backs and light lines from the bottom."""
    n = 256
    fy, fx = np.meshgrid(np.fft.fftfreq(n) * n, np.fft.rfftfreq(n) * n, indexing="ij")
    f = np.hypot(fx, fy)
    along = np.abs(fx * 0.55 + fy * 0.835) / np.maximum(f, 1e-6)
    amp = np.where((f >= 3) & (f < 54), (0.10 + along ** 2) / np.maximum(f, 1) ** 1.95, 0)
    z = np.fft.irfft2(amp * np.exp(2j * np.pi * np.random.default_rng(611).random(f.shape)), s=(n, n))
    z /= z.std()

    def slope(axis):
        d = np.roll(z, -1, axis) - np.roll(z, 1, axis)
        return d / d.std()
    facing = 0.45 * slope(1) + 0.89 * slope(0)
    base = srgb(0x1F5A7E) * (1 - smoothstep(-2, 2, z)[..., None]) + srgb(0x2F7FA0) * smoothstep(-2, 2, z)[..., None]
    sky = smoothstep(0.1, 3.0, facing)[..., None]
    out = base * (1 - 0.62 * sky) + srgb(0x9CC6DA) * 0.62 * sky
    out *= (1 - 0.24 * smoothstep(0.2, 2.6, -facing))[..., None]
    # Caustics: thin where two fields of long waves cross zero, broken up by a third.
    a, b, c = (fft_noise(n, 620 + i, 3.2, 2, 11) for i in range(3))
    line = np.exp(-(a / 0.13) ** 2) + np.exp(-(b / 0.13) ** 2)
    line = np.clip(line, 0, 1.2) * smoothstep(-0.8, 1.2, c)
    out = out * (1 - 0.13 * line[..., None]) + srgb(0xBFE6EC) * 0.13 * line[..., None]
    glint = 0.8 * smoothstep(2.5, 3.6, facing)[..., None]
    save(name, out * (1 - glint) + glint * srgb(0xF4FBFF))


def slick(name="slick"):
    """A pool of blood on the road, wet at the edge, with drops around it."""
    n = 128
    yy, xx = np.mgrid[0:n, 0:n]
    d = np.hypot(yy - 63.5, xx - 63.5)
    wave, fine = fft_noise(n, 31, 3.0, 2, 9), fft_noise(n, 32, 2.5, 6, 40)
    depth = 37 + 7 * wave + 1.6 * fine - d
    r = np.random.default_rng(5)
    ang, far = r.uniform(0, 2 * math.pi, 46), r.uniform(38, 58, 46)
    spots = drops(n, np.stack([63.5 + np.cos(ang) * far, 63.5 + np.sin(ang) * far], -1),
                  np.stack([np.cos(ang), np.sin(ang)], -1), r.gamma(2, 0.8, 46).clip(0.7, 4), np.ones(46), 3.0)
    alpha = np.maximum(smoothstep(-0.8, 1.6, depth), spots) * 0.93
    rgb = np.array([0.105, 0.004, 0.004]) + np.array([0.12, 0.004, 0.003]) * np.exp(-np.maximum(depth, 0) / 3.5)[..., None]
    shine = smoothstep(1.3, 2.3, fft_noise(n, 33, 3.4, 2, 12)) * smoothstep(4, 9, depth)
    rgb = rgb + shine[..., None] * np.array([0.30, 0.20, 0.20])
    rgb, alpha = shrink(rgb, alpha, (64, 64))
    save(name, rgb, alpha)


JOBS = {
    "boom": lambda: boom("boom", 1),
    "blast": lambda: boom("blast", 23),
    "cloud": lambda: smoke_puffs("cloud", 40),
    "flame": flames,
    "smoke": smoke,
    "burning": fire_ball,
    "spark": sparks,
    "blood": lambda: blood("blood", 5),
    "water": water,
    "slick": slick,
    **{"splash%d" % i: (lambda i=i: splash("splash%d" % i, 500 + 17 * i)) for i in range(effects.SPLASHES)},
}


def run(job):
    JOBS[job]()


def sheet(path):
    """Every picture over grey, one row per kind."""
    from PIL import Image
    rows = {}
    for f in sorted(os.listdir(effects.ASSETS)):
        if f.endswith(".png"):
            rows.setdefault(f[:-4].rstrip("0123456789"), []).append(Image.open(os.path.join(effects.ASSETS, f)).convert("RGBA"))
    wide = max(sum(i.width + 4 for i in row) for row in rows.values())
    out = Image.new("RGBA", (wide, sum(max(i.height for i in row) + 4 for row in rows.values())), (120, 132, 140, 255))
    y = 0
    for row in rows.values():
        x = 0
        for i in row:
            out.alpha_composite(i, (x, y))
            x += i.width + 4
        y += max(i.height for i in row) + 4
    out.convert("RGB").save(path)


if __name__ == "__main__":
    args = sys.argv[1:]
    picture_sheet = args.pop(args.index("--sheet") + 1) if "--sheet" in args else None
    names = [a for a in args if a != "--sheet"]
    if names or not picture_sheet:
        with ProcessPoolExecutor(4) as pool:
            list(pool.map(run, names or JOBS))
    if picture_sheet:
        sheet(picture_sheet)
