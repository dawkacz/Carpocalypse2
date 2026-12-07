#!/usr/bin/env python3
"""Unit checks for the #94 damage/camera/suspension playtest harness.

    python3 scripts/testdata/test_playtest_damage.py

No game needed. Covers the telemetry summaries and the grid rewrite the
playtest tool uses before a crash/bumps run.
"""
import os
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "tools"))

import playtest_damage as pt  # noqa: E402
from track import constants  # noqa: E402
from vehicles import specs  # noqa: E402
from vehicles.carfile import camera_positions  # noqa: E402


def row(**kwargs):
    """One telemetry sample with defaults for the columns the summaries read."""
    base = {
        "v_fwd": 10.0, "x": -25.0, "z": 8.0, "dmg_sum": 0, "last_impact": 7,
        "oldd0": 0.05, "oldd1": 0.05, "oldd2": 0.05, "oldd3": 0.05,
        "susp_h_f": 0.06, "susp_h_r": 0.06, "ride_height": 0.04,
        "cam_bump_x": 0.0, "cam_bump_y": 0.1, "cam_bump_z": -0.3,
        "cam_cock_x": 0.0, "cam_cock_y": 0.12, "cam_cock_z": -0.1,
        "cam_world_x": -25.0, "cam_world_y": 0.2, "cam_world_z": 7.7,
        "camera_mode": 8,
    }
    for c in pt.DAMAGE_COLS:
        base[c] = 0
    base.update(kwargs)
    return base


class PlaytestDamageHelpers(unittest.TestCase):
    def test_damage_summary_reports_which_units_rose(self):
        """A wall hit that damages the engine and left-front wheel shows up as
        deltas and picks the impact side from the first rising frame."""
        rows = [
            row(v_fwd=15.0),
            row(v_fwd=12.0, dmg_engine=20, dmg_lf_wheel=8, dmg_sum=28, last_impact=4),
            row(v_fwd=1.0, dmg_engine=25, dmg_lf_wheel=8, dmg_sum=33, last_impact=4),
        ]
        s = pt.damage_summary(rows)
        self.assertEqual(s["delta"], {"dmg_engine": 25, "dmg_lf_wheel": 8})
        self.assertEqual(s["last_impact"], "front")
        self.assertEqual(s["impact_inferred"], "front")
        self.assertEqual(s["dmg_sum_end"], 33)
        self.assertAlmostEqual(s["v_peak"], 15.0)

    def test_damage_summary_empty_when_chance_misses(self):
        """Player hits are PercentageChance-gated: a clean miss still records
        the impact side and peak speed with an empty delta."""
        rows = [row(v_fwd=18.0, last_impact=4), row(v_fwd=0.5, last_impact=4)]
        s = pt.damage_summary(rows)
        self.assertEqual(s["delta"], {})
        self.assertEqual(s["last_impact"], "front")

    def test_infer_front_when_wall_leaves_impact_unknown(self):
        """Wall hits never latch last_impact_location; engine damage still
        marks the hit as a front impact for the report."""
        rows = [
            row(v_fwd=10.0, last_impact=7),
            row(v_fwd=1.0, dmg_engine=40, dmg_transmission=5, dmg_sum=45, last_impact=7),
        ]
        s = pt.damage_summary(rows)
        self.assertEqual(s["last_impact"], "unknown")
        self.assertEqual(s["impact_inferred"], "front")

    def test_suspension_summary_peak_to_peak(self):
        """Bumps travel is the range of each wheel's oldd over the run."""
        rows = [
            row(oldd0=0.04, oldd1=0.05, oldd2=0.05, oldd3=0.05),
            row(oldd0=0.055, oldd1=0.05, oldd2=0.048, oldd3=0.05),
            row(oldd0=0.045, oldd1=0.052, oldd2=0.05, oldd3=0.049),
        ]
        s = pt.suspension_summary(rows)
        self.assertAlmostEqual(s["oldd0_pp"], 0.015)
        self.assertAlmostEqual(s["oldd1_pp"], 0.002)
        self.assertAlmostEqual(s["oldd2_pp"], 0.002)
        self.assertAlmostEqual(s["oldd3_pp"], 0.001)

    def test_camera_summary_matches_car_file(self):
        """Internal mode plus bumper/cockpit offsets matching camera_positions
        counts as a pass for the car-mounted camera check."""
        spec = specs.PLAYER_VEHICLE
        bumper, cockpit = camera_positions(spec)
        r = row(
            cam_bump_x=bumper[0], cam_bump_y=bumper[1], cam_bump_z=bumper[2],
            cam_cock_x=cockpit[0], cam_cock_y=cockpit[1], cam_cock_z=cockpit[2],
            cam_world_x=-25.1, cam_world_y=0.3, cam_world_z=7.8, camera_mode=8,
        )
        s = pt.camera_summary([r], spec)
        self.assertTrue(s["ok"])
        self.assertTrue(s["match_file"])
        self.assertEqual(s["camera_mode"], 8)
        self.assertGreater(s["cam_planar_offset"], 0.0)

    def test_crash_start_faces_the_left_cliff(self):
        """The crash grid sits inside WALL_INNER and yaw 90 aims at -x."""
        self.assertLess(pt.CRASH_START[0], -20.0)
        self.assertGreater(pt.CRASH_START[0], -constants.WALL_INNER)
        self.assertEqual(pt.CRASH_YAW, 90)
        # A few model units of run-up before the pine/wall belt.
        self.assertGreater(constants.WALL_INNER + pt.CRASH_START[0], 2.0)
        self.assertEqual(pt.RAM_YAW, 90)
        self.assertEqual(pt.RAM_START, constants.TRACK_START)

    def test_set_grid_rewrites_start_and_yaw(self):
        """set_grid updates both the position and the yaw comment lines the
        track writer emits."""
        from datatree import v

        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "DATA", "RACES", "TESTTRK")
            os.makedirs(path)
            race = os.path.join(path, "TESTTRK.TXT")
            with open(race, "w", newline="") as f:
                f.write("\r\n".join([
                    v("%s,%s,%s" % constants.TRACK_START, "grid start"),
                    v(0, "grid direction (yaw, degrees)"),
                    "END",
                    "",
                ]))
            pt.set_grid(tmp, pt.CRASH_START, pt.CRASH_YAW)
            with open(race, newline="") as f:
                lines = f.read().split("\r\n")
            self.assertTrue(lines[0].startswith("%s,%s,%s" % pt.CRASH_START))
            self.assertTrue(lines[1].startswith("%s\t" % pt.CRASH_YAW))


if __name__ == "__main__":
    unittest.main()
