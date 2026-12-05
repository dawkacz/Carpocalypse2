"""Ground/scenery track mesh and material table."""
import brfile
import geom

from track import surface
from track.constants import (
    PROP_COLOURS,
    SHED_HALF,
    SHED_HEIGHT,
    TRACK_BARNS,
    TRACK_COLOURS,
    TRACK_HALF,
    TRACK_HOUSES,
    TRACK_SHOPS,
    TRACK_TILES,
    TRACK_TREES,
    UNLIT_GROUND,
)
from track.perimeter import add_perimeter, track_ground_material

def track_mesh():
    """The whole track as one brfile.Mesh: the tiled ground, arched road and
    pavement ribbons, then houses (wall box plus gable roof), trees (trunk
    plus diamond crown), shops and barns, and the perimeter woods and
    mountains. Scenery is part of the track model so cars collide with it.

    Road, kerb and finish colours live on the ribbons (``track.surface``).
    A grid tile that would have been painted with those colours is grass,
    unless it sits inside the carriageway, in which case it is omitted so
    the racing line has one floor. Pavement tiles stay under the kerb ribbon.
    """
    h, n = TRACK_HALF, TRACK_TILES
    step = 2 * h / n
    mesh = brfile.Mesh()
    # A grid of small squares rather than one big quad: the renderer drops
    # polygons far larger than the view. Y comes from geom.height_at so a
    # later elevation function lifts the field with the ribbons.
    mesh.vertices = [
        (-h + step * i, geom.height_at(-h + step * i, -h + step * j), -h + step * j)
        for j in range(n + 1) for i in range(n + 1)
    ]
    mesh.materials = list(TRACK_COLOURS)
    for j in range(n):
        for i in range(n):
            a, b = j * (n + 1) + i, j * (n + 1) + i + 1
            c, e = a + n + 1, b + n + 1
            x0, z0 = -h + step * i, -h + step * j
            mat = track_ground_material(x0 + 0.5 * step, z0 + 0.5 * step, i, j)
            if mat in surface.RIBBON_MATERIALS:
                corners = (
                    (x0, z0), (x0 + step, z0),
                    (x0 + step, z0 + step), (x0, z0 + step),
                )
                if surface.tile_covered(corners):
                    continue
                # The square used to wear the road colour out to its far
                # corner. Grass shows past the arc; under the pavement the
                # ribbon (slightly higher) hides it.
                mat = ("GRASS.MAT", "GRASS2.MAT")[((i >> 1) + (j >> 1)) % 2]
            # Wound so the normals point up (+y), as the engine's floor test expects.
            mesh.faces += [(a, c, b), (b, c, e)]
            mesh.face_materials += [mesh.materials.index(mat) + 1] * 2
    surface.add_road_surface(mesh)
    for x, z, colour in TRACK_HOUSES:
        wall = "WALL%06X.MAT" % colour
        # A 10 m square house: 3.8 m walls, ridge at 6.5 m.
        mesh.box((x - 0.75, 0, z - 0.75), (x + 0.75, 0.55, z + 0.75), wall)
        mesh.roof_x((x - 0.85, 0.55, z - 0.85), (x + 0.85, 0.55, z + 0.85), 0.95, "ROOF.MAT")
    for x, z in TRACK_TREES:
        # An 8 m tree: 3 m trunk under a crown 5 m across.
        mesh.box((x - 0.06, 0, z - 0.06), (x + 0.06, 0.45, z + 0.06), "TRUNK.MAT")
        mesh.diamond((x, 0.8, z), 0.35, 0.4, "LEAVES.MAT")
    add_perimeter(mesh)
    # Shops and barns: three walls and a roof, open on the side facing the
    # road, where a separate breakable actor (shop window, plank wall) closes it.
    s = SHED_HALF
    for x, z in TRACK_SHOPS:  # open towards -x
        mesh.box((x + s - 0.04, 0, z - s), (x + s, SHED_HEIGHT, z + s), "SHOPWALL.MAT")
        for side in (-1, 1):
            mesh.box((x - s, 0, z + side * s - (0.04 if side > 0 else 0)),
                     (x + s, SHED_HEIGHT, z + side * s + (0.04 if side < 0 else 0)), "SHOPWALL.MAT")
        mesh.box((x - s - 0.05, SHED_HEIGHT, z - s - 0.05), (x + s + 0.05, SHED_HEIGHT + 0.05, z + s + 0.05), "AWNING.MAT")
    for x, z in TRACK_BARNS:  # open towards +z
        mesh.box((x - s, 0, z - s), (x + s, SHED_HEIGHT, z - s + 0.04), "BARNWALL.MAT")
        for side in (-1, 1):
            mesh.box((x + side * s - (0.04 if side > 0 else 0), 0, z - s),
                     (x + side * s + (0.04 if side < 0 else 0), SHED_HEIGHT, z + s), "BARNWALL.MAT")
        mesh.roof_x((x - s - 0.05, SHED_HEIGHT, z - s - 0.05), (x + s + 0.05, SHED_HEIGHT, z + s + 0.05),
                    SHED_HEIGHT + 0.3, "ROOF.MAT")
    return mesh


def track_materials():
    """Material dicts for every name track_mesh uses. Ground is unlit (flat
    colour, as bright as the colour itself); scenery is lit but flat-shaded
    so each face of a box reads as its own shade."""
    mats = [dict(name=k, colour=c, flags=0) for k, c in TRACK_COLOURS.items()
            if k.startswith(UNLIT_GROUND)]
    lit = dict(TRACK_COLOURS, **{"WALL%06X.MAT" % c: c for _, _, c in TRACK_HOUSES}, **PROP_COLOURS)
    mats += [dict(name=k, colour=c, flags=brfile.BR_MATF_LIGHT, ka=0.7, kd=0.5)
             for k, c in lit.items() if not k.startswith(UNLIT_GROUND)]
    return mats
