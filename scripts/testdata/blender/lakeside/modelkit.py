"""Low-poly models for the lakeside track: a mesh collector and OBJ output.

Models are in design metres, y up, z south, origin on the ground. Every
face names the texture it wears (``assets/tracks/lakeside/textures``); the
DATA writer decides from the name whether it is a cut-out, solid and so on.
"""
import math
import os

import numpy as np

import common as c

MODELS = os.path.join(c.TRACK_ASSETS, "models")


class Model:
    """Vertices with one uv each and triangles with a texture name."""

    def __init__(self):
        self.v, self.t, self.f, self.m = [], [], [], []

    def add(self, verts, uvs, tris, texture):
        base = len(self.v)
        self.v += [tuple(map(float, p)) for p in verts]
        self.t += [tuple(map(float, p)) for p in uvs]
        self.f += [tuple(base + int(i) for i in t) for t in tris]
        self.m += [texture] * len(tris)

    def quad(self, a, b, d, e, texture, uv=((0, 1), (1, 1), (1, 0), (0, 0))):
        """A quad given counter-clockwise seen from its front, starting at
        the picture's lower left corner (``uv`` v = 1 is the bottom row)."""
        self.add([a, b, d, e], uv, [(0, 1, 2), (0, 2, 3)], texture)

    def merge(self, other, offset=(0, 0, 0), yaw=0.0, scale=1.0):
        """Add a turned (radians about y) and moved copy of another model."""
        ca, sa = math.cos(yaw), math.sin(yaw)
        base = len(self.v)
        self.v += [(offset[0] + scale * (x * ca + z * sa), offset[1] + scale * y, offset[2] + scale * (-x * sa + z * ca))
                   for x, y, z in other.v]
        self.t += other.t
        self.f += [tuple(base + i for i in t) for t in other.f]
        self.m += other.m

    def box(self, lo, hi, texture, tile=1.0, skip=(), turn=False):
        """An upright box with planar texturing, ``tile`` metres per repeat.
        ``skip`` names faces to leave out: x-, x+, y-, y+, z-, z+."""
        (x0, y0, z0), (x1, y1, z1) = lo, hi
        faces = {
            "z+": [(x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)],
            "z-": [(x1, y0, z0), (x0, y0, z0), (x0, y1, z0), (x1, y1, z0)],
            "x+": [(x1, y0, z1), (x1, y0, z0), (x1, y1, z0), (x1, y1, z1)],
            "x-": [(x0, y0, z0), (x0, y0, z1), (x0, y1, z1), (x0, y1, z0)],
            "y+": [(x0, y1, z1), (x1, y1, z1), (x1, y1, z0), (x0, y1, z0)],
            "y-": [(x0, y0, z0), (x1, y0, z0), (x1, y0, z1), (x0, y0, z1)],
        }
        for k, q in faces.items():
            if k in skip:
                continue
            u = math.dist(q[0], q[1]) / tile
            w = math.dist(q[1], q[2]) / tile
            uv = [(0, w), (u, w), (u, 0), (0, 0)]
            if turn:
                uv = [(b, a) for a, b in uv]
            self.quad(*q, texture, uv)

    def tube(self, points, radii, sides, texture, around=1.0, along=1.0, cap=False):
        """A bent, tapering cylinder; ``around`` repeats, ``along`` metres."""
        p = np.asarray(points, float)
        d = np.gradient(p, axis=0)
        d /= np.linalg.norm(d, axis=1, keepdims=True)
        ref = np.array([1.0, 0, 0]) if abs(d[0][0]) < 0.8 else np.array([0, 0, 1.0])
        verts, uvs = [], []
        s = np.concatenate([[0], np.cumsum(np.linalg.norm(np.diff(p, axis=0), axis=1))])
        for k in range(len(p)):
            a = np.cross(ref, d[k])
            a /= np.linalg.norm(a)
            b = np.cross(d[k], a)
            for j in range(sides + 1):
                t = 2 * math.pi * j / sides
                verts.append(p[k] + radii[k] * (math.cos(t) * a + math.sin(t) * b))
                uvs.append((around * j / sides, -s[k] / along))
        n = sides + 1
        tris = []
        for k in range(len(p) - 1):
            for j in range(sides):
                q = (k * n + j, k * n + j + 1, (k + 1) * n + j + 1, (k + 1) * n + j)
                tris += [(q[0], q[1], q[2]), (q[0], q[2], q[3])]
        self.add(verts, uvs, tris, texture)
        if cap:
            k = len(p) - 1
            ring = [verts[k * n + j] for j in range(sides)]
            self.add([p[-1]] + ring, [(0.5, 0.5)] + [(0.5 + 0.5 * math.cos(6.283 * j / sides), 0.5 + 0.5 * math.sin(6.283 * j / sides)) for j in range(sides)],
                     [(0, 1 + j, 1 + (j + 1) % sides) for j in range(sides)], texture)

    def card(self, centre, normal, width, height, texture, bulge=0.2, up=(0, 1, 0), roll=0.0, flip=False, anchor=0.5):
        """A leaf card: a quad with its middle pushed out by ``bulge`` x
        width, so that light falls on it as on a rounded clump."""
        n = np.asarray(normal, float)
        n /= np.linalg.norm(n)
        x = np.cross(np.asarray(up, float), n)
        if np.linalg.norm(x) < 1e-3:
            x = np.cross([0, 0, 1.0], n)
        x /= np.linalg.norm(x)
        y = np.cross(n, x)
        ca, sa = math.cos(roll), math.sin(roll)
        x, y = x * ca + y * sa, y * ca - x * sa
        o = np.asarray(centre, float)
        co = [o + x * width * (u - 0.5) + y * height * (v - (1 - anchor)) for u, v in ((0, 0), (1, 0), (1, 1), (0, 1))]
        uv = [(1 - u if flip else u, 1 - v) for u, v in ((0, 0), (1, 0), (1, 1), (0, 1))]
        mid = o + y * height * (anchor - 0.5) + n * bulge * width
        self.add(co + [mid], uv + [(0.5, 0.5)], [(0, 1, 4), (1, 2, 4), (2, 3, 4), (3, 0, 4)], texture)

    def save(self, name, note=""):
        """Write models/<name>.obj, triangles grouped by texture."""
        lines = ["# %s%s" % (name, ": " + note if note else ""), "# metres, y up, origin on the ground"]
        lines += ["v %.3f %.3f %.3f" % p for p in self.v]
        lines += ["vt %.4f %.4f" % p for p in self.t]
        for tex in sorted(set(self.m)):
            lines.append("usemtl " + tex)
            lines += ["f " + " ".join("%d/%d" % (i + 1, i + 1) for i in t) for t, m in zip(self.f, self.m) if m == tex]
        os.makedirs(MODELS, exist_ok=True)
        with open(os.path.join(MODELS, name + ".obj"), "w", encoding="ascii") as f:
            f.write("\n".join(lines) + "\n")
        print("model", name, len(self.f), "triangles", sorted(set(self.m)))


