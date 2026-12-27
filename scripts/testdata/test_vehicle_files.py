#!/usr/bin/env python3
"""What the engine reads of a vehicle besides its shape: the wheel actors and
their grooves, the suspension, the scale, cockpit and grid pictures, the far
model, the lamp animation and the mesh chunks.

    python3 scripts/testdata/test_vehicle_files.py

ctest runs it as ``vehicle_file_tests``. No Blender and no game. The shape of
each design is checked by test_skinned.py.
"""
import os
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import brfile  # noqa: E402
from vehicles.carfile import FIRE_POINTS, car_actor_children, car_text, fire_vertices  # noqa: E402
from vehicles.crush import crush_text  # noqa: E402
from vehicles.skinned import vehicle_mesh, vehicle_parts  # noqa: E402
from vehicles.specs import VEHICLES  # noqa: E402
from vehicles.wheels import (  # noqa: E402
    groove_text, suspension_refs, vehicle_wheels, wheel_actors, wheel_layout, wheel_refs)


# loading.c gWheel_actor_names / gPivot_actor_names: the only actor names the
# engine looks up for a car's wheels.
ENGINE_WHEEL_ACTORS = ("FLWHEEL.ACT", "FRWHEEL.ACT", "RLWHEEL.ACT", "RRWHEEL.ACT", "IRLWHEEL.ACT", "IRRWHEEL.ACT")
ENGINE_PIVOT_ACTORS = ("FLPIVOT.ACT", "FRPIVOT.ACT", "RLPIVOT.ACT", "RRPIVOT.ACT", "IRLPIVOT.ACT", "IRRPIVOT.ACT")


def _walk(actors, parent=None):
    """(actor dict, parent dict) for every actor in a ``wheel_actors`` / child list."""
    for actor in actors:
        yield actor, parent
        yield from _walk(actor.get("children", ()), actor)


def _parse_grooves(lines):
    """Groove entries as AddGroovidelics (world.c) reads the subset the car files use.

    Returns one dict per entry: actor, object type, controlled ref, axis,
    (rock only) the angle scale and ``path_ref``: the ref of a straight
    suspension path (absolute mode, centre 0,0,0, along y), else None. Fails
    on anything the generator should not write (another path, a lollipop,
    an uncontrolled mode).
    """
    entries, i = [], 0
    while i < len(lines):
        if entries:
            assert lines[i] == "NEXT GROOVE", lines[i]
            i += 1
        actor, lollipop, nature, path = lines[i:i + 4]
        i += 4
        assert (lollipop, nature) == ("not a lollipop", "constant")
        path_ref = None
        if path == "straight":
            path_mode, path_centre, path_ref, path_dir = lines[i:i + 4]
            i += 4
            assert (path_mode, path_centre, path_dir) == ("absolute", "0,0,0", "0,1,0")
            path_ref = int(path_ref)
        else:
            assert path == "no path", path
        obj, mode, ref, centre, axis = lines[i:i + 5]
        i += 5
        assert (mode, centre) == ("controlled", "0,0,0")
        entry = dict(actor=actor, object=obj, ref=int(ref), axis=axis, path_ref=path_ref)
        if obj == "rock":
            entry["scale"] = float(lines[i])
            i += 1
        entries.append(entry)
    return entries


