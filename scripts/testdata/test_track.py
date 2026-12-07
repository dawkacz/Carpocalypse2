#!/usr/bin/env python3
"""Checks on the synthetic test track (track.py) and its generated files.

Run with ``python3 -m unittest discover -s scripts/testdata -p 'test_*.py'``
(or just ``python3 scripts/testdata/test_track.py``). It needs no game data and
no build: the roads, checkpoints, path graph and scenery are checked as
geometry, and one test generates the DATA tree and reads TESTTRK.TXT back.
"""

import math
import os
import re
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import brfile  # noqa: E402
import geom  # noqa: E402
import make_boot_data  # noqa: E402
import track  # noqa: E402
import track.elevation as elevation  # noqa: E402
import track.river as river  # noqa: E402
import track.surface as surface  # noqa: E402
import track.water as water  # noqa: E402
from generators import core  # noqa: E402

elevation.install()

LAY = track.LAYOUT


def dist(a, b):
    return math.hypot(a[0] - b[0], a[1] - b[1])


def seg_distance(p, a, b):
    """Distance from point p to segment ab."""
    dx, dz = b[0] - a[0], b[1] - a[1]
    t = max(0.0, min(1.0, ((p[0] - a[0]) * dx + (p[1] - a[1]) * dz) / (dx * dx + dz * dz)))
    return dist(p, (a[0] + dx * t, a[1] + dz * t))


class RoadShapeTests(unittest.TestCase):
    """The roads are smooth, closed where they should be and keep clear of each other."""

    def test_samples_are_evenly_spaced(self):
        for road in (track.MAIN, track.BYPASS):
            pts = road.points + ([road.points[0]] if road.closed else [])
            for a, b in zip(pts, pts[1:]):
                self.assertLessEqual(dist(a, b), track.SAMPLE_SPACING * 1.001)

    def test_no_kinks_and_no_tight_bends(self):
        # Heading change per sample is bounded by spacing / MIN_RADIUS, with a
        # little room for the straight-to-arc joins (which are tangent).
        limit = track.SAMPLE_SPACING / track.MIN_RADIUS * 1.05
        for road in (track.MAIN, track.BYPASS):
            pts = road.points + ([road.points[0], road.points[1]] if road.closed else [])
            for a, b, c in zip(pts, pts[1:], pts[2:]):
                h1 = math.atan2(b[1] - a[1], b[0] - a[0])
                h2 = math.atan2(c[1] - b[1], c[0] - b[0])
                turn = abs((h2 - h1 + math.pi) % (2 * math.pi) - math.pi)
                self.assertLessEqual(turn, limit, "kink near %s" % (b,))

    def test_main_loop_is_closed(self):
        first, last = track.MAIN.points[0], track.MAIN.points[-1]
        self.assertLessEqual(dist(first, last), track.SAMPLE_SPACING * 1.001)

    def test_main_loop_has_varied_bends(self):
        bends = track.MAIN.bends
        self.assertGreaterEqual(len(bends), 10, "v2 layout: esses + hairpin need many bends")
        self.assertGreaterEqual(len({r for _, _, r, _ in bends}), 4, "bends should differ in radius")
        self.assertEqual({turn for *_, turn in bends}, {-1, 1}, "needs left and right bends")
        # No 90 degree corners: every bend is at least rounded by MIN_RADIUS (checked in Road).
        self.assertGreaterEqual(min(r for _, _, r, _ in bends), track.MIN_RADIUS)
        # Hairpin: at least one tight bend that turns more than a right angle.
        hairpin = [b for b in bends if b[2] <= 4.5 and (b[1] - b[0]) / b[2] >= math.pi * 0.55]
        self.assertTrue(hairpin, "expected a hairpin (tight bend sweeping > ~100 deg)")

    def test_distant_road_stays_clear(self):
        """Parts of the main loop more than 25 units apart along the road never come within kerb distance."""
        pts = track.MAIN.points
        step = 5
        need = 2 * track.REACH + 1.0
        for i in range(0, len(pts), step):
            for j in range(i, len(pts), step):
                along = abs(track.MAIN.s[j] - track.MAIN.s[i])
                along = min(along, track.MAIN.length - along)
                if along > 25.0:
                    self.assertGreaterEqual(dist(pts[i], pts[j]), need, (pts[i], pts[j]))

    def test_bypass_clear_of_main_except_junctions(self):
        for s in range(0, int(track.BYPASS.length)):
            if 8.0 < s < track.BYPASS.length - 8.0:
                p = track.BYPASS.point_at(s)
                self.assertGreaterEqual(min(dist(p, q) for q in track.MAIN.points), 2 * track.REACH + 1.0, p)

    def test_bypass_ends_on_main_centre_line(self):
        for end in (track.BYPASS.points[0], track.BYPASS.points[-1]):
            self.assertLessEqual(min(dist(end, q) for q in track.MAIN.points), track.SAMPLE_SPACING)

    def test_bypass_is_a_true_shortcut(self):
        """The infield route is a genuine shortcut: 15-25% shorter than the esses+hairpin section."""
        a = track.MAIN.closest_s(*track.BYPASS.points[0])
        b = track.MAIN.closest_s(*track.BYPASS.points[-1])
        skipped = (b - a) % track.MAIN.length
        ratio = track.BYPASS.length / skipped
        self.assertLess(ratio, 0.85, "shortcut should beat the long way by at least 15%")
        self.assertGreater(ratio, 0.75, "shortcut should stay within 25% so AI pathing stays sane")

    def test_everything_inside_the_ground(self):
        for road in (track.MAIN, track.BYPASS):
            for x, z in road.points:
                self.assertLessEqual(max(abs(x), abs(z)) + track.REACH + 2.0, track.TRACK_HALF)


