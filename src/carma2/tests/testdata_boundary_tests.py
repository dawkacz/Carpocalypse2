"""Regression tests for the synthetic test map's perimeter blockers (scripts/testdata/make_boot_data.py).

Runs under ctest (testdata_boundary_tests) with plain Python 3: no game data, no compiler, no window.

What they pin down:
  * The cliff ring is gap-free: every point on the ring 29 units from the centre (inside the wall band,
    past the woods) lies inside a cliff box, at every height from the ground up to the wall's top. Any
    path from the arena to the ground's edge crosses that ring, so a car cannot leave the map.
  * The wall reaches past the ground's edge, rises from the ground, and is tall enough for a crash.
  * Wall pieces are small (the renderer drops huge polygons) and mountains stand on the wall.
  * Gameplay stays inside the cliff: the start grid, opponent path, checkpoint gates, props, shops and barns.
    The five road gates stay across the road (the cliff stops off-map bypasses). Hills fade to y = 0 before
    the woods, so the wall still rises from the ground; the racing line itself is not flat. The infield
    shortcut dips under the river; that bed stays inside the same height cap and the cliff ring stays at y = 0.
  * Pines never overlap a house, tree, shop or barn, and the woods/rock tiles are not ped spawn tiles.
  * Everything fits on the minimap image, so the player's map position is never off the image.
"""
import math
import os
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.path.insert(0, os.path.join(REPO, "scripts", "testdata"))
import make_boot_data as m  # noqa: E402
import track  # noqa: E402


def ring_distance(x, z):
    return max(abs(x), abs(z))


def material_boxes(mesh, material):
    """Axis-aligned bounds of each connected piece of ``mesh`` using ``material``: (min, max) corners.

    Mesh.convex gives every part its own vertices, so connected components over shared vertex indices are
    exactly the parts (boxes, pyramids)."""
    index = mesh.materials.index(material) + 1
    parent = {}

    def find(a):
        while parent.setdefault(a, a) != a:
            parent[a] = parent[parent[a]]
            a = parent[a]
        return a

    for face, mat in zip(mesh.faces, mesh.face_materials):
        if mat == index:
            for v in face[1:]:
                parent[find(v)] = find(face[0])
    groups = {}
    for v in list(parent):
        groups.setdefault(find(v), []).append(mesh.vertices[v])
    return [(tuple(min(p[k] for p in pts) for k in range(3)), tuple(max(p[k] for p in pts) for k in range(3)))
            for pts in groups.values()]