class WheelActorTests(unittest.TestCase):
    """The tyres used to be part of the body mesh, so they neither steered nor
    rolled. Invariant: every road wheel is its own engine-named actor with an
    explicit matrix transform and a controlled groove bound to a ref the car
    file feeds (steering angle or spin)."""

    def test_wheel_models_are_named_like_the_engine_actors(self):
        """LinkCrushModel pairs actor and model by name up to the extension."""
        for spec in VEHICLES:
            models = vehicle_wheels(spec)
            self.assertEqual(len(models), 2 * len(spec["axles"]), spec["name"])
            for name in models:
                self.assertIn(name + ".ACT", ENGINE_WHEEL_ACTORS)

    def test_wheels_sit_on_their_axles(self):
        """Each wheel model is centred on its axle's z and on the side its name says."""
        for spec in VEHICLES:
            models = vehicle_wheels(spec)
            for w in wheel_layout(spec):
                verts = models[w["corner"] + "WHEEL"].vertices
                cx = (min(p[0] for p in verts) + max(p[0] for p in verts)) / 2
                cz = (min(p[2] for p in verts) + max(p[2] for p in verts)) / 2
                self.assertAlmostEqual(cz, spec["axles"][w["axle"]], places=3, msg=(spec["name"], w["corner"]))
                self.assertEqual(cx < 0, w["side"] == "L", (spec["name"], w["corner"]))

    def test_front_axle_steers_and_the_rest_drive(self):
        """Matches the physics wheels in car_text: steered front, driven rear (the lorry's two rear axles too)."""
        for spec in VEHICLES:
            layout = wheel_layout(spec)
            self.assertEqual([w["corner"] for w in layout if w["steer"]], ["FL", "FR"], spec["name"])
            self.assertTrue(all(w["driven"] != w["steer"] for w in layout))
        lorry = next(spec for spec in VEHICLES if len(spec["axles"]) == 3)
        self.assertEqual([w["corner"] for w in wheel_layout(lorry)], ["FL", "FR", "RL", "RR", "IRL", "IRR"])

    def test_actors_have_matrix_transforms_and_pivots(self):
        """No TRANSFORM chunk means BR_TRANSFORM_IDENTITY, which the renderer draws
        at the parent's origin whatever the grooves write into the matrix."""
        for spec in VEHICLES:
            actors = list(_walk(wheel_actors(spec)))
            for actor, parent in actors:
                self.assertEqual(actor.get("translation"), (0.0, 0.0, 0.0), actor["name"])
                if actor["name"] in ENGINE_WHEEL_ACTORS and actor["name"][:2] in ("FL", "FR"):
                    self.assertIsNotNone(parent, actor["name"])
                    self.assertEqual(parent["name"], actor["name"][:2] + "PIVOT.ACT")
                    self.assertIsNone(parent.get("model"))
            names = {a["name"] for a, _p in actors}
            self.assertTrue(names <= set(ENGINE_WHEEL_ACTORS) | set(ENGINE_PIVOT_ACTORS), names)
            # The body actor's children carry them (car_actor_children).
            meshes = {spec["name"]: None, **vehicle_parts(spec), **vehicle_wheels(spec)}
            top = {c["name"] for c in car_actor_children(spec, meshes)}
            # The wheel models are not listed again as plain model actors.
            self.assertFalse(top & set(vehicle_wheels(spec)))
            self.assertTrue({a["name"] for a in wheel_actors(spec)} <= top)

    def test_grooves_bind_every_ref_once(self):
        """Steering refs drive rock grooves about y on the pivots; spin refs drive
        spin grooves about x on the wheels; suspension refs drive straight paths
        on the pivots and unsteered wheels. One groove per ref: the binding
        table keeps a single value pointer per slot."""
        for spec in VEHICLES:
            steering, driven, non_driven = wheel_refs(spec)
            entries = _parse_grooves(groove_text(spec))
            by_ref = {}
            for e in entries:
                self.assertNotIn(e["ref"], by_ref, spec["name"])
                by_ref[e["ref"]] = e
            for e in entries:
                if e["path_ref"] is not None:
                    self.assertNotIn(e["path_ref"], by_ref, spec["name"])
                    by_ref[e["path_ref"]] = dict(e, object="path")
            sus = [r for refs in suspension_refs(spec).values() for r in refs if r >= 0]
            self.assertEqual(sorted(r for r, e in by_ref.items() if e["object"] == "path"), sorted(sus), spec["name"])
            by_ref = {r: e for r, e in by_ref.items() if e["object"] != "path"}
            for ref in steering:
                self.assertEqual((by_ref[ref]["object"], by_ref[ref]["axis"], by_ref[ref]["scale"]), ("rock", "y", 1.0))
                self.assertIn(by_ref[ref]["actor"], ENGINE_PIVOT_ACTORS)
            spins = [r for r in driven + non_driven if r >= 0]
            self.assertEqual(sorted(spins + steering), sorted(by_ref), spec["name"])
            for ref in spins:
                self.assertEqual((by_ref[ref]["object"], by_ref[ref]["axis"]), ("spin", "x"))
                self.assertIn(by_ref[ref]["actor"], ENGINE_WHEEL_ACTORS)
            self.assertEqual(len(driven), 4)
            self.assertEqual(len(non_driven), 4)

    def test_car_file_carries_the_refs_and_grooves(self):
        """car_text writes the steering count and refs, both spin ref lines and the groove block in LoadCar order."""
        for spec in VEHICLES:
            lines = [line.split("\t")[0] for line in car_text(spec)]
            steering, driven, non_driven = wheel_refs(spec)
            i = lines.index("START OF GROOVE")
            j = lines.index("END OF GROOVE")
            self.assertEqual(lines[i + 1:j], groove_text(spec))
            # Anchor on the count's own comment: the "none" placeholders before it come and go with the art.
            k = [line.split("\t")[-1] for line in car_text(spec)].index("// number of steerable wheels")
            self.assertEqual(lines[k], str(len(steering)))
            self.assertEqual(lines[k + 1:k + 1 + len(steering)], [str(r) for r in steering])
            self.assertIn(",".join(map(str, driven)), lines)
            self.assertIn(",".join(map(str, non_driven)), lines)


