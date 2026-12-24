"""Where everything is on the lakeside track (standard Python only).

x points right (east), z down the map (south); lengths are game units. The
village lies on the north shore, the road circles the lake clockwise as seen
from above, and a plank bridge over the island cuts the lap short. Heights are
not in here: scripts/testdata/blender/lakeside/terrain.py shapes the ground
from this layout and commits it as a mesh, which ``assets.Ground`` samples.
"""
import math

from lakeside.constants import METRE
from track.layout import Road, RoadNet

# The map: the ground mesh reaches GROUND_HALF from the centre, an unseen wall
# stops the cars at WALL_RING ("ring" is a rounded square, see ``ring``).
GROUND_HALF = 78.0
WALL_RING = 57.0
COLUMNS = 13                  # track columns along each side

ROAD_HALF = 0.90              # the asphalt lake road
STREET_HALF = 0.95            # the cobbled village street
QUAY_HALF = 0.85              # the promenade
LANE_HALF = 0.60              # lanes and the farm track
BRIDGE_HALF = 0.62            # the plank bridge
VERGE = 0.38                  # grass and gravel strip beside a road
PAVEMENT = 0.42               # slab pavement beside the village streets
KERB = 0.03

DECK_Y = 0.42                 # plank bridge deck above the water

# (x, z, corner radius), clockwise.
MAIN_VERTICES = [
    (-36.0, -26.0, 9.0),      # into the village from the west
    (-15.0, -31.5, 16.0),
    (6.0, -29.6, 16.0),       # past the church square
    (28.0, -32.5, 10.0),
    (43.0, -21.0, 9.0),       # out along the east shore
    (40.0, -4.0, 14.0),       # the bridge over the outflow is just after this
    (46.5, 13.0, 10.0),
    (42.0, 30.0, 9.0),
    (25.0, 41.0, 10.0),
    (9.0, 36.5, 9.0),         # the plank bridge comes ashore here
    (-10.0, 44.0, 9.0),       # up the hill
    (-29.0, 40.0, 9.0),
    (-44.5, 28.0, 9.0),
    (-42.0, 10.0, 14.0),      # beach and camp site
    (-48.0, -8.0, 9.0),       # forest
]
QUAY_VERTICES = [(-30.5, -27.55, 0.0), (-23.0, -23.4, 5.0), (21.0, -23.4, 5.0), (31.5, -29.9, 0.0)]
BRIDGE_VERTICES = [(2.0, -23.4, 0.0), (2.0, -9.0, 7.0), (-4.0, 4.0, 8.0), (9.0, 22.0, 9.0), (9.0, 36.8, 0.0)]
CHURCH_LANE_VERTICES = [(-19.0, -30.6, 0.0), (-20.5, -42.0, 5.0), (-3.0, -48.0, 6.0), (17.0, -45.0, 5.0), (17.5, -31.0, 0.0)]
LANES = [
    [(-9.5, -31.0, 0.0), (-9.5, -23.4, 0.0)],
    [(2.0, -30.0, 0.0), (2.0, -23.4, 0.0)],
    [(13.0, -30.4, 0.0), (13.0, -23.4, 0.0)],
]
FARM_VERTICES = [(-46.6, -13.0, 0.0), (-40.0, -22.0, 0.0)]


class Way(Road):
    """A road with its name, half width, surface and what lies beside it."""

    def __init__(self, name, vertices, closed, half, surface, side, order):
        super().__init__(vertices, closed)
        self.name, self.half, self.surface, self.side, self.order = name, half, surface, side, order


