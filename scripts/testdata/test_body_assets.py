"""Checks for the Blender-authored vehicle bodies in assets/vehicles/.

``scripts/testdata/blender/build_vehicles.py`` models each body in Blender
and exports it as an OBJ; ``vehicles/body_asset.py`` turns that into the body
actor's mesh. These tests hold the committed assets to the same gameplay
contract the Blender script validates, without needing Blender:

- the crush code's 0x400 vertex limit (every vehicle model, not only bodies);
- inside the collision box, never under the ground;
- clear of every flap, bumper and pane the procedural actors occupy;
- closed, outward-facing parts (the coordinate change kept the winding);
- built for the current spec numbers, with stems sharing a design agreeing;
- the menu side view rasterises the triangles;
- extra Blender actors (the loader's bucket) meet the same contract and
  line up with the body they hang on;
- the road wheels are separate, correctly named and transformed actors with
  steering and spin grooves, so the engine can turn and roll them.

Run: ``python3 scripts/testdata/test_body_assets.py`` (also a CTest test,
``vehicle_asset_tests``).
"""
import os
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import brfile  # noqa: E402
import carart  # noqa: E402
from vehicles.body_asset import (  # noqa: E402
    MAX_CRUSH_VERTICES, ROLES, VERTEX_BUDGET, actor_asset_mesh, actor_obj_path, asset_paths, body_asset_mesh,
    read_body_obj, spec_fingerprint)
from vehicles.carfile import car_actor_children  # noqa: E402
from vehicles.crush import crush_text  # noqa: E402
from vehicles.loader import BUCKET_SUFFIX, loader_parts  # noqa: E402
from vehicles.mesh import flap_panels, vehicle_mesh  # noqa: E402
from vehicles.parts import vehicle_parts  # noqa: E402
from vehicles.specs import VEHICLES, vehicle_colours  # noqa: E402
from vehicles.carfile import car_text  # noqa: E402
from vehicles.wheels import (  # noqa: E402
    groove_text, suspension_refs, vehicle_wheels, wheel_actors, wheel_layout, wheel_refs)

DESIGN_SPECS = [spec for spec in VEHICLES if spec.get("body_asset")]


def _groups(spec):
    """``read_body_obj`` groups of ``spec``'s design."""
    return read_body_obj(asset_paths(spec["body_asset"])["obj"])[1]


def _keepout(spec):
    """Every box of the flap, bumper and pane actors (not the lorry freight), shrunk 0.5 mm."""
    boxes = []
    for ident, mesh in vehicle_parts(spec).items():
        if ident.endswith(("cargo", "ldor", "rdor")):
            continue
        for part in mesh.parts:
            if part[0] == "box":
                boxes.append((ident, [c + 0.0005 for c in part[1]], [c - 0.0005 for c in part[2]]))
    return boxes


def _signed_volume(verts, tris):
    """Volume enclosed by a triangle mesh; positive when the faces wind outward (CCW)."""
    total = 0.0
    for a, b, c in tris:
        (ax, ay, az), (bx, by, bz), (cx, cy, cz) = verts[a], verts[b], verts[c]
        total += ax * (by * cz - bz * cy) - ay * (bx * cz - bz * cx) + az * (bx * cy - by * cx)
    return total / 6.0


