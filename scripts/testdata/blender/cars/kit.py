"""Building kit of the realistic vehicles: one description, three meshes.

A vehicle module describes its bodywork once, as panels: a flat outline seen
from the side, the top, the front or the rear, with holes, and a function
that lifts every point of it to the curved surface. ``Car`` turns the same
calls into

- ``high``: the model that Cycles photographs (rounded edges, open panel
  gaps, handles, lamps, trim);
- ``low``: the model that the game draws and crushes, a few hundred corners
  per part, wearing those photographs;
- ``lod``: one coarse mesh for cars in the distance.

Because a panel is a height field over the plane it is photographed on, its
texture coordinates are simply its plane coordinates and nothing is
stretched by unwrapping.

Vehicle space is the game's: metres, x to the right, y up, z to the rear
(the nose points at -z), the origin on the ground between the axles. Blender
gets (x, -z, y).
"""
import math
import os
import sys

import bpy
import bmesh  # after bpy, which provides it
import numpy as np
from mathutils import Matrix, Vector
from mathutils.geometry import delaunay_2d_cdt

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "lakeside"))
import common as c  # noqa: E402

# view: (axis across, axis up or down, axis it looks along, side it sees)
VIEWS = {"L": (2, 1, 0, -1), "R": (2, 1, 0, 1), "T": (0, 2, 1, 1), "F": (0, 1, 2, -1), "B": (0, 1, 2, 1)}


def curve(*points):
    """A smooth function through (at, value) points, constant outside them."""
    from scipy.interpolate import PchipInterpolator
    x, y = zip(*points)
    if len(x) == 1:
        return lambda t: np.full_like(np.asarray(t, float), y[0])
    f = PchipInterpolator(x, y)
    return lambda t: f(np.clip(t, x[0], x[-1]))


def arc(ca, cb, r, t0, t1):
    """An outline item: the arc round (ca, cb) from angle t0 to t1 (degrees)."""
    return ("arc", ca, cb, r, t0, t1)


def line(*points):
    """An outline item: points along a curved edge, not to be split."""
    return ("line", [tuple(map(float, p)) for p in points])


def mirrored(half):
    """A closed outline from its x >= 0 half, which starts and ends at x = 0."""
    back = []
    for item in reversed(half):
        if item[0] == "line":
            back.append(("line", [(-x, b) for x, b in reversed(item[1]) if x > 1e-6]))
        elif item[0] == "arc":
            raise ValueError("arcs are not mirrored")
        elif item[0] > 1e-6:
            back.append((-item[0],) + tuple(item[1:]))
    return list(half) + back


def corners(outline):
    """The points of an outline without its radii and arcs."""
    out = []
    for item in outline:
        out += item[1] if item[0] == "line" else [] if item[0] == "arc" else [item[:2]]
    return out


def inside(points, loops):
    """Which 2D ``points`` lie within the loops (even-odd rule: holes count)."""
    p = np.asarray(points, float)
    hit = np.zeros(len(p), bool)
    for loop in loops:
        a = np.asarray(loop, float)
        b = np.roll(a, -1, axis=0)
        for (x0, y0), (x1, y1) in zip(a, b):
            if y0 == y1:
                continue
            cross = (y0 > p[:, 1]) != (y1 > p[:, 1])
            hit ^= cross & (p[:, 0] < (x1 - x0) * (p[:, 1] - y0) / (y1 - y0) + x0)
    return hit


def distance(points, loops):
    """Distance from each point to the nearest edge of the loops."""
    p = np.asarray(points, float)
    best = np.full(len(p), 1e9)
    for loop in loops:
        a = np.asarray(loop, float)
        for q0, q1 in zip(a, np.roll(a, -1, axis=0)):
            d = q1 - q0
            t = np.clip(((p - q0) @ d) / max(d @ d, 1e-12), 0, 1)
            best = np.minimum(best, np.linalg.norm(p - q0 - t[:, None] * d, axis=1))
    return best


