"""Put the lakeside pieces together: columns of ground with what stands on them.

The game draws and collides one track column at a time, so everything is
sorted into a COLUMNS x COLUMNS grid. A column's own model is its ground (plus
the unseen wall at the map's edge); trees and buildings are child actors that
share a model; the greenery cars drive through is merged into one child model.

The lake is drawn as a mirror: under the translucent, drifting water sheet lie
upside-down copies of the land, the trees and the houses, and past them the
lower half of the sky picture, which shows the mirrored sky. The
lake's bed is solid but entirely clear, so it does not hide them.
"""
import math

import brfile
from lakeside import assets, layout as L, props, scatter
from lakeside.constants import METRE

# Greenery is made of cut-out cards; ">" (first letter of the material) lets
# cars through. The renderer blends cut-outs without writing depth, in the
# order of the triangles, so crowns are one-sided shells: only the near side
# is drawn and no far leaf shows on top of a near one.
FOLIAGE = {"LIME", "BIRCH", "PINE", "SPRUCE", "WILLOW", "REEDS", "TALLGRASS", "FLOWERS", "BUSH", "TREELINE"}
TWO_SIDED = {"REEDS", "TALLGRASS", "FLOWERS", "SPRUCE"}
# Digits select the material modifiers in write.MODIFIERS (grip of tyres).
GRIP = {
    "COBBLE": "0", "SLABS": "0", "KERBS": "0",
    "MEADOW": "1", "GRASS": "1", "VERGE": "1", "FORMEAD": "1", "GRAVGRAS": "1", "SANDMEAD": "1",
    "FOREST": "2", "TRACK": "3", "GRAVEL": "3", "SAND": "4", "BANK": "5", "PLANKS": "6",
}
WATER = "!LVWATER"
REFLECT_SOFT = 6.0       # how far from the water greenery is mirrored
REFLECT_THINGS = 16.0    # and trees, houses and props
WATER_M = 9.0            # metres per repeat of the ripples


def material(texture):
    """Material name of a texture on solid or drive-through things."""
    if texture in FOLIAGE:
        return ">LV" + texture
    return GRIP.get(texture, "") + "LV" + texture


def mirrored(texture):
    """Material name for the reflection: nothing down there is solid."""
    return ">MV" + texture


def column_of(x, z):
    size = 2 * L.GROUND_HALF / L.COLUMNS
    return tuple(max(0, min(L.COLUMNS - 1, int((q + L.GROUND_HALF) / size))) for q in (x, z))


class Columns:
    """Triangles per column and layer: {(cx, cz): {texture: triangles}}."""

    def __init__(self):
        self.ground, self.soft, self.mirror, self.water = {}, {}, {}, {}
        self.children = {}

    def add(self, layer, tri, texture, at=None):
        x, z = at or (sum(p[0] for p, _ in tri) / 3, sum(p[2] for p, _ in tri) / 3)
        layer.setdefault(column_of(x, z), {}).setdefault(texture, []).append(tri)


def _moved(tri, x, y, z, rows, scale=METRE):
    """A model's triangle (metres) placed in the world."""
    return tuple(((x + scale * (p[0] * rows[0] + p[2] * rows[6]), y + scale * p[1], z + scale * (p[0] * rows[2] + p[2] * rows[8])), uv)
                 for p, uv in tri)


def ring_line(ring, spacing):
    """Points along the rounded square of size ``ring``, counted evenly."""
    pts = []
    n = 720
    for k in range(n):
        a = 2 * math.pi * k / n
        c, s = math.cos(a), math.sin(a)
        r = ring / L.ring(c, s)
        pts.append((c * r, s * r))
    out, left = [pts[0]], spacing
    for (x0, z0), (x1, z1) in zip(pts, pts[1:] + pts[:1]):
        d = math.hypot(x1 - x0, z1 - z0)
        at = 0.0
        while d - at >= left:
            at += left
            out.append((x0 + (x1 - x0) * at / d, z0 + (z1 - z0) * at / d))
            left = spacing
        left -= d - at
    return out


def edge_wall(cols, ground):
    """The unseen wall round the map, cut at the column borders."""
    line = ring_line(L.WALL_RING, 1.0)
    size = 2 * L.GROUND_HALF / L.COLUMNS
    cut = []
    for (x0, z0), (x1, z1) in zip(line, line[1:] + line[:1]):
        ts = [0.0, 1.0]
        for a, b in ((x0, x1), (z0, z1)):
            for k in range(L.COLUMNS + 1):
                v = -L.GROUND_HALF + k * size
                if (a - v) * (b - v) < 0:
                    ts.append((v - a) / (b - a))
        ts.sort()
        cut += [((x0 + (x1 - x0) * s, z0 + (z1 - z0) * s), (x0 + (x1 - x0) * t, z0 + (z1 - z0) * t)) for s, t in zip(ts, ts[1:])]
    uv = (0.5, 0.5)
    for (x0, z0), (x1, z1) in cut:
        y0, y1 = ground.height(x0, z0) - 1.0, ground.height(x1, z1) - 1.0
        a, b, d, e = (x0, y0, z0), (x1, y1, z1), (x1, y1 + 9.0, z1), (x0, y0 + 9.0, z0)
        for tri in ((a, d, b), (a, e, d)):       # facing the lake
            cols.add(cols.ground, tuple((p, uv) for p in tri), "BED")


