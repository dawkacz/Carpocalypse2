"""Build the lakeside trees, bushes and reeds from the baked leaf cards.

    <blender python> scripts/testdata/blender/lakeside/plants.py

A tree is a solid trunk with a few boughs and a crown of bent cards that face
outwards like the scales of a cone, so the sun shades the whole crown.
"""
import math
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common as c  # noqa: E402
from modelkit import Model  # noqa: E402


def sphere(n, r, low=-1.0):
    """``n`` directions spread evenly over a sphere, none below ``low``."""
    k = np.arange(n) + 0.5
    y = 1 - (1 - low) * k / n
    a = k * 2.39996 + r.random() * 6.283
    s = np.sqrt(np.maximum(1 - y * y, 0))
    return np.stack([np.cos(a) * s, y, np.sin(a) * s], 1)


def crown(m, r, centre, radii, n, size, texture, low=-0.55, tilt=0.35, bulge=0.22):
    """Cover an ellipsoid with ``n`` cards of about ``size`` metres."""
    centre, radii = np.asarray(centre, float), np.asarray(radii, float)
    for d in sphere(n, r, low):
        p = centre + d * radii * (0.70 + 0.16 * r.random())
        normal = d / radii + tilt * r.normal(size=3) / radii.mean()
        w = size * (0.85 + 0.35 * r.random())
        m.card(p, normal, w, w, texture, bulge, roll=0.35 * r.normal(), flip=r.random() < 0.5)
    # A few cards through the middle, so one cannot look right through.
    for a in (0.3, 1.35, 2.4):
        m.card(centre, (math.cos(a), 0.15, math.sin(a)), radii[0] * 1.5, radii[1] * 1.5, texture, 0.05)


def trunk(m, r, height, r0, r1, texture, lean=0.03, sides=7, around=2, along=2.0, flare=1.35):
    y = np.linspace(-0.15, height, 6)
    x = np.cumsum(r.normal(size=6)) * lean * height / 6
    z = np.cumsum(r.normal(size=6)) * lean * height / 6
    rad = np.linspace(r0, r1, 6)
    rad[0] *= flare
    p = np.stack([x - x[0], y, z - z[0]], 1)
    m.tube(p, rad, sides, texture, around, along)
    return p


def boughs(m, r, base, n, y0, y1, reach, rise, r0, texture):
    for k in range(n):
        a = k * 2.4 + r.random()
        y = y0 + (y1 - y0) * (k + 0.5) / n
        q = np.array([np.interp(y, base[:, 1], base[:, i]) for i in range(3)])
        e = q + np.array([math.cos(a) * reach, rise * (0.8 + 0.4 * r.random()), math.sin(a) * reach])
        mid = (q + e) / 2 + (0, 0.08 * reach, 0)
        m.tube([q, mid, e], [r0, r0 * 0.7, r0 * 0.3], 4, texture, 1, 2.0)


def lime(seed, height, spread):
    """A village lime: short stout trunk, dense round crown."""
    r, m = c.rng(seed), Model()
    t = trunk(m, r, height * 0.52, 0.30, 0.16, "BARK")
    boughs(m, r, t, 5, height * 0.24, height * 0.42, spread * 0.6, height * 0.17, 0.10, "BARK")
    crown(m, r, (t[-1][0], height * 0.60, t[-1][2]), (spread, height * 0.38, spread), 34, spread * 0.95, "LIME")
    return m


def birch(seed, height, spread):
    """A birch: slim white trunk up into a light, drooping crown."""
    r, m = c.rng(seed), Model()
    t = trunk(m, r, height * 0.88, 0.15, 0.04, "BIRCHBARK", 0.05, 6, 1, 1.6)
    boughs(m, r, t, 6, height * 0.35, height * 0.75, spread * 0.6, height * 0.07, 0.045, "BIRCHBARK")
    for k, (y, s) in enumerate(((0.45, 0.85), (0.62, 1.0), (0.78, 0.80), (0.92, 0.50))):
        at = np.array([np.interp(y * height, t[:, 1], t[:, i]) for i in (0, 2)])
        crown(m, r, (at[0], y * height, at[1]), (spread * s, height * 0.13, spread * s), 9 - k, spread * 1.0, "BIRCH", -0.8)
    return m


