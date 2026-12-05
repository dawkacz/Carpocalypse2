"""Layout of the synthetic test track (``DATA/RACES/TESTTRK``).

Pure geometry and placement, no file formats: ``track/write.py`` turns the
``LAYOUT`` built here into the ground model, the track actors, the checkpoint
quads and the opponent path graph, and ``test_track.py`` checks it.

Coordinates are world units (1 unit = 6.9 m), x to the right and z towards the
bottom of the map; the player's car starts facing -z (yaw 0). The ground is a
square, ``TRACK_HALF`` units from the centre each way. Its height is not stored
here: ``track.elevation`` installs ``geom.height_at``, and the gates and path
nodes below sample that so they stay on the surface.

The roads are rounded polygons: straight edges joined by circular arcs that
are tangent to both neighbours (``Road``), so the road has no kink. There are
two of them (see ``MAIN_VERTICES`` and ``BYPASS_VERTICES``):

* the main loop, clockwise seen from above: a long start straight on the left,
  a sweeping bend onto a top straight (barns), a three-bend S-curve (esses), a
  short approach, a tight hairpin that dips into the infield then exits onto
  the right-hand straight (shops), a bottom straight (fences) and a corner
  back onto the start;
* an infield shortcut that leaves the top straight after the barns, curves
  through the centre of the arena and rejoins the right-hand straight after
  the hairpin. It skips the esses and the hairpin and is about 20% shorter
  than that section, so it is a genuine alternative with a length reward; no
  checkpoint gate lies on the part it skips, so every route passes every gate.

Everything is deterministic: the scenery that is not placed by hand is chosen
with a seeded generator that only uses ``random.random()`` (stable across
Python versions), so the generated files are byte-identical from run to run.
"""

import bisect
import math
import random

import geom

TRACK_HALF = 30.0
# Real-world sizes, like the vehicles: a 14 m road (two units) between 7 m
# kerbs.
ROAD_HALF_WIDTH = 1.0
KERB_WIDTH = 1.0
REACH = ROAD_HALF_WIDTH + KERB_WIDTH
# The tightest bend a road may have (centre line radius). The player's car
# turns on a radius of 0.88 at full lock (VEHICLES ``turn``), the lorry 1.66.
MIN_RADIUS = 4.0
SAMPLE_SPACING = 0.2  # distance between centre line samples

# Main loop vertices (x, z, fillet radius), clockwise from the bottom-left
# corner. The edge from the last vertex back to the first is the start straight.
MAIN_VERTICES = [
    (-22.0, 17.0, 5.0),    # out of the bottom straight onto the start straight
    (-22.0, -17.0, 8.0),   # sweeping bend onto the top straight
    (-14.0, -22.0, 5.0),   # top straight (barns sit beyond this edge)
    (-4.0, -22.0, 5.0),    # end of top straight into the esses
    (4.0, -14.0, 5.0),     # esses: left kink into the infield
    (14.0, -22.0, 5.0),    # esses: right kink back out
    (20.0, -15.0, 6.0),    # short approach into the hairpin
    (22.0, -4.0, 4.0),     # hairpin entry
    (11.0, 4.0, 4.0),      # hairpin apex (tight left, ~120 deg)
    (22.0, 8.0, 4.0),      # hairpin exit onto the right-hand straight
    (22.0, 22.0, 5.0),     # SE corner onto the bottom straight (shops on the right)
    (-10.0, 22.0, 9.0),    # bottom straight into the SW corner
]
# Bypass / shortcut vertices: the first and last are the ends, on the main
# loop's centre line; the middle one is filleted. Leaves after the barns,
# rejoins after the hairpin so the esses + hairpin are the long way round.
BYPASS_VERTICES = [
    (-7.0, -22.0, 0.0),
    (0.0, 8.0, 9.0),
    (22.0, 13.0, 0.0),
]