class SuspensionGrooveTests(unittest.TestCase):
    """The wheels follow their springs: MungeCarGraphics writes each corner's
    travel into its suspension refs, and a straight y path slides the actor."""

    def test_each_single_axle_end_slides_with_its_springs(self):
        """Every corner of an end with one axle has its ref in slot 0 (odd slots
        are driven negated) and slides the right actor: a steered wheel's
        pivot (the wheel rides on it, with no path of its own) or the wheel.
        The engine's left is -x, the wheel models' L side. An end with two
        axles (the lorry's rear) has none: one ref binds one groove."""
        for spec in VEHICLES:
            refs = suspension_refs(spec)
            self.assertEqual([len(refs[c]) for c in ("lf", "rf", "lr", "rr")], [4, 4, 2, 2])
            for c in refs:
                self.assertTrue(all(r == -1 for r in refs[c][1:]), (spec["name"], c))
            entries = {e["actor"]: e for e in _parse_grooves(groove_text(spec))}
            layout = wheel_layout(spec)
            for end, steer in (("f", True), ("r", False)):
                axles = {w["axle"] for w in layout if w["steer"] == steer}
                for w in (w for w in layout if w["steer"] == steer):
                    ref = refs[w["side"].lower() + end][0]
                    wheel = entries[w["corner"] + "WHEEL.ACT"]
                    if len(axles) != 1:
                        self.assertEqual(ref, -1, spec["name"])
                        self.assertIsNone(wheel["path_ref"], spec["name"])
                        continue
                    if steer:
                        self.assertEqual(entries[w["corner"] + "PIVOT.ACT"]["path_ref"], ref, spec["name"])
                        self.assertIsNone(wheel["path_ref"], spec["name"])
                    else:
                        self.assertEqual(wheel["path_ref"], ref, spec["name"])
            meshes = vehicle_wheels(spec)
            for w in layout:
                xs = [p[0] for p in meshes[w["corner"] + "WHEEL"].vertices]
                self.assertEqual(w["side"] == "L", sum(xs) < 0, (spec["name"], w["corner"]))
        lorry = next(s for s in VEHICLES if s["kind"] == "lorry")
        self.assertEqual(suspension_refs(lorry)["lr"], [-1, -1])

    def test_car_file_writes_the_suspension_refs(self):
        """car_text's four suspension lines are ``suspension_refs`` in LoadCar order."""
        for spec in VEHICLES:
            lines = car_text(spec)
            refs = suspension_refs(spec)
            for corner, label in (("lf", "left-front"), ("rf", "right-front"), ("lr", "left-rear"), ("rr", "right-rear")):
                (line,) = [l.split("\t")[0] for l in lines if l.endswith("// %s suspension refs" % label)]
                self.assertEqual(line, ",".join(map(str, refs[corner])), spec["name"])


