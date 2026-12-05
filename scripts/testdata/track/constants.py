"""Track-related constants (layout pointers into track_layout.layout)."""
from track import layout as track_layout

# The synthetic track: a square of grass, TRACK_HALF units from the
# centre each way (1 unit = 6.9 m), with the hills from track/elevation.py,
# crossed by a winding road circuit with
# esses, a hairpin and an infield shortcut, five checkpoint gates, scenery
# and props. The shape and where everything stands is in track_layout.py (LAYOUT);
# this file turns it into files. A perimeter of woods and mountains (see
# "Perimeter blockers" below) closes the square so cars cannot reach its
# edge. A bright cartoon daytime look: flat, saturated colours that contrast
# with each other.
TRACK_NAME = "TESTTRK"
TRACK_HALF = track_layout.TRACK_HALF
# Half-unit grass tiles. Road and kerb edges are arched ribbons
# (track/surface.py), not paint on this grid.
TRACK_TILES = int(2 * TRACK_HALF * 2)
SKY_SIZE = (128, 48)  # sky texture, wrapped twice around the horizon
# Grid start on the left straight, cars facing -z along the road.
TRACK_START = track_layout.TRACK_START
# Scenery: (x, z, wall colour) houses and (x, z) trees.
TRACK_HOUSES = track_layout.LAYOUT.houses
TRACK_TREES = track_layout.LAYOUT.trees
# Ground and scenery colours (material name -> RGB).
TRACK_COLOURS = {
    "GRASS.MAT": 0x5DBB4B, "GRASS2.MAT": 0x6CCB58, "ROAD.MAT": 0x8A8F98,
    "KERBRED.MAT": 0xE53935, "KERBWHT.MAT": 0xFFFFFF, "FINISH.MAT": 0x202020, "ROOF.MAT": 0xC0392B,
    "TRUNK.MAT": 0x8B5A2B, "LEAVES.MAT": 0x2E9E3E,
    "SHOPWALL.MAT": 0xF48FB1, "AWNING.MAT": 0x26A69A, "BARNWALL.MAT": 0xB5651D,
    # Perimeter: forest floor and bare rock under the woods / mountains (unlit
    # ground like the grass, and neither is GRASS2.MAT, so peds never spawn
    # in the thicket or inside the mountains), then the lit mountain parts.
    "FOREST.MAT": 0x2F7A3A, "ROCKGND.MAT": 0x7A6F66,
    "PINE.MAT": 0x1F6B33, "CLIFF.MAT": 0x8C7B6B, "ROCK.MAT": 0x6F6259, "SNOW.MAT": 0xF4F8FF,
}
# Ground materials are unlit flat colour; everything else in TRACK_COLOURS is lit.
# Includes FINISH (the finish-line paint on the road) and the perimeter bands.
UNLIT_GROUND = ("GRASS", "ROAD", "KERB", "FINISH", "FOREST", "ROCKGND")

# Perimeter blockers. Distances are "ring" distances (max(|x|, |z|)) from the
# track centre, so every band is a square ring that follows the ground's
# edge. From the inside out:
#   woods   WOODS_INNER..WALL_INNER: two staggered rows of pines (forest floor
#           tiles) that slow a car down and look like the edge of the map;
#   cliff   WALL_INNER..WALL_OUTER: a solid rock wall WALL_HEIGHT high, which
#           is what actually stops a car; WALL_OUTER is past the ground's
#           edge (TRACK_HALF), so nothing the car can drive on lies behind it;
#   peaks   snow-capped mountains standing on the cliff, so the wall reads as
#           a mountain range and a car launched off a ramp or a crash cannot
#           clear it.
# Everything stays inside the minimap image (see MAP_SCALE).
WOODS_INNER = 27.0
WALL_INNER = 28.0
WALL_OUTER = 32.0
WALL_HEIGHT = 1.5      # 10 m: well above anything a car's jump reaches
WALL_SEGMENT = 3.0     # wall pieces are this long: the renderer drops huge polygons
PEAK_STEP = 4.5        # distance between mountain peaks along a side
PEAK_WIDTH, PEAK_DEPTH = 6.0, 4.0
PEAK_HEIGHTS = (2.4, 3.3, 2.8, 3.9, 3.0)  # repeating, so the skyline varies
PINE_SPACING = 0.9     # along a row; the rows are offset by half of it, so no straight gap is left
PINE_ROWS = (26.9, 27.55)
# Houses are 1.5 units wide at most, so pines keep this far from a house's
# centre (a pine is 0.6 wide at the foot).
PINE_HOUSE_CLEARANCE = 1.3
PINE_TREE_CLEARANCE = 0.5
# Shops (beyond the right-hand straight, open towards it: -x) and barns
# (beyond the top straight, open towards it: +z), 8 m square and 5 m high:
# (x, z) of the centre. The open side is closed by a breakable shop window or
# plank wall, so a car can smash its way in. The roof is above the chase
# camera (about 3.5 m up), which otherwise ends up above it, looking through.
SHED_HALF = track_layout.SHED_HALF
SHED_HEIGHT = 0.72
TRACK_SHOPS = track_layout.TRACK_SHOPS
TRACK_BARNS = track_layout.TRACK_BARNS

