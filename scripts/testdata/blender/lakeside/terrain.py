"""Shape the lakeside ground and write it as assets/tracks/lakeside/ground.obj.

    <blender python> scripts/testdata/blender/lakeside/terrain.py

Every line that matters (road edges, pavements, shore, wood borders, track
column borders) goes into one constrained triangulation, so surfaces meet
exactly along those lines and no triangle crosses into the next track column.
Each triangle then takes the material of the highest ranking surface under it,
and each corner the height of ``elevation``. The file is in game units, y up.
"""
import math
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common as c  # noqa: E402
from common import smoothstep  # noqa: E402
from lakeside import layout as L  # noqa: E402
from lakeside.constants import METRE  # noqa: E402

HALF = L.GROUND_HALF


class Line:
    """A polyline that points can be projected on."""

    def __init__(self, points, closed):
        from scipy.spatial import cKDTree
        p = np.asarray(points, float)
        self.closed = closed
        q = np.vstack([p, p[:1]]) if closed else p
        # Resample densely, so the nearest sample is as good as the nearest point.
        seg = np.hypot(*(q[1:] - q[:-1]).T)
        s = np.concatenate([[0], np.cumsum(seg)])
        self.length = s[-1]
        n = max(4, int(self.length / 0.08))
        self.s = np.arange(n) * self.length / n if closed else np.linspace(0, self.length, n)
        self.p = np.stack([np.interp(self.s, s, q[:, k]) for k in (0, 1)], -1)
        if closed:
            d = np.roll(self.p, -1, 0) - np.roll(self.p, 1, 0)
        else:
            d = np.gradient(self.p, axis=0)
        self.t = d / np.hypot(*d.T)[:, None]
        self.tree = cKDTree(self.p)

    def project(self, xz):
        """(signed lateral, + right of the heading; distance along; distance)."""
        _, i = self.tree.query(xz)
        d = xz - self.p[i]
        t = self.t[i]
        along = (d * t).sum(1)
        lat = -d[:, 0] * t[:, 1] + d[:, 1] * t[:, 0]
        return lat, self.s[i] + along, np.hypot(*d.T)

    def offset(self, lateral, spacing, first=0.0, last=None):
        """The line shifted sideways, as a polyline with loops cut out."""
        last = self.length if last is None else last
        n = max(2, int((last - first) / spacing))
        s = np.linspace(first, last, n, endpoint=not self.closed)
        i = np.clip(np.searchsorted(self.s, s), 0, len(self.s) - 1)
        p = self.p[i] + np.stack([-self.t[i, 1], self.t[i, 0]], -1) * lateral
        keep = self.tree.query(p)[0] > abs(lateral) * 0.96 - 0.01
        return p[keep]


WAYS = [(w, Line(w.points, w.closed)) for w in L.GROUND_WAYS]
SHORE = Line(L.SHORELINE, True)
ISLAND = Line(L.ISLAND_LINE, True)
STREAM = Line(L.STREAM_LINE, False)


def inside(poly, xz):
    """Vectorised point-in-polygon."""
    x, z = xz[:, 0], xz[:, 1]
    hit = np.zeros(len(xz), bool)
    q = np.asarray(poly)
    for (x0, z0), (x1, z1) in zip(q, np.roll(q, -1, 0)):
        cond = (z0 > z) != (z1 > z)
        if z0 != z1:
            hit ^= cond & (x < (x1 - x0) * (z - z0) / (z1 - z0) + x0)
    return hit


def signed_shore(xz):
    """Distance to the nearest lake or island shore, + on land."""
    a = SHORE.project(xz)[2] * np.where(inside(L.SHORELINE, xz), -1, 1)
    b = ISLAND.project(xz)[2] * np.where(inside(L.ISLAND_LINE, xz), 1, -1)
    return np.maximum(a, b)


# Gentle hills and hollows on purpose: (x, z, height, radius).
BUMPS = [
    (-18, 46, 3.4, 11), (-30, 47, 2.2, 9), (27, 46, 1.8, 9), (0, -56, 2.2, 14), (-52, -8, 1.6, 9), (-55, 22, 2.6, 12),
    (55, -16, 2.6, 12), (52, 24, 1.8, 10), (48, 44, 2.0, 10), (-46, -40, 2.4, 12), (40, -46, 2.6, 13), (-4.5, 3.6, 0.55, 4.0),
    # Two crests to fly over: on the south-west descent and on the east shore.
    (-36.8, 34.0, 0.55, 2.6), (45.2, 20.5, 0.45, 2.6),
]


