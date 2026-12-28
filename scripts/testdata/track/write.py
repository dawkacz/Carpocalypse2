"""Assemble and write DATA/RACES/TESTTRK and NONCARS specs."""
import brfile
import effects
import geom
import sounds
from lakeside.assets import write_texture
from track import elevation, layout as track_layout, water

from datatree import v
from track.constants import (
    CHECKPOINT_TIMER,
    MAP_H,
    MAP_OUTSIDE,
    MAP_SCALE,
    MAP_W,
    NON_CARS,
    PROP_COLOURS,
    PATH_WIDTH,
    SKY_SIZE,
    SMASHABLES,
    TRACK_BARNS,
    TRACK_COLOURS,
    TRACK_COLLECTIBLES,
    TRACK_HALF,
    TRACK_NAME,
    TRACK_NON_CARS,
    TRACK_SHOPS,
    TRACK_SMASHABLES,
    TRACK_START,
    WALL_OUTER,
)
from track.mesh import track_materials, track_mesh
from track.perimeter import track_ground_material
from track.props import mesh_bounds, prop_mesh

# A material whose name starts with the digit k uses entry k + 1, every other one entry 0. All of them drive like the
# road, which is what a track without a list gives; only the dust behind the wheels differs. (dust, what it is)
MODIFIERS = ((None, "road and walls"), ("grass", "grass"))
DUSTY = ("GRASS.MAT", "GRASS2.MAT")


def ground_name(material):
    """The name of a ground material in the game's files."""
    return "0" + material if material in DUSTY else material


def non_car_text(spec):
    """Lines of NONCARS/<model>.TXT for one NON_CARS entry."""
    mesh = prop_mesh(spec["model"])
    return non_car_lines(spec, mesh_bounds(mesh), PROP_COLOURS[mesh.materials[0]])


def non_car_lines(spec, bounds, colour):
    """A non-car file in ReadNonCarMechanicsData's version-100 order: the
    collision box is ``bounds`` (the prop's model), the centre of mass sits
    half way up it and the joint it snaps off (when snap is non-zero) is at
    its foot. ``colour`` (0xRRGGBB) is that of the chips that fly off."""
    (x0, y0, z0), (x1, y1, z1) = bounds
    return [
        v(100, "version"),
        v(spec["index"], "non-car number"),
        v("0,%.4f,0" % ((y0 + y1) / 2), "centre of mass"),
        v("0,0,0", "centre of mass when attached (the joint)"),
        v(1, "number of bounding shapes"),
        "polyhedron",
        v(8, "number of points"),
    ] + [v("%.4f,%.4f,%.4f" % (x, y, z), "corner") for x in (x0, x1) for y in (y0, y1) for z in (z0, z1)] + [
        v("%s,%s" % (spec["mass"], spec["mass"]), "mass unattached, attached (tonnes)"),
        v("%.4f,%.4f,%.4f" % (z1 - z0, x1 - x0, y1 - y0), "angular momentum length, width, height"),
        v(spec["snap"], "bend angle before snapping (degrees, 0 = loose)"),
        v(spec["torque"], "torque needed to move it (kN m)"),
        v(1, "number of shrapnel materials"),
        "%d,%d,%d" % rgb_tuple(colour),
    ]
def smash_spec_lines(spec):
    """Lines of one smashable spec in the track file (ReadSmashableEnvironment,
    world.c): model trigger, "remove" mode, one shower of shards cut from the
    smashed model's own faces (ReadShrapnelSpec), and no sounds, explosion,
    slick, side effects, award or race variables."""
    return [
        v(0, "flags"),
        v(spec["model"] + ".DAT", "trigger: model"),
        v("remove", "mode"),
        v(spec["threshold"], "removal threshold"),
        v(0, "number of sounds"),
        v(1, "number of shrapnel showers"),
        v("shards", "shrapnel type"),
        v("0.5,2", "min,max speed"),
        v(0.6, "impactee velocity factor"),
        v(1.0, "random velocity max"),
        v(1.0, "random up velocity max"),
        v(0.5, "random normal velocity max"),
        v(10, "random spin rate max"),
        v("2,4", "min,max lifetime (seconds)"),
        v(0.004, "longest shard edge, squared"),
        v(0, "shard flags"),
        v(spec["shard"], "shard material"),
        v(0, "number of explosion groups"),
        v("none", "slick"),
        v(0, "number of non-car cuboid activations"),
        v(0, "number of side effects"),
        v(0, "extension flags"),
        v(0, "room turn-on code"),
        v("none", "award"),
        v(0, "number of race variable changes"),
        v(0, "reserved"),
        v(0, "reserved"),
        v(0, "reserved"),
        v(0, "reserved"),
    ]


