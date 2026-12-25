#!/usr/bin/env python3
"""Lorry cargo box and barn doors, and the promise that other stems have no freight.

    python3 scripts/testdata/test_lorry_cargo.py

No game, SDL or renderer. Hinge indices (Mesh.box order, z fastest):

- ``lorryldor`` flap hinge ``(0, 2, 1)`` — vertical outer (-x) edge
- ``lorryrdor`` flap hinge ``(4, 6, 5)`` — vertical outer (+x) edge

Ease words are single tokens so ``GetALineAndInterpretCommand`` matches them
(it splits on spaces). Doors are ``normal`` (the normal detach force, 0.30);
the box is ``difficult`` (twice, 0.60). A wall hit is about 0.16 to 0.26, so
it swings the doors and leaves both the doors and the box on. Both thresholds
sit under the lightest car's split impulse (1.2).
"""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from datatree import DataTree  # noqa: E402
from vehicles.carfile import car_actor_children, gen_car  # noqa: E402
from vehicles.crush import crush_text  # noqa: E402
from vehicles.lorry_cargo import (  # noqa: E402
    LEFT_DOOR_HINGE,
    RIGHT_DOOR_HINGE,
    cargo_layout,
)
from vehicles.mesh import flap_panels, vehicle_cabin, vehicle_mesh  # noqa: E402
from vehicles.parts import vehicle_parts  # noqa: E402
from vehicles.specs import VEHICLE_PARTS, VEHICLES, vehicle_colours  # noqa: E402

def _token(line):
    """First token the way GetAnInt / GetALineAndInterpretCommand split a line."""
    head = line.split("//", 1)[0]
    for sep in "\t,/":
        head = head.replace(sep, " ")
    parts = head.split()
    return parts[0] if parts else ""


def _parse_wam(lines):
    """Crush entries in LoadCarCrush order. ``boring`` has no ease line."""
    if lines[0] != "VERSION 4":
        raise AssertionError(lines[0])
    count = int(_token(lines[13]))
    idx = 14
    entries = []
    for _ in range(count):
        name = _token(lines[idx])
        soft = _token(lines[idx + 1])
        kind = _token(lines[idx + 2])
        idx += 3
        entry = {"name": name, "softness": soft, "type": kind}
        if kind == "boring":
            entry["smash"] = int(_token(lines[idx]))
            idx += 1
        elif kind == "detach":
            entry["ease"] = _token(lines[idx])
            entry["detach"] = _token(lines[idx + 1])
            entry["shape"] = _token(lines[idx + 2])
            entry["smash"] = int(_token(lines[idx + 3]))
            idx += 4
        elif kind == "flap":
            entry["hinge"] = tuple(int(_token(lines[idx + i])) for i in range(3))
            entry["kev"] = int(_token(lines[idx + 3]))
            entry["ease"] = _token(lines[idx + 4])
            entry["shape"] = _token(lines[idx + 5])
            entry["smash"] = int(_token(lines[idx + 6]))
            idx += 7
        else:
            raise AssertionError(kind)
        entries.append(entry)
    if idx != len(lines):
        raise AssertionError((idx, len(lines), lines[idx:]))
    return entries


def _span(vertices, axis):
    vals = [p[axis] for p in vertices]
    return min(vals), max(vals)


class OtherVehiclesUnchangedTests(unittest.TestCase):
    def test_non_lorry_stems_have_no_freight_actors(self):
        """Car, pickup and off-road stems get flap panels, never the lorry box.

        The old hash freeze recorded geometry from before those flaps. Those
        stems may change their own panels; they must not pick up a cargo box,
        barn doors, or nested children.
        """
        for spec in VEHICLES:
            if spec["kind"] in ("lorry", "loader") or "skin" in spec:
                continue  # no flap panels (the loader and the skins have their own tests)
            n = spec["name"].lower()
            mesh = vehicle_mesh(spec)
            parts = vehicle_parts(spec)
            panels = flap_panels(spec)
            self.assertEqual(
                [p["suffix"] for p in panels],
                ["bonnet", "doorl", "doorr", panels[-1]["suffix"]],
                spec["name"],
            )
            for suffix in ("cargo", "ldor", "rdor"):
                self.assertNotIn(n + suffix, parts, spec["name"])
            for panel in panels:
                self.assertIn(n + panel["suffix"], parts, spec["name"])
            parsed = _parse_wam(crush_text(spec))
            names = {e["name"] for e in parsed}
            for suffix in ("cargo", "ldor", "rdor"):
                self.assertNotIn(n + suffix, names, spec["name"])
            self.assertEqual(
                [e["type"] for e in parsed],
                ["boring"] + ["detach"] * len(VEHICLE_PARTS) + ["flap"] * len(panels),
                spec["name"],
            )
            children = car_actor_children(spec, {spec["name"]: mesh, **parts})
            # Only the steering pivots nest an actor (their wheel); no freight nesting.
            nested = [c for c in children if "children" in c]
            self.assertTrue(all(c["name"].endswith("PIVOT.ACT") for c in nested), spec["name"])


