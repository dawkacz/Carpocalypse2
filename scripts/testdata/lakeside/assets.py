"""Readers for the committed Blender output in assets/tracks/lakeside.

Only the Python standard library is used, so generating DATA needs neither
Blender nor numpy. Textures are palette PNGs written without row filters
(blender/lakeside/common.py), which makes them quick to read.
"""
import math
import os
import struct
import zlib

import brfile
import palette
from datatree import image_stem

ASSETS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", "assets", "tracks", "lakeside")


def read_png(path):
    """(width, height, palette [(r, g, b, a)], indices) of a palette PNG."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("%s is not a PNG" % path)
    at, idat, pal, clear, head = 8, [], [], b"", None
    while at < len(data):
        size, tag = struct.unpack(">I4s", data[at:at + 8])
        body = data[at + 8:at + 8 + size]
        if tag == b"IHDR":
            head = struct.unpack(">IIBBBBB", body)
        elif tag == b"PLTE":
            pal = [tuple(body[i:i + 3]) for i in range(0, size, 3)]
        elif tag == b"tRNS":
            clear = body
        elif tag == b"IDAT":
            idat.append(body)
        at += size + 12
    width, height, depth, kind, _, _, interlace = head
    if (depth, kind, interlace) != (8, 3, 0):
        raise ValueError("%s: only plain 8-bit palette PNGs are supported" % path)
    raw = zlib.decompress(b"".join(idat))
    if any(raw[y * (width + 1)] for y in range(height)):
        raise ValueError("%s: rows are filtered" % path)
    pal = [c + (clear[i] if i < len(clear) else 255,) for i, c in enumerate(pal)]
    return width, height, pal, b"".join(raw[y * (width + 1) + 1:(y + 1) * (width + 1)] for y in range(height))


def texture_path(name):
    return os.path.join(ASSETS, "textures", name + ".png")


def write_texture(t, rel_dir, name, path, gain=None):
    """Convert a palette PNG to the game's PIX8 and PIX16 files.

    With ``gain``, a brighter copy of half the size.

    A picture with clear pixels becomes ARGB4444, which the renderers blend
    (its 8-bit version uses index 0, the masked colour, for them); any other
    becomes RGB565.
    """
    width, height, pal, indices = read_png(path)
    if gain is not None:
        pal = [tuple(min(255, round(q * gain)) for q in c[:3]) + c[3:] for c in pal]
        indices = b"".join(indices[y * width:(y + 1) * width:2] for y in range(0, height, 2))
        width, height = width // 2, height // 2
    flat = [palette.nearest(*c[:3]) or 9 if c[3] >= 128 else 0 for c in pal]
    if min(c[3] for c in pal) < 255:
        # Not palette.argb4444, which blackens clear pixels: the colour of a
        # hole's rim matters to the texture filter.
        deep = [(c[3] >> 4) << 12 | (c[0] >> 4) << 8 | (c[1] >> 4) << 4 | c[2] >> 4 for c in pal]
        kind = brfile.BR_PMT_RGBA_4444
    else:
        deep = [palette.rgb565(*c[:3]) for c in pal]
        kind = brfile.BR_PMT_RGB_565
    stem = image_stem(name)
    t.binary("%s/PIX8/%s.PIX" % (rel_dir, stem), brfile.pixelmap_file(
        [(name, width, height, indices.translate(bytes(flat + [0] * (256 - len(flat)))))]))
    # Two translated byte planes, interleaved: the big-endian 16-bit pixels.
    out = bytearray(2 * len(indices))
    pad = [0] * (256 - len(deep))
    out[0::2] = indices.translate(bytes([v >> 8 for v in deep] + pad))
    out[1::2] = indices.translate(bytes([v & 0xFF for v in deep] + pad))
    t.binary("%s/PIX16/%s.PIX" % (rel_dir, stem), brfile.pixelmap_file_raw16(name, width, height, bytes(out), kind))


def read_obj(path):
    """Triangles of an OBJ by texture: {usemtl: [((x, y, z), (u, v)) x 3]}."""
    v, vt, out, current = [], [], {}, None
    with open(path, encoding="ascii") as f:
        for line in f:
            w = line.split()
            if not w or w[0] == "#":
                continue
            if w[0] == "v":
                v.append((float(w[1]), float(w[2]), float(w[3])))
            elif w[0] == "vt":
                vt.append((float(w[1]), float(w[2])))
            elif w[0] == "usemtl":
                current = out.setdefault(w[1], [])
            elif w[0] == "f":
                tri = []
                for c in w[1:4]:
                    a, b = c.split("/")[:2]
                    tri.append((v[int(a) - 1], vt[int(b) - 1]))
                current.append(tuple(tri))
    return out


def model_names():
    """Stems of every committed scenery model."""
    return sorted(f[:-4] for f in os.listdir(os.path.join(ASSETS, "models")) if f.endswith(".obj"))


def read_model(name):
    return read_obj(os.path.join(ASSETS, "models", name + ".obj"))


def build_mesh(groups, material, scale=1.0, mirror=False, mesh=None):
    """A ``brfile.Mesh`` from ``read_obj`` triangles.

    ``material(texture)`` names the material, or returns None to leave the
    triangles out. ``mirror`` turns the model upside down about y = 0 (the
    lake's reflection) and rewinds it, so it still faces outwards.
    """
    mesh = mesh or brfile.Mesh()
    for texture, tris in groups.items():
        name = material(texture)
        if name is None:
            continue
        index, verts, uvs, faces = {}, [], [], []
        for tri in tris:
            face = []
            for p, uv in tri:
                key = (p, uv)
                if key not in index:
                    index[key] = len(verts)
                    verts.append((p[0] * scale, -p[1] * scale if mirror else p[1] * scale, p[2] * scale))
                    uvs.append(uv)
                face.append(index[key])
            if len(set(face)) == 3:
                faces.append((face[0], face[2], face[1]) if mirror else tuple(face))
        mesh.triangles(verts, faces, name, uvs=uvs)
    return mesh


class Ground:
    """The ground mesh with a lookup grid, to stand things on it."""

    CELL = 2.0
    # Drawn from above but not something to stand on.
    WET = ("BED",)

    def __init__(self):
        self.groups = read_obj(os.path.join(ASSETS, "ground.obj"))
        self.cells = {}
        for texture, tris in self.groups.items():
            for tri in tris:
                pts = [p for p, _ in tri]
                xs, zs = [p[0] for p in pts], [p[2] for p in pts]
                for i in range(int(min(xs) // self.CELL), int(max(xs) // self.CELL) + 1):
                    for k in range(int(min(zs) // self.CELL), int(max(zs) // self.CELL) + 1):
                        self.cells.setdefault((i, k), []).append((pts, texture))

    def at(self, x, z):
        """(height, texture) of the ground under (x, z), or None outside."""
        for (a, b, c), texture in self.cells.get((int(x // self.CELL), int(z // self.CELL)), ()):
            det = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2])
            if abs(det) < 1e-9:
                continue
            u = ((b[2] - c[2]) * (x - c[0]) + (c[0] - b[0]) * (z - c[2])) / det
            v = ((c[2] - a[2]) * (x - c[0]) + (a[0] - c[0]) * (z - c[2])) / det
            if u >= -1e-4 and v >= -1e-4 and u + v <= 1.0001:
                return u * a[1] + v * b[1] + (1 - u - v) * c[1], texture
        return None

    def height(self, x, z):
        hit = self.at(x, z)
        if hit is None:
            raise ValueError("no ground at %.2f, %.2f" % (x, z))
        return hit[0]


_ground = None


def ground():
    """The ground mesh, read once."""
    global _ground
    if _ground is None:
        _ground = Ground()
    return _ground


def yaw_rows(degrees):
    """The rows of a rotation about y: model +z turns towards +x."""
    a = math.radians(degrees)
    ca, sa = math.cos(a), math.sin(a)
    return (ca, 0.0, -sa, 0.0, 1.0, 0.0, sa, 0.0, ca)