def track_prop_actors():
    """Children of the track column for every placed prop, as actor_chunks
    dicts. Names carry the engine's meaning: "&NNx####" a non-car of number
    NN (FindNonCarsCB, brucetrk.c; #### is renumbered at load), "&<pound>NN"
    the collectible powerup NN, and anything else is looked up only by its
    model (smashables)."""
    index = {s["model"]: s["index"] for s in NON_CARS}
    # Actor origin is the prop's foot. Same height the ground mesh uses, so a
    # lamp on a verge is not left at y = 0, buried in the hill or floating.
    actors = [dict(name="&%02dx%04d.ACT" % (index[m], i), model=m, translation=(x, geom.height_at(x, z), z))
              for i, (m, x, z) in enumerate(TRACK_NON_CARS)]
    actors += [dict(name="%s%03d.ACT" % (m[:5], i), model=m + ".DAT", translation=(x, geom.height_at(x, z), z))
               for i, (m, x, z) in enumerate(TRACK_SMASHABLES)]
    actors += [dict(name="&\xa3%02d%04d.ACT" % (p, i), model=m, translation=(x, geom.height_at(x, z), z))
               for i, (m, p, x, z) in enumerate(TRACK_COLLECTIBLES)]
    return actors
def sky_pixels(width, height):
    """RGB rows of the sky texture: a blue gradient, lighter towards the
    horizon (the bottom row), with a few puffy white clouds made of
    overlapping circles."""
    top, bottom = (0x3D, 0x8E, 0xE0), (0xA8, 0xDA, 0xF8)
    clouds = [(cx + dx, cy + dy, r) for cx, cy in ((20, 18), (70, 12), (108, 24))
              for dx, dy, r in ((0, 0, 7), (-7, 3, 5), (7, 3, 5), (3, -4, 5))]
    rows = []
    for y in range(height):
        f = y / (height - 1)
        sky = tuple(int(top[k] + (bottom[k] - top[k]) * f) for k in range(3))
        for x in range(width):
            cloud = any((x - cx) ** 2 + (y - cy) ** 2 <= r * r for cx, cy, r in clouds)
            rows.append((0xFF, 0xFF, 0xFF) if cloud else sky)
    return rows


# Track map image (map_pixels) and the world -> map transform in TESTTRK.TXT:
# map pixel = (MAP_SCALE * x + MAP_W / 2, MAP_SCALE * z + MAP_H / 2). The
# minimap copies a window around the player's map position out of this image
# (MapOverlay, displays.c) and blanks it when that position is off the image,
# so the image must cover the whole track at this scale.
MAP_W, MAP_H = 640, 480
MAP_SCALE = 7  # pixels per world unit (6.9 m)
MAP_OUTSIDE = (24, 48, 30)  # beyond the track's edge


def map_pixels():
    """RGB rows of the top-down map: the ground colours over the track (the
    road loop and kerbs; one colour for both grass shades, the woods and the
    rock ring around them), dark beyond the mountains."""
    h = TRACK_HALF
    rows = []
    for py in range(MAP_H):
        z = (py + 0.5 - MAP_H / 2) / MAP_SCALE
        for px in range(MAP_W):
            x = (px + 0.5 - MAP_W / 2) / MAP_SCALE
            if abs(x) > WALL_OUTER or abs(z) > WALL_OUTER:
                rows.append(MAP_OUTSIDE)
                continue
            if abs(x) > h or abs(z) > h:
                # Rock band past the ground mesh, under the cliff / mountains.
                rows.append(rgb_tuple(TRACK_COLOURS["ROCKGND.MAT"]))
                continue
            m = track_ground_material(x, z, int((x + h) * 2), int((z + h) * 2))
            rows.append(rgb_tuple(TRACK_COLOURS["GRASS.MAT" if m == "GRASS2.MAT" else m]))
    return rows


def rgb_tuple(colour):
    """0xRRGGBB -> (r, g, b)."""
    return (colour >> 16) & 0xFF, (colour >> 8) & 0xFF, colour & 0xFF
