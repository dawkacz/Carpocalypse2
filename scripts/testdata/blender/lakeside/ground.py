"""Bake the tileable ground and wall textures of the lakeside track.

    <blender python> scripts/testdata/blender/lakeside/ground.py [NAME ...]

Every texture starts as a periodic height map plus albedo map (numpy) which
Cycles renders from above, so gaps, stones and cracks have real shading. The
strip textures (roads, verges) tile only along their length.
"""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common as c  # noqa: E402
from common import fft_noise, mix, smoothstep, srgb, worley  # noqa: E402

N = 1024        # working resolution of the height maps
TEXTURES = {}


def texture(fn):
    TEXTURES[fn.__name__.upper()] = fn
    return fn


def streaks(shape, seed, beta, keep, along, low=10):
    """Noise drawn out along one axis (0 = down the tile): wood grain, reed,
    bark. ``keep`` is how many waves per tile survive in that direction."""
    f = np.fft.rfft(fft_noise(shape, seed, beta, low), axis=along)
    f[(slice(keep, None),) if along == 0 else (slice(None), slice(keep, None))] = 0
    n = shape if np.isscalar(shape) else shape[along]
    out = np.fft.irfft(f, n=n, axis=along)
    return out / out.std()


def jitter(ids, seed, spread, base):
    """One random shade of ``base`` for every stone / board number."""
    r = c.rng(seed)
    n = int(ids.max()) + 1
    k = 1 + spread * r.normal(size=(n, 1)) + 0.10 * spread * r.normal(size=(n, 3))
    return (np.asarray(base) * np.clip(k, 0.35, 1.9))[ids]


def stones(n, seed, h_m, size=N, steps=6, gap=0.10, stretch=(1, 1)):
    """Rounded stones: (height, nearest id, gap mask 0..1 with 1 = gap)."""
    pts = c.relaxed_points(n, seed, steps)
    d, i = worley(size, pts, 2, stretch)
    # Warp the borders a little, so the stones are not straight-sided.
    edge = (d[..., 1] - d[..., 0]) * np.sqrt(n)
    edge = edge + 0.05 * fft_noise(size, seed + 5, 1.5, 20, 90)
    r = c.rng(seed + 1)
    dome = np.clip(edge / 0.62, 0, 1) ** 0.42
    z = h_m * dome * (0.75 + 0.35 * r.random(n))[i]
    return z, i, 1 - smoothstep(gap * 0.4, gap * 1.7, edge)


def bricks(w_n, h_n, seed, size=N, joint=0.07, offset=0.5, aspect=1.0, wobble=0.012):
    """A running bond of ``w_n`` x ``h_n`` rectangles.

    Returns (edge distance in brick heights, id, joint mask). ``aspect`` is
    a brick's width over its height.
    """
    h, w = (size, size) if np.isscalar(size) else size
    ys, xs = np.mgrid[0:h, 0:w]
    u = (xs + 0.5) / w * w_n + wobble * w_n / 4 * fft_noise((h, w), seed + 7, 2.5, 1, 12)
    v = (ys + 0.5) / h * h_n + wobble * h_n / 4 * fft_noise((h, w), seed + 8, 2.5, 1, 12)
    row = np.floor(v).astype(int) % h_n
    u = u + offset * (row % 2) if np.isscalar(offset) else u + np.asarray(offset)[row]
    col = np.floor(u).astype(int) % w_n
    fu, fv = u % 1.0, v % 1.0
    e = np.minimum(np.minimum(fu, 1 - fu) * aspect, np.minimum(fv, 1 - fv))
    return e, row * w_n + col, 1 - smoothstep(joint * 0.5, joint * 1.3, e)


# --- ground ---------------------------------------------------------------

@texture
def cobble():
    """Old rounded field stones with sand and moss in the gaps, 3.2 m."""
    z, i, gap = stones(420, 11, 0.060, gap=0.22)
    z = z + 0.0012 * fft_noise(N, 3, 1.6, 30)
    a = jitter(i, 12, 0.16, srgb(0x8F8A83))
    warm = c.rng(13).random(int(i.max()) + 1)[i]
    a = mix(a, a * np.array([1.18, 0.98, 0.84]), smoothstep(0.62, 0.8, warm))
    a = mix(a, a * np.array([0.72, 0.76, 0.82]), smoothstep(0.8, 0.95, warm))
    a = a * (1 + 0.10 * fft_noise(N, 14, 1.2, 25)[..., None])
    moss = smoothstep(0.1, 1.0, fft_noise(N, 15, 2.6, 1, 9))
    dirt = mix(np.broadcast_to(srgb(0x6A5E4C), a.shape), np.broadcast_to(srgb(0x4C5A2E), a.shape), moss)
    dirt = dirt * (1 + 0.22 * fft_noise(N, 16, 0.9, 30)[..., None])
    return z, mix(a, dirt, gap), (3.2, 3.2), (512, 512)


