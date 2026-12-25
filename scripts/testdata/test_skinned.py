#!/usr/bin/env python3
"""Checks on the realistic vehicles (vehicles/skinned.py) and their assets.

    python3 scripts/testdata/test_skinned.py

ctest runs it as ``vehicle_skin_tests``. It needs no Blender and no game: the
committed files of assets/vehicles/<skin> are read back as the generator does
and held to what the engine asks of a car: the crush code's vertex limit, the
collision box, hinges that swing the right way, wheels where the car file puts
them, and pictures of the right size.
"""
import math
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from datatree import DataTree  # noqa: E402
from lakeside.assets import read_png  # noqa: E402
from test_lorry_cargo import _parse_wam  # noqa: E402
from vehicles import skinned  # noqa: E402
from vehicles.body_asset import MAX_CRUSH_VERTICES, VERTEX_BUDGET, WORLD_SCALE  # noqa: E402
from vehicles.carfile import car_text, gen_car  # noqa: E402
from vehicles.crush import crush_text  # noqa: E402
from vehicles.images import GRID_NAME_MAX, GRID_PORTRAITS  # noqa: E402
from vehicles.lod import lod_and_shell_meshes, lod_model_name  # noqa: E402
from vehicles.mesh import vehicle_mesh  # noqa: E402
from vehicles.parts import vehicle_parts  # noqa: E402
from vehicles.specs import LAKE_OPPONENTS, OPPONENTS, VEHICLES, game_spec, vehicle_colours  # noqa: E402
from vehicles.wheels import vehicle_wheels  # noqa: E402

SKINNED = [spec for spec in VEHICLES if "skin" in spec]
# How far mirrors, lamps and aerials may stick out of the collision box, in
# design units (gen_car's own limit).
SLACK = 0.035
TAIL_PICTURES = ("tail_off", "tail_brk", "tail_rev", "tail_both")


def triangles(mesh):
    """The corners of every face of a ``brfile.Mesh``."""
    return [tuple(mesh.vertices[k] for k in face[:3]) for face in mesh.faces]


def normal(a, b, c):
    """Cross product of two sides: the face's direction, twice its area long."""
    u, w = [b[k] - a[k] for k in range(3)], [c[k] - a[k] for k in range(3)]
    return u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0]


