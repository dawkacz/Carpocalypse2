#!/usr/bin/env python3
"""Checks on the pedestrians: their models in assets/peds, their moves, and the files about them (peds.py).

Run with ``python3 scripts/testdata/test_peds.py``; ctest runs it as ``testdata_peds_tests``. It needs no game data,
no build and no Blender.
"""
import math
import os
import re
import struct
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import peds  # noqa: E402
from lakeside import assets as lake_assets, write as lake_write  # noqa: E402
from lakeside.assets import read_png  # noqa: E402
from test_effects import Files, source, values  # noqa: E402


def pose(move, frame):
    make, frames, _, _ = peds.MOVE_LIST[move]
    return make(frame, frames)


def bone_points(name, turns):
    """{bone: points} in units, y up from the sole, z to the front, of a person whose bones are held as ``turns`` says."""
    _, joints = peds.read(name)
    at, world = {}, {}
    for bone, parent, _ in peds.BONES:
        m = peds.bone_matrix(bone, **turns.get(bone, {}))

        def to_file(p):
            return p[0], -p[2], p[1]        # x left, y back, z up

        def from_file(p):
            return p[0], p[2], -p[1]

        def turn(p, m=m):
            q = to_file(p)
            return from_file([sum(q[i] * m[i][k] for i in range(3)) for k in range(3)])
        if parent < 0:
            world[bone] = lambda p, turn=turn: turn(p)
        else:
            up = peds.NAMES[parent]
            offset = [(joints[bone][i] - joints[up][i]) * peds.METRE for i in range(3)]
            world[bone] = lambda p, turn=turn, offset=offset, up=up: world[up]([a + b for a, b in zip(turn(p), offset)])
        verts = peds.read(name)[0][bone][0]
        at[bone] = [world[bone]([(p[i] - joints[bone][i]) * peds.METRE for i in range(3)]) for p in verts]
    return at


class ModelTests(unittest.TestCase):
    def test_everybody_has_every_bone(self):
        for name in peds.PEOPLE:
            bones, joints = peds.read(name)
            self.assertEqual(set(bones), set(peds.NAMES), name)
            self.assertEqual(set(joints), set(peds.NAMES), name)
            self.assertEqual(joints["PELVIS"], (0.0, 0.0, 0.0), name)

    def test_size_and_budget(self):
        """People, standing on the ground, of so many triangles that sixty of them do not matter."""
        for name in peds.PEOPLE:
            bones, _ = peds.read(name)
            points = [p for verts, _, _ in bones.values() for p in verts]
            self.assertAlmostEqual(min(p[1] for p in points), 0.0, delta=0.02, msg=name)
            self.assertTrue(1.5 < max(p[1] for p in points) < 2.1, name)
            self.assertLessEqual(sum(len(tris) for _, _, tris in bones.values()), 2000, name)

    def test_left_is_left(self):
        """x runs to the person's left, so the left arm and leg are there."""
        for name in peds.PEOPLE:
            _, joints = peds.read(name)
            for bone in ("ARM", "FORE", "LEG", "SHIN"):
                self.assertGreater(joints["L" + bone][0], 0, (name, bone))
                self.assertLess(joints["R" + bone][0], 0, (name, bone))

    def test_picture(self):
        for name in peds.PEOPLE:
            w, h, pal, px = read_png(os.path.join(peds.ASSETS, name.lower(), "skin.png"))
            self.assertEqual((w, h), (512, 512), name)
            self.assertEqual(min(pal[i][3] for i in set(px)), 255, name)
            for bone, (_, uvs, _) in peds.read(name)[0].items():
                self.assertTrue(all(-1e-4 <= q <= 1 + 1e-4 for uv in uvs for q in uv), (name, bone))


class RootTests(unittest.TestCase):
    def test_the_root_is_over_the_ground(self):
        """CastRayDownThruFaces looks for the ground from the root down, then from the grounding offset higher. With
        both on the ground it missed it now and then, and people fell over while they walked."""
        self.assertGreater(peds.ROOT_HEIGHT, 0.01)
        t = Files()
        peds.write_form(t)
        offsets = [float(ln.split("\t")[0]) for ln in map(str, t.files["PEDS/MOVES/%s.TXT" % peds.MOVES]) if "grounding offset" in ln]
        self.assertEqual(len(offsets), len(peds.MOVE_LIST))
        self.assertEqual(set(offsets), {peds.ROOT_HEIGHT})

    def test_the_soles_are_on_the_ground(self):
        """What the root is lifted by, the models and the joints below it are lowered by."""
        for name in peds.PEOPLE:
            _, joints = peds.read(name)
            t = Files()
            peds.write_person(t, name)
            lines = values(t.files["PEDS/PEEPS/%s/%s.TXT" % (name, name)])
            at = lines.index(name[:5] + "LLEG")
            leg = float(lines[at + 2].split(",")[1])
            self.assertAlmostEqual(leg + peds.ROOT_HEIGHT, joints["LLEG"][1] * peds.METRE, places=4)
            rest = min(p[1] for p in peds.read(name)[0]["PELVIS"][0]) * peds.METRE
            self.assertAlmostEqual(min(p[1] for p in peds.bone_mesh(name, "PELVIS").vertices), rest - peds.ROOT_HEIGHT, places=5)