class PerimeterWall(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.mesh = m.track_mesh()
        cls.walls = material_boxes(cls.mesh, "CLIFF.MAT")

    def inside_wall(self, x, y, z):
        eps = 1e-6
        return any(lo[0] - eps <= x <= hi[0] + eps and lo[1] - eps <= y <= hi[1] + eps
                   and lo[2] - eps <= z <= hi[2] + eps for lo, hi in self.walls)

    def test_ring_is_closed_at_every_height(self):
        """No gap in the cliff: the ring in the middle of the wall band is solid from the ground to the top."""
        r = (m.WALL_INNER + m.TRACK_HALF) / 2
        steps = int(2 * r / 0.05)
        for k in range(steps + 1):
            a = -r + 2 * r * k / steps
            for x, z in ((a, -r), (a, r), (-r, a), (r, a)):
                for y in (0.0, 0.3, 0.75, 1.2, m.WALL_HEIGHT):
                    self.assertTrue(self.inside_wall(x, y, z), "gap in the cliff at (%.2f, %.2f, %.2f)" % (x, y, z))

    def test_wall_covers_the_whole_band_between_inner_face_and_ground_edge(self):
        """The cliff is thick: every ground point past WALL_INNER is under the wall."""
        for ix in range(-int(m.TRACK_HALF * 4), int(m.TRACK_HALF * 4) + 1):
            for iz in range(-int(m.TRACK_HALF * 4), int(m.TRACK_HALF * 4) + 1):
                x, z = ix / 4, iz / 4
                if m.WALL_INNER + 0.01 < ring_distance(x, z) < m.TRACK_HALF:
                    self.assertTrue(self.inside_wall(x, 0.5, z), "ground at (%.2f, %.2f) is not walled" % (x, z))

    def test_wall_rises_from_the_ground_and_is_tall(self):
        for lo, hi in self.walls:
            self.assertEqual(lo[1], 0.0, "cliff box must start on the ground")
            self.assertAlmostEqual(hi[1], m.WALL_HEIGHT)
        # Hills stay under half a unit. A wall of 1.5 still clears a jump off them.
        self.assertGreaterEqual(m.WALL_HEIGHT, 1.0)

    def test_wall_extends_past_the_ground_edge(self):
        self.assertGreater(m.WALL_OUTER, m.TRACK_HALF)
        top = max(ring_distance(x, z) for lo, hi in self.walls for x, z in ((lo[0], lo[2]), (hi[0], hi[2])))
        self.assertAlmostEqual(top, m.WALL_OUTER)

    def test_wall_pieces_are_small(self):
        for lo, hi in self.walls:
            size = sorted((hi[0] - lo[0], hi[2] - lo[2]))
            self.assertLessEqual(size[0], m.WALL_SEGMENT + 1e-6, "length along the side")
            self.assertAlmostEqual(size[1], m.WALL_OUTER - m.WALL_INNER, msg="thickness")

    def test_woods_ground_is_flush_with_the_wall_foot(self):
        """Forest and rock tiles meet the cliff at y = 0, so a valley cannot run under it."""
        import geom
        wanted = {self.mesh.materials.index(name) + 1 for name in ("FOREST.MAT", "ROCKGND.MAT")}
        seen = 0
        for face, mat in zip(self.mesh.faces, self.mesh.face_materials):
            if mat not in wanted:
                continue
            vs = [self.mesh.vertices[i] for i in face]
            if min(ring_distance(v[0], v[2]) for v in vs) < m.WOODS_INNER:
                continue
            seen += 1
            for v in vs:
                self.assertEqual(v[1], 0.0, "ground under the woods is not flush with the cliff")
                self.assertEqual(geom.height_at(v[0], v[2]), 0.0)
        self.assertGreater(seen, 10)

    def test_mountains_stand_on_the_wall_inside_the_band(self):
        rock = material_boxes(self.mesh, "ROCK.MAT")
        snow = material_boxes(self.mesh, "SNOW.MAT")
        self.assertGreaterEqual(len(rock), 4 * 13)
        self.assertEqual(len(rock), len(snow), "every peak has a snow cap")
        for lo, hi in rock:
            self.assertAlmostEqual(lo[1], m.WALL_HEIGHT)
            self.assertGreater(hi[1], m.WALL_HEIGHT + 0.5)
            self.assertGreaterEqual(min(ring_distance(x, z) for x in (lo[0], hi[0]) for z in (lo[2], hi[2])),
                                    m.WALL_INNER - 1e-6 - 2.0, "peak base stays near the wall")
        extent = max(max(abs(p[0]), abs(p[2])) for p in self.mesh.vertices)
        self.assertLessEqual(extent, m.WALL_OUTER + 1e-6)

    def test_everything_fits_the_minimap_image(self):
        extent = max(max(abs(p[0]), abs(p[2])) for p in self.mesh.vertices)
        self.assertLessEqual(extent * m.MAP_SCALE, min(m.MAP_W, m.MAP_H) / 2)

    def test_faces_wound_consistently(self):
        """Every face index is valid and no face is degenerate (the engine's face tests divide by area)."""
        n = len(self.mesh.vertices)
        for a, b, c in self.mesh.faces:
            self.assertTrue(0 <= a < n and 0 <= b < n and 0 <= c < n)
            pa, pb, pc = (self.mesh.vertices[i] for i in (a, b, c))
            u = [pb[k] - pa[k] for k in range(3)]
            w = [pc[k] - pa[k] for k in range(3)]
            cross = (u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0])
            self.assertGreater(math.sqrt(sum(c * c for c in cross)), 1e-9)