# Props: models in PROPS.DAT, each with its origin on the ground. Colours of
# every prop material (also written to GROUND.MAT, the track's material file).
PROP_COLOURS = {
    "LAMPPOST.MAT": 0x455A64, "LAMPHEAD.MAT": 0xFFF59D,
    "SIGNPOST.MAT": 0x9E9E9E, "SIGNFACE.MAT": 0x1E63D6, "SIGNMARK.MAT": 0xFFFFFF,
    "POLERED.MAT": 0xE53935, "POLEWHT.MAT": 0xFFFFFF,
    "BIN.MAT": 0x2E7D32, "BINLID.MAT": 0x263238,
    "SHOPGLAS.MAT": 0x9BD7F5, "PLANKS.MAT": 0xC68642, "FENCE.MAT": 0xFFFFFF,
    "COIN.MAT": 0xFFC107, "TOOLBOX.MAT": 0xE53935, "HANDLE.MAT": 0x263238,
    # Shard materials: what the smashed glass, planks and fence fly apart into.
    "GLASSHRD.MAT": 0xCFEFFF, "WOODSHRD.MAT": 0x8D5A2B, "FENCESHR.MAT": 0xF0F0F0,
}
# Hittable non-cars, read by ReadNonCarMechanicsData (loading.c) from
# DATA/NONCARS/<name>.TXT. "index" is the non-car number: a track actor named
# "&<index, 2 digits>x<4 digits>" uses it. Masses in tonnes; snap: how far
# (degrees) it bends on its base before breaking off, 0 = standing loose;
# torque (kN m) needed to move it.
# shortcut: everything stands loose (snap 0). With a joint (snap > 0) the
# port treats the object as an immovable wall at any torque, so give lamps,
# signs and poles their snap back once that engine path is fixed.
NON_CARS = [
    dict(index=1, model="LAMP", mass=0.3, snap=0.0, torque=8.0),
    dict(index=2, model="SIGN", mass=0.08, snap=0.0, torque=3.0),
    dict(index=3, model="POLE", mass=0.1, snap=0.0, torque=4.0),
    dict(index=4, model="BIN", mass=0.04, snap=0.0, torque=0.5),
]
# Placements (model, x, z), all chosen in track_layout.py: lamps along the outside of
# the main loop, signs before each bend and on the shortcut, poles at each
# bend's apex and either side of each checkpoint gate, and bins on the verges.
TRACK_NON_CARS = (
    [("LAMP", x, z) for x, z in track_layout.LAYOUT.lamps]
    + [("SIGN", x, z) for x, z in track_layout.LAYOUT.signs]
    + [("POLE", x, z) for x, z in track_layout.LAYOUT.poles + track_layout.LAYOUT.gate_poles]
    + [("BIN", x, z) for x, z in track_layout.LAYOUT.bins]
)

# Breakables, one smashable spec each (ReadSmashableEnvironment, world.c),
# triggered by model: the spec names a model identifier ending ".DAT", and
# every track actor using that model is smashed on its own. Removed on a hit
# at least "threshold" hard, flying apart into shards of "shard".
SMASHABLES = [
    dict(model="SHOPGLAS", shard="GLASSHRD.MAT", threshold=0.01),
    dict(model="PLANKS", shard="WOODSHRD.MAT", threshold=0.02),
    dict(model="FENCE", shard="FENCESHR.MAT", threshold=0.005),
]
# (model, x, z): a window on every shop's open side, a plank wall on every
# barn's, and picket fences along the outer verge of the bottom straight
# (with a gap to drive through).
TRACK_SMASHABLES = (
    [("SHOPGLAS", x - SHED_HALF, z) for x, z in TRACK_SHOPS]
    + [("PLANKS", x, z + SHED_HALF) for x, z in TRACK_BARNS]
    + [("FENCE", x + 0.5, track_layout.FENCE_Z) for x in track_layout.FENCE_XS]
)

# Collectibles: powerups in POWERUP.TXT (indices 66..85 spin in place,
# SetSpinningPowerup), placed as track actors named "&<pound><index>...".
COLLECTIBLE_CASH, COLLECTIBLE_REPAIR = 66, 67
TRACK_COLLECTIBLES = (
    [("COIN", COLLECTIBLE_CASH, x, z) for x, z in track_layout.LAYOUT.coins]
    + [("TOOLBOX", COLLECTIBLE_REPAIR, x, z) for x, z in TRACK_SHOPS + track_layout.LAYOUT.toolboxes]
    + [("COIN", COLLECTIBLE_CASH, x, z) for x, z in TRACK_BARNS]
)
MAP_W, MAP_H = 640, 480
MAP_SCALE = 7  # pixels per world unit (6.9 m)
MAP_OUTSIDE = (24, 48, 30)  # beyond the track's edge
# Seconds added to the race timer at each checkpoint, per skill level.
CHECKPOINT_TIMER = 20
# How far (units) from a path section's centre line an opponent may be and
# still count as on it: the road plus its kerbs.
PATH_WIDTH = track_layout.REACH
TRACK_LAPS = 2