# Start grid: the player's car in the first slot (SetInitialPosition puts every
# other car 1 unit to the left (-x) and the rows 2 units behind, +z), so the
# start sits half a unit right of the centre line to keep both columns on the
# road.
TRACK_START = (-21.5, 0.1, 8.0)

# Checkpoints, in the order they must be driven. Each is a point on the main
# loop's centre line; the quad is a gate across the road and kerbs. The last
# one is the finish and sits behind the start grid: the engine ends the lap
# when the last checkpoint is crossed, and a gate ahead of the grid would be
# crossed in the wrong order right after the start. Gates 1-2 sit before the
# shortcut leaves, gates 3-5 after it rejoins, so both routes share every gate.
CHECKPOINT_POINTS = [
    (-22.0, -4.0),   # 1: start straight, after the grid
    (-12.0, -22.0),  # 2: top straight, before the shortcut junction
    (22.0, 15.0),    # 3: right-hand straight, after the shortcut rejoins
    (2.0, 22.0),     # 4: bottom straight
    (-22.0, 13.0),   # 5: finish, behind the grid
]
# The engine holds at most five checkpoints (tRace_info.checkpoints[5]) and
# does not check the count it reads.
MAX_CHECKPOINTS = 5
GATE_HALF_WIDTH = 2.6  # a little wider than road plus kerbs
GATE_HEIGHT = 2.0

# Shops (beyond the right-hand straight, open towards it: -x) and barns
# (beyond the top straight, open towards it: +z): (x, z) of the centre. Their
# footprint is axis aligned, so they stand beside straights that run along an
# axis (checked in test_track.py).
SHED_HALF = 0.6
TRACK_SHOPS = [(26.8, 12.0), (26.8, 15.0)]
TRACK_BARNS = [(-11.0, -25.2), (-8.0, -25.2)]
# Picket fences along the outer verge of the bottom straight (axis aligned
# along x): x of every section's left end, with a gap to drive through.
FENCE_Z = 25.4
FENCE_XS = [x for x in range(-6, 15) if abs(x + 0.5) > 2]

HOUSE_COLOURS = [0xFFD23F, 0x80CBC4, 0xB39DDB, 0xFFAB76]
HOUSE_COUNT = 9
TREE_COUNT = 30
HOUSE_ROAD_CLEARANCE = 5.5  # centre of a house to the nearest road centre line
TREE_ROAD_CLEARANCE = 4.0
SCENERY_LIMIT = 27.5  # keep scenery this far inside the ground's edge

SEED = 20241205


def _norm(x, z):
    n = math.hypot(x, z)
    return x / n, z / n


