"""One description of a person, two meshes: a fine one to photograph and a coarse one for the game.

A person is made of lofts: rings of rounded rectangles strung along a limb, the trunk or a skirt. The fine mesh runs
smoothly through the rings, is dented by ``relief`` (folds, a nose, hair) and coloured by ``paint``; the coarse mesh
has only the rings and a few sides. Both share one texture layout, round the loft (u) and along it (v), so the baked
light and colours of the fine mesh fit the coarse one without any unwrapping. A left limb is built and baked, and the
right one is its mirror image with the same piece of the texture.

Space: metres, the game's axes: x to the person's left, y up, z to the front, the origin on the ground between the
feet. The arms hang down and the legs are straight: the bones' rest pose. Blender gets (x, -z, y).
"""
import math
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "lakeside"))
import common as c  # noqa: E402

FINE_ROUND, FINE_ALONG = 96, 128


class Loft:
    """Rings (at, a, b, ra, rb[, square]) strung along an axis.

    ``axis`` "y": ``at`` is the height, ``a`` ``b`` the centre in x and z, ``ra`` ``rb`` the half widths. "z": the ring
    stands upright at depth ``at``, ``a`` ``b`` are x and y. ``square`` is the exponent of the rounded rectangle, 2 for
    an ellipse. ``seam`` is where the texture closes, in degrees from the back towards the person's left.
    """

    def __init__(self, bone, name, rings, paint, sides=8, axis="y", seam=0, density=1.0, relief=None, twin=False):
        self.bone, self.name, self.paint, self.sides = bone, name, paint, sides
        self.axis, self.seam, self.density, self.relief, self.twin = axis, seam, density, relief, twin
        self.rings = np.array([tuple(r) + (2.0,) * (6 - len(r)) for r in rings], float)
        r = self.rings
        # The way along the surface, not only along the axis: a flat cap gets its share of the texture as well.
        d = np.diff(r, axis=0)
        way = np.hypot(np.hypot(d[:, 0], d[:, 1] * 0.5 + 0.7 * d[:, 3]), d[:, 2] * 0.5 + 0.7 * d[:, 4])
        self.length = way.sum()
        self.v = np.concatenate([[0], np.cumsum(way)]) / self.length
        self.girth = math.pi * float(np.max(r[:, 3] + r[:, 4]))
        self.rect = (0.0, 0.0, 1.0, 1.0)

    def ring(self, v):
        from scipy.interpolate import PchipInterpolator
        return PchipInterpolator(self.v, self.rings)(np.clip(v, 0, 1))

    def points(self, u, v, dent=True):
        """Surface points for arrays ``u`` (0..1 round) and ``v`` (0..1 along)."""
        r = self.ring(v)
        t = 2 * np.pi * np.asarray(u) + math.radians(self.seam)
        s, k = np.sin(t), -np.cos(t)
        e = 2.0 / r[..., 5]
        a = r[..., 1] + r[..., 3] * np.sign(s) * np.abs(s) ** e
        b = r[..., 2] + r[..., 4] * np.sign(k) * np.abs(k) ** e
        p = np.stack([a, r[..., 0], b] if self.axis == "y" else [a, b, r[..., 0]], -1)
        if dent and self.relief is not None:
            if self.axis == "y":
                out = np.stack([s, np.zeros_like(s), k], -1)
            else:
                out = np.stack([s, k, np.zeros_like(s)], -1)
            p = p + out * np.asarray(self.relief(p, t % (2 * np.pi)))[..., None]
        return p

    def grid(self, nu, vs):
        """(points [len(vs), nu + 1, 3], uvs in the loft's own 0..1)."""
        u, v = np.meshgrid(np.linspace(0, 1, nu + 1), vs)
        return self.points(u, v), np.stack([u, v], -1)

    def outward(self):
        """True when (along, round) turns to the outside, so the faces of both meshes are wound the same way."""
        p, _ = self.grid(8, np.linspace(0.45, 0.55, 3))
        a, b = p[2, 1] - p[0, 1], p[1, 2] - p[1, 0]
        centre = p[1, :8].mean(0)
        return np.dot(np.cross(a, b), p[1, 1] - centre) > 0

    def faces(self, nu, nv):
        """Quads as corner numbers of ``grid``."""
        i = np.arange(nv * (nu + 1)).reshape(nv, nu + 1)
        q = np.stack([i[:-1, :-1], i[1:, :-1], i[1:, 1:], i[:-1, 1:]], -1).reshape(-1, 4)
        return q if self.outward() else q[:, ::-1]


def layout(lofts, size):
    """Give every loft its rectangle on a square texture: rows of falling height. Returns pixels per metre."""
    pad = 3
    order = sorted(lofts, key=lambda k: -k.length * k.density)

    def place(ppm):
        x = y = pad
        high = 0
        for k in order:
            w, h = int(round(k.girth * k.density * ppm)), int(round(k.length * k.density * ppm))
            if w > size - 2 * pad:
                return False
            if x + w + pad > size:
                x, y, high = pad, y + high + 2 * pad, 0
            if y + h + pad > size:
                return False
            k.rect = (x, y, w, h)
            x += w + 2 * pad
            high = max(high, h)
        return True
    ppm = 2000.0
    while not place(ppm):
        ppm *= 0.985
    return ppm


def coarse(loft, size):
    """The game's triangles: [((x, y, z), (u, v)) x 3], v measured from the picture's top."""
    p, uv = loft.grid(loft.sides, loft.v)
    x, y, w, h = loft.rect
    # Half a pixel inside, so the filter never reaches the neighbour.
    t = np.stack([(x + 0.5 + uv[..., 0] * (w - 1)) / size, (y + 0.5 + uv[..., 1] * (h - 1)) / size], -1)
    p, t = p.reshape(-1, 3), t.reshape(-1, 2)
    out = []
    for q in loft.faces(loft.sides, len(loft.v)):
        for tri in ((q[0], q[1], q[2]), (q[0], q[2], q[3])):
            a, b, d = p[tri[0]], p[tri[1]], p[tri[2]]
            if np.linalg.norm(np.cross(b - a, d - a)) > 1e-7:
                out.append([(tuple(p[i]), tuple(t[i])) for i in tri])
    return out


def to_blender(p):
    p = np.asarray(p)
    return np.stack([p[..., 0], -p[..., 2], p[..., 1]], -1)
