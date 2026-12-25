"""The race on the lakeside track: grid, checkpoint gates, opponent paths."""
import math

import opponent_paths
from lakeside import layout as L
from lakeside.assets import ground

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

# The opponents' ways, and their highest speed there in metres a second (bends
# lower it). They choose at random where ways meet. The cross lanes and the
# plank bridge are the player's alone: a car pushed off its line there is stuck
# between two houses, or in the lake.
SPEEDS = {"main": 45, "quay": 22, "church lane": 16}
OPPONENT_WAYS = [w for w in L.WAYS if w.name in SPEEDS]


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
    (a, b, highest speed in m/s, half width)."""
    return opponent_paths.path_graph([(w, SPEEDS[w.name], w.half) for w in OPPONENT_WAYS], ground().height)