class LorryCargoTests(unittest.TestCase):
    def spec(self):
        return next(s for s in VEHICLES if s["name"] == "LORRY")

    def test_cab_and_chassis_stay_on_the_body(self):
        """The body mesh is still the cab, glass and full-length chassis.

        The old cargo box reached y = 0.5 and used LORRYCARGO.MAT. That
        material must not be on the body, or the freight would crush with
        the cab. The chassis still runs (almost) the whole collision length
        so the frame is there after the box leaves; it stops short of the
        bumpers. The glass cabin corners are the same formula as before.
        """
        spec = self.spec()
        mesh = vehicle_mesh(spec)
        z0 = spec["min"][2]
        z1 = spec["max"][2]
        bx = spec["body_x"]
        self.assertEqual(
            vehicle_cabin(spec),
            ((-bx + 0.01, 0.24, z0 + 0.01), (bx - 0.01, 0.34, z0 + 0.24)),
        )
        self.assertIn(spec["name"] + "GLASS.MAT", mesh.materials)
        self.assertIn(spec["name"] + ".MAT", mesh.materials)
        self.assertNotIn(spec["name"] + "CARGO.MAT", mesh.materials)
        self.assertNotIn(spec["name"] + "BARN.MAT", mesh.materials)
        # The cab roof is at 0.38; the wind deflector and exhaust stack
        # (Blender body, assets/vehicles/lorry) rise toward the box top but
        # stay under the collision box.
        cab = [p for p in mesh.vertices if p[2] <= cargo_layout(spec)["cab_back"] + 1e-6]
        self.assertTrue(any(abs(p[1] - 0.38) < 1e-4 for p in cab))
        self.assertLessEqual(max(p[1] for p in mesh.vertices), spec["max"][1])
        low = [p for p in mesh.vertices if p[1] <= 0.1]
        self.assertLess(min(p[2] for p in low), z0 + 0.04)
        self.assertGreater(max(p[2] for p in low), z1 - 0.03)
        layout = cargo_layout(spec)
        # Nothing above the cargo floor reaches into the freight volume, so
        # the box can leave without taking part of the cab or stack.
        cab_z = max(p[2] for p in mesh.vertices if p[1] > 0.3)
        self.assertGreaterEqual(cab_z, layout["cab_back"])
        self.assertGreater(layout["z_front"], cab_z)

    def test_cargo_box_and_barn_doors_are_separate_actors(self):
        """Three extra actors: a detachable open box and two hinged doors.

        Doors sit on the rear face, split by a seam, and their flap indices
        are the outer vertical edge of the panel (the first eight vertices).
        They are children of the cargo actor; bumpers stay on the car.
        """
        spec = self.spec()
        parts = vehicle_parts(spec)
        layout = cargo_layout(spec)
        n = spec["name"].lower()
        shared = {n + suffix for suffix, *_ in VEHICLE_PARTS}
        self.assertEqual(set(parts) - shared, {n + "cargo", n + "ldor", n + "rdor"})
        colours = set(vehicle_colours(spec))
        for mesh in list(parts.values()) + [vehicle_mesh(spec)]:
            for mat in mesh.materials:
                self.assertIn(mat, colours, mat)

        shell = parts[n + "cargo"]
        self.assertIn(spec["name"] + "CARGO.MAT", shell.materials)
        self.assertIn(spec["name"] + "TYRE.MAT", shell.materials)
        self.assertNotIn(spec["name"] + "BARN.MAT", shell.materials)
        self.assertAlmostEqual(_span(shell.vertices, 2)[0], layout["z_front"])
        self.assertAlmostEqual(_span(shell.vertices, 2)[1], layout["z_door"])
        self.assertAlmostEqual(_span(shell.vertices, 0)[0], layout["x0"])
        self.assertAlmostEqual(_span(shell.vertices, 0)[1], layout["x1"])
        self.assertAlmostEqual(min(p[1] for p in shell.vertices), layout["y0"])
        self.assertAlmostEqual(max(p[1] for p in shell.vertices), layout["y1"])

        entries = {e["name"]: e for e in _parse_wam(crush_text(spec))}
        self.assertEqual(entries[n]["type"], "boring")
        self.assertEqual(entries[n]["softness"], "normal")
        self.assertEqual(entries[n + "cargo"]["type"], "detach")
        self.assertEqual(entries[n + "cargo"]["detach"], "fully_detach")
        self.assertEqual(entries[n + "cargo"]["ease"], "difficult")
        self.assertEqual(entries[n + "cargo"]["shape"], "box")
        self.assertEqual(len(entries), 1 + len(VEHICLE_PARTS) + 3)

        for suffix, hinge, outer_x in (
            ("ldor", LEFT_DOOR_HINGE, layout["x0"]),
            ("rdor", RIGHT_DOOR_HINGE, layout["x1"]),
        ):
            ident = n + suffix
            door = parts[ident]
            entry = entries[ident]
            self.assertEqual(entry["type"], "flap")
            self.assertEqual(entry["hinge"], hinge)
            self.assertEqual(entry["kev"], 0)
            self.assertEqual(entry["ease"], "normal")
            self.assertEqual(entry["shape"], "box")
            self.assertIn("dor", ident)
            self.assertGreaterEqual(len(ident), 4)
            self.assertLess(len(ident), 16)
            self.assertGreater(len(door.vertices), 8)
            panel = door.vertices[:8]
            h0, h1, h2 = (door.vertices[i] for i in hinge)
            self.assertAlmostEqual(h0[0], outer_x)
            self.assertAlmostEqual(h1[0], outer_x)
            self.assertAlmostEqual(h0[2], h1[2])
            self.assertGreater(abs(h0[1] - h1[1]), 0.2)
            self.assertNotAlmostEqual(h2[2], h0[2])
            self.assertAlmostEqual(_span(panel, 2)[0], layout["z_door"])
            self.assertAlmostEqual(_span(panel, 2)[1], layout["z1"])
            # Hardware may stand a few mm proud of the collision box; gen_car allows 1 cm.
            self.assertLessEqual(max(p[2] for p in door.vertices), spec["max"][2] + 0.01)
            self.assertGreaterEqual(min(p[1] for p in door.vertices), 0.0)

        left_panel = parts[n + "ldor"].vertices[:8]
        right_panel = parts[n + "rdor"].vertices[:8]
        self.assertLess(max(p[0] for p in left_panel), 0.0)
        self.assertGreater(min(p[0] for p in right_panel), 0.0)
        self.assertAlmostEqual(max(p[0] for p in left_panel), -min(p[0] for p in right_panel))

        children = car_actor_children(spec, {spec["name"]: vehicle_mesh(spec), **parts})
        by_name = {c["name"]: c for c in children}
        self.assertNotIn(n + "ldor", by_name)
        self.assertNotIn(n + "rdor", by_name)
        self.assertIn(n + "fbmp", by_name)
        hung = [c["name"] for c in by_name[n + "cargo"]["children"]]
        self.assertEqual(hung, [n + "ldor", n + "rdor"])

    def test_gen_car_writes_a_lorry_inside_the_collision_box(self):
        """gen_car's bounds assert is the check that hardware stays inside the hull.

        The written ``LORRY.WAM`` matches ``crush_text``. TESTCAR's crush text
        has no cargo actor (the baseline hash covers the rest of that file).
        """
        with tempfile.TemporaryDirectory() as tmp:
            gen_car(DataTree(tmp))
            wam = os.path.join(tmp, "DATA", "CARS", "LORRY", "LORRY.WAM")
            with open(wam, encoding="ascii") as f:
                text = f.read().replace("\r\n", "\n").rstrip("\n")
        self.assertEqual(text.split("\n"), crush_text(self.spec()))
        self.assertNotIn("lorrycargo", "\n".join(crush_text(VEHICLES[0])))


if __name__ == "__main__":
    unittest.main()
