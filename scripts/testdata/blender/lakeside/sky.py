"""Paint the lakeside sky: haze, ray-marched cumulus and wooded hills.

    <blender python> scripts/testdata/blender/lakeside/sky.py

The picture covers half the horizon and is wrapped twice (the engine's
"horizontal repetitions"). Rows are linear in elevation, as MungeSkyModel maps
them: from TOP degrees above the horizon to BOTTOM below. What is below the
horizon is the mirror image of the sky, because the lake is a translucent
sheet over it: this is what a calm lake reflects where nothing stands behind.
"""
import math
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common as c  # noqa: E402
from common import mix, smoothstep, srgb  # noqa: E402
from lakeside.constants import SKY_BOTTOM, SKY_HEIGHT, SKY_TOP, SKY_WIDTH  # noqa: E402


def volume_noise(shape, cell, seed, beta, low, high):
    """Periodic 3-D noise; ``cell`` is each axis' step in km and ``low`` /
    ``high`` bound the wavelength in km."""
    fs = [np.fft.fftfreq(shape[0], cell[0]), np.fft.fftfreq(shape[1], cell[1]), np.fft.rfftfreq(shape[2], cell[2])]
    f = np.sqrt(fs[0][:, None, None] ** 2 + fs[1][None, :, None] ** 2 + fs[2][None, None] ** 2)
    amp = np.where((f >= 1 / high) & (f <= 1 / low), 1 / np.maximum(f, 1e-6) ** (beta / 2), 0)
    spec = amp * np.exp(2j * np.pi * c.rng(seed).random(f.shape))
    out = np.fft.irfftn(spec, s=shape, axes=(0, 1, 2))
    return out / out.std()


def clouds(az, el):
    """March view rays through a field of fair-weather cumulus.

    ``az`` [w] and ``el`` [h] are in radians (``el`` > 0). Returns
    (brightness [h, w], cover [h, w], distance in km [h, w]).
    """
    from scipy.ndimage import map_coordinates
    n, layers = 448, 40
    size, base, thick = 36.0, 1.45, 1.35           # km: period, cloud base, depth
    cell = (thick / layers, size / n, size / n)
    cover = c.fft_noise(n, 5, 2.4, 5, 24)
    puff = volume_noise((layers * 2, n, n), cell, 50, 3.6, 0.16, 2.2)[:layers]
    puff = puff + 0.45 * np.abs(volume_noise((layers * 2, n, n), cell, 51, 3.0, 0.15, 0.6)[:layers])
    z = (np.arange(layers) + 0.5)[:, None, None] / layers
    # A flat base and a domed top: tall only where the cover is thick.
    dome = np.clip((cover - 0.62) / 1.3, 0, 1)[None] ** 0.7
    shape = dome * 1.05 - z + 0.21 * puff * (0.25 + z)
    rho = smoothstep(0.0, 0.10, shape) * smoothstep(0.0, 0.04, z) * smoothstep(0.03, 0.20, dome)
    # Light from the sun, high on one side: accumulate downwards, sheared.
    trans = np.empty_like(rho)
    depth = np.zeros((n, n))
    step = thick / layers
    for k in range(layers - 1, -1, -1):
        trans[k] = np.exp(-depth)
        depth = np.roll(depth + rho[k] * step * 3.4, k % 3 != 0, 1)
    h, w = len(el), len(az)
    light, through, dist = np.zeros((h, w)), np.ones((h, w)), np.zeros((h, w))
    steps = 72
    s = np.sin(el)[:, None]
    for k in range(steps):
        height = base + thick * (k + 0.5) / steps
        ground = np.minimum(height / np.tan(np.maximum(el, 0.012)), 90)[:, None]
        x = ground * np.cos(az)[None] / size * n
        y = ground * np.sin(az)[None] / size * n
        co = [np.full((h, w), (height - base) / thick * layers - 0.5), y % n, x % n]
        d = map_coordinates(rho, co, order=1, mode="wrap")
        t = map_coordinates(trans, co, order=1, mode="wrap")
        path = np.minimum(thick / steps / np.maximum(s, 0.05), 1.0)
        a = 1 - np.exp(-d * path * 11)
        light += through * a * (0.20 + 0.80 * t ** 0.9 + 0.12 * (height - base) / thick)
        dist += through * a * ground
        through *= 1 - a
    cov = 1 - through
    return light / np.maximum(cov, 1e-3), cov, dist / np.maximum(cov, 1e-3)