class Road:
    """One road: a rounded polygon sampled into a dense centre line.

    ``vertices`` are (x, z, radius): the polygon corners and the radius of the
    arc that rounds each one (0 = sharp, only allowed for the ends of an open
    road). ``closed`` joins the last vertex to the first. After construction
    ``points`` are the centre line samples (about ``SAMPLE_SPACING`` apart),
    ``s`` their distance along the road and ``length`` the total length (for a
    closed road including the closing edge). ``bends`` lists the arcs as
    (s start, s end, radius, turn direction: +1 right, -1 left, seen from above
    with x right and z down)."""

    def __init__(self, vertices, closed):
        self.closed = closed
        self.vertices = vertices
        n = len(vertices)
        # Per vertex: (tangent point in, tangent point out, centre, radius, turn, arc sweep)
        corners = []
        for i, (x, z, r) in enumerate(vertices):
            if r == 0.0:
                if closed or 0 < i < n - 1:
                    raise ValueError("a sharp vertex is only allowed at the end of an open road")
                corners.append(None)
                continue
            if r < MIN_RADIUS:
                raise ValueError("vertex %d: radius %.2f is below MIN_RADIUS" % (i, r))
            px, pz, _ = vertices[(i - 1) % n]
            nx, nz, _ = vertices[(i + 1) % n]
            u1 = _norm(px - x, pz - z)
            u2 = _norm(nx - x, nz - z)
            cos_phi = max(-1.0, min(1.0, u1[0] * u2[0] + u1[1] * u2[1]))
            phi = math.acos(cos_phi)  # interior angle at the vertex
            tangent = r / math.tan(phi / 2)
            bx, bz = _norm(u1[0] + u2[0], u1[1] + u2[1])
            dist_c = r / math.sin(phi / 2)
            centre = (x + bx * dist_c, z + bz * dist_c)
            t_in = (x + u1[0] * tangent, z + u1[1] * tangent)
            t_out = (x + u2[0] * tangent, z + u2[1] * tangent)
            # +1 when the road turns right (clockwise with x right, z down).
            heading_in = (-u1[0], -u1[1])
            cross = heading_in[0] * u2[1] - heading_in[1] * u2[0]
            corners.append((t_in, t_out, centre, r, 1 if cross > 0 else -1, math.pi - phi, tangent))
        for i in range(n if closed else n - 1):
            j = (i + 1) % n
            edge = math.hypot(vertices[j][0] - vertices[i][0], vertices[j][1] - vertices[i][1])
            used = (corners[i][6] if corners[i] else 0.0) + (corners[j][6] if corners[j] else 0.0)
            if used > edge - 0.5:
                raise ValueError("edge %d-%d (%.1f long) is too short for its two arcs (%.1f)" % (i, j, edge, used))

        # Waypoints along the whole road: arc samples (dense) and the sharp ends.
        waypoints = []
        arcs = []  # per bend: (first waypoint index, last waypoint index, radius, turn)
        for i in range(n):
            c = corners[i]
            if c is None:
                waypoints.append((vertices[i][0], vertices[i][1]))
                continue
            t_in, t_out, centre, r, turn, sweep, _ = c
            a0 = math.atan2(t_in[1] - centre[1], t_in[0] - centre[0])
            # With z down, increasing angle runs clockwise on the page, which is a right turn.
            steps = max(2, int(math.ceil(r * sweep / SAMPLE_SPACING)))
            first = len(waypoints)
            for k in range(steps + 1):
                a = a0 + turn * sweep * k / steps
                waypoints.append((centre[0] + r * math.cos(a), centre[1] + r * math.sin(a)))
            arcs.append((first, len(waypoints) - 1, r, turn))
        if closed:
            waypoints.append(waypoints[0])

        wp_s = [0.0]
        for k in range(1, len(waypoints)):
            wp_s.append(wp_s[-1] + math.hypot(waypoints[k][0] - waypoints[k - 1][0], waypoints[k][1] - waypoints[k - 1][1]))
        self.length = wp_s[-1]
        self.bends = [(wp_s[f], wp_s[l], r, turn) for f, l, r, turn in arcs]

        # Resample so no two samples are more than SAMPLE_SPACING apart (straights are long).
        self.points = [waypoints[0]]
        self.s = [0.0]
        for k in range(1, len(waypoints)):
            (px, pz), (x, z) = waypoints[k - 1], waypoints[k]
            seg = wp_s[k] - wp_s[k - 1]
            steps = max(1, int(math.ceil(seg / SAMPLE_SPACING)))
            for m in range(1, steps + 1):
                f = m / steps
                self.points.append((px + (x - px) * f, pz + (z - pz) * f))
                self.s.append(wp_s[k - 1] + seg * f)
        if closed:
            # The last sample repeats the first.
            self.points.pop()
            self.s.pop()

    def _locate(self, s):
        """(index of the sample at or before s, fraction to the next) for a distance s."""
        if self.closed:
            s %= self.length
        else:
            s = max(0.0, min(self.length, s))
        k = bisect.bisect_right(self.s, s) - 1
        k = max(0, min(len(self.points) - 1, k))
        nxt_s = self.s[k + 1] if k + 1 < len(self.points) else self.length
        span = nxt_s - self.s[k]
        return k, ((s - self.s[k]) / span if span > 0 else 0.0)

    def _next(self, k):
        return self.points[(k + 1) % len(self.points)] if (self.closed or k + 1 < len(self.points)) else self.points[k]

    def point_at(self, s):
        """(x, z) on the centre line at distance s along the road (wraps on a closed road)."""
        k, f = self._locate(s)
        (x0, z0), (x1, z1) = self.points[k], self._next(k)
        return x0 + (x1 - x0) * f, z0 + (z1 - z0) * f

    def tangent_at(self, s):
        """Unit heading (x, z) at distance s."""
        d = 0.15
        a = self.point_at(s - d if self.closed else max(0.0, s - d))
        b = self.point_at(s + d if self.closed else min(self.length, s + d))
        return _norm(b[0] - a[0], b[1] - a[1])

    def offset_at(self, s, lateral):
        """(x, z) at distance s, ``lateral`` units to the right of the heading
        (the inside of a clockwise loop's bends; negative = left)."""
        x, z = self.point_at(s)
        tx, tz = self.tangent_at(s)
        # Right of heading (tx, tz) with y up and x right is (-tz, tx): +x for heading -z.
        return x - tz * lateral, z + tx * lateral

    def closest_s(self, x, z):
        """Distance along the road of the sample nearest to (x, z), by brute force."""
        best = min(range(len(self.points)), key=lambda k: (self.points[k][0] - x) ** 2 + (self.points[k][1] - z) ** 2)
        return self.s[best]

    def radius_at(self, s):
        """Bend radius at distance s, or None on a straight."""
        for s0, s1, r, _ in self.bends:
            if s0 <= s <= s1:
                return r
        return None


