"""The race on the lakeside track: grid, checkpoint gates, opponent paths."""
import math

from lakeside import layout as L
from lakeside.assets import ground

# Distances along the lake road. The grid stands in the village street; the
# plank bridge leaves after gate 1 and comes ashore before gate 2, so the
# short cut misses no gate. The last gate is the finish, behind the grid.
START_S = 27.0
GATES = [L.MAIN.closest_s(-2.0, -30.5), L.MAIN.closest_s(-12.0, 43.6), L.MAIN.closest_s(-43.0, 19.0),
         L.MAIN.closest_s(-46.6, -12.0), L.MAIN.closest_s(-27.5, -28.2)]
GATE_HALF_WIDTH = L.ROAD_HALF + 1.5
GATE_HEIGHT = 3.0

# Highest path speed (0..255) by kind of road, and in its bends.
SPEEDS = {"main": (255, 190), "quay": (190, 130), "church lane": (150, 110), "bridge": (110, 80)}
LANE_SPEED = (90, 70)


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
    x, z = L.MAIN.offset_at(START_S, 0.45)
    return (x, ground().height(x, z) + 0.06, z), round(heading_degrees(L.MAIN, START_S))


def checkpoint_quads():
    """Gates as four points each, seen driving through: bottom left, top
    left, top right, bottom right (the engine derives the direction)."""
    out = []
    for s in GATES:
        (lx, lz), (rx, rz) = L.MAIN.offset_at(s, -GATE_HALF_WIDTH), L.MAIN.offset_at(s, GATE_HALF_WIDTH)
        ly, ry = ground().height(lx, lz) - 0.3, ground().height(rx, rz) - 0.3
        out.append([(lx, ly, lz), (lx, ly + GATE_HEIGHT, lz), (rx, ry + GATE_HEIGHT, rz), (rx, ry, rz)])
    return out


def deck_height(s):
    """Height of the plank bridge's deck at distance ``s`` along it."""
    n = L.BRIDGE.length
    ends = [ground().height(*L.BRIDGE.point_at(e)) for e in (0.0, n)]
    k = 2.6      # a ramp at each end
    lift = L.DECK_Y
    if s < k:
        return ends[0] + (lift - ends[0]) * s / k
    if s > n - k:
        return ends[1] + (lift - ends[1]) * (n - s) / k
    return lift


def path_graph():
    """(nodes, sections): nodes are (x, y, z); a section is (a, b, highest
    speed, half width). Ways that end on another way share its node there."""
    nodes, sections, by_way = [], [], {}
    joins = {w.name: set() for w in L.WAYS}
    ends = {}
    # Ends first: every open way starts and stops on a way listed before it.
    for w in L.WAYS:
        if w.closed:
            continue
        ends[w.name] = []
        for s in (0.0, w.length):
            x, z = w.point_at(s)
            best = min((p for p in L.WAYS if p is not w and p.order < w.order),
                       key=lambda p: math.dist(p.point_at(p.closest_s(x, z)), (x, z)))
            at = best.closest_s(x, z)
            joins[best.name].add(at)
            ends[w.name].append((best.name, at))
    for w in L.WAYS:
        fixed = set(joins[w.name])
        if not w.closed:
            fixed |= {0.0, w.length}
        marks = [m for m in _marks(w) if all(_apart(w, m, f) > 1.6 for f in fixed)]
        stops = sorted(fixed | set(marks))
        ids = []
        for s in stops:
            if not w.closed and s in (0.0, w.length):
                name, at = ends[w.name][0 if s == 0.0 else 1]
                ids.append(by_way[name][at])
                continue
            x, z = w.point_at(s)
            nodes.append((x, deck_height(s) if w is L.BRIDGE else ground().height(x, z), z))
            ids.append(len(nodes) - 1)
        by_way[w.name] = dict(zip(stops, ids))
        fast, slow = SPEEDS.get(w.name, LANE_SPEED)
        n = len(stops)
        for k in range(n if w.closed else n - 1):
            a, b = stops[k], stops[(k + 1) % n] + (w.length if k == n - 1 else 0)
            bend = w.radius_at(((a + b) / 2) % w.length if w.closed else (a + b) / 2)
            sections.append((ids[k], ids[(k + 1) % n], fast if bend is None else slow, w.half))
    return nodes, sections


def _apart(w, a, b):
    d = abs(a - b)
    return min(d, w.length - d) if w.closed else d


def _marks(w):
    """Node distances along a way: every 3 units in bends, 6 on straights."""
    out, s = [], 0.0
    while s < w.length - (1.5 if w.closed else 0.5):
        out.append(s)
        s += 3.0 if w.radius_at(s % w.length) is not None else 6.0
        # Do not step over the start of a bend.
        for first, _, _, _ in w.bends:
            if out[-1] + 0.5 < first < s:
                s = first
    return out