class CheckpointTests(unittest.TestCase):
    """Gates are valid for the engine and are crossed in order by every route."""

    def setUp(self):
        self.quads = track.checkpoint_quads()
        self.s_start = track.MAIN.closest_s(track.TRACK_START[0], track.TRACK_START[2])

    def test_count_within_engine_limit(self):
        self.assertGreaterEqual(len(self.quads), 5)
        self.assertLessEqual(len(self.quads), track.MAX_CHECKPOINTS)

    def test_normals_point_along_the_road(self):
        for (cx, cz), quad in zip(track.CHECKPOINT_POINTS, self.quads):
            s = track.MAIN.closest_s(cx, cz)
            tx, tz = track.MAIN.tangent_at(s)
            n = track.quad_normal(quad)
            self.assertAlmostEqual(n[1], 0.0, places=6)
            cos = (n[0] * tx + n[2] * tz) / math.hypot(n[0], n[2])
            self.assertGreater(cos, 0.999)

    def test_gates_span_road_and_kerbs(self):
        for quad in self.quads:
            self.assertGreaterEqual(dist((quad[0][0], quad[0][2]), (quad[3][0], quad[3][2])) / 2, track.REACH)
            self.assertGreaterEqual(quad[1][1] - quad[0][1], 1.0)

    def test_gates_sit_on_the_ground(self):
        """Each upright's foot is the terrain under it, and the finish stays flat."""
        for quad in self.quads:
            for foot, head in ((quad[0], quad[1]), (quad[3], quad[2])):
                self.assertAlmostEqual(foot[1], geom.height_at(foot[0], foot[2]), places=5)
                self.assertAlmostEqual(head[1] - foot[1], track.GATE_HEIGHT, places=5)
        finish = self.quads[-1]
        for foot in (finish[0], finish[3]):
            self.assertEqual(foot[1], 0.0)

    def test_gates_are_in_lap_order(self):
        rel = [(track.MAIN.closest_s(x, z) - self.s_start) % track.MAIN.length for x, z in track.CHECKPOINT_POINTS]
        self.assertEqual(rel, sorted(rel), "checkpoints must follow the lap")
        self.assertEqual(len(set(rel)), len(rel))

    def test_gates_spread_around_the_lap(self):
        """Race flow: no huge empty stretch and no two gates stacked on the same corner."""
        rel = [(track.MAIN.closest_s(x, z) - self.s_start) % track.MAIN.length for x, z in track.CHECKPOINT_POINTS]
        gaps = [(rel[(i + 1) % 5] - rel[i]) % track.MAIN.length for i in range(5)]
        self.assertGreaterEqual(min(gaps), track.MAIN.length * 0.08)
        self.assertLessEqual(max(gaps), track.MAIN.length * 0.45)

    def test_finish_is_behind_the_start_grid(self):
        # Four cars: two rows, the second 2 units back (+z) and 0.4 more for odd slots.
        rear = track.TRACK_START[2] + 2.0 + 0.4 + 0.6
        self.assertGreater(track.CHECKPOINT_POINTS[-1][1], rear)
        # And no other gate lies between the grid and the finish along the road.
        finish = (track.MAIN.closest_s(*track.CHECKPOINT_POINTS[-1]) - self.s_start) % track.MAIN.length
        self.assertEqual(finish, max((track.MAIN.closest_s(x, z) - self.s_start) % track.MAIN.length
                                     for x, z in track.CHECKPOINT_POINTS))

    def test_bypass_does_not_skip_a_gate(self):
        for quad in self.quads:
            a, b = (quad[0][0], quad[0][2]), (quad[3][0], quad[3][2])
            nearest = min(seg_distance(p, a, b) for p in track.BYPASS.points)
            # The bypass's own junctions are outside every gate.
            self.assertGreater(nearest, 1.0)
        # Equivalently the bypass lies strictly between two consecutive gates.
        gates = sorted((track.MAIN.closest_s(x, z) for x, z in track.CHECKPOINT_POINTS))
        a = track.MAIN.closest_s(*track.BYPASS.points[0])
        b = track.MAIN.closest_s(*track.BYPASS.points[-1])
        between = [g for g in gates if a < g < b]
        self.assertEqual(between, [], "a gate sits on the section the bypass skips")

    def test_main_loop_hits_every_gate(self):
        for quad in self.quads:
            a, b = (quad[0][0], quad[0][2]), (quad[3][0], quad[3][2])
            self.assertLess(min(seg_distance(p, a, b) for p in track.MAIN.points), 0.01)


class PathGraphTests(unittest.TestCase):
    """The opponent path graph follows the roads and fits the loader's limits."""

    def setUp(self):
        self.nodes, self.sections = track.path_graph()

    def test_nodes_lie_on_roads(self):
        """Nodes sit on the centre line and on the terrain, not on y = 0."""
        lifted = 0
        for x, y, z in self.nodes:
            self.assertAlmostEqual(y, geom.height_at(x, z), places=5)
            self.assertLess(track.NET.road_distance(x, z), 0.15)
            if abs(y) > 0.05:
                lifted += 1
        self.assertGreater(lifted, 0, "path nodes should follow the hills")

    def test_section_lengths_are_sensible(self):
        for a, b, speed, _ in self.sections:
            d = dist((self.nodes[a][0], self.nodes[a][2]), (self.nodes[b][0], self.nodes[b][2]))
            self.assertGreater(d, 0.5)
            self.assertLess(d, 12.0)
            self.assertTrue(0 <= speed <= 255)

    def test_section_stays_on_road(self):
        """A section is a straight line between nodes: its middle must still be on the road."""
        for a, b, _, _ in self.sections:
            mid = ((self.nodes[a][0] + self.nodes[b][0]) / 2, (self.nodes[a][2] + self.nodes[b][2]) / 2)
            self.assertLess(track.NET.road_distance(*mid), track.ROAD_HALF_WIDTH * 0.5)

    def test_node_degrees(self):
        degree = [0] * len(self.nodes)
        for a, b, _, _ in self.sections:
            degree[a] += 1
            degree[b] += 1
        self.assertLessEqual(max(degree), 8, "the loader keeps at most 8 sections per node")
        self.assertEqual(sorted(degree).count(3), 2, "exactly the two shortcut junctions have three roads")
        self.assertEqual(min(degree), 2)

    def test_graph_is_connected_and_the_loop_closes(self):
        adj = {i: set() for i in range(len(self.nodes))}
        for a, b, _, _ in self.sections:
            adj[a].add(b)
            adj[b].add(a)
        seen, todo = {0}, [0]
        while todo:
            for n in adj[todo.pop()]:
                if n not in seen:
                    seen.add(n)
                    todo.append(n)
        self.assertEqual(len(seen), len(self.nodes))
        # One loop plus one shortcut: sections = nodes + 1.
        self.assertEqual(len(self.sections), len(self.nodes) + 1)

    def test_bends_are_slower(self):
        speeds = {s for _, _, s, _ in self.sections}
        self.assertEqual(speeds, {track.STRAIGHT_SPEED, track.BEND_SPEED})


