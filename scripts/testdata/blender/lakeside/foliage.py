"""Render the lakeside plants: ground cover seen from above and cut-out cards.

    <blender python> scripts/testdata/blender/lakeside/foliage.py [NAME ...]

Ground cover (GRASS, FOREST, MEADOW) is modelled blade by blade on a torus, so
the tiles repeat without a seam. The cards (branches, reeds, tall grass) are
rendered from the front; what is not plant is clear.
"""
import os
import sys

import bpy
import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common as c  # noqa: E402
from common import srgb  # noqa: E402

TILE = 5.3  # metres; one game unit
GROUND, CARDS = {}, {}
# Turf shades itself almost black in depth; this lifts it to a sunny green.
GAIN = {"GRASS": 1.75, "MEADOW": 1.6, "FOREST": 1.5, "LIME": 1.9, "BIRCH": 1.45, "PINE": 1.9, "SPRUCE": 2.0,
        "WILLOW": 1.35, "BUSH": 1.8, "REEDS": 1.15, "TALLGRASS": 1.15, "FLOWERS": 1.4}


def ground(fn):
    GROUND[fn.__name__.upper()] = fn
    return fn


def card(width, height, res):
    """Register a card ``width`` x ``height`` metres rendered at ``res``."""
    def deco(fn):
        CARDS[fn.__name__.upper()] = (fn, width, height, res)
        return fn
    return deco


class Leaves:
    """Collects thin leaves, blades and twigs into one coloured mesh."""

    def __init__(self):
        self.v, self.f, self.col, self.n = [], [], [], 0

    def blades(self, base, direction, length, width, colour, bend=0.3, side=None, segments=3, tip=0.05,
               belly=0.35):
        """Pointed blades (grass, leaves, needles).

        ``base``, ``direction`` [n, 3]; ``length``, ``width`` [n]; ``colour``
        [n, 3]. They widen until ``belly`` of the length and bend down by
        ``bend`` x length. ``side`` [n, 3] is the direction of the width.
        """
        base, d = np.asarray(base, float), np.asarray(direction, float)
        n = len(base)
        d = d / np.linalg.norm(d, axis=1, keepdims=True)
        if side is None:
            side = np.cross(d, c.rng(n).normal(size=(n, 3)))
        side = np.cross(np.cross(d, side), d)
        side = side / (np.linalg.norm(side, axis=1, keepdims=True) + 1e-9)
        length, width = np.broadcast_to(length, n)[:, None], np.broadcast_to(width, n)[:, None]
        bend = np.broadcast_to(bend, n)[:, None]
        rows = []
        for k in range(segments + 1):
            t = k / segments
            p = base + d * length * t + np.array([[0, 0, -1.0]]) * bend * length * t * t
            w = t / belly if t < belly else (1 - t) / (1 - belly)
            w = width * max(w, tip) * 0.5 if 0 < k else width * 0.22
            rows += [p - side * w, p + side * w]
        v = np.stack(rows, 1).reshape(-1, 3)
        m = 2 * (segments + 1)
        i0 = self.n + np.arange(n)[:, None] * m
        for k in range(segments):
            self.f.append(np.concatenate([i0 + 2 * k, i0 + 2 * k + 1, i0 + 2 * k + 3, i0 + 2 * k + 2], 1))
        self.v.append(v)
        self.col.append(np.repeat(np.broadcast_to(colour, (n, 3)), m, 0))
        self.n += len(v)

    def tube(self, points, radius, colour, sides=5):
        """A twig through ``points`` [k, 3], ``radius`` per point."""
        p = np.asarray(points, float)
        r = np.broadcast_to(radius, len(p))
        d = np.gradient(p, axis=0)
        d /= np.linalg.norm(d, axis=1, keepdims=True) + 1e-9
        a = np.cross(d, [0.123, 0.98, 0.15])
        a /= np.linalg.norm(a, axis=1, keepdims=True) + 1e-9
        b = np.cross(d, a)
        ang = np.arange(sides) / sides * 2 * np.pi
        ring = p[:, None] + r[:, None, None] * (np.cos(ang)[None, :, None] * a[:, None] + np.sin(ang)[None, :, None] * b[:, None])
        idx = self.n + np.arange(len(p) * sides).reshape(len(p), sides)
        nxt = np.roll(idx, -1, 1)
        self.f.append(np.stack([idx[:-1], nxt[:-1], nxt[1:], idx[1:]], -1).reshape(-1, 4))
        self.v.append(ring.reshape(-1, 3))
        self.col.append(np.broadcast_to(colour, (len(p) * sides, 3)))
        self.n += len(p) * sides

    def wrap(self, size):
        """Repeat everything around the tile, so it tiles without a seam."""
        v, f, col, n = np.concatenate(self.v), np.concatenate(self.f), np.concatenate(self.col), self.n
        self.v, self.f, self.col, self.n = [], [], [], 0
        cx = v[f].mean(1)
        for ox in (-1, 0, 1):
            for oy in (-1, 0, 1):
                p = cx[:, :2] + (ox * size, oy * size)
                keep = np.all((p > -0.6) & (p < size + 0.6), 1)
                self.v.append(v + (ox * size, oy * size, 0))
                self.f.append(f[keep] + self.n)
                self.col.append(col)
                self.n += n

    def build(self, name="leaves", rough=0.6, translucent=0.35):
        v, f, col = np.concatenate(self.v), np.concatenate(self.f), np.concatenate(self.col)
        me = bpy.data.meshes.new(name)
        me.vertices.add(len(v))
        me.vertices.foreach_set("co", v.astype(np.float32).ravel())
        me.loops.add(f.size)
        me.loops.foreach_set("vertex_index", f.astype(np.int32).ravel())
        me.polygons.add(len(f))
        me.polygons.foreach_set("loop_start", np.arange(0, f.size, 4, dtype=np.int32))
        me.polygons.foreach_set("loop_total", np.full(len(f), 4, np.int32))
        at = me.color_attributes.new("col", "FLOAT_COLOR", "POINT")
        at.data.foreach_set("color", np.concatenate([np.clip(col, 0, 1), np.ones((len(v), 1))], 1).astype(np.float32).ravel())
        me.update()
        m = c.material(name, rough=rough, spec=0.25, translucent=translucent)
        nt = m.node_tree
        node = nt.nodes.new("ShaderNodeVertexColor")
        node.layer_name = "col"
        for n in nt.nodes:
            if n.type == "BSDF_PRINCIPLED":
                nt.links.new(node.outputs[0], n.inputs["Base Color"])
            if n.type == "BSDF_TRANSLUCENT":
                nt.links.new(node.outputs[0], n.inputs[0])
        me.materials.append(m)
        return c.link(bpy.data.objects.new(name, me))