class RoadNet:
    """Nearest-road queries over several roads with a uniform grid of centre line samples."""

    CELL = 2.5

    def __init__(self, roads):
        self.roads = roads
        self.cells = {}
        for ri, road in enumerate(roads):
            for (x, z), s in zip(road.points, road.s):
                self.cells.setdefault((int(math.floor(x / self.CELL)), int(math.floor(z / self.CELL))), []).append((x, z, ri, s))

    def nearest(self, x, z, limit=CELL):
        """(distance, road index, distance along that road) of the nearest centre
        line sample within ``limit``, or None. Exact to the sample spacing."""
        cx, cz = int(math.floor(x / self.CELL)), int(math.floor(z / self.CELL))
        reach = int(math.ceil(limit / self.CELL))
        best = None
        best_d2 = limit * limit
        for gx in range(cx - reach, cx + reach + 1):
            for gz in range(cz - reach, cz + reach + 1):
                for sx, sz, ri, s in self.cells.get((gx, gz), ()):
                    d2 = (sx - x) ** 2 + (sz - z) ** 2
                    if d2 <= best_d2:
                        best_d2 = d2
                        best = (math.sqrt(d2), ri, s)
        return best

    def road_distance(self, x, z, limit=12.0):
        """Distance from (x, z) to the nearest road centre line (``limit`` if farther)."""
        hit = self.nearest(x, z, limit)
        return hit[0] if hit else limit


MAIN = Road(MAIN_VERTICES, closed=True)
BYPASS = Road(BYPASS_VERTICES, closed=False)
NET = RoadNet([MAIN, BYPASS])
MAIN_INDEX, BYPASS_INDEX = 0, 1

FINISH_S = MAIN.closest_s(*CHECKPOINT_POINTS[-1])
# The finish line is painted across the road this many units either side of the gate.
FINISH_LINE_HALF = 0.5


