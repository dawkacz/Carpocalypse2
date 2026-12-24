"""The race on the lakeside track: grid, checkpoint gates, opponent paths."""
import math

from lakeside import layout as L
from lakeside.assets import ground

# Metres in a unit (the engine's WORLD_SCALE).
UNIT_M = 6.9

# Distances along the lake road. The grid stands in the village street, whose
# straight is as long as its four rows from here back. The plank bridge leaves
# after gate 1 and comes ashore before gate 2, so the short cut misses no gate.
# The last gate is the finish, behind the grid.
START_S = 22.0
# The player starts somewhere on that grid. The opponents, whom RACES.TXT
# names, take the network start points instead, in the file's order
# (SetInitialPosition): two by two in the street ahead of the player.
OPPONENT_ROWS = (30.4, 28.2, 26.0)
# More start points for network games, where the cars start apart.
NETWORK_S = (62.0, 90.0, 118.0, 150.0, 180.0, 212.0, 245.0, 268.0)
GATES = [L.MAIN.closest_s(-2.0, -30.5), L.MAIN.closest_s(-12.0, 43.6), L.MAIN.closest_s(-43.0, 19.0),
         L.MAIN.closest_s(-46.6, -12.0), L.MAIN.closest_s(-27.5, -28.2)]
GATE_HALF_WIDTH = L.ROAD_HALF + 1.5
GATE_HEIGHT = 3.0

# The opponents' ways, and their highest speed there in metres a second. They
# choose at random where ways meet. The cross lanes and the plank bridge are
# the player's alone: a car pushed off its line there is stuck between two
# houses, or in the lake.
SPEEDS = {"main": 45, "quay": 22, "church lane": 16}
OPPONENT_WAYS = [w for w in L.WAYS if w.name in SPEEDS]
# Sideways acceleration (g) of opponents in the road's bends. The fire engine
# holds 0.78, and they take each other's paint off on the way.
BEND_G = 0.6


def heading_degrees(road, s):
    """Yaw of a car that drives along the road at distance ``s`` (0 = -z,
    positive turns left, seen from above)."""
    tx, tz = road.tangent_at(s)
    return math.degrees(math.atan2(-tx, -tz)) % 360


def start():
    """((x, y, z), yaw in whole degrees) of the first grid slot.

    SetInitialPosition puts every other car one unit to the left, so the
    first slot is half a unit right of the centre line.
    """
    x, z = L.MAIN.offset_at(START_S, 0.5)
    return (x, ground().height(x, z) + 0.06, z), round(heading_degrees(L.MAIN, START_S))


def network_starts():
    """((x, y, z), yaw) of every network start point: the opponents' places
    first, then those round the lake."""
    out = []
    for s, sides in [(s, (0.5, -0.5)) for s in OPPONENT_ROWS] + [(s, (0.0,)) for s in NETWORK_S]:
        for side in sides:
            x, z = L.MAIN.offset_at(s, side)
            out.append(((x, ground().height(x, z) + 0.06, z), round(heading_degrees(L.MAIN, s))))
    return out


def checkpoint_quads():
    """Gates as four points each, seen driving through: bottom left, top
    left, top right, bottom right (the engine derives the direction)."""
    out = []
    for s in GATES:
        (lx, lz), (rx, rz) = L.MAIN.offset_at(s, -GATE_HALF_WIDTH), L.MAIN.offset_at(s, GATE_HALF_WIDTH)
        # On a slope the verge can lie higher than the road.
        road = ground().height(*L.MAIN.point_at(s))
        ly, ry = (min(road, ground().height(x, z)) - 0.3 for x, z in ((lx, lz), (rx, rz)))
        out.append([(lx, ly, lz), (lx, ly + GATE_HEIGHT, lz), (rx, ry + GATE_HEIGHT, rz), (rx, ry, rz)])
    return out


# Between these distances along BRIDGE lies its deck; before and after them
# the way runs over the quay and the lake road's verge.
DECK = (1.52, L.BRIDGE.length - 1.25)
DECK_STEP = 0.25


def _deck_profile():
    """Deck heights every DECK_STEP: level over the water, a boardwalk just
    above the ground on the island, and flush with the land at both ends."""
    n = int(round((DECK[1] - DECK[0]) / DECK_STEP))
    land = [ground().height(*L.BRIDGE.point_at(DECK[0] + (DECK[1] - DECK[0]) * k / n)) for k in range(n + 1)]
    want = [max(L.DECK_Y, h + 0.035) for h in land]
    want[0], want[-1] = land[0] + 0.004, land[-1] + 0.004
    # Widen the humps, then smooth: never below what is wanted.
    r = 4
    high = [max(want[max(0, k - r):k + r + 1]) for k in range(n + 1)]
    out = [sum(high[max(0, k - r):k + r + 1]) / len(high[max(0, k - r):k + r + 1]) for k in range(n + 1)]
    for end, step in ((0, 1), (n, -1)):          # come down (or up) to the land
        for k in range(8):
            i, t = end + step * k, k / 8
            t = t * t * (3 - 2 * t)
            out[i] = max(want[end] * (1 - t) + out[i] * t, land[i] + 0.004)
    return out