MAIN = Way("main", MAIN_VERTICES, True, ROAD_HALF, "ROAD", "verge", 0)
QUAY = Way("quay", QUAY_VERTICES, False, QUAY_HALF, "COBBLE", "pavement", 2)
BRIDGE = Way("bridge", BRIDGE_VERTICES, False, BRIDGE_HALF, "PLANKS", None, 5)
CHURCH_LANE = Way("church lane", CHURCH_LANE_VERTICES, False, LANE_HALF + 0.1, "TRACK", "verge", 3)
CROSS_LANES = [Way("lane %d" % i, v, False, LANE_HALF, "COBBLE", "verge", 4) for i, v in enumerate(LANES)]
# The ground roads in order of rank: where two overlap the first one's surface
# is laid. The plank bridge is a model of its own, not part of the ground.
GROUND_WAYS = [MAIN, QUAY, CHURCH_LANE] + CROSS_LANES
WAYS = GROUND_WAYS + [BRIDGE]

# The part of the lake road that is the cobbled village street, as distances
# along MAIN (its first sample is at the first vertex's bend).
STREET = (MAIN.closest_s(-28.0, -28.1), MAIN.closest_s(29.0, -31.6))

# The shore, clockwise. Rounded into a smooth curve by ``shore_points``.
SHORE = [
    (-19.0, -21.7), (-8.0, -21.7), (2.0, -21.7), (12.0, -21.7), (21.0, -21.7),
    (28.0, -21.0), (34.0, -17.0), (36.3, -10.0), (36.0, -3.0), (39.0, 2.6), (41.5, 8.0), (41.0, 16.0),
    (37.0, 26.0), (28.0, 33.0), (18.0, 34.5), (9.0, 33.0), (0.0, 33.5), (-9.0, 37.0), (-20.0, 36.0),
    (-31.0, 32.0), (-38.0, 24.0), (-37.5, 15.0), (-38.0, 6.0), (-42.5, -3.0), (-41.0, -12.0), (-33.0, -19.0), (-26.0, -21.3),
]
# Between these x the north shore is the quay: a straight stone wall.
QUAY_WALL = (-19.0, 21.0)
QUAY_Z = -21.7
QUAY_TOP = 0.42
ISLAND = [(-9.0, 1.0), (-6.0, -1.8), (-1.5, -1.2), (1.2, 2.2), (0.8, 6.6), (-2.6, 9.0), (-7.2, 8.0), (-9.6, 4.8)]
# The outflow: a stream from the lake's east shore under the road bridge.
STREAM = [(39.4, 3.2), (44.0, 4.4), (50.0, 3.0), (57.0, 6.0), (66.0, 4.0), (80.0, 7.0)]
STREAM_HALF = 0.95

# Sandy beach: this much of the shore around the point is sand, WIDTH deep.
BEACH = (-38.0, 12.0, 9.5)
BEACH_WIDTH = 3.0
# Another small one at the south-east camp site.
CAMP = (37.5, 25.0, 5.0)

# Cobbled church square on the north side of the street, and yards of gravel.
SQUARE = [(-6.5, -30.0), (-6.5, -36.4), (10.5, -36.4), (10.5, -29.5)]
TERRACE = [(-3.25, -25.62), (0.45, -25.62), (0.45, -24.70), (-3.25, -24.70)]      # slabs before the inn
YARDS = [
    [(20.0, -36.0), (20.0, -41.5), (28.5, -41.5), (28.5, -33.0)],       # fire station
    [(-33.0, -30.0), (-33.0, -37.0), (-24.0, -37.0), (-24.0, -30.0)],   # farmyard
    [(24.0, -23.6), (31.0, -25.5), (32.0, -21.0), (25.0, -21.8)],       # boat yard
]

# Woods: rough polygons of forest floor with trees.
WOODS = [
    [(-53, -22), (-49, -20), (-45, -24), (-38, -30), (-34, -40), (-28, -44), (-24, -56), (-56, -56)],
    [(-56, -20), (-51.5, -16), (-52.0, 4), (-47, 10), (-47.5, 26), (-46, 34), (-34, 43.5), (-30, 56), (-56, 56)],
    [(-26, 48), (-10, 48.5), (6, 42), (14, 41.5), (20, 46), (22, 56), (-26, 56)],
    [(46, 33), (50, 14), (50, 9), (56, 9), (56, 56), (30, 56), (30, 44)],
    [(46.5, -1), (45, -8), (47.5, -20), (42, -30), (32, -38), (32, -56), (56, -56), (56, -1)],
    [(-22, -50), (-4, -52.5), (18, -50), (28, -46), (28, -57), (-22, -57)],
    [(-5.5, 38.8), (-10, 40.0), (-22, 38.6), (-14, 38.0)],
]

