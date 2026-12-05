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
- the menu side view rasterises the triangles.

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
    MAX_CRUSH_VERTICES, ROLES, VERTEX_BUDGET, asset_paths, body_asset_mesh, read_body_obj, spec_fingerprint)
from vehicles.mesh import flap_panels, vehicle_mesh  # noqa: E402
from vehicles.parts import vehicle_parts  # noqa: E402
from vehicles.specs import VEHICLES, vehicle_colours  # noqa: E402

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
        """All seven stems have a Blender body; each design ships .blend, .obj and a preview."""
        self.assertEqual(len(DESIGN_SPECS), len(VEHICLES))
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
            for ident, mesh in vehicle_parts(spec).items():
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
            for _name, _verts, _tris, roles, _smooth in _groups(spec):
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

    def test_stale_asset_is_refused(self):
        """A spec change without re-running Blender fails loudly instead of shipping a misfit body."""
        spec = dict(DESIGN_SPECS[0])
        spec["radius"] = spec["radius"] + 0.01
        with self.assertRaises(ValueError):
            body_asset_mesh(spec)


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
        mesh.triangles([(0, 0, 1), (1, 0, 1), (0, 1, 1)], [(0, 1, 2)], "B.MAT")
        self.assertEqual(mesh.faces, [(0, 2, 1), (3, 4, 5)])
        self.assertEqual(mesh.face_materials, [1, 2])
        self.assertEqual(mesh.materials, ["A.MAT", "B.MAT"])
        self.assertEqual([p[0] for p in mesh.parts], ["tris", "tris"])


class SmoothingTests(unittest.TestCase):
    def test_bodies_keep_creases(self):
        """Each body splits into several smoothing groups (sharp edges), all fitting BRender's u16 mask."""
        for spec in DESIGN_SPECS:
            masks = {m for *_head, smooth in _groups(spec) for m in smooth}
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