def shrink(loop, by):
    """Move every edge of a closed loop inwards (outwards for a hole loop
    that runs the other way) by ``by``."""
    a = np.asarray(loop, float)
    keep = np.linalg.norm(a - np.roll(a, 1, axis=0), axis=1) > 1e-6
    a = a[keep]
    area = np.sum(a[:, 0] * np.roll(a[:, 1], -1) - np.roll(a[:, 0], -1) * a[:, 1])
    s = by if area > 0 else -by
    d0 = a - np.roll(a, 1, axis=0)
    d1 = np.roll(a, -1, axis=0) - a
    n0 = np.stack([-d0[:, 1], d0[:, 0]], 1) / np.linalg.norm(d0, axis=1)[:, None]
    n1 = np.stack([-d1[:, 1], d1[:, 0]], 1) / np.linalg.norm(d1, axis=1)[:, None]
    m = n0 + n1
    k = np.maximum(np.sum(m * n0, axis=1), 0.35)
    return a + s * m / k[:, None]


class Region:
    """A photograph on the atlas: a view of a rectangle of vehicle space.

    ``half`` pictures one half of a symmetric view (x >= 0) and shows it
    mirrored on the other side. ``turn`` lays a view from the top on its
    side: the nose points left, as in the view of the left side.
    """

    def __init__(self, view, a0, a1, b0, b1, layers=("body",), scale=1.0, half=False, gain=1.0, dust=0.0, turn=False):
        self.view, self.a0, self.a1, self.b0, self.b1 = view, a0, a1, b0, b1
        self.layers, self.scale, self.half, self.gain, self.dust = layers, scale, half, gain, dust
        self.turn = turn
        self.x = self.y = 0
        self.ppm = 1.0

    def pixels(self, ppm):
        size = max(4, round((self.a1 - self.a0) * ppm * self.scale)), max(4, round((self.b1 - self.b0) * ppm * self.scale))
        return size[::-1] if self.turn else size

    def uv(self, p, size):
        """Atlas coordinates of a point; v runs down the picture."""
        a_axis, b_axis, _, _ = VIEWS[self.view]
        a, b = p[a_axis], p[b_axis]
        if self.half:
            a = abs(a)
        w, h = self.pixels(self.ppm)
        s = (a - self.a0) / (self.a1 - self.a0)
        if self.view in ("F", "R"):           # x (or z) runs to the left
            s = 1 - s
        t = (b - self.b0) / (self.b1 - self.b0)
        if self.view != "T":
            t = 1 - t
        if self.turn:
            s, t = t, 1 - s
        s, t = min(max(s, 0.5 / w), 1 - 0.5 / w), min(max(t, 0.5 / h), 1 - 0.5 / h)
        return (self.x + s * w) / size, (self.y + t * h) / size


class Atlas:
    """The vehicle's one texture: photographs packed on a square."""

    PAD = 3

    def __init__(self, regions, size=1024):
        self.regions, self.size = regions, size
        self.swatches = {}                       # paint name -> cell, in order of use
        lo, hi = 20.0, 600.0
        for _ in range(24):
            mid = (lo + hi) / 2
            lo, hi = (mid, hi) if self._pack(mid) else (lo, mid)
        if not self._pack(lo):
            raise ValueError("the pictures do not fit")
        self.ppm = lo
        for r in regions.values():
            r.ppm = lo

    def _pack(self, ppm):
        """Bottom-left packing, tallest picture first."""
        todo = sorted(self.regions.values(), key=lambda r: -r.pixels(ppm)[1])
        n = 16                                   # swatch cells along the bottom
        sky = [0] * self.size
        for r in todo:
            w, h = (q + 2 * self.PAD for q in r.pixels(ppm))
            best = None
            for x in range(0, self.size - w + 1, 4):
                y = max(sky[x:x + w])
                if best is None or y < best[0]:
                    best = (y, x)
            if best is None or best[0] + h > self.size - n:
                return False
            y, x = best
            sky[x:x + w] = [y + h] * w
            r.x, r.y = x + self.PAD, y + self.PAD
        return True

    def swatch(self, name):
        k = self.swatches.setdefault(name, len(self.swatches))
        return (k * 16 + 8) / self.size, 1 - 8 / self.size