class Woods(unittest.TestCase):
    def test_ring_points_are_unique_and_on_the_ring(self):
        pts = m.ring_points(27.0, 0.9, 0.45)
        self.assertEqual(len(set((round(x, 6), round(z, 6)) for x, z in pts)), len(pts))
        for x, z in pts:
            self.assertAlmostEqual(ring_distance(x, z), 27.0)

    def test_pines_stay_between_arena_and_wall_and_clear_of_scenery(self):
        pines = m.perimeter_pines()
        self.assertGreater(len(pines), 300)
        for x, z in pines:
            self.assertGreaterEqual(ring_distance(x, z), m.WOODS_INNER - 0.5)
            self.assertLess(ring_distance(x, z), m.WALL_INNER)
            for hx, hz, _ in m.TRACK_HOUSES:
                self.assertFalse(abs(x - hx) < 1.0 and abs(z - hz) < 1.0, "pine inside a house")
            for tx, tz in m.TRACK_TREES:
                self.assertFalse(abs(x - tx) < 0.3 and abs(z - tz) < 0.3, "pine inside a tree")

    def test_woods_leave_no_straight_gap_for_a_car(self):
        """A car-wide corridor driven straight out through the woods always meets a pine.

        Each pine is 0.6 wide at the foot and a car about 0.32 wide, so a pine blocks any corridor whose
        centre is within 0.46 of it along the side. Stretches beside a house or shed are exempt: pines
        are left out there and the building itself, then the cliff, fill the space."""
        reach = 0.3 + 0.16
        # (does the point belong to this side, its coordinate along the side) for south, east, north, west.
        sides = [(lambda x, z: z < 0 and abs(z) >= abs(x), lambda x, z: x),
                 (lambda x, z: x > 0 and abs(x) >= abs(z), lambda x, z: z),
                 (lambda x, z: z > 0 and abs(z) >= abs(x), lambda x, z: x),
                 (lambda x, z: x < 0 and abs(x) >= abs(z), lambda x, z: z)]
        pines = m.perimeter_pines()
        sheds = list(m.TRACK_SHOPS) + list(m.TRACK_BARNS)
        for on_side, along in sides:
            pine_u = [along(x, z) for x, z in pines if on_side(x, z)]
            clear_u = ([along(hx, hz) for hx, hz, _ in m.TRACK_HOUSES
                        if on_side(hx, hz) and ring_distance(hx, hz) > m.WOODS_INNER - 2]
                       + [along(sx, sz) for sx, sz in sheds
                          if on_side(sx, sz) and ring_distance(sx, sz) > m.WOODS_INNER - 2])
            for k in range(-int(m.WOODS_INNER / 0.02), int(m.WOODS_INNER / 0.02) + 1):
                u = k * 0.02
                if any(abs(u - c) < m.PINE_HOUSE_CLEARANCE + reach for c in clear_u):
                    continue
                self.assertTrue(any(abs(u - a) < reach for a in pine_u), "gap in the woods at %.2f" % u)