class VehicleScaleTests(unittest.TestCase):
    """The designs (specs, part builders, OBJs) are in design units and the
    DATA is written ``VEHICLE_SCALE`` times bigger, so box, wheels, crush
    positions and models stay in step without touching the engine."""

    def test_game_spec_scales_lengths_only(self):
        """Every length is multiplied; mass, power and grip are kept; a game
        spec cannot be scaled a second time."""
        from vehicles.specs import VEHICLE_SCALE, game_spec
        for spec in VEHICLES:
            game = game_spec(spec)
            for key in ("radius", "turn"):
                self.assertAlmostEqual(game[key], VEHICLE_SCALE * spec[key], places=5, msg=spec["name"])
            for key in ("min", "max", "axles"):
                for a, b in zip(game[key], spec[key]):
                    self.assertAlmostEqual(a, VEHICLE_SCALE * b, places=5, msg=spec["name"])
            for (gx, gz, gs), (x, z, s) in zip(game["wheels"], spec["wheels"]):
                self.assertEqual((gs,), (s,))
                self.assertAlmostEqual(gx, VEHICLE_SCALE * x, places=5)
                self.assertAlmostEqual(gz, VEHICLE_SCALE * z, places=5)
            for key in ("mass", "speed", "accel", "grip", "traction", "brake"):
                self.assertEqual(game[key], spec[key], spec["name"])
            self.assertEqual(spec.get("scale"), None, "game_spec must not change the design spec")
            with self.assertRaises(ValueError):
                game_spec(game)

    def test_car_and_crush_files_are_in_game_units(self):
        """car_text's collision corners and wheel diameters, and crush_text's
        bend points, are the scaled design values (the box's bottom is the
        ride clearance, RIDE_CLEARANCE scaled radii of the smaller wheels)."""
        from vehicles.specs import RIDE_CLEARANCE, game_spec
        for spec in VEHICLES:
            game = game_spec(spec)
            front = game.get("front_radius", game["radius"])
            values = [line.split("\t")[0] for line in car_text(spec)]
            for x in (game["min"][0], game["max"][0]):
                for y in (round(RIDE_CLEARANCE * min(front, game["radius"]), 4), game["max"][1]):
                    for z in (game["min"][2], game["max"][2]):
                        self.assertIn("%s,%s,%s" % (x, y, z), values, spec["name"])
            for radius in (front, game["radius"]):
                self.assertIn(str(2 * radius), values, spec["name"])
            crush = [str(line).split("\t")[0] for line in crush_text(spec)]
            self.assertIn(str(game["min"][2]), crush, spec["name"])
            self.assertIn(str(game["max"][2]), crush, spec["name"])

    def test_mesh_scaled_keeps_topology(self):
        """Mesh.scaled multiplies the vertices about the origin and keeps
        faces, materials and smoothing, so hinge indices stay valid."""
        from vehicles.specs import VEHICLE_SCALE
        mesh = vehicle_mesh(VEHICLES[0])
        big = mesh.scaled(VEHICLE_SCALE)
        self.assertEqual(big.faces, mesh.faces)
        self.assertEqual(big.face_materials, mesh.face_materials)
        self.assertEqual(big.materials, mesh.materials)
        self.assertEqual(big.face_smoothing, mesh.face_smoothing)
        for p, q in zip(mesh.vertices, big.vertices):
            for k in range(3):
                self.assertAlmostEqual(q[k], VEHICLE_SCALE * p[k])


