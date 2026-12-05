"""Ground/scenery track mesh and material table."""
import brfile
import geom

from track import elevation, river, surface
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
    Houses, trees, shops and barns stand on ``geom.height_at`` at their
    centre. The perimeter stays on y = 0: the terrain is zero there.
    """
    elevation.install()
    h, n = TRACK_HALF, TRACK_TILES
    step = 2 * h / n
    mesh = brfile.Mesh()
    # A grid of small squares rather than one big quad: the renderer drops
    # polygons far larger than the view. Y comes from geom.height_at, which
    # track.elevation has set, so the field and the ribbons share one surface.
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
    # Water sheet, bed under the bridges, rails and the infield span.
    # The shortcut ribbon already follows the bed via height_at.
    river.add_river(mesh)
    for x, z, colour in TRACK_HOUSES:
        wall = "WALL%06X.MAT" % colour
        # A 10 m square house: 3.8 m walls, ridge at 6.5 m, standing on the
        # terrain under its centre. The slope across the footprint is small.
        y = geom.height_at(x, z)
        mesh.box((x - 0.75, y, z - 0.75), (x + 0.75, y + 0.55, z + 0.75), wall)
        mesh.roof_x((x - 0.85, y + 0.55, z - 0.85), (x + 0.85, y + 0.55, z + 0.85), y + 0.95, "ROOF.MAT")
    for x, z in TRACK_TREES:
        # An 8 m tree: 3 m trunk under a crown 5 m across.
        y = geom.height_at(x, z)
        mesh.box((x - 0.06, y, z - 0.06), (x + 0.06, y + 0.45, z + 0.06), "TRUNK.MAT")
        mesh.diamond((x, y + 0.8, z), 0.35, 0.4, "LEAVES.MAT")
    add_perimeter(mesh)
    # Shops and barns: three walls and a roof, open on the side facing the
    # road, where a separate breakable actor (shop window, plank wall) closes it.
    # The same ground height lifts the shell and, in track.write, the breakable.
    s = SHED_HALF
    for x, z in TRACK_SHOPS:  # open towards -x
        y = geom.height_at(x, z)
        mesh.box((x + s - 0.04, y, z - s), (x + s, y + SHED_HEIGHT, z + s), "SHOPWALL.MAT")
        for side in (-1, 1):
            mesh.box((x - s, y, z + side * s - (0.04 if side > 0 else 0)),
                     (x + s, y + SHED_HEIGHT, z + side * s + (0.04 if side < 0 else 0)), "SHOPWALL.MAT")
        mesh.box((x - s - 0.05, y + SHED_HEIGHT, z - s - 0.05),
                 (x + s + 0.05, y + SHED_HEIGHT + 0.05, z + s + 0.05), "AWNING.MAT")
    for x, z in TRACK_BARNS:  # open towards +z
        y = geom.height_at(x, z)
        mesh.box((x - s, y, z - s), (x + s, y + SHED_HEIGHT, z - s + 0.04), "BARNWALL.MAT")
        for side in (-1, 1):
            mesh.box((x + side * s - (0.04 if side > 0 else 0), y, z - s),
                     (x + side * s + (0.04 if side < 0 else 0), y + SHED_HEIGHT, z + s), "BARNWALL.MAT")
        mesh.roof_x((x - s - 0.05, y + SHED_HEIGHT, z - s - 0.05),
                    (x + s + 0.05, y + SHED_HEIGHT, z + s + 0.05),
                    y + SHED_HEIGHT + 0.3, "ROOF.MAT")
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
    # `!` as the first character is the engine's non-solid water. The second
    # character is not `!`, so a car under the sheet is not drowned.
    # Two-sided so the sheet is visible from the bed. The bed and the bridge
    # decks are ordinary solid faces.
    mats.append(dict(name=river.WATER_MATERIAL, colour=0x2E86C1,
                      flags=brfile.BR_MATF_LIGHT | brfile.BR_MATF_TWO_SIDED,
                      opacity=170, ka=0.6, kd=0.4))
    mats.append(dict(name=river.BED_MATERIAL, colour=0x6B5344, flags=0))
    mats.append(dict(name=river.BRIDGE_MATERIAL, colour=0xB7B1A8, flags=0))
    return mats