def read_obj(path):
    """{texture: [((x, y, z), (u, v)) x 3]} of a model written by ``save``."""
    from lakeside.assets import read_obj as read
    return read(path)


def place(name, at=(0, 0, 0), yaw=0.0, scale=1.0):
    """Put a saved model into the Blender scene (z up), with its textures.

    Used to render distant woods and preview pictures from the same models
    and textures that the game draws.
    """
    import bpy
    ca, sa = math.cos(yaw), math.sin(yaw)
    for tex, tris in read_obj(os.path.join(MODELS, name + ".obj")).items():
        mat = bpy.data.materials.get(tex) or textured(tex)
        v, uv, f = [], [], []
        for tri in tris:
            f.append((len(v), len(v) + 1, len(v) + 2))
            for (x, y, z), t in tri:
                x, z = x * ca + z * sa, -x * sa + z * ca
                v.append((at[0] + scale * x, at[1] - scale * z, at[2] + scale * y))
                uv.append((t[0], 1 - t[1]))
        c.mesh_object(name, v, f, uv, [mat])


def picture(tex):
    """A stored texture as a linear [h, w, 4] array."""
    from PIL import Image
    im = np.asarray(Image.open(os.path.join(c.TRACK_ASSETS, "textures", tex + ".png")).convert("RGBA")) / 255.0
    lin = np.where(im <= 0.04045, im / 12.92, ((im + 0.055) / 1.055) ** 2.4)
    return np.dstack([lin[..., :3], im[..., 3]])


def textured(tex):
    """A Blender material showing a stored texture, with its holes."""
    im = picture(tex)
    cut = im[..., 3].min() < 1
    return c.material(tex, image=im, rough=0.9, spec=0.1, alpha_image=cut, translucent=0.25 if cut else 0.0)