class BodyAssetTests(unittest.TestCase):
    def test_every_stem_uses_a_committed_design(self):
        """Every stem has a Blender body; each design ships .blend, .obj and a preview.
        (The realistic vehicles have a skin instead: test_skinned.py.)"""
        self.assertEqual([s["name"] for s in VEHICLES if s not in DESIGN_SPECS and "skin" not in s], [])
        for spec in DESIGN_SPECS:
            for kind, path in asset_paths(spec["body_asset"]).items():
                self.assertTrue(os.path.isfile(path), path)
                self.assertGreater(os.path.getsize(path), 1000, path)

    def test_fingerprint_matches_spec(self):
        """The OBJ header records the spec numbers it was modelled around; stems sharing a design agree."""
        by_design = {}
        for spec in DESIGN_SPECS:
            header, _groups_ = read_body_obj(asset_paths(spec["body_asset"])["obj"])
            self.assertEqual(header["spec"], spec_fingerprint(spec), spec["name"])
            by_design.setdefault(spec["body_asset"], set()).add(spec_fingerprint(spec))
        for design, prints in by_design.items():
            self.assertEqual(len(prints), 1, design)

    def test_vertex_counts_fit_the_crush_limit(self):
        """crush.c / flap.c abort above 0x400 vertices on any crushable model; bodies keep some headroom."""
        for spec in VEHICLES:
            body = vehicle_mesh(spec)
            self.assertLessEqual(len(body.vertices), VERTEX_BUDGET, spec["name"])
            for ident, mesh in {**vehicle_parts(spec), **vehicle_wheels(spec)}.items():
                self.assertLessEqual(len(mesh.vertices), MAX_CRUSH_VERTICES, ident)
            # brfile writes u16 face indices.
            self.assertLess(len(body.vertices), 0x10000)

    def test_body_stays_in_the_collision_box_and_above_ground(self):
        """1 cm slack past the box, as gen_car allows; nothing below y = 0 (the car would spawn stuck)."""
        for spec in DESIGN_SPECS:
            mn, mx = spec["min"], spec["max"]
            for p in vehicle_mesh(spec).vertices:
                self.assertGreaterEqual(p[1], -1e-6, (spec["name"], p))
                for k in range(3):
                    self.assertGreaterEqual(p[k], mn[k] - 0.01, (spec["name"], p))
                    self.assertLessEqual(p[k], mx[k] + 0.01, (spec["name"], p))

    def test_body_keeps_clear_of_flaps_bumpers_and_panes(self):
        """The shell is cut round the procedural actors, so it never shows through a closed panel."""
        for spec in DESIGN_SPECS:
            keep = _keepout(spec)
            for name, verts, *_rest in _groups(spec):
                if name.startswith("pin_"):
                    continue  # hinge posts sit just inboard of each hinge on purpose
                for p in verts:
                    for ident, a, c in keep:
                        self.assertFalse(all(a[k] < p[k] < c[k] for k in range(3)),
                                         "%s %s is inside %s at %s" % (spec["name"], name, ident, p))

    def test_parts_are_closed_and_wound_outward(self):
        """Every OBJ object encloses positive volume: the Blender->game axis map kept CCW-outward winding."""
        for spec in DESIGN_SPECS:
            for name, verts, tris, *_rest in _groups(spec):
                edges = {}
                for a, b, c in tris:
                    for e in ((a, b), (b, c), (c, a)):
                        edges[e] = edges.get(e, 0) + 1
                open_edges = [e for e in edges if (e[1], e[0]) not in edges]
                self.assertEqual(open_edges, [], "%s %s is not closed" % (spec["name"], name))
                self.assertGreater(_signed_volume(verts, tris), 0.0, "%s %s is inside out" % (spec["name"], name))

    def test_roles_map_to_the_vehicle_materials(self):
        """usemtl roles become <name><role>.MAT, all of which the car's .MAT file defines."""
        for spec in DESIGN_SPECS:
            colours = set(vehicle_colours(spec))
            body = vehicle_mesh(spec)
            for mat in body.materials:
                self.assertIn(mat, colours, spec["name"])
            self.assertIn(spec["name"] + ".MAT", body.materials)
            self.assertIn(spec["name"] + "TAIL.MAT", body.materials)
            for _name, _verts, _tris, roles, *_rest in _groups(spec):
                for role in roles:
                    self.assertIn(role, ROLES)

    def test_hinge_posts_survive_export(self):
        """Every flap hinge vertex has its own pin_ post vertex within 1.2 cm (the crush loader's anchor)."""
        from vehicles.mesh import flap_mesh_and_hinges
        for spec in DESIGN_SPECS:
            pins = [p for name, verts, *_rest in _groups(spec) if name.startswith("pin_") for p in verts]
            panels = flap_panels(spec)
            self.assertEqual(len(pins), 4 * 3 * len(panels), spec["name"])  # a tetrahedron per hinge vertex
            for panel in panels:
                mesh, hinges = flap_mesh_and_hinges(panel)
                for index in hinges:
                    h = mesh.vertices[index]
                    nearest = min(sum((h[k] - p[k]) ** 2 for k in range(3)) ** 0.5 for p in pins)
                    self.assertLess(nearest, 0.012, (spec["name"], panel["suffix"], index))

    def test_wheel_records_follow_the_axles(self):
        """The body records one tyre per axle and side so carart can draw the wheels."""
        for spec in DESIGN_SPECS:
            wheels = [part for part in body_asset_mesh(spec).parts if part[0] == "cylinder_x"]
            self.assertEqual(len(wheels), 2 * len(spec["axles"]), spec["name"])
            self.assertEqual(sorted({round(w[1][2], 5) for w in wheels}), sorted(round(z, 5) for z in spec["axles"]))

    def test_stem_without_a_design_is_refused(self):
        """There is no box-built fallback body any more: a stem must name a Blender design."""
        spec = dict(DESIGN_SPECS[0])
        del spec["body_asset"]
        with self.assertRaises(ValueError):
            vehicle_mesh(spec)

    def test_stale_asset_is_refused(self):
        """A spec change without re-running Blender fails loudly instead of shipping a misfit body."""
        spec = dict(DESIGN_SPECS[0])
        spec["radius"] = spec["radius"] + 0.01
        with self.assertRaises(ValueError):
            body_asset_mesh(spec)