@texture
def slabs():
    """Concrete pavement slabs, half a metre square, weathered, 3 m."""
    e, i, gap = bricks(6, 6, 21, joint=0.02, offset=0.5, wobble=0.004)
    r = c.rng(22)
    z = 0.012 * smoothstep(0, 0.035, e) + (0.004 * r.random(int(i.max()) + 1))[i]
    z = z + 0.0006 * fft_noise(N, 23, 1.0, 60)
    a = jitter(i, 24, 0.055, srgb(0xA5A198))
    stain = smoothstep(0.2, 2.2, fft_noise(N, 25, 2.4, 1, 20))
    a = mix(a, a * np.array([0.72, 0.70, 0.64]), stain)
    a = a * (1 + 0.06 * fft_noise(N, 26, 0.7, 50)[..., None])
    a = mix(a, np.broadcast_to(srgb(0x4E4B37), a.shape), gap * 0.9)
    return z, a, (3.0, 3.0), (512, 512)


@texture
def gravel():
    """Fine gravel yard with a few weeds, 3.5 m."""
    z1, i1, g1 = stones(2600, 31, 0.012, steps=2, gap=0.2)
    z2, i2, g2 = stones(7000, 32, 0.006, steps=1, gap=0.2)
    big = smoothstep(-0.2, 0.5, fft_noise(N, 33, 1.2, 8, 60))
    z = np.maximum(z1 * big, z2) + 0.006 * fft_noise(N, 34, 2.6, 1, 10)
    top = (z1 * big > z2)
    a = np.where(top[..., None], jitter(i1, 35, 0.2, srgb(0xA39B8C)), jitter(i2, 36, 0.24, srgb(0x958A78)))
    a = mix(a, np.broadcast_to(srgb(0x6B5D48), a.shape), 0.8 * np.where(top, g1, g2))
    a = a * (1 + 0.07 * fft_noise(N, 37, 2.4, 1, 8)[..., None])
    return z, a, (3.5, 3.5), (512, 512)


@texture
def sand():
    """Lake beach: raked by wind, footprints worn smooth, some grit, 4 m."""
    z = 0.010 * fft_noise(N, 41, 3.0, 2, 14) + 0.0022 * fft_noise(N, 42, 1.4, 14, 120)
    grit = smoothstep(2.3, 3.0, fft_noise(N, 43, 0.4, 60))
    z = z + 0.003 * grit
    a = np.broadcast_to(srgb(0xC9B48C), (N, N, 3)) * (1 + 0.05 * fft_noise(N, 44, 1.0, 30)[..., None])
    a = mix(a, a * np.array([0.88, 0.85, 0.79]), smoothstep(0.4, 2.2, fft_noise(N, 45, 2.6, 1, 10)))
    a = mix(a, np.broadcast_to(srgb(0x6E6252), a.shape), 0.7 * grit)
    return z, a, (4.0, 4.0), (512, 512)


def asphalt_base(shape, seed, size_m):
    """Worn asphalt: height, albedo. ``shape`` (h, w); aggregate, cracks."""
    h, w = shape
    grain = fft_noise(shape, seed, 0.3, 90)
    z = 0.0016 * grain + 0.004 * fft_noise(shape, seed + 1, 3.0, 1, 8)
    a = np.broadcast_to(srgb(0x6C6B69), (h, w, 3)) * (1 + 0.10 * grain[..., None])
    a = a * (1 + 0.06 * fft_noise(shape, seed + 2, 2.4, 1, 16)[..., None])
    # Crazed surface: the borders of large warped cells, only in worn places.
    k = max(1, round(h / w))
    pts = c.relaxed_points(90, seed + 3, 1)
    ys, xs = np.mgrid[0:h, 0:w]
    warp = [0.012 * fft_noise(shape, seed + 5 + q, 1.8, 2, 60) for q in (0, 1)]
    from scipy.spatial import cKDTree
    q = np.stack([((xs + 0.5) / w + warp[0]) % 1.0, ((ys + 0.5) / h * k + warp[1]) % k], -1)
    box = (1.0, float(k))
    d, _ = cKDTree(np.mod(pts * box, box), boxsize=box).query(q.reshape(-1, 2), k=2, workers=-1)
    edge = (d[:, 1] - d[:, 0]).reshape(shape) * w
    where = smoothstep(0.75, 1.5, fft_noise(shape, seed + 4, 2.6, 1, 7))
    crack = np.clip(1 - edge / (0.8 + 2.2 * where), 0, 1) * smoothstep(0, 0.35, where)
    z = z - 0.008 * crack
    a = mix(a, np.broadcast_to(srgb(0x33312E), a.shape), 0.75 * crack)
    return z, a


