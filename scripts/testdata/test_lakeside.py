#!/usr/bin/env python3
"""Checks on the lakeside village track (lakeside/) and its committed assets.

Run with ``python3 scripts/testdata/test_lakeside.py``; ctest runs it as
``lakeside_track_tests``. It needs no game data, no build and no Blender: the
layout is checked as geometry, assets/tracks/lakeside is read back, and one
test class generates DATA/RACES/LAKEVIL and reads the race description.
"""
import math
import os
import re
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import datatree  # noqa: E402
from generators import races  # noqa: E402
from lakeside import assets, bridges, layout as L, paths, props, scatter, scene, write  # noqa: E402
from lakeside.constants import METRE, TRACK_NAME  # noqa: E402
from vehicles.handling import MEASURED  # noqa: E402
from vehicles.specs import LAKE_OPPONENTS, OPPONENTS, VEHICLE_SCALE, VEHICLES  # noqa: E402

# Fixed tables of the engine (LoadTrack's storage spaces, BRender's 16-bit
# vertex numbers) and what one column may cost collision tests.
MAX_STORED = 1000
MAX_VERTICES = 65535
MAX_COLUMN_FACES = 4000
# Draw calls if the whole map were in view. The software Vulkan driver of the
# CI machines runs out of memory maps near 4000, four passes over.
MAX_DRAWS = 2600


def road_gap(x, z, ways=None):
    """Distance from the nearest road's edge, negative on it."""
    return min(math.dist(w.point_at(w.closest_s(x, z)), (x, z)) - w.half for w in ways or L.WAYS)


def outline(building, steps=8):
    """Points along a building's walls."""
    c = L.footprint_corners(building)
    return [(p[0] + (q[0] - p[0]) * k / steps, p[1] + (q[1] - p[1]) * k / steps) for p, q in zip(c, c[1:] + c[:1]) for k in range(steps)]


class LayoutTests(unittest.TestCase):
    """Houses and trees keep off the roads and off each other."""

    def test_buildings_stand_clear_of_the_roads(self):
        for b in L.BUILDINGS:
            gap = min(road_gap(x, z) for x, z in outline(b))
            self.assertGreater(gap, 0.40, "%s at %.1f, %.1f" % b[:3])

    def test_buildings_do_not_overlap(self):
        walls = [outline(b) for b in L.BUILDINGS]
        for i, b in enumerate(L.BUILDINGS):
            for j in range(i + 1, len(L.BUILDINGS)):
                gap = min(L.footprint_distance(L.BUILDINGS[j], x, z) for x, z in walls[i])
                self.assertGreater(gap, 0.08, "%s and %s near %.1f, %.1f" % (b[0], L.BUILDINGS[j][0], b[1], b[2]))

    def test_buildings_stand_on_level_ground(self):
        """Their walls reach 1.2 m into the ground and no more (FOOTING). Uphill
        the ground may cover the plinth."""
        g = assets.ground()
        for b in L.BUILDINGS:
            floor = g.height(b[1], b[2])
            for x, z in outline(b, 4):
                self.assertGreater(g.height(x, z), floor - 1.0 * METRE, "%s at %.1f, %.1f" % b[:3])
                self.assertLess(g.height(x, z), floor + 1.4 * METRE, "%s at %.1f, %.1f" % b[:3])

    def test_footprints_match_the_models(self):
        """BUILDING_SIZE is what the models' walls really measure."""
        for name, (width, depth) in L.BUILDING_SIZE.items():
            walls = [p for p, _ in (c for tri in assets.read_model(name)[name] for c in tri)]
            wide = max(p[0] for p in walls) - min(p[0] for p in walls)
            deep = max(p[2] for p in walls) - min(p[2] for p in walls)
            self.assertLess(abs(wide - width), 0.2, name)
            self.assertLessEqual(depth - 0.2, deep, name)
            self.assertLess(deep, depth + 3.8, name)          # porches and awnings are extra

    def test_trees_keep_clear(self):
        solid, _ = scatter.grow()
        self.assertGreater(len(solid), 250)
        for model, x, _, z, _ in solid:
            self.assertGreater(road_gap(x, z), 0.30, "%s at %.1f, %.1f" % (model, x, z))
            self.assertGreater(min(L.footprint_distance(b, x, z) for b in L.BUILDINGS), 0.55, "%s at %.1f, %.1f" % (model, x, z))
            self.assertLess(L.ring(x, z), L.WALL_RING)