def rolling(xz, seed=4):
    """Slow aperiodic noise, about -1..1."""
    r = c.rng(seed)
    out = np.zeros(len(xz))
    for _ in range(26):
        k = 10 ** r.uniform(-1.25, -0.25)
        a = r.random() * 6.283
        out += np.sin(xz[:, 0] * k * math.cos(a) + xz[:, 1] * k * math.sin(a) + r.random() * 6.283) * 0.10 / k ** 0.45
    return out


def natural(xz):
    """The land before any road is built on it."""
    d = signed_shore(xz)
    land = np.maximum(d, 0)
    x, z = xz.T
    h = 0.34 + 0.72 * smoothstep(0.5, 9, land) + 1.1 * smoothstep(8, 26, land)
    h = h + 0.42 * rolling(xz) * smoothstep(3, 12, land)
    for bx, bz, bh, br in BUMPS:
        h = h + bh * np.exp(-((x - bx) ** 2 + (z - bz) ** 2) / (0.72 * br * br))
    ring = (np.abs(x) ** 5 + np.abs(z) ** 5) ** 0.2
    h = h + 4.6 * smoothstep(50, 74, ring) + 1.2 * smoothstep(50, 60, ring)
    # The banks: a wall along the quay, a long slope at the beaches.
    quay = (z < -20) & (x > L.QUAY_WALL[0]) & (x < L.QUAY_WALL[1])
    slope = np.full(len(xz), 0.34)
    for bx, bz, br in (L.BEACH, L.CAMP):
        near = smoothstep(br * 1.25, br * 0.7, np.hypot(x - bx, z - bz))
        slope = slope * (1 - near) + 0.085 * near
    bank = 0.015 + slope * land
    k = 0.12
    natural_h = -k * np.log(np.exp(-h / k) + np.exp(-np.minimum(bank, 40) / k)) + 0.0
    h = np.where(quay, np.where(d > 0.0, L.QUAY_TOP + 0.045 * np.maximum(land - 2.6, 0), 0.0), natural_h)
    # Under water: shelving from the bank, sheer under the quay.
    deep = -d
    bed = -0.02 - 0.20 * np.minimum(deep, 3) - 0.9 * smoothstep(0.8, 6, deep)
    bed = np.where(quay, -0.55 - 0.9 * smoothstep(0.3, 5, deep), bed)
    h = np.where(d < 0, bed, h)
    # The stream has cut itself a little valley.
    sl, _, sd = STREAM.project(xz)
    cut = -0.30 + 0.32 * smoothstep(0.25, 1.0, sd / L.STREAM_HALF) + 0.5 * np.maximum(sd - L.STREAM_HALF, 0)
    h = np.where((d > -0.3) & (x > 38.5), np.minimum(h, cut), h)
    return h


def smooth_profile(h, spacing, sigma, closed):
    from scipy.ndimage import gaussian_filter1d
    return gaussian_filter1d(h, sigma / spacing, mode="wrap" if closed else "nearest")


def profiles():
    """Height along every road's centre line, following the smoothed land."""
    out = []
    for w, line in WAYS:
        h = natural(line.p)
        if w is L.MAIN:
            # Do not dip into the stream's cut: the road bridges it.
            i = np.argmin(STREAM.project(line.p)[2])
            k = np.abs((line.s - line.s[i] + line.length / 2) % line.length - line.length / 2) < 3.2
            h[k] = 0.62
        h = np.maximum(smooth_profile(h, line.length / len(line.p), 1.7, line.closed), 0.40)
        if w is L.QUAY:
            h = np.maximum(h, L.QUAY_TOP)
        if not line.closed:
            # Meet the roads of higher rank at both ends.
            for end, at in ((0, line.p[0]), (-1, line.p[-1])):
                for (pw, pl), ph in zip(WAYS, out):
                    lat, s, dist = pl.project(at[None])
                    if dist[0] < pw.half + 0.3:
                        target = np.interp(s[0] % pl.length, pl.s, ph)
                        away = np.abs(line.s - line.s[end])
                        h = h + (target - h[end]) * smoothstep(5.0, 0.9, away)
                        break
        out.append(h)
    return out


PROFILES = profiles()


def is_street(s):
    return (s % WAYS[0][1].length > L.STREET[0]) & (s % WAYS[0][1].length < L.STREET[1])