def pine(seed, height, spread):
    """A forest pine: a tall bare trunk with a flat crown at the top."""
    r, m = c.rng(seed), Model()
    t = trunk(m, r, height * 0.93, 0.22, 0.06, "BARK", 0.02, 7, 1, 2.0)
    boughs(m, r, t, 6, height * 0.55, height * 0.85, spread * 0.75, height * 0.04, 0.055, "BARK")
    for k, (y, s) in enumerate(((0.62, 0.70), (0.74, 1.0), (0.86, 0.85), (0.96, 0.5))):
        crown(m, r, (0, y * height, 0), (spread * s, height * 0.075, spread * s), 9 - k, spread * 1.05, "PINE", -0.5, bulge=0.18)
    return m


def spruce(seed, height, spread):
    """A spruce: tiers of drooping boughs down to the ground."""
    r, m = c.rng(seed), Model()
    trunk(m, r, height * 0.97, 0.20, 0.02, "BARK", 0.0, 6, 1, 2.0)
    tiers = 14
    for k in range(tiers):
        f = k / (tiers - 1)
        y = height * (0.13 + 0.85 * f)
        reach = spread * (1 - f) ** 0.9 + 0.30
        n = 6 if k < 5 else 5 if k < 9 else 4
        for j in range(n):
            a = (j + 0.5 * (k % 2) + 0.2 * r.normal()) * 2 * math.pi / n
            out = np.array([math.cos(a), 0, math.sin(a)])
            side = np.array([-out[2], 0, out[0]])
            w = reach * 0.98
            p0 = np.array([0, y, 0])
            p1 = p0 + out * reach + (0, -0.34 * reach - 0.10, 0)
            up = np.array([0, 0.18 * reach, 0])
            mid = (p0 + p1) / 2 + up * 1.3
            m.add([p0 - side * w / 2, p1 - side * w / 2 - up, p1 + side * w / 2 - up, p0 + side * w / 2, mid],
                  [(0, 1), (1, 1), (1, 0), (0, 0), (0.5, 0.5)], [(0, 4, 1), (1, 4, 2), (2, 4, 3), (3, 4, 0)], "SPRUCE")
    return m


def willow(seed, height, spread):
    """A weeping willow for the shore: curtains of hanging strands."""
    r, m = c.rng(seed), Model()
    t = trunk(m, r, height * 0.45, 0.42, 0.26, "BARK", 0.05)
    boughs(m, r, t, 7, height * 0.30, height * 0.44, spread * 0.65, height * 0.32, 0.14, "BARK")
    for ring_r, y, n, w, h in ((1.0, 0.66, 13, 3.0, 5.2), (0.72, 0.84, 10, 2.9, 4.8), (0.38, 0.97, 7, 2.6, 4.2)):
        for k in range(n):
            a = (k + 0.3 * r.normal()) * 2 * math.pi / n
            o = np.array([math.cos(a), 0.25, math.sin(a)])
            p = (o[0] * spread * ring_r, y * height * (0.94 + 0.1 * r.random()), o[2] * spread * ring_r)
            m.card(p, o, w, h * height / 9, "WILLOW", 0.12, anchor=0.9, flip=r.random() < 0.5)
    for a in (0.2, 1.2, 2.2):
        m.card((0, height * 0.93, 0), (math.cos(a), 0.9, math.sin(a)), spread * 1.5, spread * 1.3, "WILLOW", 0.18)
    return m


def bush(seed, size):
    r, m = c.rng(seed), Model()
    for k in range(6):
        a = k * math.pi / 3 + 0.2 * r.normal()
        o = np.array([math.cos(a), 0.3, math.sin(a)])
        m.card((o[0] * size * 0.32, size * 0.33, o[2] * size * 0.32), o, size * 1.25, size * 0.85, "BUSH", 0.18)
    m.card((0, size * 0.52, 0), (0.15, 1, 0.1), size * 1.1, size * 1.1, "BUSH", 0.12)
    return m