class SceneryTests(unittest.TestCase):
    """Scenery and props keep off the road and off each other."""

    def test_deterministic(self):
        again = track.build_layout()
        for name in ("houses", "trees", "lamps", "signs", "poles", "bins", "gate_poles", "coins", "toolboxes"):
            self.assertEqual(getattr(LAY, name), getattr(again, name), name)

    def test_counts(self):
        self.assertEqual(len(LAY.houses), track.HOUSE_COUNT)
        self.assertEqual(len(LAY.trees), track.TREE_COUNT)
        self.assertGreaterEqual(len(LAY.lamps), 10)
        self.assertGreaterEqual(len(LAY.signs), 4)
        self.assertGreaterEqual(len(LAY.poles), 6)
        self.assertEqual(len(LAY.gate_poles), 2 * len(track.CHECKPOINT_POINTS))
        self.assertGreaterEqual(len(LAY.coins), 12)
        self.assertGreaterEqual(len(LAY.toolboxes), 1)
        # Non-car objects share the track root's count; keep it modest.
        self.assertLess(len(make_boot_data.TRACK_NON_CARS), 80)

    def test_houses_and_trees_clear_of_roads(self):
        for x, z, _ in LAY.houses:
            self.assertGreaterEqual(track.NET.road_distance(x, z), track.HOUSE_ROAD_CLEARANCE)
        for x, z in LAY.trees:
            self.assertGreaterEqual(track.NET.road_distance(x, z), track.TREE_ROAD_CLEARANCE)

    def test_props_are_off_the_road_and_kerbs(self):
        for name in ("lamps", "signs", "poles", "bins", "gate_poles"):
            for x, z in getattr(LAY, name):
                self.assertGreaterEqual(track.NET.road_distance(x, z), track.REACH + 0.3, (name, x, z))

    def test_collectibles_are_on_the_road(self):
        for x, z in LAY.coins + LAY.toolboxes:
            self.assertLessEqual(track.NET.road_distance(x, z), track.ROAD_HALF_WIDTH)

    def test_everything_inside_the_ground(self):
        pts = ([(x, z) for x, z, _ in LAY.houses] + LAY.trees + LAY.lamps + LAY.signs + LAY.poles
               + LAY.bins + LAY.gate_poles + LAY.coins + LAY.toolboxes)
        for x, z in pts:
            self.assertLess(max(abs(x), abs(z)), track.TRACK_HALF - 0.5)

    def test_nothing_overlaps(self):
        pts = ([(x, z, 1.4) for x, z, _ in LAY.houses] + [(x, z, 0.35) for x, z in LAY.trees]
               + [(x, z, 0.1) for x, z in LAY.lamps + LAY.signs + LAY.poles + LAY.bins + LAY.gate_poles])
        for i, a in enumerate(pts):
            for b in pts[i + 1:]:
                self.assertGreater(dist(a, b), a[2] + b[2], (a, b))

    def test_nothing_in_the_start_grid(self):
        sx, _, sz = track.TRACK_START
        for x, z in LAY.coins + LAY.lamps + LAY.signs + LAY.poles + LAY.bins:
            self.assertFalse(abs(x - sx) < 2.5 and sz - 2 < z < sz + 5, (x, z))

    def test_shops_and_barns_face_a_straight(self):
        # A shop is open towards -x: the road beside it runs straight along z.
        for x, z in track.TRACK_SHOPS:
            near = [p for p in track.MAIN.points if abs(p[1] - z) <= track.SHED_HALF + 0.5 and p[0] > 10.0]
            self.assertTrue(near)
            for px, _ in near:
                self.assertAlmostEqual(px, near[0][0], delta=1e-6)
            gap = x - track.SHED_HALF - near[0][0]
            self.assertGreaterEqual(gap, track.REACH + 0.5)
            self.assertLessEqual(gap, track.REACH + 4.0, "the shop window should be near the road")
        # A barn is open towards +z: the road runs straight along x.
        for x, z in track.TRACK_BARNS:
            near = [p for p in track.MAIN.points if abs(p[0] - x) <= track.SHED_HALF + 0.5 and p[1] < -10.0]
            self.assertTrue(near)
            for _, pz in near:
                self.assertAlmostEqual(pz, near[0][1], delta=1e-6)
            gap = near[0][1] - (z + track.SHED_HALF)
            self.assertGreaterEqual(gap, track.REACH + 0.5)
            self.assertLessEqual(gap, track.REACH + 4.0)

    def test_fences_follow_the_bottom_straight(self):
        for x in track.FENCE_XS:
            near = [p for p in track.MAIN.points if x - 1 <= p[0] <= x + 2 and p[1] > 10.0]
            for _, pz in near:
                self.assertAlmostEqual(pz, near[0][1], delta=1e-6)
            self.assertAlmostEqual(track.FENCE_Z - near[0][1], track.REACH + 1.4, places=6)
        self.assertTrue(any(x < 0 for x in track.FENCE_XS) and any(x > 0 for x in track.FENCE_XS))

    def test_scenery_not_inside_a_shop_or_barn(self):
        sheds = track.TRACK_SHOPS + track.TRACK_BARNS
        pts = [(x, z) for x, z, _ in LAY.houses] + LAY.trees + LAY.lamps + LAY.bins + LAY.signs + LAY.poles
        for p in pts:
            for s in sheds:
                self.assertGreater(dist(p, s), 1.3)