def shades(r, n, colours, spread=0.18):
    """``n`` random mixtures of the listed sRGB colours, brighter and darker."""
    cols = np.array([srgb(x) for x in colours])
    w = r.dirichlet(np.full(len(cols), 0.6), n)
    return w @ cols * np.clip(1 + spread * r.normal(size=(n, 1)), 0.4, 1.8)


def up_dirs(r, n, lean):
    """Directions around straight up; ``lean`` is the mean sideways part."""
    d = np.concatenate([r.normal(size=(n, 2)) * lean, np.ones((n, 1))], 1)
    return d / np.linalg.norm(d, axis=1, keepdims=True)


def field(size, seed, beta=2.4, low=1, high=10):
    """A periodic noise field to sample at tile positions."""
    f = c.fft_noise(256, seed, beta, low, high)
    return lambda p: f[(p[:, 1] / size * 256).astype(int) % 256, (p[:, 0] / size * 256).astype(int) % 256]


def soil(size, colour, seed, rough=0.02):
    """The earth under the plants."""
    n = 256
    z = rough * c.fft_noise(n, seed, 2.2, 2, 60)
    a = np.broadcast_to(srgb(colour), (n, n, 3)) * (1 + 0.2 * c.fft_noise(n, seed + 1, 1.0, 8)[..., None])
    pad = 32
    z = np.pad(z, pad, mode="wrap")
    k = n + 2 * pad
    ys, xs = np.mgrid[0:k, 0:k]
    v = np.stack([(xs - pad) / n * size, (ys - pad) / n * size, z], -1).reshape(-1, 3)
    i = np.arange(k * k).reshape(k, k)
    f = np.stack([i[:-1, :-1], i[:-1, 1:], i[1:, 1:], i[1:, :-1]], -1).reshape(-1, 4)
    img = np.pad(a, ((pad, pad), (pad, pad), (0, 0)), mode="wrap")
    uv = np.stack([(xs + 0.5) / k, (ys + 0.5) / k], -1).reshape(-1, 2)
    return c.mesh_object("soil", v, f, uv, [c.material("soil", image=np.clip(img[::-1], 0, 1))])