def ground_material(x, z, i, j):
    """Ground material for the tile centred at (x, z), tile indices (i, j) at
    two tiles to a unit: the finish line on the road at the last checkpoint,
    road within ROAD_HALF_WIDTH of a road's centre line, red / white kerbs just
    outside it (striped every unit along the road), and two alternating greens
    elsewhere (a checkerboard of 1-unit squares that shows motion)."""
    hit = NET.nearest(x, z, REACH)
    if hit is None:
        return ("GRASS.MAT", "GRASS2.MAT")[((i >> 1) + (j >> 1)) % 2]
    d, road, s = hit
    if d < ROAD_HALF_WIDTH:
        if road == MAIN_INDEX:
            ds = abs((s - FINISH_S + MAIN.length / 2) % MAIN.length - MAIN.length / 2)
            if ds < FINISH_LINE_HALF:
                return ("FINISH.MAT", "KERBWHT.MAT")[(i + j) % 2]
        return "ROAD.MAT"
    return ("KERBRED.MAT", "KERBWHT.MAT")[int(s) % 2]


def checkpoint_quads():
    """The gate of each checkpoint as four points (bottom left, top left, top
    right, bottom right as seen driving through, y up), in CHECKPOINT_POINTS
    order. The engine tests a car's last move against both triangles of the
    quad with its normal (points 1 - 0 cross 2 - 0 order) so the winding is
    chosen to make that normal the direction of travel."""
    quads = []
    for x, z in CHECKPOINT_POINTS:
        s = MAIN.closest_s(x, z)
        cx, cz = MAIN.point_at(s)
        tx, tz = MAIN.tangent_at(s)
        rx, rz = -tz, tx  # to the right of the heading
        w = GATE_HALF_WIDTH
        # Each upright sits on the ground under it, so a banked gate still
        # meets the road and the normal stays horizontal (the sides are vertical).
        left = (cx - rx * w, cz - rz * w)
        right = (cx + rx * w, cz + rz * w)
        y_l = geom.height_at(*left)
        y_r = geom.height_at(*right)
        quads.append([
            (left[0], y_l, left[1]), (left[0], y_l + GATE_HEIGHT, left[1]),
            (right[0], y_r + GATE_HEIGHT, right[1]), (right[0], y_r, right[1]),
        ])
    return quads


def quad_normal(quad):
    """The normal the engine derives for a checkpoint quad (cross of
    points[1] - points[0] and points[2] - points[0], as LoadTrack's reader does)."""
    p0, p1, p2 = quad[0], quad[1], quad[2]
    a = tuple(p1[k] - p0[k] for k in range(3))
    b = tuple(p2[k] - p0[k] for k in range(3))
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


# Highest speed (path section maximum, 0-255) opponents are allowed in a bend,
# and on straights. The original game's own scale for these bytes is not
# documented here, so only the ratio matters: bends are capped lower.
STRAIGHT_SPEED = 255
BEND_SPEED = 170


def _node_distances(road, forced, max_straight_gap, max_bend_gap):
    """Distances along ``road`` for its path nodes. Every bend's two ends are
    nodes, so a straight section never cuts a corner; between them nodes are
    spread evenly, at most ``max_straight_gap`` apart on a straight and
    ``max_bend_gap`` (or 0.7 radii if less) in a bend. ``forced`` distances
    (junctions) are always nodes and displace a neighbour closer than 0.75.
    An open road's far end is included; a closed road's is its start."""
    pieces = []
    cur = 0.0
    for s0, s1, r, _ in sorted(road.bends):
        if s0 > cur + 1e-9:
            pieces.append((cur, s0, max_straight_gap))
        pieces.append((s0, s1, min(max_bend_gap, 0.7 * r)))
        cur = s1
    if cur < road.length - 1e-9:
        pieces.append((cur, road.length, max_straight_gap))
    out = []
    for start, end, gap in pieces:
        n = max(1, int(math.ceil((end - start) / gap)))
        out += [start + (end - start) * k / n for k in range(n)]
    if not road.closed:
        out.append(road.length)
    for f in sorted(forced):
        out = [s for s in out if abs(s - f) >= 0.75 or s == f]
        if f not in out:
            out.append(f)
        out.sort()
    return out


