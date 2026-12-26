#!/usr/bin/env python3
"""Unit checks for the comparison of two builds of the game (tools/compare_runs.py).

    python3 scripts/testdata/test_compare_runs.py

No game needed: a small script stands in for it. Covers what counts as the same drive, and what is said of one that
differs or does not come to its end.
"""
import os
import shutil
import stat
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "tools"))

import compare_runs  # noqa: E402

LINES = ["t,x,world", "0.033,1.5,7", "0.066,1.6,8"]


class FirstDifferenceTests(unittest.TestCase):
    def test_same(self):
        self.assertIsNone(compare_runs.first_difference(LINES, list(LINES)))

    def test_names_the_first_frame_and_its_columns(self):
        other = LINES[:1] + ["0.033,1.5,9", "0.066,1.7,9"]
        self.assertEqual(compare_runs.first_difference(LINES, other), "frame 0 (0.033 s): world 7 / 9")

    def test_every_digit_counts(self):
        other = LINES[:2] + ["0.066,1.60,8"]
        self.assertEqual(compare_runs.first_difference(LINES, other), "frame 1 (0.066 s): x 1.6 / 1.60")

    def test_one_is_longer(self):
        self.assertEqual(compare_runs.first_difference(LINES, LINES[:2]), "one is longer: 2 and 1 frames")

    def test_other_columns(self):
        self.assertIn("columns differ", compare_runs.first_difference(LINES, ["t,x"] + LINES[1:]))


@unittest.skipIf(os.name == "nt", "the stand-in for the game is a shell script")
class DriveTests(unittest.TestCase):
    """What ``drive`` does with a game, here a shell script."""

    def setUp(self):
        self.folder = tempfile.mkdtemp()
        self.addCleanup(shutil.rmtree, self.folder)
        kept = compare_runs.playtest.set_grid
        compare_runs.playtest.set_grid = lambda folder, position, yaw: None
        self.addCleanup(setattr, compare_runs.playtest, "set_grid", kept)

    def game(self, script):
        path = os.path.join(self.folder, "game")
        with open(path, "w") as f:
            f.write("#!/bin/sh\n" + script)
        os.chmod(path, os.stat(path).st_mode | stat.S_IXUSR)
        return path

    def test_a_drive_that_ends(self):
        """The lines without the comments, the fixed clock is on, and no other C2_ variable gets in."""
        os.environ["C2_SHADOWS"] = "0"
        self.addCleanup(os.environ.pop, "C2_SHADOWS")
        game = self.game('printf "# start\\nt,switches\\n$C2_FRAME_TIME,$C2_TESTDRIVE$C2_SHADOWS$C2_CLASSIC\\n# done\\n"'
                         ' > "$C2_TELEMETRY"\nexec sleep 20\n')
        lines = compare_runs.drive(game, self.folder, "ram", {"C2_CLASSIC": "1"}, "software", 10)
        self.assertEqual(lines, ["t,switches", "33,ram1"])

    def test_a_game_that_stops_too_early(self):
        game = self.game('printf "t\\n1\\n" > "$C2_TELEMETRY"\nexit 1\n')
        self.assertIsNone(compare_runs.drive(game, self.folder, "ram", {}, "software", 10))


if __name__ == "__main__":
    unittest.main()