class CockpitGridReflectTests(unittest.TestCase):
    """#88: cockpit overlays, grid portraits, reflective windscreen material."""

    def test_car_file_names_cockpit_grid_and_reflect(self):
        """car_text / car_screen_text no longer say none for the three art slots."""
        from vehicles.carfile import car_screen_text, car_text
        from vehicles.images import COCKPIT_VIEWS, grid_image_line, reflective_material_name

        spec = VEHICLES[0]
        text = car_text(spec)
        self.assertTrue(any(grid_image_line(spec) in ln for ln in text))
        self.assertTrue(any(reflective_material_name(spec) in ln for ln in text))
        self.assertFalse(any(ln.startswith("none,none,none\t") for ln in text))
        screen = car_screen_text()
        for view in COCKPIT_VIEWS:
            self.assertTrue(any(ln.startswith(view + "\t") for ln in screen), view)
        self.assertFalse(any(ln.startswith("none\t// cockpit") for ln in screen))

    def test_grid_image_names_fit_the_games_fields(self):
        """LoadCar copies the three names of a car file with strcpy into tCar_spec.grid_icon_names. A longer name ran
        into the next field, and builds with checked copies stopped there: no race with that car could start."""
        import re
        from vehicles.carfile import car_text
        from vehicles.images import grid_portrait_name
        from vehicles.specs import VEHICLES

        header = os.path.join(HERE, "..", "..", "src", "original", "include", "carpocalypse2_types.h")
        with open(header, encoding="latin-1") as f:
            count, size = map(int, re.search(r"char grid_icon_names\[(\d+)\]\[(\d+)\];", f.read()).groups())
        for spec in VEHICLES:
            line = [ln for ln in car_text(spec) if "// grid images" in ln]
            self.assertEqual(len(line), 1, spec["name"])
            names = re.split(r"[\t ,/]+", line[0].split("//")[0].strip())
            self.assertEqual(len(names), count, spec["name"])
            self.assertEqual(len(set(names)), count, spec["name"])
            for name in names:
                self.assertLess(len(name), size, name)  # one byte is for the terminating 0
        with self.assertRaises(ValueError):
            grid_portrait_name({"name": "ELEVENCHARS"}, "OPP")

    def test_image_names_fit_the_games_list(self):
        """The game lists the images of a folder in tName_list. HATCHBACKTAILREV filled its 16 letters without a
        terminating 0, so the game looked for a file named after that and the next one, and stopped."""
        import re
        import tempfile
        from datatree import IMAGE_STEM_MAX, DataTree
        from vehicles.carfile import gen_car

        header = os.path.join(HERE, "..", "..", "src", "original", "include", "carpocalypse2_types.h")
        with open(header, encoding="latin-1") as f:
            size = int(re.search(r"char items\[\d+\]\[(\d+)\];\s*\} tName_list;", f.read()).group(1))
        self.assertEqual(IMAGE_STEM_MAX, size - 1)  # one byte is for the terminating 0
        with tempfile.TemporaryDirectory() as tmp:
            tree = DataTree(tmp)
            gen_car(tree)  # every car; raises for a name that is too long
            tree.image("CARS", "A" * IMAGE_STEM_MAX, 1, 1)
            with self.assertRaises(ValueError):
                tree.image("CARS", "A" * (IMAGE_STEM_MAX + 1), 1, 1)

    def test_gen_car_writes_the_pixelmaps_and_reflect_mat(self):
        """Grid/reflect PIX land under the car; cockpit overlays under each graf PIXELMAP."""
        import tempfile
        from datatree import DataTree
        from vehicles.carfile import gen_car
        from vehicles.images import COCKPIT_VIEWS, GRID_PORTRAITS, grid_portrait_name, reflective_map_name
        from vehicles.specs import GRAF_DIRS
        from vehicles.textures import vehicle_paint_materials
        from vehicles.images import reflective_material_name

        spec = VEHICLES[0]
        mats = {m["name"]: m for m in vehicle_paint_materials(spec)}
        self.assertIn(reflective_material_name(spec), mats)
        self.assertEqual(mats[reflective_material_name(spec)]["colour_map"], reflective_map_name(spec))
        with tempfile.TemporaryDirectory() as tmp:
            gen_car(DataTree(tmp))
            for which in GRID_PORTRAITS:
                path = os.path.join(tmp, "DATA", "CARS", spec["name"], "PIX16",
                                    grid_portrait_name(spec, which) + ".PIX")
                self.assertTrue(os.path.isfile(path), path)
            refl = os.path.join(tmp, "DATA", "CARS", spec["name"], "PIX16",
                                reflective_map_name(spec) + ".PIX")
            self.assertTrue(os.path.isfile(refl), refl)
            for g in GRAF_DIRS:
                for view in COCKPIT_VIEWS:
                    path = os.path.join(tmp, "DATA", g, "PIXELMAP", "PIX16", view + ".PIX")
                    self.assertTrue(os.path.isfile(path), path)