# Trees with a place of their own: (model, x, z).
TREES = [
    ("WILLOW1", -29.5, -21.2), ("WILLOW1", 30.6, -20.9), ("WILLOW1", -8.4, 6.6), ("WILLOW1", 26.5, 34.6),
    ("WILLOW1", -33.6, 31.6), ("WILLOW1", 37.4, -12.6), ("WILLOW1", -41.0, -15.6),
    ("LIME1", -5.4, -35.4), ("LIME1", 9.4, -35.4), ("LIME2", -5.6, -32.6), ("LIME2", 9.6, -32.2),
    ("BIRCH1", -8.6, 2.6), ("BIRCH2", -7.4, 0.4), ("BIRCH1", -0.2, 5.4), ("BIRCH2", -3.5, 8.0), ("BIRCH2", 0.2, 2.4), ("PINE2", -5.4, 7.6),
    ("LIME2", -14.6, -26.2), ("BIRCH2", -4.0, -26.0), ("LIME2", 7.6, -26.3), ("BIRCH1", 18.4, -26.6),
]
# Keep the avenue off these views and places.
OPEN = [
    [(-46, 3), (-37, 3), (-37, 21), (-47, 21)],
    [(36, -14), (44, -14), (46, 8), (36, 8)],
    [(3, 32), (15, 32), (15, 40), (3, 40)],
]


# --- buildings ------------------------------------------------------------

# Outer walls in metres (width along the front, depth): blender/lakeside/
# buildings.py. The church's include its tower and apse.
BUILDING_SIZE = {
    "HOUSE1": (11.4, 8.8), "HOUSE1B": (11.4, 8.8), "HOUSE2": (8.6, 11.0), "HOUSE2B": (8.6, 11.0), "HOUSE3": (10.6, 8.6),
    "COTTAGE": (11.0, 7.4), "COTTAGEB": (11.0, 7.4), "SHOP": (11.0, 9.4), "INN": (17.6, 10.4), "BARN": (15.0, 9.6),
    "BOATHSE": (6.4, 9.4), "FIRESTN": (15.4, 10.0), "CHURCH": (11.0, 29.0),
}
# From the edge of a road to the front wall: behind the pavement, behind a
# verge, and with a front garden (cottages have a porch 2 m deep).
AT_PAVEMENT, AT_VERGE, AT_GARDEN = 0.58, 0.62, 1.05


def _placed(model, x, z, yaw):
    """A building whose centre is at (x, z); yaw 0 faces south, 90 east."""
    return (model, x, z, yaw % 360, *BUILDING_SIZE[model])


def _beside(way, x, z, side, model, gap):
    """A building beside ``way`` near (x, z), its front to the road; ``side``
    is -1 for left and 1 for right of the way's direction."""
    s = way.closest_s(x, z)
    bx, bz = way.offset_at(s, side * (way.half + gap + BUILDING_SIZE[model][1] * METRE / 2))
    cx, cz = way.point_at(s)
    return _placed(model, bx, bz, math.degrees(math.atan2(cx - bx, cz - bz)))