class MoveTests(unittest.TestCase):
    def test_every_core_move(self):
        """The moves without a fallback in gPed_move_fsm: one that is missing ends the game."""
        self.assertLessEqual({0, 30, 40, 72, 74, 80, 81, 91, 94, 95, 111, 112}, set(peds.MOVE_LIST))
        self.assertIn("gPed_move_fsm", source("pedestrn.c"))

    def test_files_have_the_size_that_is_read(self):
        for move, (_, frames, _, _) in peds.MOVE_LIST.items():
            data = peds.move_file(move)
            self.assertEqual(struct.unpack_from("<ii", data), (len(peds.BONES), frames))
            self.assertEqual(len(data), 8 + len(peds.BONES) * 37 + frames * len(peds.BONES) * 48, move)

    def test_rotations_only_rotate(self):
        for move, (_, frames, _, _) in peds.MOVE_LIST.items():
            for f in (0, frames // 3, frames - 1):
                for bone in peds.NAMES:
                    m = peds.bone_matrix(bone, **pose(move, f).get(bone, {}))
                    for i in range(3):
                        for j in range(3):
                            self.assertAlmostEqual(sum(m[i][k] * m[j][k] for k in range(3)), float(i == j), places=6)

    def test_a_walk_is_a_walk(self):
        """The legs go to the front and to the back in turn, knees bend backwards, and the feet stay near the ground."""
        for move in (30, 40, 111):
            _, frames, _, _ = peds.MOVE_LIST[move]
            left = [pose(move, f)["LLEG"]["pitch"] for f in range(frames)]
            right = [pose(move, f)["RLEG"]["pitch"] for f in range(frames)]
            self.assertGreater(max(left), 15)
            self.assertLess(min(left), -5)
            self.assertAlmostEqual(left[0], right[frames // 2], places=5)
            for f in range(frames):
                self.assertLessEqual(pose(move, f)["LSHIN"]["pitch"], 0)
                low = min(p[1] for points in bone_points("CLERK", pose(move, f)).values() for p in points)
                self.assertTrue(-0.02 < low < 0.05, (move, f, low))

    def test_pitch_swings_to_the_front(self):
        """Seen in the game: positive pitch takes a leg, an arm and the head to where the person looks."""
        for bone in ("LLEG", "RARM", "TORSO"):
            still = bone_points("CLERK", {})[bone]
            bent = bone_points("CLERK", {bone: dict(pitch=40)})[bone]
            self.assertGreater(sum(p[2] for p in bent) / len(bent), sum(p[2] for p in still) / len(still) + 0.01, bone)

    def test_getting_up_starts_lying_and_ends_on_the_feet(self):
        for move, side in ((80, 1), (81, -1)):
            frames = peds.MOVE_LIST[move][1]
            head = [sum(p[1] for p in q) / len(q) for q in (bone_points("CLERK", pose(move, f))["HEAD"] for f in (0, frames - 1))]
            self.assertLess(head[0], 0.08)
            self.assertGreater(head[1], 0.17)
            nose = [p[2] for p in bone_points("CLERK", pose(move, 0))["HEAD"]]
            self.assertGreater(side * sum(nose), 0, move)


class SpawnTests(unittest.TestCase):
    def test_the_village_has_the_grounds_that_people_appear_on(self):
        """A spawn list that names a material the track does not have leaves the streets empty."""
        grounds = {lake_assets.ground().at(x * 1.0, z * 1.0)[1] for x in range(-60, 61, 3) for z in range(-60, 61, 3)
                   if lake_assets.ground().at(x * 1.0, z * 1.0)}
        for name, density in lake_write.PED_GROUND:
            self.assertIn(name, grounds)
            self.assertTrue(0 < density <= 3)

    def test_giblets_have_a_model_each(self):
        have = {name for name, _, _, _ in peds.LUMPS}
        for _, _, most, models in peds.LUMP_SIZES:
            self.assertLessEqual(set(models), have)
            self.assertLessEqual(most, 10)
        self.assertTrue(all(re.fullmatch(r"[A-Z]+", n) for n in have))
        self.assertTrue(math.isclose(sum(m for _, _, m in peds.BONES), 80, abs_tol=5))


if __name__ == "__main__":
    unittest.main()
