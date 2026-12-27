"""Write DATA/RACES/LAKEVIL, the lakeside village track."""
import brfile
import effects
import sounds
from datatree import v
from lakeside import assets, layout as L, paths, props, scene
from lakeside.constants import SKY_BOTTOM, SKY_HEIGHT, SKY_REPETITIONS, SKY_TOP, TRACK_NAME
from track import water as river_water
from track.props import mesh_bounds
from track.write import non_car_lines, smash_spec_lines

DIR = "RACES/" + TRACK_NAME

# Map image: pixels per unit, and its size.
MAP_W, MAP_H, MAP_SCALE = 640, 480, 4

# Grip by the material's first letter: entry 0 is every other name, entry k
# the names that start with digit k - 1 (scene.GRIP). (wall friction, tyre
# friction, down force, bumpiness, dust that wheels raise (effects.DUST), what
# it is)
MODIFIERS = [
    (1.0, 1.0, 1.0, 0.0, None, "asphalt, walls"),
    (1.0, 0.95, 1.0, 0.0, None, "cobbles, slabs"),
    (1.0, 0.80, 1.0, 0.0, "grass", "grass"),
    (1.0, 0.74, 1.0, 0.0, "earth", "forest floor"),
    (1.0, 0.82, 1.0, 0.0, "gravel", "gravel, farm track"),
    (1.0, 0.66, 1.0, 0.0, "sand", "sand"),
    (1.0, 0.60, 1.0, 0.0, "mud", "wet bank"),
    (1.0, 0.88, 1.0, 0.0, None, "planks"),
]
# Where pedestrians start, and how many per 100 square metres.
PED_GROUND = (("SLABS", 1.2), ("COBBLE", 0.5))
CHECKPOINT_TIMER = 30
# Repeats per second of the water's ripples along x and z.
WATER_ROLL = (0.020, 0.030)
# What lies upside down under the lake faces away from the sun, and is in the
# shadow of the land over it: solid ground more so than leaves, which take less
# shadow. The mirrored materials have brighter textures to make up for it.
MIRROR_GAIN = 2.6
MIRROR_GAIN_FOLIAGE = 1.7


def map_pixels():
    """The minimap: the ground seen from above in flat colours."""
    colours = {
        "ROAD": (92, 92, 94), "COBBLE": (150, 138, 126), "SLABS": (170, 166, 158), "TRACK": (150, 130, 98),
        "GRAVEL": (160, 152, 138), "SAND": (208, 188, 144), "FOREST": (44, 72, 34), "FORMEAD": (66, 92, 44),
        "GRASS": (104, 142, 62), "MEADOW": (92, 118, 56), "BANK": (112, 104, 78), "BED": (52, 100, 122), "PLANKS": (180, 160, 130),
    }
    g = assets.ground()
    rows = []
    half = L.WALL_RING
    for py in range(MAP_H):
        z = (py + 0.5 - MAP_H / 2) / MAP_SCALE
        for px in range(MAP_W):
            x = (px + 0.5 - MAP_W / 2) / MAP_SCALE
            if abs(x) > half + 1 or abs(z) > half + 1 or L.ring(x, z) > half:
                rows.append((24, 40, 26))
                continue
            hit = g.at(x, z)
            if hit is None:
                rows.append((24, 40, 26))
            elif hit[0] < 0 and hit[1] != "FIELDSTONE":
                rows.append(colours["BED"])
            else:
                rows.append(colours.get(hit[1], colours["MEADOW"]))
    # The plank bridge is not part of the ground.
    s = 0.0
    while s <= L.BRIDGE.length:
        x, z = L.BRIDGE.point_at(s)
        cx, cz = int(MAP_SCALE * x + MAP_W / 2), int(MAP_SCALE * z + MAP_H / 2)
        for a in (-1, 0, 1):
            for b in (-1, 0, 1):
                rows[(cz + b) * MAP_W + cx + a] = colours["PLANKS"]
        s += 0.2
    return rows


def write_models(t):
    """The column models, the shared scenery models and the track actor."""
    cols, used = scene.build()
    textures = set()
    for layer in (cols.ground, cols.soft, cols.mirror):
        for groups in layer.values():
            textures |= set(groups)
    for name in used:
        textures |= set(props.shape(name))
    textures.discard(scene.WATER)
    out = brfile.file_info(brfile.FILE_TYPE_MODEL)
    columns = []
    for cx in range(L.COLUMNS):
        for cz in range(L.COLUMNS):
            key = (cx, cz)
            tag = "%02d%02d" % key
            children = list(cols.children.get(key, ()))
            # The engine scans the ground's faces before it prepares them.
            out += scene.mesh_of(cols.ground[key], scene.material).chunks("LVG" + tag, flags=brfile.BR_MODF_KEEP_ORIGINAL)
            if key in cols.soft:
                out += scene.mesh_of(cols.soft[key], scene.material).chunks("LVS" + tag)
                children.append(dict(name="LVS%s.ACT" % tag, model="LVS" + tag, translation=(0, 0, 0)))
            if key in cols.mirror:
                out += scene.mesh_of(cols.mirror[key], scene.mirrored, mirror=True).chunks("LVR" + tag)
                children.append(dict(name="LVR%s.ACT" % tag, model="LVR" + tag, translation=(0, 0, 0)))
            if key in cols.water:
                out += scene.mesh_of(cols.water[key], scene.material).chunks("LVW" + tag)
                children.append(dict(name="LVW%s.ACT" % tag, model="LVW" + tag, translation=(0, 0, 0)))
            columns.append(dict(name="%d %d" % key, model="LVG" + tag, children=children))
    for name in sorted(used):
        # A model trigger looks for a name that ends ".DAT".
        out += scene.model_mesh(name).chunks("LV" + name + (".DAT" if name in props.SMASHABLES else ""))
    t.binary(DIR + "/%s.DAT" % TRACK_NAME, out)
    t.binary(DIR + "/%s.MAT" % TRACK_NAME, brfile.material_file(scene.materials(textures)))
    t.binary(DIR + "/%s.ACT" % TRACK_NAME, brfile.actor_file(dict(
        name="%d %d 0.000 %d" % (L.COLUMNS, L.COLUMNS, cols.non_cars), children=columns)))
    return textures