PAD, PAD_BLEND = 0.10, 0.9      # level ground round a building, and the slope away from it


def footprint_gap(b, xz):
    """Distance to a building's walls, 0 inside (layout.footprint_distance)."""
    _, bx, bz, yaw, width, depth = b
    a = math.radians(yaw)
    dx, dz = xz[:, 0] - bx, xz[:, 1] - bz
    u, v = dx * math.cos(a) - dz * math.sin(a), dx * math.sin(a) + dz * math.cos(a)
    return np.hypot(np.maximum(np.abs(u) - width * METRE / 2, 0), np.maximum(np.abs(v) - depth * METRE / 2, 0))


def pad_heights():
    """Ground level of every building: that of the road side of its front."""
    front = []
    for b in L.BUILDINGS:
        a = math.radians(b[3])
        reach = b[5] * METRE / 2 + PAD
        front.append((b[1] + reach * math.sin(a), b[2] + reach * math.cos(a)))
    return elevation(front, pads=False)


_pads = None


def elevation(xz, pads=True):
    """Ground height with the roads, their verges and pavements laid in, and
    the plots of the buildings levelled."""
    global _pads
    xz = np.asarray(xz, float)
    h = natural(xz)
    room = np.full(len(xz), 99.0)       # to the nearest pavement or verge
    square = inside(L.SQUARE, xz)
    for (w, line), prof in reversed(list(zip(WAYS, PROFILES))):
        lat, s, dist = line.project(xz)
        road = np.interp(s % line.length if line.closed else s, line.s, prof)
        a = np.abs(lat)
        crown = 0.018 * (1 - np.minimum(a / w.half, 1) ** 2)
        paved = np.full(len(xz), w.side == "pavement") | (is_street(s) if w is L.MAIN else False)
        side = np.where(paved, L.PAVEMENT + L.KERB, L.VERGE)
        # The pavement stands a kerb higher; a country road has a shallow ditch.
        edge = np.where(paved, 0.022 * smoothstep(w.half, w.half + L.KERB, a), -0.035 * smoothstep(w.half + 0.1, w.half + L.VERGE, a))
        reach = np.where(STREAM.project(xz)[2] < 1.8, 0.7, 2.6 if w is not L.QUAY else 1.4)
        t = smoothstep(0, 1, (dist - w.half - side) / reach)
        h = (road + crown + edge) * (1 - t) + h * t
        if w is L.MAIN:
            # The church square is level with the street it opens onto.
            sq = square & (dist > w.half + side)
            h = np.where(sq, road + 0.022 + 0.012 * np.minimum(a - w.half, 6), h)
        room = np.minimum(room, dist - w.half - side)
    if pads:
        if _pads is None:
            _pads = pad_heights()
        gaps = np.stack([footprint_gap(b, xz) for b in L.BUILDINGS])
        near = np.argmin(gaps, 0)
        t = smoothstep(PAD + PAD_BLEND, PAD, gaps[near, np.arange(len(xz))]) * smoothstep(0.0, 0.06, room)
        h = h * (1 - t) + _pads[near] * t
    return h


# --- lines ----------------------------------------------------------------

# Strips that blend one ground into another: (line, half width, material
# where the line's inner side is u = 0).
def outline(poly):
    return Line(L.smooth_closed(poly, 1.0) if len(poly) > 4 else poly, True)


WOOD_LINES = [Line(L.smooth_closed(w, 1.2), True) for w in L.WOODS]
YARD_LINES = [Line(y, True) for y in L.YARDS]
WOOD_BLEND, YARD_BLEND, BANK_OUT, BANK_IN = 0.55, 0.30, 0.55, 0.40


def beach_line():
    """The landward edge of the sand: the shore pushed out by the beach width."""
    lines = []
    for bx, bz, br in (L.BEACH, L.CAMP):
        a = np.linspace(0, 2 * np.pi, 40, endpoint=False)
        r = br * (1 + 0.07 * np.sin(a * 3 + 1) + 0.05 * np.sin(a * 5))
        lines.append(Line(np.stack([bx + r * 0.62 * np.cos(a), bz + r * np.sin(a)], -1), True))
    return lines


SAND_LINES = beach_line()