# Just under the picture's top row: the texture repeats, and at the very edge
# the filter would mix in the trunks of its bottom row.
TREELINE_TOP = 0.015


def treelines(cols, ground):
    """Three rows of distant wood on the hills behind the wall, the farthest
    first: they are drawn in this order."""
    length, height = 46.0 * METRE, 20.7 * METRE
    for ring, scale, shift in ((72.0, 1.25, 0.71), (65.0, 1.1, 0.37), (59.5, 0.95, 0.0)):
        line = ring_line(ring, 2.2)
        total = sum(math.dist(a, b) for a, b in zip(line, line[1:] + line[:1]))
        repeat = round(total / (length * scale))
        u = [shift + repeat * k / len(line) for k in range(len(line) + 1)]
        for k in range(len(line)):
            (x0, z0), (x1, z1) = line[k], line[(k + 1) % len(line)]
            y0, y1 = ground.height(x0, z0) - 0.15, ground.height(x1, z1) - 0.15
            h = height * scale
            a, b = ((x0, y0, z0), (u[k], 0.985)), ((x1, y1, z1), (u[k + 1], 0.985))
            d, e = ((x1, y1 + h, z1), (u[k + 1], TREELINE_TOP)), ((x0, y0 + h, z0), (u[k], TREELINE_TOP))
            for tri in ((a, b, d), (a, d, e)):
                cols.add(cols.soft, tri, "TREELINE")
                cols.add(cols.mirror, tri, "TREELINE")


def build():
    """Everything placed. Returns (columns, used models, mirrored models)."""
    g = assets.ground()
    cols = Columns()
    for texture, tris in g.groups.items():
        for tri in tris:
            cols.add(cols.ground, tri, texture)
            ys = [p[1] for p, _ in tri]
            if min(ys) < 0:
                # The water's surface over it (it dips under the banks).
                cols.add(cols.water, tuple(((p[0], 0.0, p[2]), (p[0] / (WATER_M * METRE), p[2] / (WATER_M * METRE))) for p, _ in tri), WATER)
            if texture != "BED" and max(ys) > 0:
                cols.add(cols.mirror, tuple(((q[0], max(q[1], 0.0), q[2]), uv) for q, uv in tri), texture)
    edge_wall(cols, g)
    treelines(cols, g)
    solid, soft = scatter.grow()
    shapes = {}
    for model, x, y, z, yaw in soft:
        shape = shapes.setdefault(model, assets.read_model(model))
        rows = assets.yaw_rows(yaw)
        reflect = scatter.shore_gap(x, z) < REFLECT_SOFT
        for texture, tris in shape.items():
            for tri in tris:
                moved = _moved(tri, x, y, z, rows)
                cols.add(cols.soft, moved, texture, (x, z))
                if reflect and max(p[1] for p, _ in moved) > 0:
                    cols.add(cols.mirror, tuple(((p[0], max(p[1], 0.0), p[2]), uv) for p, uv in moved), texture, (x, z))
    used, reflected = set(), set()
    things = solid + props.standing(g)
    for i, (model, x, y, z, yaw) in enumerate(things):
        used.add(model)
        rows = assets.yaw_rows(yaw)
        child = cols.children.setdefault(column_of(x, z), [])
        child.append(dict(name="LVT%04d.ACT" % i, model="LV" + model, translation=(x, y, z), rotation=rows))
        if scatter.shore_gap(x, z) < REFLECT_THINGS:
            reflected.add(model)
            child.append(dict(name="LVM%04d.ACT" % i, model="MV" + model, translation=(x, -y, z), rotation=rows))
    return cols, used, reflected


def mesh_of(groups, name_of, mirror=False):
    """A world-space layer of a column as a ``brfile.Mesh``."""
    return assets.build_mesh(groups, lambda t: t if t == WATER else name_of(t), mirror=mirror)


def model_mesh(name, mirror=False):
    """A committed scenery model in game units."""
    return assets.build_mesh(assets.read_model(name), mirrored if mirror else material, METRE, mirror)


def materials(textures):
    """``brfile.material_chunks`` arguments for solid, soft and mirrored use.

    The loader replaces ka and kd by the track file's lighting; only names,
    maps, flags and opacity matter here.
    """
    out = []
    for texture in sorted(textures):
        two = brfile.BR_MATF_TWO_SIDED if texture in TWO_SIDED else 0
        flags = brfile.BR_MATF_LIGHT | brfile.BR_MATF_SMOOTH | two
        out.append(dict(name=material(texture), colour_map="LV" + texture, flags=flags))
        out.append(dict(name=mirrored(texture), colour_map="MV" + texture, flags=flags))
    out.append(dict(name=WATER, colour_map="LVWATER", opacity=WATER_OPACITY,
                    flags=brfile.BR_MATF_LIGHT | brfile.BR_MATF_TWO_SIDED))
    return out


# The sheet lets most of the mirror image through (0..255).
WATER_OPACITY = 96