def turf(r, g, n, lean, length, colours, seed, dry=0.0):
    """Grass blades over the tile, longer and greener in lush patches."""
    p = r.random((n, 2)) * TILE
    lush = field(TILE, seed)(p)
    base = np.concatenate([p, np.zeros((n, 1))], 1)
    ln = length * np.clip(1 + 0.12 * lush + 0.3 * r.normal(size=n), 0.35, 2.2)
    col = shades(r, n, colours, 0.20) * (1 + 0.10 * lush)[:, None]
    straw = r.random(n) < dry * np.clip(1 - 0.5 * lush, 0.2, 2)
    col[straw] = shades(r, int(straw.sum()), (0xA99B62, 0x8C7F4C), 0.15)
    g.blades(base, up_dirs(r, n, lean), ln, 0.007 + 0.004 * r.random(n), col, bend=0.45)


@ground
def grass():
    """Mown village green and verges: short turf, clover, some daisies."""
    r, g = c.rng(1), Leaves()
    soil(TILE, 0x5E6236, 2)
    turf(r, g, 210000, 0.60, 0.085, (0x7C9A42, 0x688838, 0x96A850), 3, dry=0.10)
    # Clover: three small round leaves near the ground.
    n = 5200
    p = r.random((n * 3, 2)) * TILE
    p = p[field(TILE, 5)(p) > 0.5][:n]
    n = len(p)
    for k in range(3):
        a = r.random(n) * 6.283 + k * 2.09
        d = np.stack([np.cos(a), np.sin(a), 0.35 * np.ones(n)], 1)
        g.blades(np.concatenate([p, 0.05 * np.ones((n, 1))], 1), d, 0.020, 0.022, shades(r, n, (0x3F6A2E, 0x58803C)),
                 bend=0.1, side=np.stack([-np.sin(a), np.cos(a), 0 * a], 1), belly=0.6, tip=0.5)
    n = 90
    p = r.random((n, 2)) * TILE
    for k in range(9):
        a = np.full(n, k * 0.698)
        d = np.stack([np.cos(a), np.sin(a), 0.15 * np.ones(n)], 1)
        g.blades(np.concatenate([p, 0.085 * np.ones((n, 1))], 1), d, 0.016, 0.010, srgb(0xE9E6DC), bend=0.05,
                 side=np.stack([-np.sin(a), np.cos(a), 0 * a], 1), belly=0.6, tip=0.5)
    return g


@ground
def meadow():
    """Unmown summer meadow: longer, yellower, full of seed heads."""
    r, g = c.rng(11), Leaves()
    soil(TILE, 0x55492C, 12)
    turf(r, g, 95000, 0.8, 0.20, (0x6B8038, 0x5A7030, 0x8E9450), 13, dry=0.35)
    n = 900
    p = r.random((n, 2)) * TILE
    head = shades(r, n, (0xC9A93A, 0xE4DFD0, 0x7C5FA0, 0xB4442F), 0.1)
    for k in range(6):
        a = np.full(n, k * 1.047) + r.random(n)
        d = np.stack([np.cos(a), np.sin(a), 0.4 * np.ones(n)], 1)
        g.blades(np.concatenate([p, 0.17 * np.ones((n, 1))], 1), d, 0.020, 0.013, head, bend=0.1, belly=0.6, tip=0.4)
    return g