def gen_track(t):
    """DATA/RACES/TESTTRK/: everything LoadTrack (world3.c) reads for the
    track every race in RACES uses.

    The directory holds TESTTRK.TXT (the race description), the ground model
    and its material (loaded from every .DAT / .MAT in the directory by
    LoadTrackModels / LoadTrackMaterials), a PIX16 map image found by
    identifier, and TESTTRK.ACT, the track actor: one track column (see
    below). The ground model keeps its faces (KEEP_ORIGINAL) because
    ExtractColumns scans them before LoadTrack prepares the track models.
    TESTTRK.TXT follows LoadTrack's read order. It lists the smashable specs
    (SMASHABLES) and the non-car files (NON_CARS, written to DATA/NONCARS);
    the grass gets a name that raises dust (MODIFIERS), and the river splashes
    (effects.py); the other optional lists (groove, sounds) are empty. FUNK scrolls the
    water texture; BOX special volumes fill the river under the sheet and one DEFAULT special volume is the
    behaviour at the water face (see track/river.py and track/water.py). PROPS.DAT holds the models of
    every placed prop: hittable non-cars, breakables and collectibles."""
    elevation.install()
    d = "RACES/" + TRACK_NAME
    ground = track_mesh()
    ground.materials = [ground_name(m) for m in ground.materials]
    t.binary(d + "/GROUND.DAT", brfile.file_info(brfile.FILE_TYPE_MODEL)
             + ground.chunks("GROUND", flags=brfile.BR_MODF_KEEP_ORIGINAL))
    t.binary(d + "/GROUND.MAT", brfile.material_file([dict(m, name=ground_name(m["name"])) for m in track_materials()]))
    # Every .DAT in the track directory is loaded, so the prop models sit
    # beside the ground. Smashables are found by a model identifier ending
    # ".DAT" (a model trigger in ReadSmashableEnvironment).
    smash_models = {s["model"] for s in SMASHABLES}
    props = brfile.file_info(brfile.FILE_TYPE_MODEL)
    for kind in [s["model"] for s in NON_CARS] + sorted(smash_models) + ["COIN", "TOOLBOX"]:
        props += prop_mesh(kind).chunks(kind + ".DAT" if kind in smash_models else kind)
    t.binary(d + "/PROPS.DAT", props)
    for spec in NON_CARS:
        t.text("NONCARS/%s.TXT" % spec["model"], non_car_text(spec))
    # Root identifier "<columns x> <columns z> <extra room> <non-car count>"
    # makes ExtractColumns split the track into columns; each child named
    # "<x> <z>" is one column, which the race renderer (actor_0x4) draws.
    # The props are children of the column, where ProcessModelsCB finds them.
    t.binary(d + "/%s.ACT" % TRACK_NAME, brfile.actor_file(dict(
        name="1 1 0.000 %d" % len(TRACK_NON_CARS),
        children=[dict(name="0 0", model="GROUND", children=track_prop_actors())])))
    t.image(d, "TESTMAP", MAP_W, MAP_H, rgb=map_pixels())
    t.image(d, "TESTSKY", SKY_SIZE[0], SKY_SIZE[1], rgb=sky_pixels(*SKY_SIZE))
    # The water sheet's ripple texture (GROUND.MAT's water material maps it).
    write_texture(t, d, water.TEXTURE, effects.picture_path("water"))

    water_boxes = water.underwater_volumes()
    quads = track_layout.checkpoint_quads()
    assert len(quads) <= track_layout.MAX_CHECKPOINTS
    path_nodes, path_sections = track_layout.path_graph()
    lines = [
        # Version 1 adds the global lighting block (ReadGlobalLightingInfo).
        # Without it the lighting stays zero: in 16-bit modes
        # SmoothificateWorldMaterial gives every track material ka/kd from
        # here, so the whole world renders nearly black.
        "VERSION 1",
        v("255,250,235", "directional light colour (warm white sun)"),
        v("0.55,0.45", "ambient, diffuse when plaything ambient is 0"),
        v("0.55,0.45", "ambient, diffuse when plaything ambient is 1"),
        v("0.55,0.45", "ambient, diffuse otherwise (all track materials)"),
        v("%s,%s,%s" % TRACK_START, "grid start"),
        v(0, "grid direction (yaw, degrees)"),
        v(len(quads), "number of checkpoints"),
    ]
    for k, quad in enumerate(quads):
        lines += [v("%d,%d,%d" % ((CHECKPOINT_TIMER,) * 3), "checkpoint %d: timer increment, each skill level" % (k + 1)),
                  v(1, "checkpoint %d: number of quads" % (k + 1))]
        lines += [v("%.3f,%.3f,%.3f" % p, "quad point %d" % i) for i, p in enumerate(quad)]
    lines += [
        v(len(SMASHABLES), "number of smashable specs"),
    ]
    for spec in SMASHABLES:
        lines += smash_spec_lines(spec)
    lines += [
        # Peds spawn on the light grass squares (ReadPedSpecs): movement
        # profile 0, ped group 0, density per 100 square metres, no
        # exclusion or exception materials, so they wander onto the road.
        v(1, "number of ped spawn specs"),
        ground_name("GRASS2.MAT"), v(0, "movement index"), v(0, "group index"), v(1.0, "peds per 100 square metres"),
        v(0, "exclusion materials"), v(0, "exception materials"),
        v("TESTADD.DAT", "additional models and actors (none exist)"),
        v("TESTSKY", "sky texture"),
        v(2, "sky horizontal repetitions"),
        v(30, "sky vertical size (degrees)"),
        v(SKY_SIZE[1], "horizon position (pixels below top): the bottom row"),
        v("none", "depth cue mode"),
        v("7,0", "degree of depth cue"),
        v("0,0,0", "depth cue colour"),
        v(0, "default engine noise"),
        # BOX volumes fill the river under the sheet (track.water): a car
        # wholly under the water finds no `!` face, so without them it was
        # not in water at all. DEFAULT replaces the underwater volume used
        # when a car touches a `!` water face. Both share track.water's
        # physics: viscosity above 2 is what the physics treats as deep
        # water; gravity is not 1 so the volume is not a no-op. Engine noise
        # index 2 is the muffled pitch. The loader then forces DEFAULT's
        # material modifier to the low-grip water slot.
        v(len(water_boxes) + 1, "number of special volumes"),
    ] + water.special_volume_lines(water_boxes, sounds) + [
        "DEFAULT",
        v(water.GRAVITY, "gravity multiplier"),
        v(water.VISCOSITY, "viscosity multiplier"),
        v(0.0, "car damage per millisecond"),
        v(0.0, "pedestrian damage per millisecond"),
        v(0, "camera effect index"),
        v(0, "sky colour"),
        "none",
        v(sounds.VOLUME_ENTRY, "entry noise"),
        v(sounds.VOLUME_EXIT, "exit noise"),
        v(water.ENGINE_NOISE, "engine noise index"),
        v(0, "material index"),
        v(2, "number of sound generators (ReadSoundGenerators, sound.c)"),
        "POINT", v("%.1f,1.0,%.1f" % (TRACK_START[0] + 2.0, TRACK_START[2] - 4.0), "generator 0: position"),
        "RANDOM", v("3.0,8.0", "random gap between sounds (seconds)"),
        v(20, "max deviation percent"),
        v(2, "number of sound alternatives"),
        v(sounds.AMBIENT_DRIP, "sound id"), v(sounds.AMBIENT_BIRDS, "sound id"),
        "POINT", v("0.0,1.0,0.0", "generator 1: position (track centre)"),
        "CONTINUOUS", v(0, "max deviation percent"),
        v(1, "number of sound alternatives"),
        v(sounds.AMBIENT_WIND, "sound id"),
        v("none", "default windscreen"),
        v("none", "windscreen in darkness"),
        v("none", "windscreen in fog"),
        v(0, "number of special screen areas"),
        v("TESTMAP", "map pixelmap"),
        # World -> map: x and z onto the map image, centred (see MAP_SCALE).
        v("%d,0,0" % MAP_SCALE, "map matrix row 0"),
        v("0,0,0", "map matrix row 1"),
        v("0,%d,0" % MAP_SCALE, "map matrix row 2"),
        v("%d,%d,0" % (MAP_W // 2, MAP_H // 2), "map matrix row 3"),
        # The water sheet's texture drifts (track.water.funk_lines).
        "START OF FUNK",
    ] + water.funk_lines() + [
        "END OF FUNK",
        "START OF GROOVE",
        "END OF GROOVE",
        "START OF OPPONENT PATHS",
        v(len(path_nodes), "number of path nodes"),
    ]
    lines += [v("%.3f,%.3f,%.3f" % p, "node %d" % i) for i, p in enumerate(path_nodes)]
    lines.append(v(len(path_sections), "number of path sections"))
    for i, (a, b, speed, _) in enumerate(path_sections):
        lines.append(v("%d,%d,0,%d,0,%d,%s,0" % (a, b, speed, speed, PATH_WIDTH),
                       "section %d: nodes, min/max speed each way, width, type" % i))
    lines += [
        v(0, "number of cop start points"),
        "END OF OPPONENT PATHS",
        "START OF DRONE PATHS",
        v(0, "drone path version (0 = none)"),
        "END OF DRONE PATHS",
        v(len(MODIFIERS), "number of material modifiers"),
    ]
    for dust, what in MODIFIERS:
        lines += [v(1.0, "%s: car wall friction" % what), v(1.0, "tyre road friction"), v(1.0, "down force"), v(0.0, "bumpiness"),
                  v(0, "tyre sound index"), v(0, "crash sound index"), v(0, "scrape noise index"), v(1.0, "sparkiness"),
                  v(effects.smoke_type(dust), "smoke type"), v("NONE", "skid mark material")]
    lines += [
        v(len(NON_CARS), "number of non-car objects"),
    ]
    lines += ["%s.TXT" % s["model"] for s in NON_CARS]
    lines += effects.shade_table_lines() + [
        v(0, "number of network start points"),
    ] + effects.splash_lines() + [
        v(1.0, "yon multiplier"),
        TRACK_NAME + ".TXT",
    ]
    t.text("%s/%s.TXT" % (d, TRACK_NAME), lines)