class SkinnedVehicleTests(unittest.TestCase):
    def test_six_vehicles_with_all_their_files(self):
        self.assertEqual([s["name"] for s in SKINNED], ["ESTATE", "MICRO", "CAMPER", "ROADSTER", "FIRETRK", "TRACTOR"])
        for spec in SKINNED:
            for name in [spec["skin"] + ".obj", spec["skin"] + ".png", "skin.png", "menu.png"] + [p + ".png" for p in TAIL_PICTURES]:
                self.assertGreater(os.path.getsize(skinned.asset(spec["skin"], name)), 500, (spec["skin"], name))

    def test_each_is_raced_by_a_villager(self):
        """The opponents of the lakeside race drive these six, one each."""
        self.assertEqual([OPPONENTS[k][3] for k in LAKE_OPPONENTS], [s["name"] + ".TXT" for s in SKINNED])
        names = [o[0] for o in OPPONENTS]
        self.assertEqual(len(set(names)), len(names))

    def test_names_fit_the_engines_buffers(self):
        """actor_name[16] in the crush data; the driver pictures' names, made
        of the car's and up to three letters, end up in char[14] (8.3)."""
        for spec in SKINNED:
            self.assertLessEqual(max(len(spec["name"] + w) for w in GRID_PORTRAITS), GRID_NAME_MAX)
            for ident in vehicle_parts(spec):
                self.assertLessEqual(len(ident), 15, ident)

    def test_vertex_counts_fit_the_crush_limit(self):
        """crush.c aborts above 0x400 vertices. The far mesh is a small part
        of the near one."""
        for spec in SKINNED:
            body = vehicle_mesh(spec)
            self.assertLessEqual(len(body.vertices), VERTEX_BUDGET, spec["name"])
            for ident, mesh in {**vehicle_parts(spec), **vehicle_wheels(spec)}.items():
                self.assertLessEqual(len(mesh.vertices), MAX_CRUSH_VERTICES, (spec["name"], ident))

    def test_shell_is_the_whole_vehicle_without_its_wheels(self):
        """The engine draws SHELL in place of the parts until the first dent."""
        for spec in SKINNED:
            whole = [vehicle_mesh(spec), *vehicle_parts(spec).values()]
            meshes = lod_and_shell_meshes(spec)
            self.assertEqual(sorted(meshes), sorted([lod_model_name(spec), "SHELL"]))
            self.assertEqual(len(meshes["SHELL"].vertices), sum(len(m.vertices) for m in whole))
            self.assertEqual(len(meshes["SHELL"].faces), sum(len(m.faces) for m in whole))
            near = len(meshes["SHELL"].faces) + sum(len(m.faces) for m in vehicle_wheels(spec).values())
            self.assertLess(len(meshes[lod_model_name(spec)].faces), near / 2, spec["name"])

    def test_stays_in_the_box_and_above_the_ground(self):
        for spec in SKINNED:
            for name, mesh in {"SHELL": skinned.shell_mesh(spec), "far": skinned.far_mesh(spec), **vehicle_wheels(spec)}.items():
                for p in mesh.vertices:
                    self.assertGreaterEqual(p[1], 0.0, (spec["name"], name))
                    for k in range(3):
                        self.assertTrue(spec["min"][k] - SLACK <= p[k] <= spec["max"][k] + SLACK, (spec["name"], name, p))

    def test_fills_its_box(self):
        """What is hit is what is seen: the bodywork reaches every side of the
        collision box but its bottom (the ride height) within 15 cm."""
        for spec in SKINNED:
            points = skinned.shell_mesh(spec).vertices
            if spec["kind"] == "tractor":                      # all wheels
                points = points + [p for m in vehicle_wheels(spec).values() for p in m.vertices]
            for k in range(3):
                self.assertLess(min(p[k] for p in points) - spec["min"][k], (0.15 if k != 1 else 9) / WORLD_SCALE, (spec["name"], k))
                self.assertLess(spec["max"][k] - max(p[k] for p in points), 0.15 / WORLD_SCALE, (spec["name"], k))

    def test_faces_are_sound(self):
        """No slivers without an area, uvs on the picture, three distinct
        corners, and the vehicle turned outside out."""
        for spec in SKINNED:
            for name, part in skinned.read(spec["skin"]).items():
                self.assertEqual(len(part.verts), len(part.uvs))
                for tri in part.tris:
                    self.assertEqual(len(set(tri)), 3, (spec["name"], name))
                    self.assertGreater(math.hypot(*normal(*(part.verts[k] for k in tri))), 1e-8, (spec["name"], name, tri))
                for u, w in part.uvs:
                    self.assertTrue(-1e-3 <= u <= 1 + 1e-3 and -1e-3 <= w <= 1 + 1e-3, (spec["name"], name, u, w))
            volume = 0.0
            for a, b, c in triangles(skinned.shell_mesh(spec)):
                n = normal(a, b, c)
                volume += sum(n[k] * a[k] for k in range(3)) / 6
            box = math.prod(spec["max"][k] - spec["min"][k] for k in range(3))
            self.assertGreater(volume, 0.05 * box, spec["name"])

    def test_materials_are_the_vehicles_own(self):
        for spec in SKINNED:
            colours = set(vehicle_colours(spec))
            for mesh in [skinned.shell_mesh(spec), skinned.far_mesh(spec), *vehicle_wheels(spec).values()]:
                self.assertLessEqual(set(mesh.materials), colours, spec["name"])
            self.assertIn(spec["name"] + "TAIL.MAT", skinned.shell_mesh(spec).materials)
            if spec["kind"] != "tractor":                      # which has no cab
                self.assertIn(spec["name"] + "WINDOW.MAT", skinned.shell_mesh(spec).materials)


class CrushFileTests(unittest.TestCase):
    """The .WAM file against the parts that the vehicle has."""

    def test_every_part_has_one_record(self):
        for spec in SKINNED:
            entries = _parse_wam([str(ln) for ln in crush_text(spec)])
            self.assertEqual([e["name"] for e in entries], [spec["name"].lower(), *vehicle_parts(spec)])
            kinds = {e["name"][len(spec["name"]):]: e["type"] for e in entries}
            self.assertEqual(kinds.pop(""), "boring")
            for part, kind in kinds.items():
                self.assertEqual(kind, "flap" if part in skinned.FLAPS else "detach", (spec["name"], part))

    def test_flaps_hinge_on_the_edge_where_they_are_fixed(self):
        """Doors swing round their front edge, on an upright axis; bonnets
        round the edge by the windscreen, hatches round their upper edge and
        a boot lid round its front edge, on an axis across the car."""
        for spec in SKINNED:
            for name, part in skinned.read(spec["skin"]).items():
                if name not in skinned.FLAPS:
                    self.assertIsNone(part.hinge, (spec["name"], name))
                    continue
                kind, ids = part.hinge
                self.assertEqual(len(set(ids)), 3)
                a, b, c = (part.verts[k] for k in ids)
                axis = [abs(q - p) for p, q in zip(a, b)]
                up = name.startswith("door")
                self.assertEqual(axis.index(max(axis)), 1 if up else 0, (spec["name"], name))
                self.assertGreater(max(axis), 0.25, (spec["name"], name))
                # Where along the car (or, for a hatch, up it) the hinge is and the part reaches.
                k, end = {"doorl": (2, min), "doorr": (2, min), "bonnet": (2, max)}.get(name, (1, max) if kind == "x+y" else (2, min))
                reach = [p[k] for p in part.verts]
                edge = end(reach)
                size = max(reach) - min(reach)
                for p in (a, b):
                    self.assertLess(abs(p[k] - edge), 0.35 * size, (spec["name"], name, p))
                self.assertGreater(abs(c[k] - edge), 0.5 * size, (spec["name"], name, "the third point is not across the part"))

    def test_hinges_have_body_vertices_to_hold_on_to(self):
        """The loader pins a flap to the body vertices nearest to its hinge."""
        for spec in SKINNED:
            parts = skinned.read(spec["skin"])
            for name in skinned.FLAPS:
                if name in parts:
                    a, b, _ = (parts[name].verts[k] for k in parts[name].hinge[1])
                    pins = [min(parts["body"].verts, key=lambda q: math.dist(p, q)) for p in (a, b)]
                    self.assertNotEqual(*pins, (spec["name"], name))
                    for p, q in zip((a, b), pins):
                        self.assertLess(math.dist(p, q), 0.12, (spec["name"], name))