class Low:
    """One actor's low-poly mesh: corners with one uv each, materials SKIN,
    LIT (headlamps: the photograph, under a name of its own), WINDOW or TAIL."""

    def __init__(self):
        self.index, self.v, self.t, self.f, self.m = {}, [], [], [], []

    def corner(self, p, uv):
        key = tuple(round(float(q), 4) for q in p), tuple(round(float(q), 5) for q in uv)
        if key not in self.index:
            self.index[key] = len(self.v)
            self.v.append(key[0])
            self.t.append(key[1])
        return self.index[key]

    def tri(self, pts, uvs, material="SKIN"):
        f = tuple(self.corner(p, uv) for p, uv in zip(pts, uvs))
        if len(set(f)) == 3 and np.linalg.norm(np.cross(np.subtract(pts[1], pts[0]), np.subtract(pts[2], pts[0]))) > 1e-7:
            self.f.append(f)
            self.m.append(material)


class Car:
    """See the module docstring. ``quality`` is "high", "low" or "lod"."""

    def __init__(self, quality, atlas, grid, paints):
        self.quality, self.atlas, self.grid = quality, atlas, grid
        self.high = quality == "high"
        self.paints = paints
        self.actors, self.hinges, self.materials, self.layers = {}, {}, {}, {}
        self.tail_box = None

    # -- outlines --
    def _points(self, outline):
        """Corner points of an outline: (points, whether the edge after each
        point may be split). Corners with a radius become arcs."""
        pts, flags = [], []
        n = len(outline)
        step = {"high": 9, "low": 40, "lod": 90}[self.quality]
        for k, item in enumerate(outline):
            if item[0] == "arc":
                _, ca, cb, r, t0, t1 = item
                m = max(2, round(abs(t1 - t0) / {"high": 5, "low": 23, "lod": 60}[self.quality]))
                for j in range(m + 1):
                    t = math.radians(t0 + (t1 - t0) * j / m)
                    pts.append((ca + r * math.cos(t), cb + r * math.sin(t)))
                    flags.append(j == m)
                continue
            if item[0] == "line":
                pts += item[1]
                flags += [False] * (len(item[1]) - 1) + [True]
                continue
            if len(item) == 2 or (not self.high and item[2] < 0.055) or item[2] == 0:
                pts.append(tuple(map(float, item[:2])))
                flags.append(True)
                continue
            p, r = np.array(item[:2], float), item[2]
            before, after = outline[k - 1], outline[(k + 1) % n]
            q0, q1 = self._end(before, -1), self._end(after, 0)
            u0, u1 = (q0 - p) / np.linalg.norm(q0 - p), (q1 - p) / np.linalg.norm(q1 - p)
            half = math.acos(np.clip(u0 @ u1, -1, 1)) / 2
            cut = min(r / math.tan(half), 0.49 * np.linalg.norm(q0 - p), 0.49 * np.linalg.norm(q1 - p))
            rr = cut * math.tan(half)
            centre = p + (u0 + u1) / np.linalg.norm(u0 + u1) * rr / math.sin(half)
            a, b = p + u0 * cut - centre, p + u1 * cut - centre
            sweep = math.pi - 2 * half
            m = max(1, math.ceil(math.degrees(sweep) / step))
            for j in range(m + 1):
                f = j / m
                w = (math.sin((1 - f) * sweep) * a + math.sin(f * sweep) * b) / math.sin(sweep) if sweep > 1e-3 else a
                pts.append(tuple(centre + w))
                flags.append(j == m)
        return pts, flags

    @staticmethod
    def _end(item, k):
        """The first (0) or last (-1) point of an outline item."""
        if item[0] == "line":
            return np.array(item[1][k], float)
        if item[0] == "arc":
            _, ca, cb, r, t0, t1 = item
            t = math.radians(t1 if k else t0)
            return np.array((ca + r * math.cos(t), cb + r * math.sin(t)))
        return np.array(item[:2], float)

    def _split(self, pts, flags, axes):
        """Add points along the edges: where grid lines cross them, so that
        neighbouring panels get the same ones, or every 2 cm for the photo."""
        out = []
        for k, p in enumerate(pts):
            q = pts[(k + 1) % len(pts)]
            out.append(p)
            length = math.dist(p, q)
            if self.high:
                m = int(length / 0.02)
                out += [(p[0] + (q[0] - p[0]) * j / (m + 1), p[1] + (q[1] - p[1]) * j / (m + 1)) for j in range(1, m + 1)]
                continue
            if not flags[k] or length < 0.09:
                continue
            out += self._crossings(p, q, axes)
        return out

    def _crossings(self, p, q, axes):
        if q < p:                               # the same points in either direction
            return self._crossings(q, p, axes)[::-1]
        length, ts = math.dist(p, q), []
        for k in (0, 1):
            d = q[k] - p[k]
            if abs(d) < 0.35 * length and abs(d) < 0.10:
                continue
            for g in self.grid.get(axes[k], ()):
                t = (g - p[k]) / d
                if 0.045 / length < t < 1 - 0.045 / length and all(abs(t - s) * length > 0.05 for s in ts):
                    ts.append(t)
        return [(p[0] + (q[0] - p[0]) * t, p[1] + (q[1] - p[1]) * t) for t in sorted(ts)]

    def _fill(self, loops, features, axes):
        """Triangulate the area between the loops. Returns (points, tris)."""
        verts, edges = [], []
        for loop in loops:
            n = len(verts)
            verts += [tuple(p) for p in loop]
            edges += [(n + k, n + (k + 1) % len(loop)) for k in range(len(loop))]
        lo, hi = np.min(loops[0], axis=0), np.max(loops[0], axis=0)
        for line in features:
            line = [tuple(p) for p in line]
            n = len(verts)
            verts += line
            edges += [(n + k, n + k + 1) for k in range(len(line) - 1)]
        if self.high:
            ga, gb = (np.arange(lo[k] + 0.012, hi[k], 0.026) for k in (0, 1))
            gap = 0.008
        else:
            ga, gb = (np.array([g for g in self.grid.get(axes[k], ()) if lo[k] < g < hi[k]]) for k in (0, 1))
            gap = 0.05
        if len(ga) and len(gb):
            p = np.stack(np.meshgrid(ga, gb), -1).reshape(-1, 2)
            p = p[inside(p, loops)]
            if len(p):
                p = p[distance(p, loops) > gap]
            if len(p) and features:
                p = p[distance(p, [list(f) + list(f)[::-1] for f in features]) > gap]
            verts += [tuple(q) for q in p]
        out = delaunay_2d_cdt([Vector(v) for v in verts], edges, [], 0, 1e-5)
        v = np.array([tuple(q) for q in out[0]])
        t = np.array(out[2], int)
        t = t[inside(v[t].mean(axis=1), loops)]
        used = np.unique(t)
        back = np.full(len(v), -1)
        back[used] = np.arange(len(used))
        return v[used], back[t]

    def follow(self, f, t0, t1, axis="z", swap=False):
        """An edge that runs along a curve: a ``line`` of (f(t), t), or with
        ``swap`` (t, f(t)). Two panels that follow one edge share its points."""
        lo, hi = min(t0, t1), max(t0, t1)
        if self.high:
            t = np.linspace(lo, hi, max(2, int((hi - lo) / 0.02)))
        else:
            t = np.array([lo] + [g for g in self.grid[axis] if lo + 0.05 < g < hi - 0.05] + [hi])
        if t1 < t0:
            t = t[::-1]
        v = np.asarray(f(t), float) * np.ones(len(t))
        return line(*(zip(t, v) if swap else zip(v, t)))

    # -- panels --
    def panel(self, actor, view, outline, lift, paint, holes=(), features=(), gap=0.0022, depth=0.02, layer="body",
              off=0.0, region=None, material="SKIN", detail=False):
        """A piece of bodywork.

        ``outline`` and ``holes`` are lists of (a, b[, corner radius]) and
        ``arc`` items on the plane of ``view``: (z, y) from the sides,
        (x, z) from the top, (x, y) from the front and rear. ``lift(a, b)``
        gives the third coordinate (for the sides: the distance from the
        centre plane). ``features`` are lines to keep as edges. ``detail``
        parts are only in the photographs.
        """
        if detail and not self.high:
            return
        a_axis, b_axis, up, sign = VIEWS[view]
        axes = ("xyz"[a_axis], "xyz"[b_axis])
        loops = []
        for k, loop in enumerate([outline, *holes]):
            pts, flags = self._points(loop)
            if self.high and gap:
                pts = [tuple(p) for p in shrink(pts, gap if k == 0 else -gap)]
                flags = [True] * len(pts)
            loops.append(self._split(pts, flags, axes))
        lines = [f if self.high else self._line(f, axes) for f in features]
        v, tris = self._fill(loops, lines, axes)

        def solid(p, d=0.0):
            p = np.asarray(p, float)
            h = np.asarray(lift(p[:, 0], p[:, 1]), float) * np.ones(len(p)) + off - d
            out = np.empty((len(p), 3))
            out[:, a_axis], out[:, b_axis] = p[:, 0], p[:, 1]
            out[:, up] = -h if view == "L" else h if view in "RT" else (h + 2 * d - 2 * off if view == "F" else h)
            return out

        top = solid(v)
        e = np.cross(top[tris[:, 1]] - top[tris[:, 0]], top[tris[:, 2]] - top[tris[:, 0]])[:, up] * sign
        tris = np.where((e < 0)[:, None], tris[:, ::-1], tris)
        if self.high:
            # Normals from the surface itself: those of the triangles show
            # every sliver at the panel's edge in the polished paint.
            da, db = (solid(v + d) - solid(v - d) for d in ((0.003, 0.0), (0.0, 0.003)))
            normals = np.cross(da, db)
            normals *= (np.sign(normals[:, up]) * sign / np.linalg.norm(normals, axis=1))[:, None]
            verts, faces, smooth = [top], [tuple(t) for t in tris], [True] * len(tris)
            n = len(top)
            if depth:
                for loop in loops:
                    m = len(loop)
                    verts += [solid(loop), solid(loop, depth)]
                    faces += [(n + k, n + (k + 1) % m, n + m + (k + 1) % m, n + m + k) for k in range(m)]
                    smooth += [False] * m
                    n += 2 * m
            self.mesh(np.concatenate(verts), faces, paint, layer, smooth, normals)
            return
        low = self.actors.setdefault(actor, Low())
        region = region or view
        if region == "R" and "R" not in self.atlas.regions:
            region = "L"                    # both sides wear one picture
        r = self.atlas.regions[region] if material in ("SKIN", "LIT") else None
        for t in tris:
            p = top[t]
            low.tri(p, [r.uv(q, self.atlas.size) if r else self._own_uv(material, view, v[i], outline) for q, i in zip(p, t)], material)

    def _line(self, line, axes):
        """A feature line reduced to its ends and grid crossings."""
        line = np.asarray(line, float)
        keep = [line[0]]
        g = self.grid.get(axes[0], ())
        for x in g:
            if line[0][0] < x < line[-1][0]:
                keep.append((x, np.interp(x, line[:, 0], line[:, 1])))
        return [tuple(p) for p in keep + [line[-1]]]

    def _own_uv(self, material, view, p, outline):
        """Glass and tail lamps have pictures of their own."""
        if material == "TAIL":
            x0, x1, y0, y1 = self.tail_box
            return (abs(p[0]) - x0) / (x1 - x0), 1 - (p[1] - y0) / (y1 - y0)
        pts = np.array(corners(outline), float)
        lo, hi = pts.min(axis=0), pts.max(axis=0)
        s, t = (np.asarray(p) - lo) / (hi - lo)
        return 0.02 + 0.96 * s, (0.02 + 0.96 * t if view == "T" else 0.98 - 0.96 * t)

    def side(self, actor, outline, lift, paint, **how):
        """The same panel on both sides; "{}" in ``actor`` becomes l or r."""
        for view in "LR":
            self.panel(actor.format(view.lower()), view, outline, lift, paint, **how)

    def flap(self, actor, kind, hinge0, hinge1, hinge2):
        """Remember a hinged part's corners nearest to three points: the two
        ends of its hinge and a point off that line."""
        if self.quality != "low":
            return
        v = np.array(self.actors[actor].v)
        self.hinges[actor] = (kind, [int(np.argmin(np.linalg.norm(v - np.array(p), axis=1))) for p in (hinge0, hinge1, hinge2)])

    # -- solids --
    def faces(self, actor, verts, quads, paint, uv="swatch", layer="body", detail=False, smooth=False, regions=None):
        """Any solid. ``uv``: "swatch" paints it in the plain colour of
        ``paint``, "photo" maps each face from the side it faces."""
        if self.high:
            self.mesh(np.asarray(verts, float), quads, paint, layer, [smooth] * len(quads))
            return
        if detail:
            return
        low = self.actors.setdefault(actor, Low())
        v = np.asarray(verts, float)
        for q in quads:
            n = np.cross(v[q[1]] - v[q[0]], v[q[2]] - v[q[0]])
            r = None
            if uv == "photo":
                n = n / max(np.linalg.norm(n), 1e-9)
                views = regions or {"L": "L", "R": "L", "T": "T", "F": "F", "B": "B"}
                best = max(views, key=lambda k: n[VIEWS[k][2]] * VIEWS[k][3])
                if n[VIEWS[best][2]] * VIEWS[best][3] > 0.35:
                    r = self.atlas.regions[views[best]]
            for k in range(1, len(q) - 1):
                p = [v[q[0]], v[q[k]], v[q[k + 1]]]
                low.tri(p, [r.uv(o, self.atlas.size) if r else self.atlas.swatch(paint) for o in p])

    def box(self, actor, lo, hi, paint, r=0.01, layer="body", detail=False, uv="swatch", turn=0.0, tilt=0.0, regions=None, skip=""):
        """A block with rounded edges. ``turn`` rotates it about y, ``tilt``
        about x (degrees), round its centre. ``skip`` lists faces (L R T F B
        U for the underside) that nobody sees."""
        lo, hi = np.array(lo, float), np.array(hi, float)
        m = (lo + hi) / 2
        rot = np.array(Matrix.Rotation(math.radians(turn), 3, "Y") @ Matrix.Rotation(math.radians(tilt), 3, "X"))
        if self.high:
            bm = bmesh.new()
            bmesh.ops.create_cube(bm, size=1.0)
            bmesh.ops.scale(bm, vec=(hi[0] - lo[0], hi[2] - lo[2], hi[1] - lo[1]), verts=bm.verts)
            if r:
                bmesh.ops.bevel(bm, geom=list(bm.edges), offset=min(r, 0.49 * min(hi - lo)), offset_type="OFFSET", segments=3, profile=0.5,
                                affect="EDGES", clamp_overlap=True)
                for f in bm.faces:
                    f.smooth = True
            me = bpy.data.meshes.new(paint)
            bm.to_mesh(me)
            bm.free()
            o = c.link(bpy.data.objects.new(paint, me))
            conv = Matrix(((1, 0, 0), (0, 0, -1), (0, 1, 0)))
            o.matrix_world = Matrix.Translation(Vector((m[0], -m[2], m[1]))) @ (conv @ Matrix(rot) @ conv.transposed()).to_4x4()
            self._dress(o, paint, layer)
            return
        if detail:
            return
        v = [m + rot @ (np.array([x, y, z]) - m) for x in (lo[0], hi[0]) for y in (lo[1], hi[1]) for z in (lo[2], hi[2])]
        q = {"L": (0, 1, 3, 2), "R": (4, 6, 7, 5), "U": (0, 4, 5, 1), "T": (2, 3, 7, 6), "F": (0, 2, 6, 4), "B": (1, 5, 7, 3)}
        self.faces(actor, v, [f for k, f in q.items() if k not in skip], paint, uv, layer, regions=regions)

    def tube(self, pts, r, paint, layer="body", closed=False, actor=None, sides=5):
        """A round bar along points; in the game only if ``actor`` is named."""
        if self.high:
            cu = bpy.data.curves.new("tube", "CURVE")
            cu.dimensions, cu.bevel_depth, cu.bevel_resolution, cu.use_fill_caps = "3D", r, 4, True
            sp = cu.splines.new("POLY")
            sp.points.add(len(pts) - 1)
            for p, q in zip(sp.points, pts):
                p.co = (q[0], -q[2], q[1], 1)
            sp.use_cyclic_u = closed
            sp.use_smooth = True
            self._dress(c.link(bpy.data.objects.new("tube", cu)), paint, layer)
        elif actor and self.quality == "low":
            p = np.asarray(pts, float)
            v, q = [], []
            for k in range(len(p)):
                d = p[min(k + 1, len(p) - 1)] - p[max(k - 1, 0)]
                d /= np.linalg.norm(d)
                a = np.cross(d, (0, 1, 0) if abs(d[1]) < 0.8 else (1, 0, 0))
                a /= np.linalg.norm(a)
                b = np.cross(d, a)
                v += [p[k] + r * (math.cos(2 * math.pi * j / sides) * a + math.sin(2 * math.pi * j / sides) * b) for j in range(sides)]
            for k in range(len(p) - 1):
                q += [(k * sides + j, k * sides + (j + 1) % sides, (k + 1) * sides + (j + 1) % sides, (k + 1) * sides + j) for j in range(sides)]
            self.faces(actor, v, q, paint)

    def on(self, view, pts, lift, off=0.0):
        """3D points of a line drawn on a surface (see ``panel``)."""
        a_axis, b_axis, up, sign = VIEWS[view]
        p = np.asarray(pts, float)
        h = np.asarray(lift(p[:, 0], p[:, 1]), float) * np.ones(len(p))
        out = np.empty((len(p), 3))
        out[:, a_axis], out[:, b_axis] = p[:, 0], p[:, 1]
        out[:, up] = {"L": -h - off, "R": h + off, "T": h + off, "F": h - off, "B": h + off}[view]
        return out

    def ring(self, view, outline, lift, r, paint, off=0.0, layer="body"):
        """Trim or rubber round an opening."""
        if not self.high:
            return
        for w in ("LR" if view == "LR" else view):
            pts, flags = self._points(outline)
            self.tube(self.on(w, self._split(pts, flags, "  "), lift, off), r, paint, layer, closed=True)

    def strip(self, view, line, lift, half, high, paint, layer="body"):
        """A raised moulding along a line on the surface."""
        if not self.high:
            return
        line = np.asarray(line, float)
        d = np.gradient(line, axis=0)
        n = np.stack([-d[:, 1], d[:, 0]], 1) / np.linalg.norm(d, axis=1)[:, None]
        outline = [tuple(p) for p in line + n * half] + [tuple(p) for p in (line - n * half)[::-1]]
        for w in ("LR" if view == "LR" else view):
            self.panel(None, w, outline, lift, paint, gap=0, off=high, depth=high + 0.004, layer=layer)

    def lathe(self, profile, paint, centre=(0, 0, 0), axis="x", n=72, layer="body", smooth=True, actor=None, low=None, sides=8, uv="swatch", regions=None):
        """Turn a profile of (radius, position along the axis). In the game
        only with an ``actor``: the profile ``low`` with that many ``sides``,
        its outside to the left of the way the profile runs."""
        if not self.high:
            if actor is None or self.quality == "lod" and sides < 8:
                return
            profile, n = low or profile, sides if self.quality == "low" else sides - 2
        v, q = [], []
        for r, h in profile:
            for k in range(n):
                t = 2 * math.pi * k / n
                a, b = r * math.cos(t), r * math.sin(t)
                p = {"x": (h, a, b), "y": (a, h, b), "z": (a, b, h)}[axis]
                v.append(np.add(p, centre))
        for k in range(len(profile) - 1):
            q += [(k * n + j, k * n + (j + 1) % n, (k + 1) * n + (j + 1) % n, (k + 1) * n + j) for j in range(n)]
        if not self.high:
            q = [f[::-1] for f in q] if axis == "y" else q
            self.faces(actor, v, q, paint, uv, layer, smooth=smooth, regions=regions)
            return
        self.mesh(np.array(v), q, paint, layer, [smooth] * len(q))

    def text(self, body, view, a, b, size, lift, paint, depth=0.004, layer="body", align="CENTER"):
        """Lettering on a flat spot of the surface."""
        if not self.high:
            return
        cu = bpy.data.curves.new("text", "FONT")
        cu.body, cu.size, cu.extrude, cu.align_x, cu.align_y = body, size, depth, align, "CENTER"
        o = c.link(bpy.data.objects.new("text", cu))
        p = self.on(view, [(a, b)], lift, 0.002)[0]
        right, up = {"L": ((0, 0, 1), (0, 1, 0)), "R": ((0, 0, -1), (0, 1, 0)), "F": ((-1, 0, 0), (0, 1, 0)),
                     "B": ((1, 0, 0), (0, 1, 0)), "T": ((1, 0, 0), (0, 0, -1))}[view]
        r, u = (Vector((q[0], -q[2], q[1])) for q in (right, up))
        o.matrix_world = Matrix.Translation(Vector((p[0], -p[2], p[1]))) @ Matrix((r, u, r.cross(u))).transposed().to_4x4()
        self._dress(o, paint, layer)

    # -- Blender --
    def mesh(self, verts, faces, paint, layer, smooth, normals=()):
        """A Blender mesh; ``normals`` are those of its first vertices."""
        v = np.stack([verts[:, 0], -verts[:, 2], verts[:, 1]], 1)
        me = bpy.data.meshes.new(paint)
        me.from_pydata([tuple(p) for p in v], [], [tuple(int(i) for i in f) for f in faces])
        me.polygons.foreach_set("use_smooth", smooth)
        me.update()
        if len(normals):
            own = np.zeros((len(v), 3))              # zero: as Blender has it
            own[:len(normals)] = np.stack([normals[:, 0], -normals[:, 2], normals[:, 1]], 1)
            me.normals_split_custom_set([tuple(own[q.vertex_index]) for q in me.loops])
        self._dress(c.link(bpy.data.objects.new(paint, me)), paint, layer)

    def _dress(self, obj, paint, layer):
        import studio
        if paint not in self.materials:
            self.materials[paint] = studio.material(paint, self.paints[paint])
        obj.data.materials.clear()
        obj.data.materials.append(self.materials[paint])
        self.layers.setdefault(layer, []).append(obj)