@texture
def road():
    """The lake road, 8 m wide and 16 m long: crumbled edges, patches, worn
    wheel tracks and faded lines. u runs across, v along."""
    shape = (N, N // 2)
    z, a = asphalt_base(shape, 50, None)
    a = a.copy()
    h, w = shape
    x = (np.arange(w) + 0.5) / w * 8.0
    y = (np.arange(h) + 0.5) / h * 16.0
    X, Y = np.meshgrid(x, y)
    track = sum(np.exp(-((X - t) / 0.42) ** 2) for t in (1.25, 3.0, 5.0, 6.75))
    a = a * (1 - 0.13 * track[..., None])
    oil = np.exp(-((X - 2.1) / 0.25) ** 2) + np.exp(-((X - 5.9) / 0.25) ** 2)
    a = a * (1 - 0.10 * (oil * (0.6 + 0.4 * fft_noise(shape, 61, 2.2, 2, 20)))[..., None])
    # Repair patches: darker, smooth rectangles with a sealed joint.
    for px, py, pw, ph, shade in ((1.7, 3.2, 1.5, 2.3, 0.76), (5.7, 10.4, 1.9, 3.1, 0.82), (4.6, 5.9, 0.9, 0.9, 0.70)):
        ed = np.minimum(pw / 2 - np.abs(X - px), ph / 2 - np.abs(Y - py)) + 0.02 * fft_noise(shape, 62, 2, 4, 60)
        m = smoothstep(-0.01, 0.03, ed)
        a = mix(a, a * shade + 0.004, m)
        joint = np.exp(-(ed / 0.035) ** 2)
        a = mix(a, np.broadcast_to(srgb(0x2F2E2D), a.shape), 0.55 * joint)
        z = z + 0.004 * m
    # Paint: edge lines and a dashed centre line, scuffed off in the tracks.
    wear = smoothstep(-0.9, 0.7, fft_noise(shape, 63, 1.2, 12, 200) + 0.55 * fft_noise(shape, 64, 2.4, 1, 14))
    paint = np.maximum(1 - smoothstep(0.055, 0.075, np.abs(X - 0.55)), 1 - smoothstep(0.055, 0.075, np.abs(X - 7.45)))
    dash = (1 - smoothstep(0.05, 0.07, np.abs(X - 4.0))) * ((Y % 8.0 > 1.0) & (Y % 8.0 < 5.0))
    paint = np.maximum(paint, dash) * (0.25 + 0.75 * wear)
    a = mix(a, np.broadcast_to(srgb(0xCFCBBF), a.shape), 0.85 * paint)
    # Edges: broken asphalt with sand and grass washed over it.
    edge = np.minimum(X, 8 - X) + 0.10 * fft_noise(shape, 65, 2.0, 3, 60) + 0.05 * fft_noise(shape, 66, 1.0, 20)
    dirt = 1 - smoothstep(0.05, 0.42, edge)
    soil = np.broadcast_to(srgb(0x7B6C54), a.shape) * (1 + 0.2 * fft_noise(shape, 67, 0.8, 40)[..., None])
    a = mix(a, soil, dirt)
    z = z - 0.02 * dirt + 0.004 * dirt * fft_noise(shape, 68, 0.8, 40)
    return z, a, (8.0, 16.0), (512, 1024)


@texture
def track():
    """The unpaved lake track, 6 m wide and 12 m long: two sandy ruts, grass
    down the middle and on the sides. u runs across, v along."""
    shape = (N, N // 2)
    h, w = shape
    X, Y = np.meshgrid((np.arange(w) + 0.5) / w * 6.0, (np.arange(h) + 0.5) / h * 12.0)
    wander = 0.10 * fft_noise(shape, 71, 2.8, 1, 5)
    rut = np.maximum(np.exp(-((X - 1.7 + wander) / 0.62) ** 4), np.exp(-((X - 4.3 + wander) / 0.62) ** 4))
    pebble = fft_noise(shape, 72, 0.6, 40)
    soil = np.broadcast_to(srgb(0x94805F), (h, w, 3)) * (1 + 0.13 * pebble[..., None])
    soil = soil * (1 + 0.10 * fft_noise(shape, 73, 2.4, 1, 20)[..., None])
    stone = smoothstep(1.9, 2.3, fft_noise(shape, 74, 0.9, 25, 140))
    soil = mix(soil, np.broadcast_to(srgb(0xA9A296), soil.shape), stone)
    z = -0.05 * rut + 0.004 * pebble + 0.010 * stone + 0.02 * fft_noise(shape, 75, 2.8, 1, 12)
    # Tread marks in the ruts.
    tread = rut * (0.5 + 0.5 * np.sin(2 * np.pi * (Y * 9 + np.abs((X * 6) % 1 - 0.5) * 2))) * smoothstep(0, 1, fft_noise(shape, 76, 2.4, 1, 6))
    z = z - 0.006 * tread
    tuft = fft_noise(shape, 77, 0.55, 50) + 0.8 * fft_noise(shape, 78, 2.0, 3, 40)
    green = smoothstep(-0.2, 0.9, 1.1 - 2.4 * rut + 0.65 * tuft)
    grass = mix(np.broadcast_to(srgb(0x4F6A2C), soil.shape), np.broadcast_to(srgb(0x8A8A48), soil.shape),
                smoothstep(-1, 1.5, fft_noise(shape, 79, 1.0, 20)))
    grass = grass * (1 + 0.30 * fft_noise(shape, 80, 0.2, 100)[..., None])
    z = z + 0.045 * green * (0.6 + 0.4 * fft_noise(shape, 80, 0.2, 100))
    return z, mix(soil, grass, green), (6.0, 12.0), (512, 1024)


@texture
def planks():
    """Jetty deck: silvery pine boards across, nail heads, 3 m square.
    v runs along the jetty."""
    r = c.rng(91)
    e, i, gap = bricks(1, 20, 92, joint=0.07, offset=np.zeros(20), aspect=20, wobble=0.0)
    y, x = np.mgrid[0:N, 0:N] / N
    grain = fft_noise((N, N), 93, 1.0, 20)
    streak = streaks((N, N), 94, 0.4, 9, 1)
    z = 0.02 * smoothstep(0, 0.10, e) + (0.006 * r.random(20))[i] + 0.0010 * streak + 0.0004 * grain
    a = jitter(i, 95, 0.13, srgb(0x9A9184))
    a = mix(a, a * np.array([1.12, 0.96, 0.78]), smoothstep(0.55, 0.8, r.random(20)[i]))
    a = a * (1 + 0.16 * streak[..., None] + 0.05 * grain[..., None])
    a = mix(a, a * 0.45, smoothstep(1.5, 2.6, fft_noise((N, N), 96, 1.5, 6, 60)) * 0.8)
    nail = np.zeros((N, N))
    for k in range(20):
        for nx in (0.08, 0.5, 0.92):
            for dy in (0.3, 0.7):
                nail = np.maximum(nail, np.exp(-(((x - nx - 0.004 * r.normal()) * N / 3.2) ** 2 + ((y - (k + dy) / 20) * N / 3.2) ** 2)))
    a = mix(a, np.broadcast_to(srgb(0x3A2F28), a.shape), 0.8 * nail)
    a = mix(a, np.broadcast_to(srgb(0x15130F), a.shape), gap)
    return z - 0.05 * gap, a, (3.0, 3.0), (512, 512)


# --- roofs and walls (seen from the front: v runs down the surface) --------

@texture
def tiles():
    """Red clay pantiles with lichen, 3 m wide and high."""
    cols, rows = 14, 9
    y, x = np.mgrid[0:N, 0:N] / N
    u, v = x * cols + 0.03 * fft_noise(N, 101, 2.6, 1, 10), y * rows + 0.05 * fft_noise(N, 102, 2.6, 1, 14)
    col, row = np.floor(u).astype(int) % cols, np.floor(v).astype(int) % rows
    fu, fv = u % 1, v % 1
    wave = np.where(fu < 0.68, np.sin(np.pi * fu / 0.68), -0.45 * np.sin(np.pi * (fu - 0.68) / 0.32))
    i = row * cols + col
    r = c.rng(103)
    lift = (0.010 * r.random(rows * cols))[i]
    # Every tile lies on the one below: thick at its lower edge.
    z = 0.035 * wave + 0.045 * fv + lift + 0.0008 * fft_noise(N, 104, 1.0, 40)
    a = jitter(i, 105, 0.15, srgb(0x9C5F48))
    a = mix(a, a * np.array([0.62, 0.58, 0.60]), smoothstep(0.8, 0.97, r.random(rows * cols)[i]))
    a = a * (1 + 0.08 * fft_noise(N, 106, 1.0, 30)[..., None])
    lichen = smoothstep(1.1, 2.1, fft_noise(N, 107, 1.4, 5, 120) + 0.5 * fft_noise(N, 108, 2.6, 1, 8))
    a = mix(a, np.broadcast_to(srgb(0x8E8C63), a.shape), 0.65 * lichen)
    a = mix(a, a * 0.55, smoothstep(0.82, 1.0, 1 - fv) * 0.5)
    return z, a, (3.0, 3.0), (512, 512)


@texture
def thatch():
    """Reed thatch, bundles running down the roof, 3 m."""
    streak = streaks(N, 111, 0.4, 26, 0)
    y, x = np.mgrid[0:N, 0:N] / N
    layer = (y * 4 + 0.10 * fft_noise(N, 112, 2.4, 2, 30)) % 1.0
    z = 0.012 * streak + 0.045 * layer + 0.02 * fft_noise(N, 113, 2.6, 2, 14)
    a = np.broadcast_to(srgb(0x86765A), (N, N, 3)) * (1 + 0.24 * streak[..., None])
    a = a * (1 + 0.12 * fft_noise(N, 114, 2.4, 1, 10)[..., None])
    a = mix(a, a * 0.6, 1 - smoothstep(0.0, 0.10, layer))
    a = mix(a, np.broadcast_to(srgb(0x5D6637), a.shape), 0.55 * smoothstep(0.7, 2.2, fft_noise(N, 115, 2.4, 1, 24)))
    return z, a, (3.0, 3.0), (512, 512)


@texture
def slate():
    """Dark wooden shingles for the boathouses and the church spire, 2.5 m."""
    e, i, gap = bricks(16, 10, 121, joint=0.05, offset=0.5, aspect=0.8, wobble=0.01)
    y, x = np.mgrid[0:N, 0:N] / N
    fv = (y * 10) % 1.0
    r = c.rng(122)
    n = int(i.max()) + 1
    streak = streaks(N, 123, 0.4, 20, 0)
    z = 0.022 * fv + (0.007 * r.random(n))[i] - 0.012 * gap + 0.001 * streak
    a = jitter(i, 124, 0.20, srgb(0x5E5550)) * (1 + 0.14 * streak[..., None])
    a = mix(a, np.broadcast_to(srgb(0x6E7355), a.shape), 0.45 * smoothstep(0.9, 2.2, fft_noise(N, 125, 2.0, 2, 40)))
    a = mix(a, a * 0.4, gap)
    return z, a, (2.5, 2.5), (512, 512)


@texture
def brick():
    """Old red brick, English garden bond-ish, 2.6 m wide and high."""
    e, i, gap = bricks(10, 34, 131, joint=0.10, offset=0.5, aspect=3.4, wobble=0.006)
    r = c.rng(132)
    n = int(i.max()) + 1
    z = 0.009 * smoothstep(0.05, 0.22, e) + (0.004 * r.random(n))[i] + 0.0008 * fft_noise(N, 133, 1.0, 40)
    a = jitter(i, 134, 0.16, srgb(0x9C5643))
    a = mix(a, a * np.array([0.55, 0.5, 0.52]), smoothstep(0.86, 0.95, r.random(n)[i]))
    a = a * (1 + 0.10 * fft_noise(N, 135, 1.0, 30)[..., None])
    a = mix(a, np.broadcast_to(srgb(0xA89E8E), a.shape), 0.9 * gap)
    a = mix(a, a * 0.72, smoothstep(0.4, 2.4, fft_noise(N, 136, 2.6, 1, 10)))
    return z, a, (2.6, 2.6), (512, 512)


@texture
def fieldstone():
    """Split granite boulders in lime mortar: footings, bridge, garden walls,
    3.2 m wide and 1.6 m high."""
    shape = (N // 2, N)
    pts = c.relaxed_points(70, 141, 5)
    d, i = worley(shape, pts, 2, (2.0, 1.0))
    edge = (d[..., 1] - d[..., 0]) * np.sqrt(35) + 0.04 * fft_noise(shape, 142, 1.6, 8, 60)
    r = c.rng(143)
    n = int(i.max()) + 1
    z = 0.05 * np.clip(edge / 0.5, 0, 1) ** 0.5 * (0.7 + 0.5 * r.random(n))[i]
    z = z + 0.006 * fft_noise(shape, 144, 2.0, 6)
    base = np.array([srgb(0x8C8580), srgb(0x9A7F72), srgb(0x6F6F70), srgb(0xA39884)])[r.integers(0, 4, n)]
    a = base[i] * (1 + 0.14 * fft_noise(shape, 145, 0.6, 40)[..., None]) * (0.85 + 0.3 * r.random(n))[i][..., None]
    gap = 1 - smoothstep(0.06, 0.20, edge)
    mortar = np.broadcast_to(srgb(0xA79E8A), a.shape) * (1 + 0.08 * fft_noise(shape, 146, 1.0, 30)[..., None])
    a = mix(a, mortar, gap)
    a = mix(a, np.broadcast_to(srgb(0x5F6B3B), a.shape), 0.5 * smoothstep(1.0, 2.2, fft_noise(shape, 147, 2.2, 2, 40)))
    return z, a, (3.2, 1.6), (512, 256)


@texture
def plaster():
    """Lime plaster with stains and hairline cracks, off-white, 4 m."""
    z = 0.003 * fft_noise(N, 151, 2.4, 3, 80) + 0.0006 * fft_noise(N, 152, 0.8, 80)
    a = np.broadcast_to(srgb(0xD6CDB9), (N, N, 3)) * (1 + 0.03 * fft_noise(N, 153, 1.6, 8)[..., None])
    a = mix(a, a * np.array([0.80, 0.76, 0.68]), smoothstep(0.3, 2.6, fft_noise(N, 154, 2.6, 1, 14)))
    n1 = fft_noise(N, 155, 2.2, 2, 50)
    gy, gx = np.gradient(n1)
    crack = (1 - smoothstep(0.4, 1.4, np.abs(n1) / (np.hypot(gx, gy) + 1e-4))) * smoothstep(0.9, 1.7, fft_noise(N, 156, 2.6, 1, 6))
    a = mix(a, a * 0.55, crack)
    return z - 0.003 * crack, a, (4.0, 4.0), (512, 512)


@texture
def boards():
    """Tarred vertical barn boards with cover strips, 3 m."""
    e, i, gap = bricks(16, 1, 161, joint=0.0, offset=np.zeros(1), aspect=1.0, wobble=0.0)
    y, x = np.mgrid[0:N, 0:N] / N
    fu = (x * 16) % 1.0
    strip = smoothstep(0.80, 0.84, fu) * (1 - smoothstep(0.96, 1.0, fu))
    streak = streaks(N, 162, 0.4, 7, 0)
    col = np.floor(x * 16).astype(int) % 16
    r = c.rng(163)
    z = 0.022 * strip + (0.008 * r.random(16))[col] + 0.0014 * streak
    a = (srgb(0x6B5745) * np.clip(1 + 0.14 * r.normal(size=(16, 1)), 0.6, 1.4))[col]
    a = a * (1 + 0.20 * streak[..., None]) * (1 + 0.06 * fft_noise(N, 164, 1.0, 30)[..., None])
    a = mix(a, np.broadcast_to(srgb(0x8A8378), a.shape), 0.35 * smoothstep(0.2, 2.0, fft_noise(N, 166, 2.2, 1, 30)))
    seam = np.exp(-(np.minimum(fu, 1 - fu) / 0.02) ** 2)
    return z - 0.02 * seam, mix(a, a * 0.25, seam), (3.0, 3.0), (512, 512)


@texture
def birchbark():
    """Birch bark: white, black lenticels and scars, 0.8 m round, 1.6 m up."""
    shape = (N, N // 2)
    band = streaks(shape, 171, 0.3, 7, 1)
    marks = smoothstep(1.5, 2.1, band + 0.35 * fft_noise(shape, 172, 1.0, 10))
    scar = smoothstep(1.75, 2.3, fft_noise(shape, 173, 2.0, 3, 24))
    a = np.broadcast_to(srgb(0xCFC9BE), (*shape, 3)) * (1 + 0.05 * band[..., None])
    a = mix(a, a * np.array([0.80, 0.70, 0.58]), smoothstep(0.6, 2.2, fft_noise(shape, 174, 2.2, 1, 12)))
    dark = np.clip(marks * 0.8 + scar, 0, 1)
    a = mix(a, np.broadcast_to(srgb(0x35302B), a.shape), dark)
    return 0.004 * dark + 0.0015 * band, a, (0.8, 1.6), (128, 256)


@texture
def bark():
    """Deeply furrowed bark for pines, limes and willows, 1 m round, 2 m up."""
    shape = (N, N // 2)
    furrow = streaks(shape, 181, 0.9, 40, 0, low=6)
    furrow = furrow + 0.7 * fft_noise(shape, 182, 1.8, 6, 60)
    ridge = smoothstep(-0.9, 0.8, furrow)
    a = mix(np.broadcast_to(srgb(0x2E241C), (*shape, 3)), np.broadcast_to(srgb(0x86705A), (*shape, 3)), ridge)
    a = a * (1 + 0.14 * fft_noise(shape, 183, 0.8, 30)[..., None])
    a = mix(a, np.broadcast_to(srgb(0x6F7453), a.shape), 0.35 * smoothstep(0.7, 2.0, fft_noise(shape, 184, 2.0, 2, 24)))
    return 0.035 * ridge + 0.003 * fft_noise(shape, 185, 1.0, 20), a, (1.0, 2.0), (128, 256)


# --- strips: one ground giving way to another ------------------------------
# u runs across the strip and v along it (STRIP_M metres per repeat).

STRIP_M = 5.3
TILE_M = {"FOREST": 5.3, "MEADOW": 5.3, "GRASS": 5.3, "SAND": 4.0, "GRAVEL": 3.5}
STRIPS = {}


def strip(fn):
    STRIPS[fn.__name__.upper()] = fn
    return fn


def baked(name, width_m, shape, turn=False):
    """A stored tile's colours (linear) laid over a strip of this width."""
    from PIL import Image
    from scipy.ndimage import map_coordinates
    img = np.asarray(Image.open(os.path.join(c.TRACK_ASSETS, "textures", name + ".png")).convert("RGB")) / 255.0
    img = np.where(img <= 0.04045, img / 12.92, ((img + 0.055) / 1.055) ** 2.4)
    if turn:
        img = img.transpose(1, 0, 2)
    h, w = shape
    n = img.shape[0]
    repeat = max(1, round(STRIP_M / TILE_M[name]))
    y = (np.arange(h) + 0.5) / h * n * repeat - 0.5
    x = (np.arange(w) + 0.5) / w * width_m / TILE_M[name] * n - 0.5
    co = np.meshgrid(y, x, indexing="ij")
    return np.stack([map_coordinates(img[..., k], co, order=1, mode="grid-wrap") for k in range(3)], -1)


def edge_mask(shape, seed, a=0.35, b=0.65, slow=0.16, fine=0.12):
    """0 on the inner side, 1 on the outer one, with a ragged border."""
    h, w = shape
    u = (np.arange(w) + 0.5)[None] / w
    square = (h, h)
    n = slow * fft_noise(square, seed, 2.4, 2, 12)[:, :w] + fine * fft_noise(square, seed + 1, 0.8, 10, 120)[:, :w]
    fade = np.sin(np.pi * u) ** 0.7        # the borders themselves stay clean
    return smoothstep(a, b, u + n * fade)


@strip
def formead():
    """Forest floor (u = 0) to meadow (u = 1), 5.8 m."""
    shape = (512, 512)
    return mix(baked("FOREST", 5.8, shape), baked("MEADOW", 5.8, shape), edge_mask(shape, 201, 0.25, 0.7, 0.2, 0.14))


@strip
def sandmead():
    """Beach sand to meadow, 5.8 m."""
    shape = (512, 512)
    m = edge_mask(shape, 211, 0.38, 0.62, 0.17, 0.09)
    sand = baked("SAND", 5.8, shape)
    dirt = sand * np.array([0.62, 0.58, 0.50])
    sand = mix(sand, dirt, smoothstep(0.0, 0.5, m) * (1 - m))
    return mix(sand, baked("MEADOW", 5.8, shape), m)


@strip
def gravgras():
    """Gravel yard to mown grass, 3.2 m."""
    shape = (512, 256)
    return mix(baked("GRAVEL", 3.2, shape), baked("GRASS", 3.2, shape), edge_mask(shape, 221, 0.38, 0.62, 0.16, 0.16))


@strip
def verge():
    """Roadside: grit washed off the road (u = 0) to meadow, 2 m."""
    shape = (512, 256)
    grit = baked("GRAVEL", 2.0, shape) * np.array([0.80, 0.74, 0.62])
    return mix(grit, baked("MEADOW", 2.0, shape), edge_mask(shape, 231, 0.18, 0.50, 0.15, 0.17))


@strip
def bank():
    """The natural shore, 5 m: meadow (u = 0), trodden earth, pebbles and
    then the shallow bed, greener and darker with depth (water at 0.58)."""
    shape = (512, 512)
    h, w = shape
    u = (np.arange(w) + 0.5)[None] / w + 0.05 * fft_noise(shape, 241, 2.4, 2, 12) * np.sin(np.pi * (np.arange(w) + 0.5) / w)[None]
    grass = baked("MEADOW", 5.0, shape)
    earth = np.broadcast_to(srgb(0x6D5C42), (*shape, 3)) * (1 + 0.16 * fft_noise(shape, 242, 1.2, 8)[..., None])
    z, i, gap = stones(2600, 243, 0.02, size=512, steps=1, gap=0.2)
    pebble = jitter(i, 244, 0.25, srgb(0xA39B8C)) * (0.30 + 0.85 * z / z.max() * (1 - 0.5 * gap))[..., None]
    out = mix(grass, earth, smoothstep(0.26, 0.40, u + 0.05 * fft_noise(shape, 245, 0.8, 12, 120)))
    out = mix(out, pebble, smoothstep(0.42, 0.52, u + 0.05 * fft_noise(shape, 246, 1.0, 8, 90)))
    wet = smoothstep(0.50, 0.57, u)
    out = out * (1 - 0.38 * wet[..., None])
    return mix(out, out * np.array([0.42, 0.62, 0.50]), smoothstep(0.60, 1.0, u))


@strip
def kerbs():
    """Granite kerbstones a metre long, 2 m of them."""
    shape = (256, 32)
    y = (np.arange(256) + 0.5) / 256 * 2
    joint = np.exp(-(np.minimum(y % 1.0, 1 - y % 1.0) / 0.012) ** 2)[:, None] * np.ones((1, 32))
    a = np.broadcast_to(srgb(0x9C9790), (*shape, 3)) * (1 + 0.09 * fft_noise(shape, 251, 0.5, 6)[..., None])
    return mix(a * np.where(y < 1, 1.0, 0.92)[:, None, None], np.broadcast_to(srgb(0x4A463E), a.shape), joint)


@strip
def water():
    """Ripples for the translucent sheet over the lake's mirror image, 8 m."""
    n = 256
    fy, fx = np.meshgrid(np.fft.fftfreq(n) * n, np.fft.rfftfreq(n) * n, indexing="ij")
    f = np.hypot(fx, fy)
    wind = np.abs(fx * 0.35 + fy * 0.94) / np.maximum(f, 1e-6)
    amp = np.where((f >= 4) & (f < 60), wind ** 2 / np.maximum(f, 1) ** 1.35, 0)
    z = np.fft.irfft2(amp * np.exp(2j * np.pi * c.rng(261).random(f.shape)), s=(n, n))
    z = z / z.std()
    slope = np.gradient(np.pad(z, 1, mode="wrap"), axis=0)[1:-1, 1:-1]
    slope = slope / slope.std()
    a = mix(np.broadcast_to(srgb(0x35606A), (n, n, 3)), np.broadcast_to(srgb(0x8FAFBB), (n, n, 3)), smoothstep(-0.6, 2.4, slope))
    return mix(a, np.broadcast_to(srgb(0x1E444C), a.shape), 0.7 * smoothstep(0.4, 2.2, -slope))


def bake_strip(name):
    """Compose one strip from baked tiles and store it."""
    path = os.path.join(c.TRACK_ASSETS, "textures", name + ".png")
    c.save_texture(path, np.clip(STRIPS[name](), 0, 1))
    print("composed", name, os.path.getsize(path) // 1024, "KB", flush=True)


def bake(name):
    """Render one texture and store it under assets/tracks/lakeside/textures."""
    z, a, size, res = TEXTURES[name]()
    img = c.render_relief(z, np.clip(a, 0.002, 0.95), size, res)
    path = os.path.join(c.TRACK_ASSETS, "textures", name + ".png")
    c.save_texture(path, img)
    print("baked", name, os.path.getsize(path) // 1024, "KB", flush=True)


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("-")]
    for n in args or [*TEXTURES, *STRIPS]:
        (bake if n in TEXTURES else bake_strip)(n)