def ridge(w, seed, height, rough, low=2, high=24):
    """Elevation (degrees) of a wooded skyline over the picture, periodic."""
    x = np.arange(w)
    r = c.rng(seed)
    y = np.zeros(w)
    for f in range(low, high):
        y += r.normal() / f ** 1.35 * np.cos(2 * np.pi * (f * x / w + r.random()))
    y = height * (1 + 0.45 * y / y.std() * 0.5)
    trees = np.zeros(w)
    for f in range(120, 900):
        trees += r.normal() * np.cos(2 * np.pi * (f * x / w + r.random()))
    return np.maximum(y, 0.12) + rough * np.abs(trees / trees.std())


def paint():
    w, h = SKY_WIDTH, SKY_HEIGHT
    up = round(h * SKY_TOP / (SKY_TOP - SKY_BOTTOM))    # rows above the horizon
    deg = SKY_TOP - (np.arange(h) + 0.5) * (SKY_TOP - SKY_BOTTOM) / h
    el = deg[:up]
    # Clear sky: deep blue overhead, milky towards the horizon.
    stops = [(0, 0xCBD3CF), (3, 0xC0CFD4), (8, 0xA5C0D4), (18, 0x7FA6CB), (SKY_TOP, 0x5D8CC0)]
    lin = np.array([srgb(x) for _, x in stops])
    sky = np.stack([np.interp(el, [s for s, _ in stops], lin[:, k]) for k in range(3)], -1)
    img = np.repeat(sky[:, None], w, 1)
    # Half a horizon plus an overlap that is faded into the start, so the
    # picture wraps round without a seam.
    over = w // 8
    parts = clouds((np.arange(w + over) + 0.5) / w * np.pi, np.radians(el))
    fade = smoothstep(0, over, np.arange(over))[None]
    light, cov, dist = (np.concatenate([p[:, w:] * (1 - fade) + p[:, :over] * fade, p[:, over:w]], 1) for p in parts)
    lit = light[..., None] * srgb(0xFFF9EF) * 1.02 + (1 - light[..., None]) * srgb(0x8E9DB0) * 0.62
    haze = 1 - np.exp(-dist / 42)
    lit = mix(lit, np.broadcast_to(srgb(0xCBD3CF), lit.shape), haze)
    # The top row is stretched up to the zenith, so clouds end below it.
    cov = cov * smoothstep(SKY_TOP, SKY_TOP - 9, el)[:, None] * smoothstep(0.2, 1.6, el)[:, None]
    img = mix(img, lit, cov)
    # Three ridges of forest and fields, each nearer, darker and greener.
    for seed, height, rough, near, air in ((7, 3.3, 0.02, 0x4F6352, 0.70), (8, 2.2, 0.05, 0x42592F, 0.45), (9, 1.2, 0.08, 0x34491F, 0.22)):
        line = ridge(w, seed, height, rough)
        m = smoothstep(-0.045, 0.045, line[None] - el[:, None])
        tex = 1 + 0.15 * c.fft_noise((up, w), seed + 20, 1.1, 20)
        wood = srgb(near) * tex[..., None]
        fields = smoothstep(0.9, 1.3, c.fft_noise((up, w), seed + 30, 2.2, 3, 60)) * smoothstep(0.1, 0.5, line[None] - el[:, None])
        wood = mix(wood, srgb(0x9C9A5A) * np.ones_like(wood), 0.8 * fields)
        img = mix(img, mix(wood, np.broadcast_to(srgb(0xB9C8D2), wood.shape), np.full((up, w), air)), m)
    out = np.empty((h, w, 3))
    out[:up] = img
    # Below: the mirrored sky, giving way to the green-blue of deep water the
    # steeper one looks down (less is reflected there).
    below = -deg[up:]
    rows = np.clip(np.round(up - 0.5 - below * up / SKY_TOP).astype(int), 0, up - 1)
    # Ripples smear a reflection up and down.
    smear = sum(img[np.clip(rows + k, 0, up - 1)] for k in range(-6, 7)) / 13
    keep = np.interp(below, [0, 1.5, 5, -SKY_BOTTOM], [0.86, 0.74, 0.55, 0.40])
    flat = np.broadcast_to(smear.mean(1, keepdims=True), smear.shape)
    smear = mix(smear, flat, np.repeat(smoothstep(4.0, -SKY_BOTTOM, below)[:, None], w, 1))
    out[up:] = smear * keep[:, None, None] + srgb(0x34606A) * (1 - keep)[:, None, None]
    return out


if __name__ == "__main__":
    path = os.path.join(c.TRACK_ASSETS, "textures", "SKY.png")
    c.save_texture(path, paint())
    print("baked SKY", os.path.getsize(path) // 1024, "KB")