class LodShellTests(unittest.TestCase):
    """#87: low-detail ``.1`` model and ``SHELL`` in the car DAT / TXT."""

    def test_car_file_and_dat_carry_lod_and_shell(self):
        """car_text lists one extra LOD; gen_car writes ``.1`` and ``SHELL`` models."""
        import re
        import struct
        import tempfile
        from datatree import DataTree
        from vehicles.carfile import car_text, gen_car
        from vehicles.lod import LOD_DISTANCE, lod_model_name
        from vehicles.specs import VEHICLE_SCALE

        spec = VEHICLES[0]
        text = car_text(spec)
        # Find the extra-levels line (value before the crush .WAM line).
        wam = next(i for i, ln in enumerate(text) if ln.endswith(".WAM\t// crush data file")
                   or (".WAM" in ln and "crush" in ln))
        # lod_car_text_lines puts count then dist just before the WAM line.
        self.assertTrue(text[wam - 2].startswith("1\t"), text[wam - 2])
        dist = float(re.split(r"\s*//", text[wam - 1])[0].strip())
        self.assertAlmostEqual(dist, (LOD_DISTANCE * VEHICLE_SCALE) ** 2, places=3)
        with tempfile.TemporaryDirectory() as tmp:
            gen_car(DataTree(tmp))
            path = os.path.join(tmp, "DATA", "CARS", spec["name"], spec["name"] + ".DAT")
            with open(path, "rb") as fh:
                data = fh.read()
            # Model identifiers are asciz inside the file.
            self.assertIn(lod_model_name(spec).encode("ascii") + b"\x00", data)
            self.assertIn(b"SHELL\x00", data)


class TailLampTests(unittest.TestCase):
    """#86: brake and reversing lamps."""

    def test_funk_swaps_tail_frames_for_brake_and_reverse(self):
        """#86: car_text FUNK section selects TAIL frames via texturebits BV."""
        import re
        import tempfile
        from datatree import DataTree
        from vehicles.carfile import car_text, gen_car
        from vehicles.textures import TAIL_FRAME_SUFFIXES, funk_lines, tail_map_name, vehicle_paint_materials

        spec = VEHICLES[0]
        lines = [re.split(r"\s*//", ln)[0].strip() for ln in funk_lines(spec)]
        self.assertEqual(lines[0], spec["name"] + "TAIL.MAT")
        self.assertEqual(lines[1:8], [
            "constant", "none", "none", "frames", "accurate", "texturebits", "BV"])
        self.assertEqual(int(lines[8]), len(TAIL_FRAME_SUFFIXES))
        self.assertEqual(lines[9:], [tail_map_name(spec, f) for f in TAIL_FRAME_SUFFIXES])
        mats = {m["name"]: m for m in vehicle_paint_materials(spec)}
        self.assertEqual(mats[spec["name"] + "TAIL.MAT"]["colour_map"], tail_map_name(spec, "OFF"))
        text = car_text(spec)
        a, b = text.index("START OF FUNK"), text.index("END OF FUNK")
        self.assertGreater(b - a, 2)
        self.assertIn(tail_map_name(spec, "BRK"), text[a:b])
        with tempfile.TemporaryDirectory() as tmp:
            gen_car(DataTree(tmp))
            for frame in TAIL_FRAME_SUFFIXES:
                path = os.path.join(tmp, "DATA", "CARS", spec["name"], "PIX16",
                                    tail_map_name(spec, frame) + ".PIX")
                self.assertTrue(os.path.isfile(path), path)