class WheelTests(unittest.TestCase):
    def test_wheels_are_where_the_physics_has_them(self):
        """Four wheels of the size the car file states, on the ground."""
        for spec in SKINNED:
            wheels = skinned.wheel_meshes(spec)
            self.assertEqual(sorted(wheels), [(0, "L"), (0, "R"), (1, "L"), (1, "R")])
            for (axle, side), mesh in wheels.items():
                radius = spec.get("front_radius", spec["radius"]) if axle == 0 else spec["radius"]
                (x0, x1), (y0, y1), (z0, z1) = ((min(p[k] for p in mesh.vertices), max(p[k] for p in mesh.vertices)) for k in range(3))
                where = (spec["name"], axle, side)
                self.assertAlmostEqual((z0 + z1) / 2, spec["axles"][axle], delta=0.01, msg=where)
                self.assertAlmostEqual((y0 + y1) / 2, radius, delta=0.01, msg=where)
                self.assertAlmostEqual(y1 - y0, 2 * radius, delta=0.02, msg=where)
                self.assertEqual(x1 < 0, side == "L", where)
                x = next(w[0] for w in spec["wheels"] if w[1] == spec["axles"][axle] and (w[0] < 0) == (side == "L"))
                self.assertTrue(x0 < x < x1, where)

    def test_the_tractors_front_wheels_are_smaller(self):
        """The car file has a diameter for the driven and one for the other wheels."""
        spec = game_spec(next(s for s in SKINNED if s["name"] == "TRACTOR"))
        self.assertLess(spec["front_radius"], 0.6 * spec["radius"])
        lines = [str(ln) for ln in car_text(spec_of("TRACTOR"))]
        for tag, radius in (("driven", spec["radius"]), ("non-driven", spec["front_radius"])):
            (line,) = [ln for ln in lines if ln.endswith("// %s wheel diameter" % tag)]
            self.assertAlmostEqual(float(line.split("\t")[0]), 2 * radius)


def spec_of(name):
    """The spec of one vehicle, by name."""
    return next(s for s in SKINNED if s["name"] == name)


class PictureTests(unittest.TestCase):
    def test_sizes(self):
        """Textures have power-of-two sides (up to 1024), the lamps' four
        pictures one size, the menu picture that of the menu."""
        for spec in SKINNED:
            size = read_png(skinned.asset(spec["skin"], "skin.png"))[:2]
            self.assertTrue(all(256 <= q <= 1024 and q & (q - 1) == 0 for q in size), (spec["skin"], size))
            tails = [read_png(skinned.asset(spec["skin"], p + ".png")) for p in TAIL_PICTURES]
            self.assertEqual(len({t[:2] for t in tails}), 1, spec["skin"])
            self.assertTrue(all(q & (q - 1) == 0 for q in tails[0][:2]), spec["skin"])
            self.assertEqual(len(skinned.menu_pixels(spec)), 192 * 128)

    def test_brake_and_reversing_lamps_light_up(self):
        """Braking makes the lamp redder, reversing brighter; both does both."""
        def mean(spec, name):
            _, _, pal, indices = read_png(skinned.asset(spec["skin"], name + ".png"))
            return [sum(pal[i][k] for i in indices) / len(indices) for k in range(3)]
        for spec in SKINNED:
            off, brk, rev, both = (mean(spec, p) for p in TAIL_PICTURES)
            self.assertGreater(brk[0], off[0] + 5, spec["skin"])
            self.assertGreater(sum(rev), sum(off) + 3, spec["skin"])
            self.assertGreater(sum(both), max(sum(brk), sum(rev)), spec["skin"])

    def test_glass_is_see_through(self):
        alphas = [p[3] for p in skinned.glass_pixels()]
        self.assertGreater(min(alphas), 60)
        self.assertLess(max(alphas), 200)

    def test_generated_folders(self):
        """gen_car writes all files of a vehicle; an unknown material in an
        OBJ would raise."""
        with tempfile.TemporaryDirectory() as tmp:
            gen_car(DataTree(tmp))
            for spec in SKINNED:
                d = os.path.join(tmp, "DATA", "CARS", spec["name"])
                for end in (".TXT", ".WAM", ".DAT", ".ACT", ".MAT"):
                    self.assertTrue(os.path.isfile(os.path.join(d, spec["name"] + end)), (spec["name"], end))


if __name__ == "__main__":
    unittest.main()