@ground
def forest():
    """Forest floor: pine needles, old leaves, twigs, moss and bilberry."""
    r, g = c.rng(21), Leaves()
    soil(TILE, 0x4A4230, 22, 0.03)
    n = 90000
    p = r.random((n, 2)) * TILE
    a = r.random(n) * 6.283
    d = np.stack([np.cos(a), np.sin(a), 0.15 * r.normal(size=n)], 1)
    g.blades(np.concatenate([p, 0.02 + 0.03 * r.random((n, 1))], 1), d, 0.05 + 0.03 * r.random(n), 0.0045,
             shades(r, n, (0x85704E, 0x66543A, 0x9A855E)), bend=0.05, belly=0.5, tip=0.4)
    n = 2600
    p = r.random((n, 2)) * TILE
    a = r.random(n) * 6.283
    d = np.stack([np.cos(a), np.sin(a), 0.25 * r.normal(size=n)], 1)
    side = np.stack([-np.sin(a), np.cos(a), 0.4 * r.normal(size=n)], 1)
    g.blades(np.concatenate([p, 0.04 + 0.03 * r.random((n, 1))], 1), d, 0.05 + 0.03 * r.random(n), 0.045,
             shades(r, n, (0x94673A, 0x7A5A38, 0xA98A4E, 0x5E4630)), bend=0.15, side=side)
    # Moss and bilberry in the damp patches.
    p = r.random((90000, 2)) * TILE
    p = p[field(TILE, 25)(p) > 0.15]
    n = len(p)
    g.blades(np.concatenate([p, 0.02 * np.ones((n, 1))], 1), up_dirs(r, n, 0.5), 0.035 + 0.03 * r.random(n), 0.010,
             shades(r, n, (0x5C6E2C, 0x465A24, 0x74803A)), bend=0.2)
    p = r.random((26000, 2)) * TILE
    p = p[field(TILE, 27)(p) > 1.15]
    n = len(p)
    a = r.random(n) * 6.283
    d = np.stack([np.cos(a), np.sin(a), 0.5 * r.random(n)], 1)
    g.blades(np.concatenate([p, 0.07 + 0.08 * r.random((n, 1))], 1), d, 0.032, 0.022, shades(r, n, (0x4E7434, 0x3A5A2A, 0x6B8A3E)), bend=0.15)
    for _ in range(70):
        q = r.random(2) * TILE
        a, ln = r.random() * 6.283, 0.15 + 0.5 * r.random()
        t = np.linspace(0, 1, 5)
        pts = np.stack([q[0] + np.cos(a) * ln * t + 0.02 * r.normal(size=5), q[1] + np.sin(a) * ln * t + 0.02 * r.normal(size=5), 0.05 + 0.02 * r.random(5)], 1)
        g.tube(pts, np.linspace(0.009, 0.004, 5), srgb(0x5A4636) * (0.7 + 0.8 * r.random()))
    return g


# --- cards ----------------------------------------------------------------

def spray(g, r, start, direction, length, leaf, n_twigs, droop, colours, wood=0x4A3A2C, twig=0.42, thick=0.012,
          leaf_gap=0.035, needle=False, flat=0.45):
    """One branch: a bent main stem with side twigs that carry leaves.

    ``leaf`` is (length, width) in metres; ``droop`` bends stem and twigs
    down; ``needle`` packs leaves all around the twig instead of in two rows.
    """
    d = np.asarray(direction, float)
    d /= np.linalg.norm(d)
    t = np.linspace(0, 1, 9)[:, None]
    wob = np.cumsum(r.normal(size=(9, 3)) * 0.012 * length, 0)
    stem = np.asarray(start) + d * length * t + np.array([[0, 0, -droop * length]]) * t * t + wob * (1, 0.6, 1)
    g.tube(stem, thick * np.linspace(1, 0.25, 9), srgb(wood))
    for k in range(n_twigs):
        s = 0.10 + 0.90 * (k + r.random()) / n_twigs
        j = min(int(s * 8), 7)
        p0 = stem[j] + (stem[j + 1] - stem[j]) * (s * 8 - j)
        ax = stem[j + 1] - stem[j]
        ax /= np.linalg.norm(ax)
        sd = np.cross(ax, [0, 1, 0]) * (1 if k % 2 else -1)
        td = ax * 0.75 + sd * (0.55 + 0.35 * r.random()) + np.array([0, flat * r.normal(), 0])
        td /= np.linalg.norm(td)
        tl = length * twig * (1.05 - 0.65 * s) * (0.7 + 0.6 * r.random())
        tt = np.linspace(0, 1, 6)[:, None]
        tw = p0 + td * tl * tt + np.array([[0, 0, -droop * tl * 1.3]]) * tt * tt + np.cumsum(r.normal(size=(6, 3)) * 0.02 * tl, 0)
        g.tube(tw, thick * 0.35 * np.linspace(1, 0.4, 6), srgb(wood), 4)
        n = max(3, int(tl / leaf_gap))
        u = (np.arange(n) + r.random(n)) / n * 4.999
        q = u.astype(int)
        pos = tw[q] + (tw[q + 1] - tw[q]) * (u - q)[:, None]
        ld = tw[q + 1] - tw[q]
        ld /= np.linalg.norm(ld, axis=1, keepdims=True) + 1e-9
        if needle:
            out = r.normal(size=(n, 3))
            out -= (out * ld).sum(1, keepdims=True) * ld
            out /= np.linalg.norm(out, axis=1, keepdims=True)
            dirs, side = ld * 0.7 + out, None
        else:
            sg = np.where(np.arange(n) % 2, 1, -1)[:, None]
            out = np.cross(ld, np.array([[0, 1, 0]]) + 0.4 * r.normal(size=(n, 3))) * sg
            dirs = ld * 0.6 + out * 0.9 + r.normal(size=(n, 3)) * 0.35 + np.array([[0, 0, -droop * 0.6]])
            side = np.cross(dirs, np.array([[0, 1, 0]]) + 0.55 * r.normal(size=(n, 3)))
        size = 0.75 + 0.5 * r.random(n)
        # Leaves further back lie in the shade of the others.
        col = shades(r, n, colours, 0.16)
        g.blades(pos, dirs, leaf[0] * size, leaf[1] * size, col, bend=0.15, side=side, belly=0.4, tip=0.02, segments=4)