class ElevationTests(unittest.TestCase):
    """Hills, banked bends and verge ripple, with a flat grid and a flat perimeter."""

    def test_start_grid_is_flat(self):
        sx, _, sz = track.TRACK_START
        for dx in (-1.0, 0.0, 0.5):
            for dz in (0.0, 2.0, 2.4):
                self.assertEqual(geom.height_at(sx + dx, sz + dz), 0.0)

    def test_the_lap_has_a_visible_hill(self):
        """Leaving the grid the road drops, and the lap rises and falls by metres."""
        self.assertEqual(geom.height_at(-22.0, 8.0), 0.0)
        self.assertLess(geom.height_at(-22.0, -10.0), -0.05)
        ys = []
        slopes = []
        step = 0.5
        prev = None
        n = int(track.MAIN.length / step)
        for k in range(n + 1):
            s = min(track.MAIN.length, step * k)
            x, z = track.MAIN.point_at(s)
            y = geom.height_at(x, z)
            ys.append(y)
            if prev is not None:
                slopes.append(abs(y - prev) / step)
            prev = y
        self.assertGreaterEqual(max(ys) - min(ys), 0.30)
        self.assertLess(max(abs(y) for y in ys), 0.55)
        self.assertLess(max(slopes), 0.12, "centre-line grade stays drivable")

    def test_heights_stay_inside_half_a_unit(self):
        worst = 0.0
        for ix in range(-30, 31):
            for iz in range(-30, 31):
                worst = max(worst, abs(geom.height_at(ix, iz)))
        self.assertLess(worst, 0.55)

    def test_hairpin_outer_kerb_is_higher(self):
        bend = max(track.MAIN.bends, key=lambda b: (b[1] - b[0]) if abs(b[2] - 4.0) < 1e-6 else -1.0)
        s0, s1, _radius, turn = bend
        s = 0.5 * (s0 + s1)
        outer = geom.height_at(*track.MAIN.offset_at(s, -turn * track.REACH))
        inner = geom.height_at(*track.MAIN.offset_at(s, turn * 0.8))
        self.assertGreater(outer, inner + 0.08)
        self.assertLess(outer - inner, 0.45)

    def test_verges_undulate_off_the_carriageway(self):
        diffs = []
        step = 1.0
        n = int(track.MAIN.length / step)
        for k in range(n + 1):
            s = min(track.MAIN.length, step * k)
            cx, cz = track.MAIN.point_at(s)
            # Skip the flat grid: the ripple there is masked out on purpose.
            if abs(cx - elevation.SPAWN_X) < 6.0 and elevation.SPAWN_Z0 - 2.0 < cz < elevation.SPAWN_Z1 + 2.0:
                continue
            for lat in (track.REACH + 1.6, -(track.REACH + 1.6)):
                x, z = track.MAIN.offset_at(s, lat)
                if max(abs(x), abs(z)) > 22.0:
                    continue
                diffs.append(geom.height_at(x, z) - geom.height_at(cx, cz))
        self.assertGreater(len(diffs), 20)
        self.assertGreaterEqual(max(diffs) - min(diffs), 0.08)

    def test_woods_and_cliff_stay_at_zero(self):
        for ix in range(-32, 33):
            for iz in range(-32, 33):
                if max(abs(ix), abs(iz)) >= elevation.PERIMETER_ZERO:
                    self.assertEqual(geom.height_at(ix, iz), 0.0)

    def test_props_follow_the_ground(self):
        from track.write import track_prop_actors
        lifted = 0
        for actor in track_prop_actors():
            x, y, z = actor["translation"]
            self.assertAlmostEqual(y, geom.height_at(x, z), places=5)
            if abs(y) > 0.05:
                lifted += 1
        self.assertGreater(lifted, 0)


class GroundMaterialTests(unittest.TestCase):
    def tile(self, x, z):
        h = track.TRACK_HALF
        return track.ground_material(x, z, int((x + h) * 2), int((z + h) * 2))

    def test_road_kerb_grass(self):
        self.assertEqual(self.tile(-22.0, -10.0), "ROAD.MAT")
        self.assertIn(self.tile(-20.5, -10.0), ("KERBRED.MAT", "KERBWHT.MAT"))
        # Infield between the start straight and the shortcut (centre is near the shortcut now).
        self.assertIn(self.tile(-10.0, 8.0), ("GRASS.MAT", "GRASS2.MAT"))
        # Mid-shortcut: the infield curve toward the right-hand rejoin.
        mid = track.BYPASS.point_at(track.BYPASS.length * 0.5)
        self.assertEqual(self.tile(mid[0], mid[1]), "ROAD.MAT", "the shortcut centre line")

    def test_finish_line_only_at_the_last_gate(self):
        h = track.TRACK_HALF
        n = int(2 * h * 2)
        finish = [(i, j) for j in range(n) for i in range(n)
                  if self.tile(-h + (i + 0.5) / 2, -h + (j + 0.5) / 2) == "FINISH.MAT"]
        self.assertGreaterEqual(len(finish), 4)
        gx, gz = track.CHECKPOINT_POINTS[-1]
        for i, j in finish:
            self.assertLess(abs(-h + (j + 0.5) / 2 - gz), 1.0)
            self.assertLess(abs(-h + (i + 0.5) / 2 - gx), track.ROAD_HALF_WIDTH + 0.1)

    def test_kerbs_are_striped_along_the_road(self):
        seen = {self.tile(-20.5, z) for z in [x * 0.5 for x in range(-8, 10)]}
        self.assertEqual(seen, {"KERBRED.MAT", "KERBWHT.MAT"})

    def test_junction_mouths_are_open(self):
        """Where the shortcut meets the right-hand straight the straight's kerb must not cross it."""
        rejoin = track.BYPASS.points[-1]
        self.assertEqual(self.tile(rejoin[0] - 1.0, rejoin[1]), "ROAD.MAT")
        self.assertEqual(self.tile(rejoin[0] - 2.0, rejoin[1]), "ROAD.MAT")


def _point_in_tri(px, pz, a, b, c):
    """True when (px, pz) is inside triangle a,b,c in the x/z plane (edges count)."""
    den = (b[1] - c[1]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[1] - c[1])
    if abs(den) < 1e-14:
        return False
    u = ((b[1] - c[1]) * (px - c[0]) + (c[0] - b[0]) * (pz - c[1])) / den
    v = ((c[1] - a[1]) * (px - c[0]) + (a[0] - c[0]) * (pz - c[1])) / den
    return u >= -1e-5 and v >= -1e-5 and (u + v) <= 1.0 + 1e-5


def _face_normal_y(mesh, face):
    """Y component of (b - a) cross (c - a). Positive means the face points up."""
    a, b, c = (mesh.vertices[i] for i in face)
    return (b[2] - a[2]) * (c[0] - a[0]) - (b[0] - a[0]) * (c[2] - a[2])


def _face_y_at(mesh, face, x, z):
    """Height of the face's plane at ``(x, z)``.

    The centroid's y is the wrong "top" once a tile tilts: a grass triangle's
    centre can sit uphill of a kerb quad that still covers the sample, even
    though the kerb is the higher surface at the sample itself.
    """
    a, b, c = (mesh.vertices[i] for i in face)
    den = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2])
    if abs(den) < 1e-14:
        return (a[1] + b[1] + c[1]) / 3.0
    u = ((b[2] - c[2]) * (x - c[0]) + (c[0] - b[0]) * (z - c[2])) / den
    v = ((c[2] - a[2]) * (x - c[0]) + (a[0] - c[0]) * (z - c[2])) / den
    return u * a[1] + v * b[1] + (1.0 - u - v) * c[1]