LOADER = [spec for spec in VEHICLES if spec["kind"] == "loader"][0]


def _bucket_groups():
    """``read_body_obj`` header and groups of the loader's bucket actor."""
    return read_body_obj(actor_obj_path(LOADER["body_asset"], BUCKET_SUFFIX))


def _bbox(points):
    """((min x, y, z), (max x, y, z)) of a point list."""
    return (tuple(min(p[k] for p in points) for k in range(3)), tuple(max(p[k] for p in points) for k in range(3)))


class LoaderBucketTests(unittest.TestCase):
    """The wheel loader's bucket: a Blender-authored detach actor in its own OBJ."""

    def test_bucket_obj_meets_the_body_contract(self):
        """Committed, built for the current spec, within budget, closed, outward, in the box, above ground."""
        header, groups = _bucket_groups()
        self.assertEqual(header["spec"], spec_fingerprint(LOADER))
        self.assertLessEqual(sum(len(g[1]) for g in groups), VERTEX_BUDGET)
        for name, verts, tris, *_rest in groups:
            edges = {}
            for a, b, c in tris:
                for e in ((a, b), (b, c), (c, a)):
                    edges[e] = edges.get(e, 0) + 1
            self.assertEqual([e for e in edges if (e[1], e[0]) not in edges], [], name)
            self.assertGreater(_signed_volume(verts, tris), 0.0, name)
            for p in verts:
                self.assertGreaterEqual(p[1], -1e-6, (name, p))
                for k in range(3):
                    self.assertGreaterEqual(p[k], LOADER["min"][k] - 0.01, (name, p))
                    self.assertLessEqual(p[k], LOADER["max"][k] + 0.01, (name, p))

    def test_bucket_is_its_own_detach_actor(self):
        """loader_parts gives one 'loaderbckt' model; it is a car child actor with a hard detach record."""
        parts = loader_parts(LOADER)
        self.assertEqual([ident for ident, _m, _l in parts], [LOADER["name"].lower() + BUCKET_SUFFIX])
        ident, mesh, lines = parts[0]
        self.assertLessEqual(len(ident), 15)  # tCar_crush_buffer_entry.actor_name[16]
        self.assertLessEqual(len(mesh.vertices), MAX_CRUSH_VERTICES)
        self.assertEqual([str(x).split("//")[0].strip() for x in lines[:6]],
                         [ident, "hard", "detach", "normal", "fully_detach", "box"])
        self.assertIn(ident, [str(x).split("//")[0].strip() for x in crush_text(LOADER)])
        meshes = {LOADER["name"]: vehicle_mesh(LOADER), **vehicle_parts(LOADER)}
        self.assertIn(ident, [child["name"] for child in car_actor_children(LOADER, meshes)])
        # Other kinds never get a bucket.
        for spec in VEHICLES:
            if spec["kind"] != "loader":
                self.assertEqual(loader_parts(spec), [], spec["name"])

    def test_bucket_sits_in_front_of_the_wheels_and_bumper(self):
        """Wider than the tyres, ahead of the front tyres and the front guard (fbmp), touching neither."""
        _header, groups = _bucket_groups()
        (bx0, _by0, bz0), (bx1, _by1, bz1) = _bbox([p for g in groups for p in g[1]])
        r = LOADER["radius"]
        self.assertLess(bz1, LOADER["axles"][0] - r)  # behind the bucket: front tyre's leading edge
        fbmp = vehicle_parts(LOADER)[LOADER["name"].lower() + "fbmp"]
        self.assertLess(bz1, min(p[2] for p in fbmp.vertices))
        self.assertAlmostEqual(bz0, LOADER["min"][2], delta=0.01)  # the teeth are the nose
        self.assertGreaterEqual(bx1 - bx0, 2 * (LOADER["body_x"] + 0.9 * r) - 1e-6)

    def test_lift_arms_meet_the_bucket_hinge(self):
        """Each lift arm's tip ends at the bucket's hinge pin on its side (within 1.5 cm in y and z)."""
        _header, groups = _bucket_groups()
        pins = {name: verts for name, verts, *_rest in groups if name.startswith("hinge_pin")}
        self.assertEqual(sorted(pins), ["hinge_pin_L", "hinge_pin_R"])
        arms = {name: verts for name, verts, *_rest in _groups(LOADER) if name.startswith("lift_arm")}
        self.assertEqual(sorted(arms), ["lift_arm_L", "lift_arm_R"])
        for tag in "LR":
            pin = pins["hinge_pin_" + tag]
            centre = [sum(p[k] for p in pin) / len(pin) for k in range(3)]
            tip_z = min(p[2] for p in arms["lift_arm_" + tag])
            tip = [p for p in arms["lift_arm_" + tag] if p[2] < tip_z + 1e-4]
            tip_y = sum(p[1] for p in tip) / len(tip)
            self.assertLess(abs(tip_z - centre[2]), 0.015, tag)
            self.assertLess(abs(tip_y - centre[1]), 0.015, tag)
            # Same side of the car, and the pin spans the arm's width.
            self.assertGreater(min(p[0] for p in tip) * centre[0], 0, tag)
            self.assertLessEqual(min(abs(p[0]) for p in pin), min(abs(p[0]) for p in tip))
            self.assertGreaterEqual(max(abs(p[0]) for p in pin), max(abs(p[0]) for p in tip))

    def test_stale_bucket_is_refused(self):
        """A loader spec change without re-running Blender fails on the bucket as well as the body."""
        spec = dict(LOADER)
        spec["max"] = (spec["max"][0], spec["max"][1] + 0.01, spec["max"][2])
        with self.assertRaises(ValueError):
            actor_asset_mesh(spec, BUCKET_SUFFIX)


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

    def test_body_mesh_has_no_road_wheels(self):
        """The body keeps every OBJ group except the wheel_<axle><side> ones (steering_wheel, tubs stay)."""
        for spec in DESIGN_SPECS:
            names = [name for name, *_rest in _groups(spec)]
            wheels = [n for n in names if n.startswith("wheel_") and not n.startswith("wheel_tub")]
            self.assertEqual(len(wheels), 2 * len(spec["axles"]), spec["name"])
            body_tris = [part for part in body_asset_mesh(spec).parts if part[0] == "tris"]
            self.assertEqual(len(body_tris), len(names) - len(wheels), spec["name"])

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
            for key in ("body_x", "radius", "turn"):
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