def bough(g, r, w, h, leaf, colours, stems=5, twigs=26, droop=0.25, **kw):
    """A roughly round clump of branches that fills a ``w`` x ``h`` card."""
    for k in range(stems):
        # The stems start all over the middle of the clump, not in one hub.
        a = k * 2.4 + 0.3 * r.normal()
        o = 0.17 * np.sqrt((k + 0.5) / stems)
        d = np.array([np.sin(a), 0.25 * r.normal(), np.cos(a) + 0.15])
        ln = (0.42 + o) * h * (0.85 + 0.2 * r.random())
        start = (-o * w * np.sin(a), 0.30 - 0.6 * k / stems + 0.05 * r.normal(), 0.03 * h - o * h * np.cos(a))
        spray(g, r, start, d * (w / h, 1, 1), ln, leaf, twigs, droop, colours, **kw)


@card(1.9, 1.9, (512, 512))
def lime(r, g, w, h):
    """Lime / oak: broad dark leaves."""
    bough(g, r, w, h, (0.105, 0.080), (0x557A30, 0x3F6426, 0x76933F), stems=15, twigs=20, droop=0.12, leaf_gap=0.045, twig=0.5)


@card(1.9, 1.9, (512, 512))
def birch(r, g, w, h):
    """Birch: small bright leaves on thin hanging twigs."""
    bough(g, r, w, h, (0.060, 0.042), (0x7C9A3C, 0x638634, 0x9AAF52), stems=15, twigs=20, droop=0.40, leaf_gap=0.028, twig=0.55, thick=0.008, wood=0x54423A)


@card(1.9, 1.9, (512, 512))
def pine(r, g, w, h):
    """Scots pine: tufts of long blue-green needles at the twig ends."""
    bough(g, r, w, h, (0.115, 0.0085), (0x4C6A40, 0x3A5836, 0x6A8450), stems=14, twigs=14, droop=-0.05, twig=0.42, leaf_gap=0.0026, needle=True, thick=0.014, wood=0x7A5238)


@card(2.6, 1.7, (512, 336))
def spruce(r, g, w, h):
    """Spruce bough: flat, dense and drooping; the stem runs left to right."""
    for k in range(4):
        spray(g, r, (-0.47 * w, 0.05 * k, 0.17 * h - 0.09 * h * k), (1, 0, 0.12 - 0.09 * k), 0.93 * w, (0.052, 0.0075), 50, 0.12 + 0.05 * k,
              (0x3A5A34, 0x2C4A2C, 0x55733E), twig=0.42, leaf_gap=0.0024, needle=True, thick=0.018)


@card(1.6, 3.2, (256, 512))
def willow(r, g, w, h):
    """Weeping willow: long strands of narrow leaves."""
    for k in range(26):
        x = (-0.46 + 0.92 * (k + r.random()) / 26) * w
        ln = h * (0.62 + 0.34 * r.random())
        t = np.linspace(0, 1, 14)
        p = np.stack([x + 0.05 * np.sin(t * 4 + r.random() * 6) + 0.05 * r.normal() * t, 0.25 * r.normal() + 0 * t, h * 0.49 - ln * t], 1)
        g.tube(p, np.linspace(0.006, 0.002, 14), srgb(0x8A7C3C), 4)
        n = int(ln / 0.022)
        u = np.sort(r.random(n)) * 12.99
        q = u.astype(int)
        pos = p[q] + (p[q + 1] - p[q]) * (u - q)[:, None]
        d = np.stack([r.normal(size=n) * 0.55, r.normal(size=n) * 0.4, -np.ones(n)], 1)
        g.blades(pos, d, 0.10 + 0.04 * r.random(n), 0.017, shades(r, n, (0x7E9A48, 0x64823A, 0xA0B060)), bend=0.05, side=np.stack([np.ones(n), 0.6 * r.normal(size=n), 0 * d[:, 0]], 1), belly=0.4, tip=0.02)