class SurfaceMeshTests(unittest.TestCase):
    """Road and pavement are arched ribbons, not painted half-unit squares.

    The logical material query (``ground_material``) is unchanged so the
    minimap and the older tile tests stay put. These checks look at the
    mesh the race actually draws.
    """

    @classmethod
    def setUpClass(cls):
        cls.mesh = make_boot_data.track_mesh()
        cls.buckets = {}
        cell = 2.0
        for fi, face in enumerate(cls.mesh.faces):
            vs = [cls.mesh.vertices[i] for i in face]
            cx = sum(v[0] for v in vs) / 3.0
            cz = sum(v[2] for v in vs) / 3.0
            cls.buckets.setdefault((int(math.floor(cx / cell)), int(math.floor(cz / cell))), []).append(fi)
        cls.cell = cell

    def _material(self, fi):
        return self.mesh.materials[self.mesh.face_materials[fi] - 1]

    def _faces_at(self, x, z):
        """Face indices whose triangle contains (x, z), searched around that cell."""
        cx, cz = int(math.floor(x / self.cell)), int(math.floor(z / self.cell))
        found = []
        for gx in range(cx - 2, cx + 3):
            for gz in range(cz - 2, cz + 3):
                for fi in self.buckets.get((gx, gz), ()):
                    a, b, c = (self.mesh.vertices[i] for i in self.mesh.faces[fi])
                    if _point_in_tri(x, z, (a[0], a[2]), (b[0], b[2]), (c[0], c[2])):
                        found.append(fi)
        return found

    def _top_material(self, x, z):
        """Material of the highest face covering (x, z), or None."""
        best, best_y = None, -1e9
        for fi in self._faces_at(x, z):
            y = _face_y_at(self.mesh, self.mesh.faces[fi], x, z)
            if y > best_y:
                best, best_y = self._material(fi), y
        return best

    def _ribbon_material(self, x, z):
        """Highest face at (x, z) that is not the water sheet or a bridge deck.

        Those two sit above the shortcut bed on purpose. The carriageway
        under them is still the driving surface the other ribbon tests check.
        """
        skip = {river.WATER_MATERIAL, river.BRIDGE_MATERIAL, river.BED_MATERIAL}
        best, best_y = None, -1e9
        for fi in self._faces_at(x, z):
            mat = self._material(fi)
            if mat in skip:
                continue
            y = _face_y_at(self.mesh, self.mesh.faces[fi], x, z)
            if y > best_y:
                best, best_y = mat, y
        return best

    def test_ribbon_faces_point_up(self):
        ribbon = [fi for fi in range(len(self.mesh.faces)) if self._material(fi) in surface.RIBBON_MATERIALS]
        self.assertGreater(len(ribbon), 100)
        for fi in ribbon:
            self.assertGreater(_face_normal_y(self.mesh, self.mesh.faces[fi]), 0.0)
            for i in self.mesh.faces[fi]:
                x, y, z = self.mesh.vertices[i]
                self.assertAlmostEqual(y, geom.height_at(x, z) + surface.SURFACE_LIFT, places=4)

    def test_centreline_is_road_or_finish_with_no_holes(self):
        for road in (track.MAIN, track.BYPASS):
            step = 2.0
            n = int(road.length / step)
            for k in range(n + 1):
                s = min(road.length, step * k)
                x, z = road.point_at(s)
                mat = self._ribbon_material(x, z)
                self.assertIn(mat, ("ROAD.MAT", "FINISH.MAT", "KERBWHT.MAT"), (road is track.BYPASS, s, x, z))

    def test_start_straight_kerbs_are_striped_arcs(self):
        # Heading -z on x = -22: right is +x. Pavement centre is 1.5 off the line.
        seen = set()
        for z in [i * 0.5 for i in range(-16, 4)]:
            mat = self._top_material(-22.0 + 1.5, z)
            self.assertIn(mat, ("KERBRED.MAT", "KERBWHT.MAT"), z)
            seen.add(mat)
        self.assertEqual(seen, {"KERBRED.MAT", "KERBWHT.MAT"})

    def test_hairpin_outer_edge_follows_the_arc(self):
        """Outer pavement vertices on the tightest bend sit on the arc, not the half-unit grid.

        Checked at the ribbon's own sample distances, so the match is the vertex
        the mesher emitted rather than a point halfway along a chord.
        """
        bend = max(track.MAIN.bends, key=lambda b: (b[1] - b[0]) if abs(b[2] - 4.0) < 1e-6 else -1.0)
        s0, s1, radius, turn = bend
        # Outside the turn is the side away from the centre of curvature.
        outer = -turn * track.REACH
        kerb_vs = []
        for fi, face in enumerate(self.mesh.faces):
            if self._material(fi) not in ("KERBRED.MAT", "KERBWHT.MAT"):
                continue
            kerb_vs.extend(self.mesh.vertices[i] for i in face)
        n = max(2, int(math.ceil(track.MAIN.length / surface.SAMPLE_SPACING)))
        inside = [track.MAIN.length * k / n for k in range(n + 1)
                  if s0 + 0.2 * (s1 - s0) <= track.MAIN.length * k / n <= s1 - 0.2 * (s1 - s0)]
        self.assertGreaterEqual(len(inside), 5)
        picked = [inside[int(i * (len(inside) - 1) / 4)] for i in range(5)]
        off_grid = 0
        for s in picked:
            x, z = track.MAIN.offset_at(s, outer)
            tx, tz = track.MAIN.tangent_at(s)
            # Centre of curvature sits ``radius`` to the right of a right turn
            # (turn +1). Right of heading (tx, tz) is (-tz, tx).
            px, pz = track.MAIN.point_at(s)
            cx = px + turn * (-tz) * radius
            cz = pz + turn * tx * radius
            nearest = min(kerb_vs, key=lambda v: (v[0] - x) ** 2 + (v[2] - z) ** 2)
            self.assertLess(math.hypot(nearest[0] - x, nearest[2] - z), 0.02)
            self.assertAlmostEqual(math.hypot(nearest[0] - cx, nearest[2] - cz), radius + track.REACH, delta=0.05)
            # A painted tile only has vertices on the 0.5 lattice.
            if abs(nearest[0] * 2 - round(nearest[0] * 2)) > 1e-3 or abs(nearest[2] * 2 - round(nearest[2] * 2)) > 1e-3:
                off_grid += 1
        self.assertGreaterEqual(off_grid, 4)

    def test_shortcut_mouth_stays_road(self):
        rejoin = track.BYPASS.points[-1]
        for dx in (1.0, 2.0):
            mat = self._top_material(rejoin[0] - dx, rejoin[1])
            self.assertEqual(mat, "ROAD.MAT", dx)

    def test_finish_band_is_checkered_on_the_mesh(self):
        s = track.FINISH_S - 0.25
        finish = self._top_material(*track.MAIN.offset_at(s, -0.75))
        white = self._top_material(*track.MAIN.offset_at(s, -0.25))
        self.assertEqual(finish, "FINISH.MAT")
        self.assertEqual(white, "KERBWHT.MAT")

    def test_pavement_has_no_holes(self):
        """Carriageway and kerb samples have a ribbon face, never open ground."""
        for road in (track.MAIN, track.BYPASS):
            step = 1.0
            n = int(road.length / step)
            for k in range(n + 1):
                s = min(road.length, step * k)
                for lat in (-1.5, -0.5, 0.0, 0.5, 1.5):
                    x, z = road.offset_at(s, lat)
                    mat = self._ribbon_material(x, z)
                    self.assertIn(
                        mat, surface.RIBBON_MATERIALS,
                        "gap at s=%.1f lat=%.1f (%.2f, %.2f): %s" % (s, lat, x, z, mat),
                    )

    def test_verge_past_the_arc_is_grass(self):
        # Just outside the pavement on the start straight, and the infield.
        self.assertIn(self._top_material(-22.0 - track.REACH - 0.45, -10.0), ("GRASS.MAT", "GRASS2.MAT"))
        self.assertIn(self._top_material(-10.0, 8.0), ("GRASS.MAT", "GRASS2.MAT"))

    def test_houses_and_trees_sit_on_the_ground(self):
        for x, z, _colour in track.LAYOUT.houses:
            y = geom.height_at(x, z)
            corner = (x - 0.75, z - 0.75)
            near = [v for v in self.mesh.vertices
                    if abs(v[0] - corner[0]) < 1e-6 and abs(v[2] - corner[1]) < 1e-6]
            self.assertTrue(any(abs(v[1] - y) < 1e-4 for v in near), (x, z, y))
        for x, z in track.LAYOUT.trees[:3]:
            y = geom.height_at(x, z)
            foot = (x - 0.06, z - 0.06)
            near = [v for v in self.mesh.vertices
                    if abs(v[0] - foot[0]) < 1e-6 and abs(v[2] - foot[1]) < 1e-6]
            self.assertTrue(any(abs(v[1] - y) < 1e-4 for v in near), (x, z, y))

    def test_ribbon_is_not_a_flat_sheet(self):
        ys = []
        for fi, face in enumerate(self.mesh.faces):
            if self._material(fi) != "ROAD.MAT":
                continue
            ys.extend(self.mesh.vertices[i][1] for i in face)
        self.assertGreater(max(ys) - min(ys), 0.30)

    def _faces_named(self, x, z, name):
        return [fi for fi in self._faces_at(x, z) if self._material(fi) == name]

    def test_underwater_shortcut_has_water_overhead_and_an_open_stretch(self):
        """Most of the deep run has the water sheet above the road and no bridge.

        The infield span crosses one station of that run; the rest is open
        so the shortcut is a place to drive under the water, not only under a deck.
        """
        open_s = (river.FULL0 + 2.0, river.FULL1 - 2.0)
        for s in open_s:
            x, z = track.BYPASS.point_at(s)
            self.assertEqual(self._top_material(x, z), river.WATER_MATERIAL, s)
            self.assertTrue(self._faces_named(x, z, "ROAD.MAT"), s)
            self.assertFalse(self._faces_named(x, z, river.BRIDGE_MATERIAL), s)
            road_y = max(_face_y_at(self.mesh, self.mesh.faces[fi], x, z)
                         for fi in self._faces_named(x, z, "ROAD.MAT"))
            self.assertLess(road_y, river.WATER_Y, s)

    def test_infield_bridge_spans_the_underwater_road(self):
        x, z = track.BYPASS.point_at(river.INFIELD_S)
        bridges = self._faces_named(x, z, river.BRIDGE_MATERIAL)
        self.assertTrue(bridges)
        deck_y = max(_face_y_at(self.mesh, self.mesh.faces[fi], x, z) for fi in bridges)
        self.assertGreater(deck_y, river.WATER_Y + 0.1)
        self.assertTrue(self._faces_named(x, z, river.WATER_MATERIAL))
        self.assertTrue(self._faces_named(x, z, "ROAD.MAT"))

    def test_main_bridges_stay_above_a_bed(self):
        for _s, x, z in river.main_crossings():
            self.assertIn(self._ribbon_material(x, z), surface.RIBBON_MATERIALS)
            road = [fi for fi in self._faces_at(x, z) if self._material(fi) in surface.RIBBON_MATERIALS]
            road_y = max(_face_y_at(self.mesh, self.mesh.faces[fi], x, z) for fi in road)
            self.assertGreater(road_y, river.WATER_Y + 0.05, (x, z))
            below = self._faces_named(x, z, river.WATER_MATERIAL) or self._faces_named(x, z, river.BED_MATERIAL)
            self.assertTrue(below, (x, z))

    def test_perimeter_and_scenery_still_in_the_mesh(self):
        mats = set()
        for fi in range(len(self.mesh.faces)):
            mats.add(self._material(fi))
        self.assertIn("CLIFF.MAT", mats)
        self.assertIn("ROOF.MAT", mats)
        self.assertIn("PINE.MAT", mats)
        self.assertIn("SHOPWALL.MAT", mats)


