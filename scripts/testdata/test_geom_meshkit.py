#!/usr/bin/env python3
"""Unit tests for geom.py and meshkit.py (no game data required)."""

import math
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import geom  # noqa: E402
import meshkit  # noqa: E402
import track  # noqa: E402


class SeededRngTests(unittest.TestCase):
    def test_reproducible_random_stream(self):
        a = [geom.seeded_rng(42).random() for _ in range(5)]
        b = [geom.seeded_rng(42).random() for _ in range(5)]
        self.assertEqual(a, b)


class HeightAtTests(unittest.TestCase):
    def tearDown(self):
        # Importing track installs the terrain. Put it back so a later module
        # in the same process (unittest discover) still sees the hills.
        import track.elevation as elevation
        elevation.install()

    def test_reset_is_flat(self):
        """``set_height_fn(None)`` is the flat plane, whatever track installed."""
        geom.set_height_fn(None)
        self.assertEqual(geom.height_at(3.5, -2.0), 0.0)

    def test_custom_height_fn(self):
        geom.set_height_fn(lambda x, z: 0.1 * x + 0.05 * z)
        self.assertAlmostEqual(geom.height_at(2.0, 4.0), 0.4)


class SampleArcRoadTests(unittest.TestCase):
    def test_matches_road_points(self):
        samples = geom.sample_arc_road(track.MAIN, spacing=None)
        self.assertEqual(len(samples), len(track.MAIN.points))
        for (x, z, s, tx, tz), (rx, rz), rs in zip(samples, track.MAIN.points, track.MAIN.s):
            self.assertAlmostEqual(x, rx)
            self.assertAlmostEqual(z, rz)
            self.assertAlmostEqual(s, rs)
            self.assertAlmostEqual(math.hypot(tx, tz), 1.0, places=5)


class FilletPolylineTests(unittest.TestCase):
    def test_matches_main_loop_sampling(self):
        pts = geom.fillet_polyline(track.MAIN.vertices, closed=True, spacing=track.SAMPLE_SPACING)
        self.assertGreaterEqual(len(pts), len(track.MAIN.points) - 2)


class LoftStripTests(unittest.TestCase):
    def test_straight_strip_width(self):
        centre = [(0.0, 0.0), (0.0, 4.0)]
        mesh = meshkit.loft_strip(centre, 1.0, 1.0, "TEST.MAT")
        xs = [v[0] for v in mesh.vertices]
        self.assertAlmostEqual(min(xs), -1.0, places=3)
        self.assertAlmostEqual(max(xs), 1.0, places=3)
        self.assertGreater(len(mesh.faces), 0)


class PanelBoxTests(unittest.TestCase):
    def test_hinge_indices_on_minus_x_face(self):
        mesh, (h0, h1, h2) = meshkit.panel_box((-0.1, 0.0, -0.2), (0.1, 0.2, 0.2), "P.MAT", "-x")
        self.assertEqual(len({h0, h1, h2}), 3)
        x0 = mesh.vertices[h0][0]
        for i in (h0, h1, h2):
            self.assertAlmostEqual(mesh.vertices[i][0], x0)

    def test_indices_match_box_vertex_order(self):
        mesh, hinges = meshkit.panel_box((0.0, 0.0, 0.0), (1.0, 1.0, 1.0), "P.MAT", "-z")
        self.assertEqual(hinges, meshkit._BOX_HINGES["-z"])

    def test_horizontal_hinges_run_along_x(self):
        """Bonnet and tailgate edges are an X axis with a third point off that line."""
        for edge in ("x-z", "x+z", "x-y", "x+y"):
            mesh, (h0, h1, h2) = meshkit.panel_box((0.0, 0.0, 0.0), (2.0, 1.0, 3.0), "P.MAT", edge)
            a, b, c = (mesh.vertices[i] for i in (h0, h1, h2))
            self.assertAlmostEqual(b[0] - a[0], 2.0)
            self.assertAlmostEqual(b[1], a[1])
            self.assertAlmostEqual(b[2], a[2])
            self.assertGreater(abs(c[1] - a[1]) + abs(c[2] - a[2]), 0.5)
            self.assertEqual(len({h0, h1, h2}), 3)


class LoftRoadTests(unittest.TestCase):
    def test_loft_road_edges_builds_mesh(self):
        mesh = meshkit.loft_road_edges(track.BYPASS, 1.0, "ROAD.MAT", spacing=2.0)
        self.assertGreater(len(mesh.vertices), 4)


class ExtrudeRingTests(unittest.TestCase):
    def test_extrude_quad_ring_has_side_faces(self):
        ring = [(0.0, 0.0), (1.0, 0.0), (1.0, 1.0)]
        mesh = meshkit.extrude_quad_ring(ring, 0.0, 0.5, "KERB.MAT")
        self.assertEqual(len(mesh.vertices), 12)


if __name__ == "__main__":
    unittest.main()