@card(2.2, 2.2, (512, 512))
def reeds(r, g, w, h):
    """Reeds and bulrushes standing in the shallows."""
    n = 330
    x = (r.random(n) - 0.5) * w * 0.97
    base = np.stack([x, 0.5 * r.normal(size=n), np.full(n, -h / 2)], 1)
    tall = h * (0.50 + 0.38 * r.random(n))
    g.blades(base, np.stack([0.10 * r.normal(size=n), 0.1 * r.normal(size=n), np.ones(n)], 1), tall, 0.022, shades(r, n, (0x7C8A48, 0x63763A, 0xA39A5E)),
             bend=0.10 * r.random(n), side=np.tile([1.0, 0.3, 0], (n, 1)), belly=0.3, tip=0.03, segments=6)
    for k in range(34):
        p = np.array([(r.random() - 0.5) * w * 0.9, 0.4 * r.normal(), -h / 2])
        top = p + (0.05 * r.normal(), 0, h * (0.72 + 0.24 * r.random()))
        g.tube(np.linspace(p, top, 5), 0.006, srgb(0x8B8A50), 4)
        if k % 3:   # the feathery reed plume
            q = np.linspace(top - (0, 0, 0.02), top + (0, 0, 0.05), 40)
            q = q - np.array([[0, 0, 1.0]]) * np.linspace(0, 0.22, 40)[:, None]
            g.blades(q, np.stack([0.5 * r.normal(size=40) + 0.25, 0.3 * r.normal(size=40), 0.7 * np.ones(40)], 1), 0.09, 0.012, shades(r, 40, (0x8C6E58, 0xA68A6A)), bend=0.4)
        else:       # the brown bulrush
            g.tube(np.linspace(top - (0, 0, 0.20), top - (0, 0, 0.03), 4), [0.012, 0.016, 0.016, 0.012], srgb(0x5A3A22), 8)


@card(2.0, 1.0, (512, 256))
def tallgrass(r, g, w, h):
    """Roadside grass with poppies, cornflowers and ox-eye daisies."""
    n = 1300
    x = (r.random(n) - 0.5) * w * 0.98
    base = np.stack([x, 0.5 * r.normal(size=n), np.full(n, -h / 2 - 0.01)], 1)
    ln = h * np.clip(0.38 + 0.22 * r.random(n) + 0.16 * np.sin(x * 5.1) * np.cos(x * 2.3), 0.15, 0.85)
    g.blades(base, up_dirs(r, n, 0.28), ln, 0.008, shades(r, n, (0x6B8438, 0x566F2E, 0x93994E, 0xB0A262)), bend=0.35 * r.random(n), segments=4)
    for k in range(60):
        p = np.array([(r.random() - 0.5) * w * 0.92, 0.4 * r.normal() - 0.2, -h / 2])
        top = p + (0.08 * r.normal(), 0, h * (0.45 + 0.42 * r.random()))
        g.tube(np.linspace(p, top, 4), 0.0032, srgb(0x6E8040), 4)
        kind = k % 5
        m = (5, 11, 13, 22, 22)[kind]
        a = np.arange(m) * 2 * np.pi / m + r.random()
        tilt = 0.35 + 0.3 * r.random()
        d = np.stack([np.cos(a), -0.4 * np.ones(m), np.sin(a) * tilt + 0.25], 1)
        if kind == 0:
            g.blades(np.tile(top, (m, 1)), d, 0.038, 0.050, srgb(0xC2301C) * (0.8 + 0.4 * r.random((m, 1))), bend=0.1, side=np.stack([-np.sin(a), 0 * a, np.cos(a)], 1), belly=0.7, tip=0.6)
        elif kind in (1, 2):
            col = srgb(0x4A5FC0) if kind == 1 else srgb(0xE8E4DA)
            g.blades(np.tile(top, (m, 1)), d, 0.028, 0.012, col, bend=0.05, side=np.stack([-np.sin(a), 0 * a, np.cos(a)], 1), belly=0.7, tip=0.5)
            g.tube(np.stack([top, top + (0, -0.012, 0.004)]), [0.009, 0.006], srgb(0xD8A820 if kind == 2 else 0x3A3A80), 7)
        else:
            q = top - np.array([[0, 0, 1.0]]) * np.linspace(0, 0.14, m)[:, None]
            g.blades(q, np.stack([0.4 * r.normal(size=m), 0.3 * r.normal(size=m), np.ones(m)], 1), 0.03, 0.008, shades(r, m, (0xB7A56A, 0x9A8A50)), bend=0.2)