class RiverTests(unittest.TestCase):
    """The infield shortcut drives under the river; the main loop crosses on bridges."""

    def test_shortcut_middle_is_under_the_water(self):
        """The offroad alternative, not a side ford, is the underwater road."""
        deep = []
        for s in (river.FULL0 + 1.0, river.INFIELD_S, river.FULL1 - 1.0):
            y = geom.height_at(*track.BYPASS.point_at(s))
            self.assertLess(y, river.WATER_Y - 0.2, s)
            deep.append(y)
        # Junctions stay dry so the shortcut still joins the loop above water.
        for s in (0.0, track.BYPASS.length):
            x, z = track.BYPASS.point_at(s)
            # The joins sit on the dry hills. They are not in the channel,
            # even where that hill is already a little below the water plane.
            self.assertLess(river.depression(x, z), 0.05, s)
            self.assertGreater(geom.height_at(x, z), river.BED_Y + 0.2, s)
        nodes, _sections = track.path_graph()
        under = [y for x, y, z in nodes if y < river.WATER_Y - 0.15]
        self.assertTrue(under, "an opponent node sits on the underwater shortcut")

    def test_shortcut_grade_stays_drivable(self):
        step = 0.5
        prev = None
        worst = 0.0
        n = int(track.BYPASS.length / step)
        for k in range(n + 1):
            y = geom.height_at(*track.BYPASS.point_at(min(track.BYPASS.length, step * k)))
            if prev is not None:
                worst = max(worst, abs(y - prev) / step)
            prev = y
        self.assertLess(worst, 0.12)

    def test_main_loop_crosses_on_two_bridges(self):
        crossings = river.main_crossings()
        self.assertEqual(len(crossings), 2)
        for s, x, z in crossings:
            deck = geom.height_at(x, z)
            self.assertGreater(deck, river.WATER_Y + 0.1, (s, x, z))
            # Clear of the checkpoint gates.
            for gx, gz in track.CHECKPOINT_POINTS:
                self.assertGreater(math.hypot(x - gx, z - gz), 6.0, (x, z, gx, gz))

    def test_water_material_is_driveable_not_drowning(self):
        """identifier[0] == '!' is non-solid water; [1] == '!' would drown the driver."""
        name = river.WATER_MATERIAL
        self.assertEqual(name[0], "!")
        self.assertNotEqual(name[1], "!")
        names = {mat["name"] for mat in make_boot_data.track_materials()}
        self.assertIn(name, names)
        self.assertIn(river.BRIDGE_MATERIAL, names)
        self.assertIn(river.BED_MATERIAL, names)