def build_lines():
    """All constraint polylines as (points [n, 2], closed)."""
    out = []
    for w, line in WAYS:
        step = 0.75 if w is L.MAIN else 0.7
        lats = [-w.half, 0.0, w.half]
        if w.side == "pavement" or w is L.MAIN:
            lats += [s * (w.half + k) for s in (-1, 1) for k in (L.KERB, L.KERB + L.PAVEMENT)]
        if w.side == "verge" or w is L.MAIN:
            lats += [s * (w.half + L.VERGE) for s in (-1, 1)]
        for lat in lats:
            p = line.offset(lat, step)
            out.append((p, line.closed))
    for line in (SHORE, ISLAND):
        inward = 1 if line is SHORE else -1     # the shore runs clockwise: the lake is on its right
        for lat, step in ((0.0, 0.7), (-BANK_OUT * inward, 0.9), (0.03 * inward, 0.7), (BANK_IN * inward, 0.8), (2.0 * inward, 2.0), (6.0 * inward, 4.0)):
            out.append((line.offset(lat, step), True))
    for lat in (-L.STREAM_HALF - 0.45, -L.STREAM_HALF, 0.0, L.STREAM_HALF, L.STREAM_HALF + 0.45):
        out.append((STREAM.offset(lat, 0.8), False))
    for lines, blend in ((WOOD_LINES, WOOD_BLEND), (YARD_LINES, YARD_BLEND), (SAND_LINES, WOOD_BLEND)):
        for line in lines:
            for lat in (-blend, blend):
                out.append((line.offset(lat, 1.0), True))
    out.append((np.asarray(L.SQUARE), True))
    out.append((np.asarray(L.TERRACE), True))
    for b in L.BUILDINGS:
        for grow in (PAD, PAD + PAD_BLEND * 0.6):
            corners = np.array(L.footprint_corners(b, grow))
            line = Line(corners, True)
            out.append((line.offset(0.0, 1.2), True))
    size = 2 * HALF / L.COLUMNS
    for k in range(L.COLUMNS + 1):
        v = -HALF + k * size
        t = np.linspace(-HALF, HALF, 2 * L.COLUMNS * 3 + 1)
        out.append((np.stack([np.full(len(t), v), t], -1), False))
        out.append((np.stack([t, np.full(len(t), v)], -1), False))
    return out


def scatter():
    """Free points between the lines: denser near roads and shores."""
    r = c.rng(6)
    pts = []
    for spacing, lo, hi in ((1.35, 0, 7), (2.6, 7, 200)):
        n = int(2 * HALF / spacing)
        g = (np.stack(np.meshgrid(np.arange(n), np.arange(n)), -1).reshape(-1, 2) + 0.5 + 0.28 * r.uniform(-1, 1, (n * n, 2))) * spacing - HALF
        d = np.min([line.project(g)[2] for _, line in WAYS] + [np.abs(signed_shore(g))], 0)
        wet = signed_shore(g) < -3
        pts.append(g[(d >= lo) & (d < hi) & ~wet & (np.abs(g).max(1) < HALF - 0.4)])
    return np.concatenate(pts)


def triangulate():
    """Vertices [n, 2] and triangles [m, 3] of the constrained triangulation."""
    from mathutils import Vector
    from mathutils.geometry import delaunay_2d_cdt
    verts, edges = [], []
    for p, closed in build_lines():
        p = np.clip(p, -HALF, HALF)
        base = len(verts)
        verts += [tuple(q) for q in p]
        n = len(p)
        for k in range(n if closed else n - 1):
            a, b = p[k], p[(k + 1) % n]
            if np.hypot(*(a - b)) < 6.5:       # not across a cut-out loop
                edges.append((base + k, base + (k + 1) % n))
    verts += [tuple(q) for q in scatter()]
    out = delaunay_2d_cdt([Vector(v) for v in verts], edges, [], 0, 0.02)
    v = np.array([tuple(q) for q in out[0]])
    f = np.array([t for t in out[2] if len(t) == 3])
    # Look down on it: x right, z down the page, faces must point up (+y).
    a, b, d = v[f[:, 0]], v[f[:, 1]], v[f[:, 2]]
    cross = (b[:, 0] - a[:, 0]) * (d[:, 1] - a[:, 1]) - (b[:, 1] - a[:, 1]) * (d[:, 0] - a[:, 0])
    f = f[np.abs(cross) > 1e-5]
    cross = cross[np.abs(cross) > 1e-5]
    f[cross > 0] = f[cross > 0][:, ::-1]
    return v, f


# --- surfaces -------------------------------------------------------------