# (model, x, z, yaw in degrees, width, depth in metres).
BUILDINGS = [
    # North side of the street, from the west: farm, houses, square, fire station.
    _placed("BARN", -28.6, -37.4, 0), _placed("COTTAGE", -34.6, -33.4, 80),
    _beside(MAIN, -21.9, -29.6, -1, "HOUSE2", AT_PAVEMENT), _beside(MAIN, -16.55, -31, -1, "HOUSE1", AT_PAVEMENT),
    _beside(MAIN, -14.15, -31.3, -1, "HOUSE3", AT_PAVEMENT), _beside(MAIN, -12.2, -31.2, -1, "HOUSE2B", AT_PAVEMENT),
    _beside(MAIN, -9.95, -31, -1, "HOUSE1B", AT_PAVEMENT),
    _placed("SHOP", -7.6, -35.45, 90), _placed("CHURCH", 2.0, -39.6, 0), _placed("HOUSE3", 11.35, -35.3, 270),
    _beside(MAIN, 13.35, -30.6, -1, "HOUSE2", AT_PAVEMENT), _beside(MAIN, 15.35, -30.9, -1, "COTTAGEB", AT_GARDEN),
    _placed("FIRESTN", 24.4, -39.6, 0),
    # Its south side.
    _beside(MAIN, -22.6, -29.4, 1, "HOUSE1", AT_PAVEMENT), _beside(MAIN, -19.2, -30.3, 1, "HOUSE3", AT_PAVEMENT),
    _beside(MAIN, -12.0, -31.2, 1, "HOUSE2", AT_PAVEMENT), _beside(MAIN, -6.7, -30.8, 1, "HOUSE1B", AT_PAVEMENT),
    _beside(MAIN, 4.9, -29.7, 1, "HOUSE1", AT_PAVEMENT), _beside(MAIN, 10.2, -30.2, 1, "HOUSE3", AT_PAVEMENT),
    _beside(MAIN, 15.3, -30.8, 1, "HOUSE2B", AT_PAVEMENT), _beside(MAIN, 19.4, -31.4, 1, "COTTAGE", AT_GARDEN),
    _beside(MAIN, 23.6, -31.9, 1, "HOUSE1", AT_PAVEMENT),
    # The quay: the inn beside the bridge, houses, the boat shed.
    _beside(QUAY, -19.8, -23.4, -1, "HOUSE1B", AT_PAVEMENT), _beside(QUAY, -17.25, -23.4, -1, "HOUSE2B", AT_PAVEMENT),
    _beside(QUAY, -11.8, -23.4, -1, "HOUSE3", AT_PAVEMENT), _beside(QUAY, -7.3, -23.4, -1, "HOUSE2", AT_PAVEMENT),
    _beside(QUAY, -1.4, -23.4, -1, "INN", 1.35), _beside(QUAY, 15.4, -23.4, -1, "HOUSE1", AT_PAVEMENT),
    _placed("BOATHSE", 28.0, -23.8, 12),
    # Up the church lane.
    _beside(CHURCH_LANE, -16.0, -44.3, 1, "COTTAGEB", AT_GARDEN), _beside(CHURCH_LANE, -11.0, -45.6, 1, "HOUSE1", AT_VERGE),
    _beside(CHURCH_LANE, -14.0, -45.0, -1, "COTTAGE", AT_GARDEN), _beside(CHURCH_LANE, 8.5, -46.6, -1, "HOUSE1B", AT_VERGE),
    _beside(CHURCH_LANE, 11.5, -46.0, 1, "COTTAGE", AT_GARDEN),
    # Farms out along the lake road.
    _beside(MAIN, 47.0, 21.0, -1, "COTTAGEB", 1.6), _beside(MAIN, 18.0, 41.0, -1, "HOUSE3", 1.5),
    _beside(MAIN, -20.0, 43.0, -1, "COTTAGE", 1.8), _placed("BARN", -25.6, 45.6, 340),
    _beside(MAIN, -46.8, -2.0, -1, "COTTAGEB", 1.7),
]



def footprint_corners(building, grow=0.0):
    """Corners of a building's walls, moved out by ``grow`` units."""
    _, bx, bz, yaw, width, depth = building
    a = math.radians(yaw)
    out = []
    for i, k in ((-1, 1), (1, 1), (1, -1), (-1, -1)):
        u, v = i * (width * METRE / 2 + grow), k * (depth * METRE / 2 + grow)
        out.append((bx + u * math.cos(a) + v * math.sin(a), bz - u * math.sin(a) + v * math.cos(a)))
    return out