class WaterTests(unittest.TestCase):
    """The river reads as water, and a car (and its camera) under it is under water."""

    @classmethod
    def setUpClass(cls):
        cls.mesh = make_boot_data.track_mesh()
        cls.boxes = water.underwater_volumes()

    def test_camera_stays_under_the_sheet_on_the_bed(self):
        """CollideCamera2 keeps the chase camera CAMERA_PUSH above the nearest
        face. On the bed that must still be below the water plane, or the
        camera pops out through the sheet (the "view from the water surface")."""
        self.assertLess(river.BED_Y + core.CAMERA_PUSH, river.WATER_Y - 0.1)
        for s in (river.FULL0 + 1.0, river.INFIELD_S, river.FULL1 - 1.0):
            y = geom.height_at(*track.BYPASS.point_at(s))
            self.assertLess(y + core.CAMERA_PUSH, river.WATER_Y - 0.1, s)

    def test_texture_tiles_without_a_seam(self):
        """Opposite edges of the ripple texture differ no more than neighbouring texels do."""
        n = water.TEXTURE_SIZE
        px = water.texture_pixels()
        self.assertEqual(len(px), n * n)

        def diff(a, b):
            return max(abs(a[k] - b[k]) for k in range(3))
        inner = max(max(diff(px[j * n + i], px[j * n + i + 1]) for i in range(n - 1)) for j in range(n))
        wrap_u = max(diff(px[j * n + n - 1], px[j * n]) for j in range(n))
        wrap_v = max(diff(px[(n - 1) * n + i], px[i]) for i in range(n))
        self.assertLessEqual(wrap_u, inner)
        self.assertLessEqual(wrap_v, inner * 1.5)
        # Water, not a flat fill: some texels are highlights, most are blue.
        blue = sum(1 for r, g, b in px if b > r + 40)
        bright = sum(1 for r, g, b in px if r > 120)
        self.assertGreater(blue, n * n // 2)
        self.assertGreater(bright, n * n // 50)

    def test_sheet_is_textured_in_world_space(self):
        """Every water-sheet vertex maps (x, z) / TEXTURE_TILE; other vertices keep (0, 0)."""
        wet = 1 + self.mesh.materials.index(river.WATER_MATERIAL)
        sheet = {i for fi, face in enumerate(self.mesh.faces) if self.mesh.face_materials[fi] == wet for i in face}
        self.assertGreater(len(sheet), 100)
        for i in sheet:
            x, _y, z = self.mesh.vertices[i]
            u, v = self.mesh.vertex_uvs[i]
            self.assertAlmostEqual(u, x / water.TEXTURE_TILE, places=6)
            self.assertAlmostEqual(v, z / water.TEXTURE_TILE, places=6)
        self.assertEqual(set(self.mesh.vertex_uvs), sheet)

    def test_material_maps_the_texture(self):
        mat = [m for m in make_boot_data.track_materials() if m["name"] == river.WATER_MATERIAL][0]
        self.assertEqual(mat["colour_map"], water.TEXTURE)
        self.assertTrue(mat["flags"] & brfile.BR_MATF_TWO_SIDED)
        self.assertLess(mat["opacity"], 255)

    def test_funk_rolls_the_water_texture(self):
        """AddFunkotronics' read order: material, nature, matrix type, movement, speeds, two "none"s."""
        lines = [re.split(r"\s*//", ln)[0].strip() for ln in water.funk_lines()]
        self.assertEqual(lines[0], river.WATER_MATERIAL)
        self.assertEqual(lines[1:4], ["constant", "roll", "linear"])
        speeds = [float(x) for x in lines[4].split(",")]
        self.assertEqual(len(speeds), 2)
        self.assertTrue(all(0.0 < sp < 0.2 for sp in speeds), "a slow drift, not a torrent")
        self.assertEqual(lines[5:], ["none", "none"])

    @staticmethod
    def _inside(box, p):
        """True when ``p`` is inside the unit-cube image ``box`` (ReadSpecialVolumes' matrix)."""
        rows, centre = box[:3], box[3]
        d = [p[k] - centre[k] for k in range(3)]
        for row in rows:
            # Rows are orthogonal, so the coordinate along each is a projection.
            length2 = sum(c * c for c in row)
            t = sum(d[k] * row[k] for k in range(3)) / length2
            if abs(t) > 1.0:
                return False
        return True

    def test_volumes_cover_the_underwater_road(self):
        """A car on the deep part of the shortcut is inside an underwater volume."""
        self.assertGreater(len(self.boxes), 5)
        s = river.FULL0
        while s <= river.FULL1:
            x, z = track.BYPASS.point_at(s)
            car = (x, geom.height_at(x, z) + 0.1, z)
            self.assertTrue(any(self._inside(b, car) for b in self.boxes), s)
            s += 0.5

    def test_volumes_stay_under_the_water_plane(self):
        """Box tops are the water plane, so a car on a deck or a bank above it is not in water."""
        for box in self.boxes:
            top = box[3][1] + box[1][1]
            self.assertAlmostEqual(top, river.WATER_Y, places=6)
            self.assertEqual(box[1][0], 0.0)
            self.assertEqual(box[1][2], 0.0)
        for _s, x, z in river.main_crossings():
            deck = (x, geom.height_at(x, z) + 0.05, z)
            self.assertFalse(any(self._inside(b, deck) for b in self.boxes), (x, z))


class VehicleFitTests(unittest.TestCase):
    """The vehicles at their game size (``VEHICLE_SCALE``) still fit the track."""

    def test_vehicles_fit_the_start_grid(self):
        """SetInitialPosition puts the columns 1 unit apart and the rows 2
        units apart: every car's collision box leaves a gap to its neighbours."""
        from vehicles.specs import VEHICLES, game_spec
        for spec in VEHICLES:
            (x0, _y0, z0), (x1, _y1, z1) = game_spec(spec)["min"], game_spec(spec)["max"]
            self.assertLess(x1 - x0, 0.9, spec["name"])
            self.assertLess(z1 - z0, 1.9, spec["name"])

    def test_vehicles_pass_under_the_infield_bridge(self):
        """The underwater shortcut runs on the bed under the infield deck:
        the tallest car, on the bed, stays under the deck surface."""
        from vehicles.specs import VEHICLES, game_spec
        for spec in VEHICLES:
            self.assertLess(river.BED_Y + game_spec(spec)["max"][1], river.DECK_Y - 0.02, spec["name"])


class GeneratedFilesTests(unittest.TestCase):
    """The generated TESTTRK.TXT agrees with the layout."""

    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory()
        tree = make_boot_data.DataTree(cls.tmp.name)
        make_boot_data.gen_track(tree)
        make_boot_data.gen_races(tree)
        path = os.path.join(cls.tmp.name, "DATA", "RACES", "TESTTRK", "TESTTRK.TXT")
        with open(path) as f:
            cls.lines = [re.split(r"\s*//", ln.rstrip("\n"))[0] for ln in f]
        with open(os.path.join(cls.tmp.name, "DATA", "RACES.TXT")) as f:
            cls.races = f.read()

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def test_checkpoints(self):
        i = self.lines.index("0")  # grid direction
        self.assertEqual(self.lines[i - 1], "%s,%s,%s" % track.TRACK_START)
        count = int(self.lines[i + 1])
        self.assertEqual(count, len(track.CHECKPOINT_POINTS))
        pos = i + 2
        for _ in range(count):
            self.assertRegex(self.lines[pos], r"^\d+,\d+,\d+$")
            self.assertEqual(self.lines[pos + 1], "1")
            for k in range(4):
                self.assertEqual(len(self.lines[pos + 2 + k].split(",")), 3)
            pos += 6
        self.assertEqual(int(self.lines[pos]), len(make_boot_data.SMASHABLES))

    def test_path_graph(self):
        a = self.lines.index("START OF OPPONENT PATHS")
        b = self.lines.index("END OF OPPONENT PATHS")
        body = self.lines[a + 1:b]
        nodes, sections = track.path_graph()
        self.assertEqual(int(body[0]), len(nodes))
        self.assertEqual(int(body[1 + len(nodes)]), len(sections))
        first = body[2 + len(nodes)].split(",")
        self.assertEqual(len(first), 8)
        self.assertEqual(int(body[-1]), 0, "no cop start points")
        for line in body[2 + len(nodes):-1]:
            f = line.split(",")
            self.assertLess(int(f[0]), len(nodes))
            self.assertLess(int(f[1]), len(nodes))
        for i, (x, y, z) in enumerate(nodes):
            written = [float(p) for p in body[1 + i].split(",")]
            self.assertAlmostEqual(written[1], y, delta=0.001)
            self.assertAlmostEqual(written[1], geom.height_at(x, z), delta=0.001)

    def test_laps(self):
        self.assertIn("\n%d\t// number of laps" % make_boot_data.TRACK_LAPS, self.races)

    def test_default_underwater_volume(self):
        """The river's DEFAULT volume is what a car under a `!` face is given.

        Viscosity above 2 is the physics threshold for deep water.
        """
        self.assertIn("DEFAULT", self.lines)
        i = self.lines.index("DEFAULT")
        self.assertAlmostEqual(float(self.lines[i + 2]), 4.0)  # viscosity
        self.assertGreater(float(self.lines[i + 2]), 2.0)
        self.assertNotEqual(float(self.lines[i + 1]), 1.0)  # gravity, so the volume is used


    def test_underwater_box_volumes(self):
        """ReadSpecialVolumes: the count covers every BOX plus DEFAULT; each BOX is 4 matrix rows,
        the ParseSpecialVolume fields and a sound-effect line."""
        i = next(k for k, ln in enumerate(self.lines) if ln == "DEFAULT")
        boxes = [k for k, ln in enumerate(self.lines) if ln == "BOX"]
        self.assertEqual(len(boxes), len(water.underwater_volumes()))
        count_at = boxes[0] - 1
        self.assertEqual(int(self.lines[count_at]), len(boxes) + 1)
        for k in boxes:
            for r in range(4):
                self.assertEqual(len(self.lines[k + 1 + r].split(",")), 3)
            self.assertLess(float(self.lines[k + 5]), 1.0)     # gravity: tints the camera
            self.assertGreater(float(self.lines[k + 6]), 2.0)  # viscosity: deep water
            self.assertEqual(self.lines[k + 16].strip(), "none")
        self.assertLess(boxes[-1], i)

    def test_funk_block_scrolls_the_water(self):
        a = self.lines.index("START OF FUNK")
        b = self.lines.index("END OF FUNK")
        self.assertEqual(self.lines[a + 1].strip(), river.WATER_MATERIAL)
        self.assertEqual(b - a - 1, len(water.funk_lines()))

    def test_water_texture_is_written(self):
        for depth in ("PIX8", "PIX16"):
            path = os.path.join(self.tmp.name, "DATA", "RACES", "TESTTRK", depth, water.TEXTURE + ".PIX")
            self.assertTrue(os.path.exists(path), path)

    def test_fullscreen_map_image_and_track_name(self):
        """Tab full-screen map loads TESTMAP via the track TXT map pixelmap line.

        Minimap and full-screen map share that image; without PIX16/TESTMAP.PIX
        (or a mismatched name) Tab would show an empty map while the race still
        runs. Issue #92.
        """
        self.assertIn("TESTMAP", self.lines)
        map_idx = self.lines.index("TESTMAP")
        # World->map matrix follows the name (3 rows of basis + translation).
        for k in range(1, 5):
            self.assertEqual(len(self.lines[map_idx + k].split(",")), 3)
        for depth in ("PIX8", "PIX16"):
            path = os.path.join(self.tmp.name, "DATA", "RACES", "TESTTRK", depth, "TESTMAP.PIX")
            self.assertTrue(os.path.exists(path), path)
            # 640x480 16-bit pixels plus a small PIX header.
            if depth == "PIX16":
                self.assertGreater(os.path.getsize(path), 640 * 480 * 2)

if __name__ == "__main__":
    unittest.main()