# Metres per repeat of the flat textures.
TILE_M = {"COBBLE": 3.2, "SLABS": 3.0, "GRAVEL": 3.5, "SAND": 4.0, "GRASS": 5.3, "MEADOW": 5.3, "FOREST": 5.3}
STRIP_M = 5.3      # length of a blend strip's texture


def classify(v, f):
    """Material name and corner uvs [m, 3, 2] for every triangle."""
    mid = v[f].mean(1)
    m = len(f)
    name = np.full(m, "MEADOW", object)
    uv = np.zeros((m, 3, 2))
    corners = v[f].reshape(-1, 2)

    def planar(mask, texture):
        uv[mask] = v[f][mask] / (TILE_M[texture] * METRE)
        name[mask] = texture

    def strip(mask, line, across, along_m, texture, wrap=True):
        """uv from the distance across and along ``line``."""
        lat, s, _ = line.project(corners)
        _, sm, _ = line.project(mid)
        s = s.reshape(-1, 3)
        if line.closed:
            s = sm[:, None] + (s - sm[:, None] + line.length / 2) % line.length - line.length / 2
            repeat = max(1, round(line.length / (along_m * METRE)))
            t = s / line.length * repeat
        else:
            t = s / (along_m * METRE)
        q = np.stack([across(lat.reshape(-1, 3)), t], -1)
        uv[mask] = q[mask]
        name[mask] = texture

    shore = signed_shore(mid)
    village = inside(VILLAGE, mid)
    planar(np.ones(m, bool), "MEADOW")
    planar(village | (shore > 0) & (mid[:, 0] > -12) & (mid[:, 0] < 4) & (np.abs(mid[:, 1] - 4) < 9), "GRASS")
    for poly, line in zip(L.WOODS, WOOD_LINES):
        lat, _, dist = line.project(mid)
        inn = inside(line.p, mid)
        planar(inn, "FOREST")
        sg = 1 if area(line.p) > 0 else -1        # + lateral points inside
        strip(dist < WOOD_BLEND, line, lambda q: 0.5 - sg * q / (2 * WOOD_BLEND), STRIP_M, "FORMEAD")
    # A strip may not run over another wood's floor.
    for line in WOOD_LINES:
        planar((name == "FORMEAD") & inside(line.p, mid) & (line.project(mid)[2] > WOOD_BLEND), "FOREST")
    for line in YARD_LINES:
        planar(inside(line.p, mid), "GRAVEL")
        sg = 1 if area(line.p) > 0 else -1
        strip(line.project(mid)[2] < YARD_BLEND, line, lambda q: 0.5 - sg * q / (2 * YARD_BLEND), STRIP_M, "GRAVGRAS")
    # Banks: earth and pebbles between the meadow and the water.
    for line, sg in ((SHORE, 1), (ISLAND, -1)):
        lat, _, dist = line.project(mid)
        near = (lat * sg > -BANK_OUT) & (lat * sg < BANK_IN) & (dist < BANK_OUT + 0.05)
        strip(near, line, lambda q: (sg * q + BANK_OUT) / (BANK_OUT + BANK_IN), STRIP_M, "BANK")
    lat, _, dist = STREAM.project(mid)
    out_east = (mid[:, 0] > 39.0) & (shore > 0)
    strip(out_east & (dist < L.STREAM_HALF + 0.45), STREAM, lambda q: 1 - np.minimum(np.abs(q) / (L.STREAM_HALF + 0.45), 1), STRIP_M, "BANK")
    for line in SAND_LINES:
        inn = inside(line.p, mid)
        planar(inn & (shore > -0.9), "SAND")
        sg = 1 if area(line.p) > 0 else -1
        strip((line.project(mid)[2] < WOOD_BLEND) & (shore > 0), line, lambda q: 0.5 - sg * q / (2 * WOOD_BLEND), STRIP_M, "SANDMEAD")
    planar(inside(L.SQUARE, mid), "COBBLE")
    planar(inside(L.TERRACE, mid), "SLABS")
    quay = (mid[:, 1] < -20.5) & (mid[:, 0] > L.QUAY_WALL[0]) & (mid[:, 0] < L.QUAY_WALL[1])
    planar(quay & (shore > 0) & (shore < 0.95), "SLABS")
    for w, line in reversed(WAYS):
        lat, s, dist = line.project(mid)
        a = np.abs(lat)
        paved = np.full(m, w.side == "pavement") | (is_street(s) if w is L.MAIN else False)
        paved &= dist < a + 0.05
        verge = ~paved & (a < w.half + L.VERGE) & (dist < a + 0.02) & (a >= w.half)
        grass = village if w is not L.MAIN else np.zeros(m, bool)
        strip(verge & ~quay, line, lambda q: np.clip((np.abs(q) - w.half) / L.VERGE, 0, 1), STRIP_M, "VERGE")
        keep = paved & (a >= w.half + L.KERB) & (a < w.half + L.KERB + L.PAVEMENT)
        strip(keep, line, lambda q: (np.abs(q) - w.half - L.KERB) / L.PAVEMENT * 0.75, 3.0, "SLABS")
        strip(paved & (a >= w.half) & (a < w.half + L.KERB), line, lambda q: (np.abs(q) - w.half) / L.KERB * 0.1, 2.0, "KERBS")
    for w, line in reversed(WAYS):
        lat, s, dist = line.project(mid)
        on = (np.abs(lat) < w.half) & (dist < np.abs(lat) + 0.02)
        street = is_street(s) if w is L.MAIN else np.zeros(m, bool)
        if w.surface == "COBBLE":
            planar(on, "COBBLE")
        else:
            strip(on & ~street, line, lambda q: 0.5 + q / (2 * w.half), {"ROAD": 16.0, "TRACK": 12.0}[w.surface], w.surface)
            planar(on & street, "COBBLE")
    # The quay wall: the sheer step at the shoreline.
    lat, _, dist = SHORE.project(mid)
    wall = quay & (lat > 0) & (lat < 0.03 + 1e-3)
    name[wall] = "FIELDSTONE"
    y = elevation(corners).reshape(-1, 3)
    uv[wall] = np.stack([v[f][..., 0] / (3.2 * METRE), -y / (1.6 * METRE)], -1)[wall]
    # The bed out of sight: solid, but nothing is drawn (what is seen there is
    # the lake's mirror image).
    lat, _, dist = SHORE.project(mid)
    li, _, di = ISLAND.project(mid)
    lake = (shore < 0)
    hidden = lake & (np.minimum(dist, di) > BANK_IN) | (quay & lake & ~wall)
    name[hidden] = "BED"
    uv[hidden] = 0
    return name, uv