def path_graph(max_straight_gap=7.0, max_bend_gap=3.0):
    """The opponent path graph: (nodes, sections). Nodes are (x, y, z) with
    ``y`` the terrain height, so a section follows the road instead of cutting
    through a hill. A section is (node a, node b, speed limit, road index).
    Nodes sit along the
    main loop (sparse on straights, dense in bends) and along the shortcut; the
    shortcut's two ends reuse the main loop's nodes at its junctions, so
    opponents can choose between the routes. Gaps are a little tighter than
    the v1 layout because the v2 lap is longer and the hairpin needs denser
    coverage. A node has at most 8 sections (the loader's limit)."""
    nodes = []
    sections = []

    def node(x, z):
        nodes.append((x, geom.height_at(x, z), z))
        return len(nodes) - 1

    junction_a = MAIN.closest_s(*BYPASS.points[0])
    junction_b = MAIN.closest_s(*BYPASS.points[-1])
    main_s = _node_distances(MAIN, {junction_a, junction_b}, max_straight_gap, max_bend_gap)
    main_ids = [node(*MAIN.point_at(s)) for s in main_s]
    for k, s in enumerate(main_s):
        nxt = (k + 1) % len(main_s)
        end = main_s[nxt] if nxt else MAIN.length
        mid = MAIN.radius_at((s + end) / 2)
        sections.append((main_ids[k], main_ids[nxt], STRAIGHT_SPEED if mid is None else BEND_SPEED, MAIN_INDEX))

    bypass_s = _node_distances(BYPASS, {0.0, BYPASS.length}, max_straight_gap, max_bend_gap)
    # The bypass's ends are the main loop's junction nodes.
    bypass_ids = ([main_ids[main_s.index(junction_a)]]
                  + [node(*BYPASS.point_at(s)) for s in bypass_s[1:-1]]
                  + [main_ids[main_s.index(junction_b)]])
    for k in range(len(bypass_s) - 1):
        mid = BYPASS.radius_at((bypass_s[k] + bypass_s[k + 1]) / 2)
        sections.append((bypass_ids[k], bypass_ids[k + 1], STRAIGHT_SPEED if mid is None else BEND_SPEED, BYPASS_INDEX))
    return nodes, sections


class Layout:
    """Everything placed on the track, in world units: lists of (x, z) unless noted."""

    def __init__(self):
        self.houses = []      # (x, z, colour)
        self.trees = []
        self.lamps = []
        self.signs = []
        self.poles = []
        self.bins = []
        self.gate_poles = []  # poles flanking the checkpoint gates
        self.coins = []       # collectible cash, on the road
        self.toolboxes = []   # collectible repairs
        self.obstacles = []   # (x, z, radius) of everything placed, for spacing