class ObjReaderTests(unittest.TestCase):
    def test_reads_objects_roles_and_relative_indices(self):
        """Vertices renumber per object; negative indices count back from the last vertex."""
        text = "\n".join([
            "# spec: test",
            "o a", "v 0 0 0", "v 1 0 0", "v 0 1 0",
            "usemtl BODY", "f 1 2 3",
            "o b", "v 0 0 1", "v 1 0 1", "v 0 1 1",
            "usemtl TYRE", "f -3 -2 -1", "usemtl HUB", "f 4/1/1 6/1/1 5/1/1",
        ])
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "t.obj")
            with open(path, "w") as fh:
                fh.write(text + "\n")
            header, groups = read_body_obj(path)
        self.assertEqual(header["spec"], "test")
        self.assertEqual([g[0] for g in groups], ["a", "b"])
        self.assertEqual(groups[1][2], [(0, 1, 2), (0, 2, 1)])
        self.assertEqual(groups[1][3], ["TYRE", "HUB"])
        self.assertEqual(groups[1][1][0], (0.0, 0.0, 1.0))

    def test_rejects_unknown_roles_and_polygons(self):
        """Only triangles and the documented roles are accepted."""
        for body in ("o a\nv 0 0 0\nv 1 0 0\nv 0 1 0\nusemtl CHROME\nf 1 2 3\n",
                     "o a\nv 0 0 0\nv 1 0 0\nv 0 1 0\nv 1 1 0\nusemtl BODY\nf 1 2 4 3\n"):
            with tempfile.TemporaryDirectory() as tmp:
                path = os.path.join(tmp, "t.obj")
                with open(path, "w") as fh:
                    fh.write(body)
                with self.assertRaises(ValueError):
                    read_body_obj(path)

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


