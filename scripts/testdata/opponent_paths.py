"""The paths that opponents follow on a synthetic track, from its roads.

A path is a chain of nodes with straight sections between them. Two things
about the engine decide where the nodes go and how fast a section is:

* It takes a car to its next section when the car passes the node between the
  two within a third of the shorter one (``CalcCorners``, oppoproc.c). A car
  that others push wider than that misses the node, leaves the road and has to
  turn back for it. So the sections are as long as the bends allow.
* It takes the car round the node on an arc between those two points, which is
  tighter than the road's bend, at up to 1.5 g. That is more than the tyres
  hold, so the sections there need a highest speed. It is in metres a second
  (``GetOpponentsSectionMaxSpeed``).

``track/layout.py`` and ``lakeside/paths.py`` name their roads and speeds, and
leave the rest to ``path_graph``.
"""
import math

# Metres in a unit (the engine's WORLD_SCALE).
UNIT_M = 6.9
# Sideways acceleration (g) of opponents where they turn. The slowest vehicle
# holds 0.73 (vehicles/handling.py), and they take each other's paint
# off on the way.
BEND_G = 0.6
# How hard (m/s^2) the limits ask cars to brake before a bend. The engine
# starts to brake for the next limit as if a car slowed down by 8, but on the
# test track they managed 3 to 6: they came in too fast after a long straight.
BRAKING = 4.0
SECTION_LENGTH = 5.0      # shorter ones only where a chord would leave the road
SECTION_LONGEST = 12.0
SECTION_OFF_ROAD = 0.35   # how far a section may cut a bend, unless the track says otherwise


def path_graph(ways, height, off_road=SECTION_OFF_ROAD):
    """The nodes and sections of a track's ways.

    ``ways`` is a list of (road, highest speed in m/s, tag), a road being a
    ``track.layout.Road``. An open road starts and stops on a road that comes
    before it in the list, and shares its node there; opponents choose at
    random where roads meet. ``height(x, z)`` is the ground's. ``off_road`` is
    how far (units) a section may cut a bend.

    Returns (nodes, sections): a node is (x, y, z), a section (node, node,
    highest speed in whole m/s, the tag of its road).
    """
    nodes, sections, ids_of = [], [], []
    joins = [set() for _ in ways]
    ends = []                       # per road: (road, distance along it) at both of its ends
    for i, (road, _, _) in enumerate(ways):
        ends.append([])
        for s in () if road.closed else (0.0, road.length):
            x, z = road.point_at(s)
            on = min(range(i), key=lambda k: math.dist(ways[k][0].point_at(ways[k][0].closest_s(x, z)), (x, z)))
            at = ways[on][0].closest_s(x, z)
            joins[on].add(at)
            ends[i].append((on, at))
    for i, (road, fastest, tag) in enumerate(ways):
        stops = _stops(road, sorted(joins[i] if road.closed else joins[i] | {0.0, road.length}), off_road)
        ids = []
        for s in stops:
            if not road.closed and s in (0.0, road.length):
                on, at = ends[i][0 if s == 0.0 else 1]
                ids.append(ids_of[on][at])
                continue
            x, z = road.point_at(s)
            nodes.append((x, height(x, z), z))
            ids.append(len(nodes) - 1)
        ids_of.append(dict(zip(stops, ids)))
        chain = [(ids[k], ids[(k + 1) % len(ids)]) for k in range(len(ids) if road.closed else len(ids) - 1)]
        limits = _speeds(chain, road.closed, sections, nodes, fastest)
        sections += [(a, b, limit, tag) for (a, b), limit in zip(chain, limits)]
    return nodes, sections


def corner_radius(before, node, after):
    """Radius (units) of the arc on which the engine takes a car round a node,
    from the section that starts at ``before`` to the one that ends at
    ``after``. The arc starts and stops a third of the shorter section from
    the node, so it is about two thirds of the bend's own radius. ``math.inf``
    where the two sections are in line."""
    (ax, _, az), (bx, _, bz), (cx, _, cz) = before, node, after
    ux, uz, vx, vz = bx - ax, bz - az, cx - bx, cz - bz
    turn = abs(math.atan2(ux * vz - uz * vx, ux * vx + uz * vz))
    reach = min(math.hypot(ux, uz), math.hypot(vx, vz)) / 3
    return reach / math.tan(turn / 2) if turn > 1e-6 else math.inf


def _speeds(chain, closed, others, nodes, fastest):
    """Highest speed (whole m/s) of every section of a road.

    ``chain`` has the road's sections as (node, node) in order, ``others`` the
    sections of the roads before it. The engine holds a car to the lower limit
    of the two sections at a node. So the shorter of the two gets the limit of
    the corner between them, and the sections before it get higher and higher
    ones, back to where a car can still slow down in time. Where an open road
    meets another one, its own section has the corner's limit: most of those
    that drive on the other road go straight on.
    """
    def length(section):
        (ax, _, az), (bx, _, bz) = nodes[section[0]], nodes[section[1]]
        return math.hypot(bx - ax, bz - az)

    def corner(before, node, after):
        return math.sqrt(BEND_G * 9.81 * corner_radius(nodes[before], nodes[node], nodes[after]) * UNIT_M)

    def before(k, limit):
        """The limit of section k when the one after it has ``limit``."""
        out[k] = min(out[k], math.sqrt(limit ** 2 + 2 * BRAKING * length(chain[k]) * UNIT_M))

    out = [float(fastest)] * len(chain)
    for k in range(0 if closed else 1, len(chain)):
        first, second = chain[k - 1], chain[k]
        limit = corner(first[0], first[1], second[1])
        if length(first) <= length(second):
            out[k - 1] = min(out[k - 1], limit)
        if length(second) <= length(first):
            out[k] = min(out[k], limit)
    if closed:
        for k in list(range(len(chain) - 1, -1, -1)) * 2:   # twice: the first round starts at any section
            before(k - 1, out[k])
    else:
        start, stop = chain[0], chain[-1]
        for a, b, limit, _ in others:
            if b == start[0]:
                out[0] = min(out[0], corner(a, b, start[1]))
            if a == stop[1]:
                out[-1] = min(out[-1], corner(stop[0], a, b))
                before(-1, limit)
        for k in range(len(chain) - 1, 0, -1):
            before(k - 1, out[k])
    return [round(v) for v in out]


def _stops(road, fixed, off_road):
    """Node distances along a road, in order: ``fixed`` ones, where other roads
    join, and the best ones between them."""
    out = []
    spans = list(zip(fixed, fixed[1:]))
    if road.closed:
        spans.append((fixed[-1], fixed[0] + road.length))
    for a, b in spans:
        out += [s % road.length if road.closed else s for s in _split(road, a, b, off_road)[:-1]]
    return sorted(out if road.closed else out + [fixed[-1]])


def _split(road, a, b, off_road):
    """Distances from a to b that cut the road into sections: near to it, and
    seldom shorter than SECTION_LENGTH (shortest path over marks 0.5 apart)."""
    n = max(1, round((b - a) / 0.5))
    marks = [a + (b - a) * i / n for i in range(n + 1)]
    points = [road.point_at(m % road.length if road.closed else m) for m in marks]
    best = [(0.0, None)] + [(math.inf, None)] * n
    for j in range(1, n + 1):
        for i in range(j - 1, -1, -1):
            length = marks[j] - marks[i]
            if length > SECTION_LONGEST:
                break
            off = _off_chord(points[i:j + 1])
            if off > off_road:
                break
            cost = best[i][0] + (off / off_road) ** 2 + max(0.0, SECTION_LENGTH - length) ** 2 + 0.2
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