_deck = None


def deck_height(s):
    """Height of the plank bridge's surface at distance ``s`` along it; past
    its ends, of the ground."""
    global _deck
    if not DECK[0] <= s <= DECK[1]:
        return ground().height(*L.BRIDGE.point_at(min(max(s, 0.0), L.BRIDGE.length)))
    if _deck is None:
        _deck = _deck_profile()
    f = (s - DECK[0]) / (DECK[1] - DECK[0]) * (len(_deck) - 1)
    k = min(int(f), len(_deck) - 2)
    return _deck[k] + (_deck[k + 1] - _deck[k]) * (f - k)


def path_graph():
    """(nodes, sections) of OPPONENT_WAYS: nodes are (x, y, z); a section is
    (a, b, highest speed in m/s, half width). Ways that end on another way share its
    node there."""
    nodes, sections, by_way = [], [], {}
    joins = {w.name: set() for w in OPPONENT_WAYS}
    ends = {}
    # Ends first: every open way starts and stops on a way listed before it.
    for w in OPPONENT_WAYS:
        if w.closed:
            continue
        ends[w.name] = []
        for s in (0.0, w.length):
            x, z = w.point_at(s)
            best = min((p for p in OPPONENT_WAYS if p is not w and p.order < w.order),
                       key=lambda p: math.dist(p.point_at(p.closest_s(x, z)), (x, z)))
            at = best.closest_s(x, z)
            joins[best.name].add(at)
            ends[w.name].append((best.name, at))
    for w in OPPONENT_WAYS:
        fixed = set(joins[w.name])
        if not w.closed:
            fixed |= {0.0, w.length}
        stops = _stops(w, sorted(fixed))
        ids = []
        for s in stops:
            if not w.closed and s in (0.0, w.length):
                name, at = ends[w.name][0 if s == 0.0 else 1]
                ids.append(by_way[name][at])
                continue
            x, z = w.point_at(s)
            nodes.append((x, ground().height(x, z), z))
            ids.append(len(nodes) - 1)
        by_way[w.name] = dict(zip(stops, ids))
        n = len(stops)
        for k in range(n if w.closed else n - 1):
            a, b = stops[k], stops[(k + 1) % n] + (w.length if k == n - 1 else 0)
            sections.append((ids[k], ids[(k + 1) % n], _speed(w, a, b), w.half))
    return nodes, sections


def _speed(w, a, b):
    """Highest speed (whole m/s) from a to b: the way's, or what the tightest
    bend allows that takes up at least a quarter of the section."""
    n = 16
    radii = [w.radius_at(s % w.length if w.closed else s) for s in (a + (b - a) * (i + 0.5) / n for i in range(n))]
    tight = [r for r in radii if r is not None]
    if len(tight) < n / 4:
        return SPEEDS[w.name]
    return min(SPEEDS[w.name], round(math.sqrt(BEND_G * 9.81 * min(tight) * UNIT_M)))


# The engine takes an opponent to its next section when the car passes the node
# between two within a third of the shorter one (CalcCorners). A car that others
# push wider than that misses the node, leaves the road and has to turn back for
# it. So the sections are as long as the bends allow.
SECTION_LENGTH = 5.0      # shorter ones only where a chord would leave the road
SECTION_LONGEST = 12.0
SECTION_OFF_ROAD = 0.35   # how far a section may cut a bend


def _stops(w, fixed):
    """Node distances along a way, in order: ``fixed`` ones, where other ways
    join, and the best ones between them."""
    out = []
    spans = list(zip(fixed, fixed[1:]))
    if w.closed:
        spans.append((fixed[-1], fixed[0] + w.length))
    for a, b in spans:
        out += [s % w.length if w.closed else s for s in _split(w, a, b)[:-1]]
    return sorted(out if w.closed else out + [fixed[-1]])


def _split(w, a, b):
    """Distances from a to b that cut the way into sections: near to the road,
    and seldom shorter than SECTION_LENGTH (shortest path over marks 0.5 apart)."""
    n = max(1, round((b - a) / 0.5))
    marks = [a + (b - a) * i / n for i in range(n + 1)]
    points = [w.point_at(m % w.length if w.closed else m) for m in marks]
    best = [(0.0, None)] + [(math.inf, None)] * n
    for j in range(1, n + 1):
        for i in range(j - 1, -1, -1):
            length = marks[j] - marks[i]
            if length > SECTION_LONGEST:
                break
            off = _off_chord(points[i:j + 1])
            if off > SECTION_OFF_ROAD:
                break
            cost = best[i][0] + (off / SECTION_OFF_ROAD) ** 2 + max(0.0, SECTION_LENGTH - length) ** 2 + 0.2
            if cost < best[j][0]:
                best[j] = (cost, i)
    out, j = [], n
    while j is not None:
        out.append(marks[j])
        j = best[j][1]
    return out[::-1]


def _off_chord(points):
    """How far a line of points strays from the straight between its ends."""
    (x0, z0), (x1, z1) = points[0], points[-1]
    length = math.dist(points[0], points[-1])
    return max(abs((x - x0) * (z1 - z0) - (z - z0) * (x1 - x0)) / length for x, z in points)