def write_textures(t, textures):
    for name in sorted(textures - {"BED"}):
        assets.write_texture(t, DIR, "LV" + name, assets.texture_path(name))
        assets.write_texture(t, DIR, "MV" + name, assets.texture_path(name),
                             MIRROR_GAIN_FOLIAGE if name in scene.FOLIAGE else MIRROR_GAIN)
    assets.write_texture(t, DIR, "LVWATER", assets.texture_path("WATER"))
    assets.write_texture(t, DIR, "LVSKY", assets.texture_path("SKY"))
    # All clear: the lake bed and the wall at the map's edge.
    t.image(DIR, "LVBED", 8, 8, rgb=[(0, 0, 0, 0)] * 64, argb4444=True)
    t.image(DIR, "LVMAP", MAP_W, MAP_H, rgb=map_pixels())


def smashable_lines():
    """The breakables, one spec per model."""
    lines = [v(len(props.SMASHABLES), "number of smashable specs")]
    for model, how in props.SMASHABLES.items():
        lines += smash_spec_lines(dict(model="LV" + model, threshold=how["threshold"], shard=scene.material(how["shard"])))
    return lines


def write_non_cars(t):
    """DATA/NONCARS files of the things cars knock over; returns the lines
    that name them in the track file."""
    lines = [v(len(props.NON_CARS), "number of non-car objects")]
    for model, how in props.NON_CARS.items():
        name = "LV%s.TXT" % model
        bounds = mesh_bounds(scene.model_mesh(model))
        t.text("NONCARS/" + name, non_car_lines(dict(how, snap=0.0), bounds, how["colour"]))
        lines.append(v(name, "non-car %d" % how["index"]))
    return lines


def lake_volume_lines():
    """One box under the whole water surface (land in it lies above it), then
    the behaviour at the water face itself."""
    xs, zs = [p[0] for p in L.SHORELINE], [p[1] for p in L.SHORELINE]
    depth = 4.0
    box = (((max(xs) - min(xs)) / 2 + 1, 0.0, 0.0), (0.0, depth / 2, 0.0), (0.0, 0.0, (max(zs) - min(zs)) / 2 + 1),
           ((max(xs) + min(xs)) / 2, -depth / 2, (max(zs) + min(zs)) / 2))
    return river_water.special_volume_lines([box], sounds) + [
        "DEFAULT",
        v(river_water.GRAVITY, "gravity multiplier"),
        v(river_water.VISCOSITY, "viscosity multiplier"),
        v(0.0, "car damage per millisecond"),
        v(0.0, "pedestrian damage per millisecond"),
        v(0, "camera effect index"),
        v(0, "sky colour"),
        "none",
        v(sounds.VOLUME_ENTRY, "entry noise"),
        v(sounds.VOLUME_EXIT, "exit noise"),
        v(river_water.ENGINE_NOISE, "engine noise index"),
        v(0, "material index"),
    ]


def sound_lines():
    """Birds in the woods, wind over the lake, water lapping at the quay."""
    spots = [("-46.0,2.0,30.0", (sounds.AMBIENT_BIRDS,)), ("46.0,2.0,-24.0", (sounds.AMBIENT_BIRDS,)),
             ("0.0,2.0,46.0", (sounds.AMBIENT_BIRDS,)), ("2.0,0.3,-21.0", (sounds.AMBIENT_DRIP, sounds.AMBIENT_BIRDS))]
    lines = [v(len(spots) + 1, "number of sound generators")]
    for at, ids in spots:
        lines += ["POINT", v(at, "position"), "RANDOM", v("2.5,9.0", "random gap between sounds (seconds)"), v(20, "max deviation percent"),
                  v(len(ids), "number of sound alternatives")] + [v(i, "sound id") for i in ids]
    return lines + ["POINT", v("0.0,1.0,5.0", "position (the lake)"), "CONTINUOUS", v(0, "max deviation percent"),
                    v(1, "number of sound alternatives"), v(sounds.AMBIENT_WIND, "sound id")]