class GameplayStaysInside(unittest.TestCase):
    def test_start_path_and_pickups_are_inside_the_woods(self):
        """Racing content stays inside the cliff; most of it is also inside the woods.

        Shops on the richer track sit at ring ~26.8, so their footprints reach into the woods band;
        they must still clear WALL_INNER so the cliff, not the shed, is the hard edge."""
        inner = m.WOODS_INNER - 0.5
        self.assertLess(ring_distance(m.TRACK_START[0], m.TRACK_START[2]), inner)
        import geom
        path_nodes, _ = track.path_graph()
        for x, y, z in path_nodes:
            self.assertLess(ring_distance(x, z), inner)
            self.assertAlmostEqual(y, geom.height_at(x, z), places=5)
            self.assertLess(abs(y), 0.55)
        shed_spots = set(m.TRACK_SHOPS + m.TRACK_BARNS)
        for _, _, x, z in m.TRACK_COLLECTIBLES:
            # Toolboxes on shops/barns sit with those sheds in the woods band.
            limit = m.WALL_INNER if (x, z) in shed_spots else inner
            self.assertLess(ring_distance(x, z), limit)
        for x, z in m.TRACK_SHOPS + m.TRACK_BARNS:
            self.assertLess(ring_distance(x, z) + m.SHED_HALF + 0.05, m.WALL_INNER)
        for _, x, z in m.TRACK_NON_CARS:
            self.assertLess(ring_distance(x, z), m.WALL_INNER)

    def test_ground_materials_by_band(self):
        h = m.TRACK_HALF
        self.assertEqual(m.track_ground_material(28.5, 0.5, int((28.5 + h) * 2), int((0.5 + h) * 2)), "ROCKGND.MAT")
        self.assertEqual(m.track_ground_material(0.5, -29.5, int((0.5 + h) * 2), int((-29.5 + h) * 2)), "ROCKGND.MAT")
        self.assertEqual(m.track_ground_material(27.5, 3.5, int((27.5 + h) * 2), int((3.5 + h) * 2)), "FOREST.MAT")
        self.assertIn(m.track_ground_material(5.5, 5.5, int((5.5 + h) * 2), int((5.5 + h) * 2)),
                      ("GRASS.MAT", "GRASS2.MAT"))
        # Start straight of the v2 track (centre line x = -22).
        self.assertEqual(m.track_ground_material(-22.0, 8.0, int((-22.0 + h) * 2), int((8.0 + h) * 2)), "ROAD.MAT")

    def test_peds_only_spawn_on_open_grass(self):
        """Peds spawn on GRASS2.MAT: no tile in the woods or under the mountains may be one."""
        h, n = m.TRACK_HALF, m.TRACK_TILES
        step = 2 * h / n
        for j in range(n):
            for i in range(n):
                x, z = -h + step * (i + 0.5), -h + step * (j + 0.5)
                if ring_distance(x, z) >= m.WOODS_INNER:
                    self.assertNotEqual(m.track_ground_material(x, z, i, j), "GRASS2.MAT")

    def test_checkpoint_gates_stay_inside_the_woods(self):
        """The five road gates from track.py stay inside the woods; the cliff blocks off-map bypasses."""
        lines = []

        class Capture:
            def text(self, rel, lines_):
                if rel.endswith("/TESTTRK.TXT"):
                    lines.extend(lines_)

            def binary(self, rel, data):
                pass

            def image(self, *args, **kwargs):
                pass

        m.gen_track(Capture())
        quads = [l.split("\t")[0] for l in lines if "quad point" in l]
        # Five gates, four corners each: foot, top, top, foot.
        self.assertEqual(len(quads), 20)
        import geom
        for g in range(5):
            pts = [tuple(float(p) for p in quads[g * 4 + k].split(",")) for k in range(4)]
            for foot, top in ((pts[0], pts[1]), (pts[3], pts[2])):
                self.assertLess(ring_distance(foot[0], foot[2]), m.WOODS_INNER)
                # Written to 3 decimals.
                self.assertAlmostEqual(foot[1], geom.height_at(foot[0], foot[2]), delta=0.001)
                self.assertAlmostEqual(top[1] - foot[1], track.GATE_HEIGHT, delta=0.001)

    def test_materials_exist_for_every_perimeter_part(self):
        names = {mat["name"] for mat in m.track_materials()}
        for needed in ("CLIFF.MAT", "ROCK.MAT", "SNOW.MAT", "PINE.MAT", "FOREST.MAT", "ROCKGND.MAT"):
            self.assertIn(needed, names)
        for mat in m.track_materials():
            if mat["name"] in ("FOREST.MAT", "ROCKGND.MAT"):
                self.assertEqual(mat["flags"], 0, "ground is unlit flat colour")

    def test_racing_line_is_not_flat(self):
        """The cliff contract still holds once the arena itself has hills."""
        import geom
        ys = [geom.height_at(*track.MAIN.point_at(s)) for s in (30.0, 70.0, 105.0, 140.0)]
        self.assertGreater(max(ys) - min(ys), 0.2)
        self.assertTrue(all(abs(y) < 0.55 for y in ys))


if __name__ == "__main__":
    unittest.main()