@card(1.6, 0.8, (256, 128))
def flowers(r, g, w, h):
    """Geraniums and petunias for window boxes and flower beds."""
    n = 1500
    p = np.stack([(r.random(n) - 0.5) * w * 0.95, 0.3 * r.normal(size=n), -h / 2 + h * 0.62 * r.random(n) ** 0.8], 1)
    d = r.normal(size=(n, 3)) * (1, 0.6, 1) + (0, -0.6, 0.3)
    g.blades(p, d, 0.05, 0.045, shades(r, n, (0x4C7230, 0x38582A, 0x6A8B3E)), bend=0.2, belly=0.5, tip=0.3)
    for k in range(75):
        q = np.array([(r.random() - 0.5) * w * 0.9, -0.5, -h / 2 + h * (0.30 + 0.45 * r.random())])
        m = 26
        s = r.normal(size=(m, 3)) * 0.022
        col = shades(r, m, [(0xC4243A,), (0xD85A86,), (0xE9E2DC,), (0xB02E2A,)][k % 4], 0.12)
        g.blades(q + s, r.normal(size=(m, 3)) * (1, 0.3, 1) + (0, -0.5, 0), 0.020, 0.020, col, bend=0.1, belly=0.6, tip=0.5)


@card(2.4, 1.6, (512, 336))
def bush(r, g, w, h):
    """A dense shrub: hazel and lilac."""
    for k in range(17):
        a = -1.45 + 2.9 * (k + 0.5) / 17 + 0.08 * r.normal()
        d = np.array([np.sin(a) * w / h * 0.72, 0.25 * r.normal(), np.cos(a) * 0.95 + 0.12])
        spray(g, r, (0.10 * w * np.sin(a), 0.2 * r.normal(), -h * 0.52), d, h * (0.80 + 0.12 * r.random()), (0.080, 0.062),
              30, 0.10, (0x54782E, 0x3E6226, 0x76923E), leaf_gap=0.036, twig=0.34)


def bake_ground(name):
    c.reset(samples=48, sky=0.80, sun=0.28)
    g = GROUND[name]()
    g.wrap(TILE)
    g.build()
    c.ortho_camera((TILE / 2, TILE / 2, 0), TILE, "top")
    img = c.render(512, 512)
    return save(name, img[..., :3] * GAIN[name], None)


def bake_card(name):
    fn, w, h, res = CARDS[name]
    c.reset(samples=96, sky=0.75, sun=0.45, sun_dir=(-0.35, -0.75, 0.75))
    g = Leaves()
    fn(c.rng(sum(map(ord, name))), g, w, h)
    g.build()
    c.ortho_camera((0, 0, 0), w, "front", h)
    img = c.render(*res)
    a = img[..., 3]
    rgb = img[..., :3] / np.maximum(a, 1e-3)[..., None]
    rgb = rgb * GAIN[name]
    # Nothing may touch the border, or a neighbouring texel shows as a line.
    a[:, :1] = a[:, -1:] = a[:1] = 0
    return save(name, rgb, np.where(a > 0.4, 1.0, 0.0))


def save(name, rgb, alpha):
    path = os.path.join(c.TRACK_ASSETS, "textures", name + ".png")
    c.save_texture(path, rgb, alpha, dither=True)
    cover = "" if alpha is None else " cover %.2f" % alpha.mean()
    print("baked", name, os.path.getsize(path) // 1024, "KB" + cover, flush=True)


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("-")]
    for n in args or [*GROUND, *CARDS]:
        (bake_ground if n in GROUND else bake_card)(n)