class RaceTests(unittest.TestCase):
    """Grid, gates and the opponents' ways."""

    def test_the_grid_is_on_the_village_street(self):
        (x, y, z), yaw = paths.start()
        self.assertLess(road_gap(x, z, [L.MAIN]), 0)
        self.assertTrue(L.STREET[0] < L.MAIN.closest_s(x, z) < L.STREET[1])
        self.assertLess(abs(y - assets.ground().height(x, z)), 0.1)
        tx, tz = L.MAIN.tangent_at(paths.START_S)
        a = math.radians(yaw)
        self.assertGreater(-math.sin(a) * tx - math.cos(a) * tz, 0.99)

    @staticmethod
    def grid_slots(cars):
        """(x, z) of the first places on the grid, as SetInitialPosition
        works them out from its start and direction."""
        (x, _, z), yaw = paths.start()
        c, s = math.cos(math.radians(yaw)), math.sin(math.radians(yaw))
        for i in range(cars):
            dx, dz = -(i % 2), (i % 2) * 0.4 + (i // 2) * 2.0
            yield x + dx * c + dz * s, z - dx * s + dz * c

    def test_every_grid_place_is_on_the_cobbles(self):
        """The player gets any of the places, so none may lie on the
        pavement or in a house front."""
        half = max(v["max"][0] for v in VEHICLES) * VEHICLE_SCALE
        for x, z in self.grid_slots(len(LAKE_OPPONENTS) + 1):
            self.assertLess(road_gap(x, z, [L.MAIN]) + half, L.STREET_HALF - L.ROAD_HALF)

    def test_named_opponents_have_a_start_point_each(self):
        """The engine puts opponents that RACES.TXT names on the network
        start points, and all of them on (0, 0, 0) when there are none."""
        starts = paths.network_starts()
        self.assertGreaterEqual(len(starts), len(LAKE_OPPONENTS))
        self.assertLessEqual(len(starts), 24)                  # tRace_info.net_starts
        length = max(v["max"][2] - v["min"][2] for v in VEHICLES) * VEHICLE_SCALE
        width = max(v["max"][0] - v["min"][0] for v in VEHICLES) * VEHICLE_SCALE
        taken = list(self.grid_slots(len(LAKE_OPPONENTS) + 1))
        for (x, y, z), yaw in starts:
            tx, tz = L.MAIN.tangent_at(L.MAIN.closest_s(x, z))
            self.assertGreater(-math.sin(math.radians(yaw)) * tx - math.cos(math.radians(yaw)) * tz, 0.99)
            self.assertLess(road_gap(x, z, [L.MAIN]) + width / 2, L.STREET_HALF - L.ROAD_HALF)
            self.assertLess(abs(y - assets.ground().height(x, z)), 0.1)
            for px, pz in taken:                               # beside or behind the others, never in them
                along, across = abs((px - x) * tx + (pz - z) * tz), abs((px - x) * tz - (pz - z) * tx)
                self.assertTrue(along > length or across > width, (x, z, px, pz))
            taken.append((x, z))

    def test_gates_span_the_road_in_driving_order(self):
        self.assertLessEqual(len(paths.GATES), 5)              # the engine's limit
        rest = [(s - paths.START_S) % L.MAIN.length for s in paths.GATES]
        self.assertEqual(rest, sorted(rest))
        for s, quad in zip(paths.GATES, paths.checkpoint_quads()):
            (lx, ly, lz), (_, top, _), _, (rx, ry, rz) = quad
            middle = ((lx + rx) / 2, (lz + rz) / 2)
            self.assertLess(math.dist(middle, L.MAIN.point_at(s)), 0.05)
            self.assertGreater(math.dist((lx, lz), (rx, rz)), 2 * L.ROAD_HALF + 1)
            self.assertLess(max(ly, ry), assets.ground().height(*middle))
            self.assertGreater(top, assets.ground().height(*middle) + 1)

    def test_the_plank_bridge_misses_no_gate(self):
        ends = [L.MAIN.closest_s(*L.BRIDGE.point_at(s)) for s in (0.0, L.BRIDGE.length)]
        self.assertFalse(any(ends[0] < s < ends[1] for s in paths.GATES), "a gate on the stretch that the bridge cuts off")

    def test_the_path_graph_is_joined_up(self):
        nodes, sections = paths.path_graph()
        reached, todo = {0}, [0]
        while todo:
            n = todo.pop()
            for a, b, _, _ in sections:
                for p, q in ((a, b), (b, a)):
                    if p == n and q not in reached:
                        reached.add(q)
                        todo.append(q)
        self.assertEqual(len(reached), len(nodes))
        for a, b, fast, half in sections:
            self.assertNotEqual(a, b)
            self.assertTrue(0 < fast <= 255)
            self.assertGreater(half, 0.5)

    def test_path_nodes_lie_on_the_road(self):
        g = assets.ground()
        for x, y, z in paths.path_graph()[0]:
            self.assertAlmostEqual(y, g.height(x, z), delta=0.05)

    def test_opponents_keep_to_wide_ways(self):
        """They turn off at random where ways meet. In the cross lanes they
        got stuck between the houses, and the plank bridge threw them into
        the lake. Every way of theirs is wider than the fire engine by half
        a car on each side."""
        nodes, sections = paths.path_graph()
        widest = max(v["max"][0] for v in VEHICLES) * VEHICLE_SCALE
        self.assertGreater(min(half for _, _, _, half in sections), widest * 1.5)
        for way in (L.BRIDGE, *L.CROSS_LANES):
            x, z = way.point_at(way.length / 2)
            self.assertGreater(min(math.dist((x, z), (n[0], n[2])) for n in nodes), 1.5, way.name)

    def test_opponents_find_every_node(self):
        """A car reaches the next section only within a third of the shorter
        section from the node between them. Sections of 2 to 3 units, as they
        were, lost many a car that another one pushed: it left the road."""
        nodes, sections = paths.path_graph()
        flat = [(x, z) for x, _, z in nodes]
        lengths = sorted(math.dist(flat[a], flat[b]) for a, b, _, _ in sections)
        self.assertGreater(lengths[0], 3.0)
        self.assertGreater(lengths[len(lengths) // 10], 4.4)
        self.assertLess(lengths[-1], 12.5)
        for a, b, _, half in sections:
            for i in range(21):
                x, z = (p + (q - p) * i / 20 for p, q in zip(flat[a], flat[b]))
                off = min(math.dist(w.point_at(w.closest_s(x, z)), (x, z)) for w in paths.OPPONENT_WAYS)
                self.assertLess(off, 0.45, "section %d-%d leaves the road" % (a, b))

    def test_opponents_slow_down_for_bends(self):
        """The limits are in metres a second: 190 was none at all."""
        nodes, sections = paths.path_graph()
        slowest = min(v["lat_g"] for v in MEASURED.values())
        for a, b, speed, _ in sections:
            self.assertTrue(10 <= speed <= 45, speed)
        self.assertLess(paths.BEND_G, slowest)
        self.assertGreater(sum(speed < 30 for _, _, speed, _ in sections), 15)

    def test_the_deck_is_drivable(self):
        """Above water and land, without steps, and flush at both ends."""
        g = assets.ground()
        s, last = paths.DECK[0], None
        while s <= paths.DECK[1]:
            y = paths.deck_height(s)
            self.assertGreater(y, g.height(*L.BRIDGE.point_at(s)) - 0.001)
            if last is not None:
                self.assertLess(abs(y - last) / 0.1, 0.35, "slope at %.1f" % s)
            last = y
            s += 0.1
        for s in paths.DECK:
            self.assertLess(abs(paths.deck_height(s) - g.height(*L.BRIDGE.point_at(s))), 0.02)


class AssetTests(unittest.TestCase):
    """What Blender wrote is complete and fits the engine."""

    def test_textures(self):
        folder = os.path.join(assets.ASSETS, "textures")
        for f in sorted(os.listdir(folder)):
            width, height, pal, pixels = assets.read_png(os.path.join(folder, f))
            # Tiled pictures repeat: their sides are powers of two.
            for side in (width, height) if pal[-1][3] == 255 else (width,):
                self.assertEqual(side & (side - 1), 0, f)
            self.assertEqual(len(pixels), width * height, f)
            self.assertLessEqual(len(pal), 256, f)
            # A hole in a leaf texture is entirely clear, a leaf entirely solid.
            self.assertTrue({p[3] for p in pal} <= {0, 255}, f)
            self.assertLessEqual(len(f) - 4, 12, f)

    def test_models_use_stored_textures(self):
        for name in assets.model_names():
            for texture, tris in assets.read_model(name).items():
                self.assertTrue(os.path.exists(assets.texture_path(texture)), "%s uses %s" % (name, texture))
                self.assertTrue(tris, name)

    def test_every_model_is_used(self):
        """Nothing in the folder is left over from an earlier design."""
        solid, soft = scatter.grow()
        placed = {p[0] for p in solid + soft + props.standing(assets.ground())}
        placed |= {props.DOUBLES[m][0] for m in placed if m in props.DOUBLES}
        self.assertEqual(sorted(set(assets.model_names()) - placed), [])

    def test_the_repository_stays_small(self):
        total = sum(os.path.getsize(os.path.join(d, f)) for d, _, files in os.walk(assets.ASSETS) for f in files)
        self.assertLess(total, 16e6)


class SceneTests(unittest.TestCase):
    """The assembled columns."""

    @classmethod
    def setUpClass(cls):
        cls.cols, cls.used = scene.build()

    def test_ground_stays_inside_its_column(self):
        """A car is tested against the columns it touches: a face that sticks
        out of its own would let it through (the mesh's corners are snapped to
        0.02)."""
        size = 2 * L.GROUND_HALF / L.COLUMNS
        for (cx, cz), groups in self.cols.ground.items():
            x0, z0 = cx * size - L.GROUND_HALF, cz * size - L.GROUND_HALF
            for texture, tris in groups.items():
                for tri in tris:
                    for (x, _, z), _ in tri:
                        self.assertTrue(x0 - 0.03 <= x <= x0 + size + 0.03 and z0 - 0.03 <= z <= z0 + size + 0.03,
                                        "%s at %.2f, %.2f in column %d %d" % (texture, x, z, cx, cz))

    def test_cutting_keeps_the_area_and_the_side(self):
        tri = (((0.0, 0.0, 0.0), (0.0, 0.0)), ((30.0, 0.0, 0.0), (1.0, 0.0)), ((0.0, 0.0, -30.0), (0.0, 1.0)))
        parts = scene.cut(tri)
        self.assertGreater(len(parts), 6)

        def up(t):
            (ax, _, az), (bx, _, bz), (cx, _, cz) = (p for p, _ in t)
            return (bz - az) * (cx - ax) - (bx - ax) * (cz - az)
        self.assertTrue(all(up(t) > 0 for t in parts))
        self.assertAlmostEqual(sum(up(t) for t in parts), up(tri), places=6)
        for t in parts:
            for (x, _, z), (u, v) in t:
                self.assertAlmostEqual(u, x / 30, places=6)
                self.assertAlmostEqual(v, -z / 30, places=6)

    def test_budgets(self):
        self.assertEqual(len(self.cols.ground), L.COLUMNS ** 2)
        self.assertLess(max(sum(map(len, g.values())) for g in self.cols.ground.values()), MAX_COLUMN_FACES)
        layers = (self.cols.ground, self.cols.soft, self.cols.mirror, self.cols.water)
        for layer in layers:
            self.assertLess(max(3 * sum(map(len, g.values())) for g in layer.values()), MAX_VERTICES)
        children = [c for group in self.cols.children.values() for c in group]
        materials = {n: len(scene.model_mesh(n).materials) for n in self.used}
        draws = sum(len(g) for layer in layers for g in layer.values())
        draws += sum(materials[c["model"][2:].replace(".DAT", "")] for c in children)
        self.assertLess(draws, MAX_DRAWS)
        self.assertLess(sum(map(len, layers)) + len(self.used), MAX_STORED)

    def test_only_the_land_above_water_is_mirrored(self):
        for groups in self.cols.mirror.values():
            for tris in groups.values():
                self.assertTrue(all(p[1] >= 0 for tri in tris for p, _ in tri))
        self.assertTrue(all(scene.mirrored(t).startswith(">") for t in ("ROAD", "TILES")), "a solid reflection")

    def test_non_cars_are_numbered_in_order(self):
        """FindNonCarsCB files them by the number in their name."""
        names = [c["name"] for group in self.cols.children.values() for c in group if re.match(r"&\d\dx", c["name"])]
        self.assertEqual(sorted(int(n[4:8]) for n in names), list(range(self.cols.non_cars)))
        known = {how["index"] for how in props.NON_CARS.values()}
        self.assertEqual({int(n[1:3]) for n in names} - known, set())

    def test_the_railing_guards_the_deep_water(self):
        rails = bridges.railing()
        self.assertGreater(len(rails), 40)
        g = assets.ground()
        for _, x, y, z, _ in rails:
            self.assertLess(g.height(x, z), y)
            self.assertLess(road_gap(x, z, [L.BRIDGE]), 0.05)


class GeneratedFilesTests(unittest.TestCase):
    """DATA/RACES/LAKEVIL as the game reads it."""

    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory()
        tree = datatree.DataTree(cls.tmp.name)
        write.gen_lakeside(tree)
        races.gen_races(tree)
        cls.data = os.path.join(cls.tmp.name, "DATA")
        cls.dir = os.path.join(cls.data, "RACES", TRACK_NAME)
        with open(os.path.join(cls.dir, TRACK_NAME + ".TXT"), encoding="latin-1") as f:
            cls.lines = [re.split(r"\s*//", ln.rstrip("\n"))[0] for ln in f]

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def test_smashables_have_models_and_shards(self):
        with open(os.path.join(self.dir, TRACK_NAME + ".DAT"), "rb") as f:
            models = f.read()
        with open(os.path.join(self.dir, TRACK_NAME + ".MAT"), "rb") as f:
            materials = f.read()
        for model, how in props.SMASHABLES.items():
            self.assertIn("LV%s.DAT" % model, self.lines)
            self.assertIn(b"LV%s.DAT\0" % model.encode(), models)
            self.assertIn(scene.material(how["shard"]).encode() + b"\0", materials)

    def test_the_villagers_race_from_their_start_points(self):
        """RACES.TXT names them one by one, and the track file has the start
        points that the engine then looks for."""
        with open(os.path.join(self.data, "RACES.TXT"), encoding="latin-1") as f:
            lines = [re.split(r"\s*//", ln.rstrip("\n"))[0] for ln in f]
        at = lines.index(TRACK_NAME + ".TXT") + 2
        count = len(LAKE_OPPONENTS)
        self.assertEqual(lines[at:at + 2 + count], [str(k) for k in (count, count, *LAKE_OPPONENTS)])
        self.assertEqual(OPPONENTS[LAKE_OPPONENTS[-1]][0], "The Farmer")
        starts = paths.network_starts()
        first = self.lines.index("%.3f,%.3f,%.3f" % starts[0][0])
        self.assertEqual(self.lines[first - 1], str(len(starts)))
        self.assertEqual(self.lines[first + 1:first + 3], [str(starts[0][1]), "%.3f,%.3f,%.3f" % starts[1][0]])

    def test_non_car_files(self):
        for model, how in props.NON_CARS.items():
            name = "LV%s.TXT" % model
            self.assertIn(name, self.lines)
            with open(os.path.join(self.data, "NONCARS", name)) as f:
                lines = f.read().splitlines()
            self.assertEqual(lines[1].split()[0], str(how["index"]))

    def test_every_texture_is_written_for_both_depths(self):
        with open(os.path.join(self.dir, TRACK_NAME + ".MAT"), "rb") as f:
            maps = set(re.findall(rb"(?:LV|MV)[A-Z0-9]+(?=\0)", f.read()))
        self.assertGreater(len(maps), 100)
        self.assertLess(len(maps), MAX_STORED)
        for depth in ("PIX8", "PIX16"):
            stored = set(os.listdir(os.path.join(self.dir, depth)))
            missing = {m.decode() for m in maps if datatree.image_stem(m.decode()) + ".PIX" not in stored}
            # A mirrored lake bed is never drawn, and names no picture.
            self.assertEqual(missing - {"MVBED"}, set())

    def test_the_race_list_names_the_track(self):
        with open(os.path.join(self.data, "RACES.TXT")) as f:
            text = f.read()
        self.assertIn("Lakeside Village\n%s.TXT" % TRACK_NAME, text)

    def test_the_file_ends_with_its_own_name(self):
        """LoadTrack's last line."""
        self.assertEqual([ln for ln in self.lines if ln][-1], TRACK_NAME + ".TXT")


if __name__ == "__main__":
    unittest.main()