class CockpitGridReflectTests(unittest.TestCase):
    """#88: cockpit overlays, grid portraits, reflective windscreen material."""

    def test_car_file_names_cockpit_grid_and_reflect(self):
        """car_text / car_screen_text no longer say none for the three art slots."""
        from vehicles.carfile import car_screen_text, car_text
        from vehicles.images import COCKPIT_VIEWS, grid_image_line, reflective_material_name

        spec = DESIGN_SPECS[0]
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

        spec = DESIGN_SPECS[0]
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

    def test_simple_and_shell_fit_the_box_and_are_cheap(self):
        """LOD and SHELL stay inside the collision box. The LOD has far fewer
        verts than the body; SHELL is the body with every hinged and loose
        part, because the engine draws it in their place until the first dent."""
        from vehicles.lod import lod_and_shell_meshes, lod_model_name, simple_mesh, shell_mesh
        for spec in DESIGN_SPECS:
            body = vehicle_mesh(spec)
            simple = simple_mesh(spec)
            shell = shell_mesh(spec)
            self.assertLess(len(simple.vertices), len(body.vertices) // 2, spec["name"])
            whole = [body, *vehicle_parts(spec).values()]
            self.assertEqual(len(shell.vertices), sum(len(m.vertices) for m in whole), spec["name"])
            self.assertEqual(len(shell.faces), sum(len(m.faces) for m in whole), spec["name"])
            extras = lod_and_shell_meshes(spec)
            self.assertEqual(set(extras), {lod_model_name(spec), "SHELL"})
            (x0, y0, z0), (x1, y1, z1) = spec["min"], spec["max"]
            for name, mesh in extras.items():
                for p in mesh.vertices:
                    self.assertGreaterEqual(p[1], 0.0, (spec["name"], name, p))
                    self.assertTrue(x0 - 0.01 <= p[0] <= x1 + 0.01, (name, p))
                    self.assertTrue(z0 - 0.01 <= p[2] <= z1 + 0.01, (name, p))

    def test_car_file_and_dat_carry_lod_and_shell(self):
        """car_text lists one extra LOD; gen_car writes ``.1`` and ``SHELL`` models."""
        import re
        import struct
        import tempfile
        from datatree import DataTree
        from vehicles.carfile import car_text, gen_car
        from vehicles.lod import LOD_DISTANCE, lod_model_name
        from vehicles.specs import VEHICLE_SCALE

        spec = DESIGN_SPECS[0]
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


class BodyTextureTests(unittest.TestCase):
    """#85: UV-mapped bodies and original paint pixelmaps (no retail art)."""

    def test_obj_vertices_carry_cylindrical_uvs(self):
        """Every exported body vertex has a vt; the wrap covers a real range of the car."""
        for spec in DESIGN_SPECS:
            groups = _groups(spec)
            us, vs = [], []
            for _name, verts, _tris, _roles, _smooth, uvs in groups:
                self.assertEqual(len(uvs), len(verts), spec["name"])
                us += [u for u, _v in uvs]
                vs += [v for _u, v in uvs]
            # Cylindrical u wraps the hull; a cab-over (lorry) is narrow in
            # yaw, so only require a clear span rather than a half-turn.
            self.assertGreater(max(us) - min(us), 0.1, spec["name"])
            self.assertGreater(max(vs) - min(vs), 0.2, spec["name"])
            mesh = body_asset_mesh(spec)
            self.assertGreater(len(mesh.vertex_uvs), 10, spec["name"])

    def test_paint_materials_and_pixelmaps(self):
        """gen_car writes a BODY colour_map and matching PIX under the car directory."""
        import tempfile
        from datatree import DataTree
        from vehicles.carfile import gen_car
        from vehicles.textures import paint_map_name, paint_pixels, vehicle_paint_materials

        spec = DESIGN_SPECS[0]
        mats = {m["name"]: m for m in vehicle_paint_materials(spec)}
        body = mats[spec["name"] + ".MAT"]
        self.assertEqual(body["colour_map"], paint_map_name(spec))
        self.assertEqual(body["colour"], 0xFFFFFF)
        px = paint_pixels(spec)
        self.assertEqual(len(px), 64 * 64)
        self.assertGreater(len(set(px)), 8, "paint is not a flat fill")
        with tempfile.TemporaryDirectory() as tmp:
            t = DataTree(tmp)
            gen_car(t)
            for stem in ("TESTCAR", "COUPE", "LORRY"):
                for depth in ("PIX8", "PIX16"):
                    path = os.path.join(tmp, "DATA", "CARS", stem, depth, stem + "BODY.PIX")
                    self.assertTrue(os.path.isfile(path), path)

    def test_funk_swaps_tail_frames_for_brake_and_reverse(self):
        """#86: car_text FUNK section selects TAIL frames via texturebits BV."""
        import re
        import tempfile
        from datatree import DataTree
        from vehicles.carfile import car_text, gen_car
        from vehicles.textures import TAIL_FRAME_SUFFIXES, funk_lines, tail_map_name, vehicle_paint_materials

        spec = DESIGN_SPECS[0]
        lines = [re.split(r"\s*//", ln)[0].strip() for ln in funk_lines(spec)]
        self.assertEqual(lines[0], spec["name"] + "TAIL.MAT")
        self.assertEqual(lines[1:8], [
            "constant", "none", "none", "frames", "approximate", "texturebits", "BV"])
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


class SmoothingTests(unittest.TestCase):
    def test_bodies_keep_creases(self):
        """Each body splits into several smoothing groups (sharp edges), all fitting BRender's u16 mask."""
        for spec in DESIGN_SPECS:
            # groups: name, verts, tris, roles, smoothing, uvs
            masks = {m for _n, _v, _t, _r, smooth, _uv in _groups(spec) for m in smooth}
            self.assertGreater(len(masks), 2, spec["name"])
            self.assertTrue(all(0 <= m <= 0xFFFF for m in masks), spec["name"])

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


class SideViewTests(unittest.TestCase):
    def test_fill_tri_covers_pixel_centres_and_depth_tests(self):
        """A right triangle covers the pixel centres under its hypotenuse; a nearer one overwrites it."""
        art = carart.Art(8, 8)
        zbuf = [-1e9] * 64
        carart._fill_tri(art, [(0, 0), (8, 0), (0, 8)], (0.0, 0.0, 0.0), (10, 10, 10), zbuf)
        covered = [(x, y) for y in range(8) for x in range(8) if art.mask[y * 8 + x]]
        self.assertTrue(all(x + y <= 7 for x, y in covered))
        self.assertEqual(len(covered), 36)
        carart._fill_tri(art, [(0, 0), (8, 0), (0, 8)], (-1.0, -1.0, -1.0), (99, 99, 99), zbuf)
        self.assertEqual(art.px[0], (10, 10, 10))  # farther (smaller x) loses
        carart._fill_tri(art, [(0, 0), (8, 0), (0, 8)], (1.0, 1.0, 1.0), (50, 50, 50), zbuf)
        self.assertEqual(art.px[0], (50, 50, 50))

    def test_menu_outline_comes_from_the_blender_body(self):
        """The side view rasterises the body triangles: a body-only pixel (the roof) is in the mask."""
        for spec in DESIGN_SPECS:
            _boxes, _wheels, tris = carart._side_primitives(spec)
            self.assertGreater(len(tris), 100, spec["name"])
            mark = carart.side_landmarks(spec)
            art = carart.car_picture(192, 128, spec["menu_paint"], spec["menu_style"], spec=spec)
            self.assertTrue(art.mask[mark["roof_y"] * 192 + mark["peak_x"]], spec["name"])


if __name__ == "__main__":
    unittest.main()