def footprint_distance(building, x, z):
    """Distance from (x, z) to a building's walls, 0 inside."""
    _, bx, bz, yaw, width, depth = building
    a = math.radians(yaw)
    dx, dz = x - bx, z - bz
    u, v = dx * math.cos(a) - dz * math.sin(a), dx * math.sin(a) + dz * math.cos(a)
    return math.hypot(max(abs(u) - width * METRE / 2, 0), max(abs(v) - depth * METRE / 2, 0))


def ring(x, z):
    """Distance of a point from the map centre as a rounded square."""
    return (abs(x) ** 5 + abs(z) ** 5) ** 0.2


def smooth_closed(points, spacing=0.8):
    """A closed Catmull-Rom curve through ``points``, sampled evenly."""
    out = []
    n = len(points)
    for i in range(n):
        p0, p1, p2, p3 = (points[(i + k) % n] for k in (-1, 0, 1, 2))
        steps = max(2, int(math.dist(p1, p2) / spacing + 0.5))
        for k in range(steps):
            t = k / steps
            out.append(tuple(
                0.5 * (2 * p1[c] + (p2[c] - p0[c]) * t + (2 * p0[c] - 5 * p1[c] + 4 * p2[c] - p3[c]) * t * t
                       + (3 * p1[c] - p0[c] - 3 * p2[c] + p3[c]) * t ** 3) for c in (0, 1)))
    return out


def smooth_open(points, spacing=0.8):
    """The same curve for an open line."""
    ends = [tuple(2 * points[0][c] - points[1][c] for c in (0, 1)), *points,
            tuple(2 * points[-1][c] - points[-2][c] for c in (0, 1))]
    out = []
    for i in range(1, len(ends) - 2):
        p0, p1, p2, p3 = ends[i - 1:i + 3]
        steps = max(2, int(math.dist(p1, p2) / spacing + 0.5))
        for k in range(steps):
            t = k / steps
            out.append(tuple(
                0.5 * (2 * p1[c] + (p2[c] - p0[c]) * t + (2 * p0[c] - 5 * p1[c] + 4 * p2[c] - p3[c]) * t * t
                       + (3 * p1[c] - p0[c] - 3 * p2[c] + p3[c]) * t ** 3) for c in (0, 1)))
    return out + [points[-1]]


def shore_points():
    """The shoreline; along the quay it is exactly straight."""
    return [(x, QUAY_Z) if QUAY_WALL[0] <= x <= QUAY_WALL[1] and z < -20.5 else (x, z) for x, z in smooth_closed(SHORE)]


def inside(poly, x, z):
    """Is (x, z) inside the polygon?"""
    hit = False
    for (x0, z0), (x1, z1) in zip(poly, poly[1:] + poly[:1]):
        if (z0 > z) != (z1 > z) and x < (x1 - x0) * (z - z0) / (z1 - z0) + x0:
            hit = not hit
    return hit


def outline_distance(poly, x, z, closed=True):
    """Distance from (x, z) to a polyline."""
    best = 1e9
    pairs = zip(poly, poly[1:] + (poly[:1] if closed else []))
    for (x0, z0), (x1, z1) in pairs:
        dx, dz = x1 - x0, z1 - z0
        t = ((x - x0) * dx + (z - z0) * dz) / (dx * dx + dz * dz + 1e-12)
        t = max(0.0, min(1.0, t))
        d = (x - x0 - t * dx) ** 2 + (z - z0 - t * dz) ** 2
        best = min(best, d)
    return math.sqrt(best)


SHORELINE = shore_points()
ISLAND_LINE = smooth_closed(ISLAND, 0.6)
STREAM_LINE = smooth_open(STREAM)


def in_water(x, z):
    """Is the point on the lake or the stream?"""
    return (inside(SHORELINE, x, z) and not inside(ISLAND_LINE, x, z)) or outline_distance(STREAM_LINE, x, z, False) < STREAM_HALF