VILLAGE = None      # set below: the land between the village's roads


def area(p):
    """Signed area; > 0 when + lateral (right of the heading) is inside."""
    x, z = np.asarray(p).T
    return 0.5 * np.sum(x * np.roll(z, -1) - np.roll(x, -1) * z)


def village_outline():
    """Main street, east lane, church lane: the gardens inside are mown."""
    lane = WAYS[2][1].p
    quay = WAYS[1][1].p
    return np.concatenate([lane, [[31.0, -31.0]], quay[::-1]])


def export(path):
    global VILLAGE
    VILLAGE = village_outline()
    v, f = triangulate()
    h = elevation(v)
    name, uv = classify(v, f)
    order = np.argsort(name.astype(str), kind="stable")
    lines = ["# Lakeside ground, written by scripts/testdata/blender/lakeside/terrain.py", "# game units, y up"]
    vt, vt_index = [], {}
    lines += ["v %.3f %.3f %.3f" % (x, y, z) for (x, z), y in zip(v, h)]
    faces, last = [], None
    # Keep texture coordinates small; whole repeats make no difference.
    uv = uv - np.floor(uv.min(1, keepdims=True))
    for i in order:
        if name[i] != last:
            last = name[i]
            faces.append("usemtl %s" % last)
        idx = []
        for q in uv[i]:
            k = "%.3f %.3f" % tuple(q)
            if k not in vt_index:
                vt_index[k] = len(vt) + 1
                vt.append("vt " + k)
            idx.append(vt_index[k])
        faces.append("f " + " ".join("%d/%d" % (a + 1, b) for a, b in zip(f[i], idx)))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="ascii") as out:
        out.write("\n".join(lines + vt + faces) + "\n")
    names, counts = np.unique(name.astype(str), return_counts=True)
    print("ground:", len(v), "vertices", len(f), "triangles", dict(zip(names.tolist(), counts.tolist())))
    col = np.floor((v[f].mean(1) + HALF) / (2 * HALF / L.COLUMNS)).astype(int)
    _, n = np.unique(col[:, 0] * 100 + col[:, 1], return_counts=True)
    print("faces per column: max", n.max(), "y", h.min(), h.max())
    return v, f, h, name


if __name__ == "__main__":
    export(os.path.join(c.TRACK_ASSETS, "ground.obj"))