def reeds(seed, n, spread):
    """A clump of reeds; its foot is under water."""
    r, m = c.rng(seed), Model()
    for k in range(n):
        a = k * 2.4 + r.random()
        d = spread * math.sqrt((k + 0.3) / n)
        s = 0.85 + 0.35 * r.random()
        m.card((math.cos(a) * d, 0.95 * s - 0.30, math.sin(a) * d), (math.cos(a * 1.7), 0.05, math.sin(a * 1.7)), 2.2 * s, 2.2 * s, "REEDS", 0.06, flip=r.random() < 0.5)
    return m


def tallgrass(seed, n, spread):
    r, m = c.rng(seed), Model()
    for k in range(n):
        a = k * 2.4 + r.random()
        d = spread * math.sqrt((k + 0.3) / n)
        s = 0.7 + 0.4 * r.random()
        m.card((math.cos(a) * d, 0.40 * s, math.sin(a) * d), (math.cos(a * 1.7), 0.10, math.sin(a * 1.7)), 1.9 * s, 0.85 * s, "TALLGRASS", 0.05, flip=r.random() < 0.5)
    return m


TREELINE_M = (46.0, 20.7)      # the distant wood's picture, metres


def treeline():
    """Photograph a stand of the trees above for the woods on the horizon."""
    from modelkit import place
    w, h = TREELINE_M
    c.reset(samples=64, sky=0.7, sun=0.5, sun_dir=(-0.35, -0.7, 0.75))
    r = c.rng(31)
    kinds = ["PINE1", "SPRUCE1", "BIRCH1", "PINE2", "SPRUCE1", "LIME1", "PINE1", "BIRCH2"]
    for k in range(62):
        # Behind the picture's borders the same trees again, so it tiles.
        x, depth = (k * 0.618 % 1.0) * w, 1.0 + 9 * r.random()
        name, yaw, scale = kinds[k % len(kinds)], r.random() * 6.28, 0.85 + 0.30 * r.random()
        for ox in (-w, 0, w):
            if -w / 2 - 5 < x - w / 2 + ox < w / 2 + 5:
                place(name, (x - w / 2 + ox, depth, -h / 2 - 0.3), yaw, scale)
                if k % 3 == 0:
                    place("BUSH1", (x - w / 2 + ox + 1.7, 0.4 + 0.1 * depth, -h / 2 - 0.2), yaw, 1.2)
    c.ortho_camera((0, 0, 0), w, "front", h)
    img = c.render(1024, 460)
    a = np.where(img[..., 3] > 0.45, 1.0, 0.0)
    a[:1] = 0
    rgb = img[..., :3] / np.maximum(img[..., 3:], 1e-3) * 2.15
    c.save_texture(os.path.join(c.TRACK_ASSETS, "textures", "TREELINE.png"), rgb, a)
    print("baked TREELINE cover %.2f" % a.mean())


if __name__ == "__main__":
    lime(1, 11.0, 3.9).save("LIME1", "village lime")
    lime(2, 8.5, 3.2).save("LIME2", "smaller lime")
    birch(3, 13.0, 2.3).save("BIRCH1", "birch")
    birch(4, 10.0, 1.9).save("BIRCH2", "young birch")
    pine(5, 17.0, 2.9).save("PINE1", "tall pine")
    pine(6, 13.5, 2.5).save("PINE2", "pine")
    spruce(7, 14.0, 2.9).save("SPRUCE1", "spruce")
    spruce(8, 8.0, 2.1).save("SPRUCE2", "young spruce")
    willow(9, 9.0, 3.7).save("WILLOW1", "weeping willow")
    bush(10, 2.3).save("BUSH1", "hazel bush")
    reeds(11, 7, 1.9).save("REEDS1", "reed bed")
    reeds(12, 4, 1.0).save("REEDS2", "small reed clump")
    tallgrass(13, 5, 1.3).save("TGRASS1", "roadside flowers")
    treeline()