def build_layout():
    """Place the scenery, props and collectibles. Roads, shops, barns and gates
    come first and everything else keeps clear of them; each item records its
    footprint so later ones stay at least a little apart."""
    lay = Layout()
    rnd = random.Random(SEED)
    obstacles = lay.obstacles

    def free(x, z, radius):
        return all((x - ox) ** 2 + (z - oz) ** 2 >= (radius + orad) ** 2 for ox, oz, orad in obstacles)

    def keep(x, z, radius):
        obstacles.append((x, z, radius))

    for x, z in TRACK_SHOPS + TRACK_BARNS:
        keep(x, z, 1.3)
    # Where the cars start: nothing to hit until the first corner.
    for k in range(6):
        keep(TRACK_START[0], TRACK_START[2] + 1.5 * k - 1.0, 3.0)

    def lateral_ok(x, z, lateral):
        """True when (x, z), placed ``lateral`` from a road, is not on another road or its kerbs."""
        return NET.road_distance(x, z) >= abs(lateral) - 0.3 and abs(x) < 29.0 and abs(z) < 29.0

    # Posts either side of every checkpoint gate, so the gates can be seen.
    for gx, gz in CHECKPOINT_POINTS:
        s = MAIN.closest_s(gx, gz)
        for side in (-1, 1):
            x, z = MAIN.offset_at(s, side * (GATE_HALF_WIDTH + 0.3))
            lay.gate_poles.append((x, z))
            keep(x, z, 0.4)

    def along(road, step, lateral, first, last, bits, test=None):
        """Items every ``step`` units from ``first`` to ``last`` on one side of ``road``."""
        s = first
        while s < last:
            x, z = road.offset_at(s, lateral)
            if lateral_ok(x, z, lateral) and free(x, z, 0.5) and (test is None or test(x, z)):
                bits.append((x, z))
                keep(x, z, 0.5)
            s += step

    # Street lamps on the outside of the main loop (clockwise, so its left).
    along(MAIN, 11.0, -2.8, 2.0, MAIN.length, lay.lamps)
    # Signs before each real bend, on the inside; poles at its apex.
    for s0, s1, r, turn in MAIN.bends:
        if (s1 - s0) / r < 0.7:
            continue
        sign_at = s0 - 6.0
        x, z = MAIN.offset_at(sign_at, turn * 2.7)
        if lateral_ok(x, z, 2.7) and free(x, z, 0.5):
            lay.signs.append((x, z))
            keep(x, z, 0.5)
        mid = (s0 + s1) / 2
        inside = turn * 2.7
        for ds in (-1.2, 1.2):
            x, z = MAIN.offset_at(mid + ds, inside)
            if lateral_ok(x, z, 2.7) and free(x, z, 0.5):
                lay.poles.append((x, z))
                keep(x, z, 0.5)
    # Signs on the bypass: one at each end of the route, on the left of the way in.
    for s in (3.0, BYPASS.length - 3.0):
        x, z = BYPASS.offset_at(s, -2.7)
        if lateral_ok(x, z, 2.7) and free(x, z, 0.5):
            lay.signs.append((x, z))
            keep(x, z, 0.5)
    # Bins, alternating verge sides along the main loop.
    along(MAIN, 21.0, 2.6, 8.0, MAIN.length, lay.bins)
    along(MAIN, 21.0, -2.6, 18.0, MAIN.length, lay.bins)

    # Cash on the racing line of both roads, away from the start grid.
    s = 16.0
    k = 0
    while s < MAIN.length - 10.0:
        x, z = MAIN.offset_at(s, (0.0, 0.5, -0.5)[k % 3])
        if free(x, z, 0.6):
            lay.coins.append((x, z))
            keep(x, z, 0.3)
        s += 12.0
        k += 1
    for frac in (0.25, 0.5, 0.75):
        x, z = BYPASS.offset_at(BYPASS.length * frac, 0.0)
        lay.coins.append((x, z))
        keep(x, z, 0.3)
    # A repair on the shortcut, a reward for taking the shorter route.
    x, z = BYPASS.offset_at(BYPASS.length * 0.62, 0.0)
    lay.toolboxes.append((x, z))
    keep(x, z, 0.3)

    # Houses then trees on a seeded scatter of the infield and the outer verge.
    attempts = 0
    while len(lay.houses) < HOUSE_COUNT and attempts < 4000:
        attempts += 1
        x = (rnd.random() * 2 - 1) * SCENERY_LIMIT
        z = (rnd.random() * 2 - 1) * SCENERY_LIMIT
        if NET.road_distance(x, z) >= HOUSE_ROAD_CLEARANCE and free(x, z, 1.6):
            lay.houses.append((x, z, HOUSE_COLOURS[len(lay.houses) % len(HOUSE_COLOURS)]))
            keep(x, z, 1.6)
    attempts = 0
    while len(lay.trees) < TREE_COUNT and attempts < 8000:
        attempts += 1
        x = (rnd.random() * 2 - 1) * SCENERY_LIMIT
        z = (rnd.random() * 2 - 1) * SCENERY_LIMIT
        if NET.road_distance(x, z) >= TREE_ROAD_CLEARANCE and free(x, z, 1.0):
            lay.trees.append((x, z))
            keep(x, z, 1.0)
    return lay


LAYOUT = build_layout()
