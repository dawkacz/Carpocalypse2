#!/usr/bin/env python3
"""The opponents' paths on both synthetic tracks, against what the engine makes of them (``opponent_paths.py``)."""
import math
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import opponent_paths  # noqa: E402
import track  # noqa: E402
import track.elevation as elevation  # noqa: E402
from lakeside import paths as lakeside_paths  # noqa: E402
from vehicles.handling import MEASURED  # noqa: E402

elevation.install()

# Sideways acceleration (m/s^2) that every vehicle can hold.
GRIP = min(v["lat_g"] for v in MEASURED.values()) * 9.81


class CornerRadiusTests(unittest.TestCase):
    def test_a_right_angle(self):
        """The arc starts a third of the shorter section (3 of 9 and 12) from
        the node. At a right angle that is its radius too."""
        self.assertAlmostEqual(opponent_paths.corner_radius((0, 5, 0), (9, 0, 0), (9, 2, 12)), 3.0)
        self.assertAlmostEqual(opponent_paths.corner_radius((9, 2, 12), (9, 0, 0), (0, 5, 0)), 3.0)

    def test_a_straight_has_none(self):
        self.assertEqual(opponent_paths.corner_radius((0, 0, 0), (4, 0, 0), (9, 0, 0)), math.inf)


class OpponentPaths:
    """What holds for the paths of every track. A track's class gives them."""
    nodes, sections = [], []
    roads = []                      # the roads that opponents drive on
    fastest = 0                     # m/s, on the main loop's straights
    shortest, off_road = 0.0, 0.0   # units: the shortest section, and how far one may cut a bend

    def flat(self, node):
        return self.nodes[node][0], self.nodes[node][2]

    def length(self, a, b):
        return math.dist(self.flat(a), self.flat(b))

    def test_opponents_find_every_node(self):
        """A car reaches its next section only within a third of the shorter
        section from the node between them. With sections of 1 to 3 units in
        the bends, cars that nudged each other missed the nodes, turned back
        for them and piled up."""
        lengths = sorted(self.length(a, b) for a, b, _, _ in self.sections)
        self.assertGreater(lengths[0], self.shortest)
        self.assertGreater(lengths[len(lengths) // 4], 4.0)
        self.assertLess(lengths[-1], 12.5)

    def test_sections_stay_on_the_road(self):
        """A section is a straight line between nodes: all of it is on the asphalt."""
        for a, b, _, _ in self.sections:
            for i in range(21):
                x, z = (p + (q - p) * i / 20 for p, q in zip(self.flat(a), self.flat(b)))
                off = min(math.dist(r.point_at(r.closest_s(x, z)), (x, z)) for r in self.roads)
                self.assertLess(off, self.off_road, "section %d-%d leaves the road" % (a, b))

    def test_opponents_hold_the_corners(self):
        """The engine takes a car round a node on an arc, at the lower limit
        of the two sections there. Limits are in metres a second, so 170 or
        190 in a bend was none at all. Every vehicle must be able to hold the
        arc, where opponents turn into another road too."""
        slow = 0
        for a, b, before, _ in self.sections:
            self.assertTrue(8 <= before <= self.fastest, before)
            for c, d, after, _ in self.sections:
                if c == b:
                    radius = opponent_paths.corner_radius(self.nodes[a], self.nodes[b], self.nodes[d])
                    speed = min(before, after)
                    self.assertLess(speed ** 2 / (radius * opponent_paths.UNIT_M), GRIP, "node %d" % b)
                    slow += speed < 20
        self.assertGreater(slow, 12)

    def test_opponents_brake_in_time(self):
        """The engine brakes for the next limit as if cars slowed down by
        8 m/s^2, which they do not: they came off a long straight at 30 m/s
        into a bend for 16. So the limits come down step by step."""
        checked = 0
        for a, b, before, road in self.sections:
            for c, _, after, other in self.sections:
                if c == b and road == other and before > after:
                    # Limits are whole numbers, half a m/s off at most.
                    braking = ((before - 0.5) ** 2 - (after + 0.5) ** 2) / (2 * self.length(a, b) * opponent_paths.UNIT_M)
                    self.assertLessEqual(braking, 4.0, "section %d-%d" % (a, b))
                    checked += 1
        self.assertGreater(checked, 8)


class TestTrackPaths(OpponentPaths, unittest.TestCase):
    nodes, sections = track.path_graph()
    roads = track.NET.roads
    fastest = track.MAIN_SPEED
    shortest, off_road = 3.3, track.ROAD_HALF_WIDTH * 0.5


class LakesidePaths(OpponentPaths, unittest.TestCase):
    nodes, sections = lakeside_paths.path_graph()
    roads = lakeside_paths.OPPONENT_WAYS
    fastest = lakeside_paths.SPEEDS["main"]
    shortest, off_road = 3.0, 0.45


if __name__ == "__main__":
    unittest.main()