class FirePointTests(unittest.TestCase):
    def test_a_burning_car_shows_its_flames(self):
        """Twelve vertices of the body, one per damage unit, with no bodywork over them. LoadCar takes a 0 for "none"."""
        self.assertEqual(len(FIRE_POINTS), 12)
        for spec in VEHICLES:
            points = vehicle_mesh(spec).vertices
            chosen = fire_vertices(spec)
            text = [str(ln).split("\t")[0] for ln in car_text(spec) if "burns here" in str(ln)]
            self.assertEqual(text, [str(i) for i in chosen])
            width = max(p[0] for p in points) - min(p[0] for p in points)
            for i in chosen:
                self.assertTrue(0 < i < len(points), spec["name"])
                x, y, z = points[i]
                above = [q for q in points if abs(q[0] - x) < 0.05 * width and abs(q[2] - z) < 0.05 * width and q[1] > y + 0.05 * width]
                self.assertEqual(above, [], (spec["name"], i))
            # the engine is in front (-z) and the gearbox at the back
            self.assertLess(points[chosen[0]][2], points[chosen[1]][2], spec["name"])


class MeshWriterTests(unittest.TestCase):
    """What brfile writes for the triangle meshes of the vehicles."""

    def test_mesh_triangles_keeps_winding_and_materials(self):
        """brfile.Mesh.triangles stores faces unflipped with 1-based per-face materials."""
        mesh = brfile.Mesh()
        mesh.triangles([(0, 0, 0), (1, 0, 0), (0, 1, 0)], [(0, 2, 1)], ["A.MAT"])
        mesh.triangles([(0, 0, 1), (1, 0, 1), (0, 1, 1)], [(0, 1, 2)], "B.MAT",
                       uvs=[(0.0, 0.0), (1.0, 0.0), (0.0, 1.0)])
        self.assertEqual(mesh.faces, [(0, 2, 1), (3, 4, 5)])
        self.assertEqual(mesh.face_materials, [1, 2])
        self.assertEqual(mesh.materials, ["A.MAT", "B.MAT"])
        self.assertEqual([p[0] for p in mesh.parts], ["tris", "tris"])
        self.assertEqual(mesh.vertex_uvs[3], (0.0, 0.0))
        self.assertEqual(mesh.vertex_uvs[5], (0.0, 1.0))

    def test_model_chunks_write_the_masks(self):
        """brfile writes a triangle's smoothing mask into br_face_FM; convex parts keep group 1."""
        import struct
        mesh = brfile.Mesh()
        mesh.box((0, 0, 0), (1, 1, 1), "A.MAT")
        mesh.triangles([(0, 0, 2), (1, 0, 2), (0, 1, 2)], [(0, 1, 2)], "B.MAT", smoothing=[4])
        data = mesh.chunks("probe")
        self.assertIn(struct.pack(">HHHHB", 8, 9, 10, 4, 0), data)
        for a, b, c in mesh.faces[:12]:  # the box's triangles
            self.assertIn(struct.pack(">HHHHB", a, b, c, 1, 0), data)


if __name__ == "__main__":
    unittest.main()