def gen_lakeside(t):
    """DATA/RACES/LAKEVIL: models, textures and the race description, in the
    order LoadTrack (world3.c) reads it."""
    textures = write_models(t)
    write_textures(t, textures)
    start, yaw = paths.start()
    starts = paths.network_starts()
    quads = paths.checkpoint_quads()
    nodes, sections = paths.path_graph()
    lines = [
        "VERSION 1",
        v("255,244,220", "directional light colour (afternoon sun)"),
        v("0.72,0.52", "ambient, diffuse when plaything ambient is 0"),
        v("0.72,0.52", "ambient, diffuse when plaything ambient is 1"),
        v("0.72,0.52", "ambient, diffuse otherwise (all track materials)"),
        v("%.3f,%.3f,%.3f" % start, "grid start"),
        v(yaw, "grid direction (yaw, degrees)"),
        v(len(quads), "number of checkpoints"),
    ]
    for k, quad in enumerate(quads):
        lines += [v("%d,%d,%d" % ((CHECKPOINT_TIMER,) * 3), "checkpoint %d: timer increment, each skill level" % (k + 1)),
                  v(1, "checkpoint %d: number of quads" % (k + 1))]
        lines += [v("%.3f,%.3f,%.3f" % p, "quad point %d" % i) for i, p in enumerate(quad)]
    lines += smashable_lines() + [
        # Pedestrians walk where the village is paved (ReadPedSpecs).
        v(len(PED_GROUND), "number of ped spawn specs"),
    ]
    for texture, density in PED_GROUND:
        lines += [scene.material(texture), v(0, "movement index"), v(0, "group index"), v(density, "peds per 100 square metres"),
                  v(0, "exclusion materials"), v(0, "exception materials")]
    lines += [
        v("LVADD.DAT", "additional models and actors (none exist)"),
        v("LVSKY", "sky texture"),
        v(SKY_REPETITIONS, "sky horizontal repetitions"),
        v(round(SKY_TOP - SKY_BOTTOM), "sky vertical size (degrees)"),
        v(round(SKY_HEIGHT * SKY_TOP / (SKY_TOP - SKY_BOTTOM)), "horizon position (pixels below top)"),
        v("none", "depth cue mode"),
        v("7,0", "degree of depth cue"),
        v("0,0,0", "depth cue colour"),
        v(0, "default engine noise"),
        v(2, "number of special volumes"),
    ] + lake_volume_lines() + sound_lines() + [
        v("none", "default windscreen"),
        v("none", "windscreen in darkness"),
        v("none", "windscreen in fog"),
        v(0, "number of special screen areas"),
        v("LVMAP", "map pixelmap"),
        v("%d,0,0" % MAP_SCALE, "map matrix row 0"),
        v("0,0,0", "map matrix row 1"),
        v("0,%d,0" % MAP_SCALE, "map matrix row 2"),
        v("%d,%d,0" % (MAP_W // 2, MAP_H // 2), "map matrix row 3"),
        "START OF FUNK",
        scene.WATER,
        v("constant", "funk nature"),
        v("roll", "matrix modification: the ripples drift"),
        v("linear", "roll movement"),
        v("%s,%s" % WATER_ROLL, "roll speed u,v (repeats per second)"),
        v("none", "lighting animation"),
        v("none", "texture animation"),
        "END OF FUNK",
        "START OF GROOVE",
        "END OF GROOVE",
        "START OF OPPONENT PATHS",
        v(len(nodes), "number of path nodes"),
    ]
    lines += [v("%.3f,%.3f,%.3f" % p, "node %d" % i) for i, p in enumerate(nodes)]
    lines.append(v(len(sections), "number of path sections"))
    lines += [v("%d,%d,0,%d,0,%d,%.2f,0" % (a, b, fast, fast, half), "section %d: nodes, min/max speed each way, width, type" % i)
              for i, (a, b, fast, half) in enumerate(sections)]
    lines += [
        v(0, "number of cop start points"),
        "END OF OPPONENT PATHS",
        "START OF DRONE PATHS",
        v(0, "drone path version (0 = none)"),
        "END OF DRONE PATHS",
        v(len(MODIFIERS), "number of material modifiers"),
    ]
    for wall, tyre, down, bump, dust, what in MODIFIERS:
        lines += [v(wall, "%s: car wall friction" % what), v(tyre, "tyre road friction"), v(down, "down force"), v(bump, "bumpiness"),
                  v(0, "tyre sound index"), v(0, "crash sound index"), v(0, "scrape noise index"), v(1.0, "sparkiness"),
                  v(effects.smoke_type(dust), "smoke type"), v("NONE", "skid mark material")]
    lines += write_non_cars(t) + effects.shade_table_lines() + [
        v(len(starts), "number of network start points"),
    ]
    for at, direction in starts:
        lines += [v("%.3f,%.3f,%.3f" % at, "network start"), v(direction, "its direction (yaw, degrees)")]
    lines += effects.splash_lines() + [
        v(1.0, "yon multiplier"),
        TRACK_NAME + ".TXT",
    ]
    t.text("%s/%s.TXT" % (DIR, TRACK_NAME), lines)
