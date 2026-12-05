#!/usr/bin/env python3
"""Checks for the synthetic vehicles' handling data and the autotuner.

    python3 scripts/testdata/test_handling.py

No game needed (CTest ``vehicle_handling_tests``). The tuned numbers in
``vehicles/handling.py`` come from ``tools/autotune_handling.py``, which
measures them in the running game; these tests check what can be checked
without it: every stem is tuned, first gear stays inside the rear tyres'
traction-scaled grip (model), top speed is sensible, the grip split and
turning circles follow the rules in ``vehicles/specs.py``, the car file
carries the values to ReadMechanics, and the tuner's telemetry metrics and
update step behave on known inputs.
"""

import math
import os
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "tools"))

import autotune_handling as at  # noqa: E402
from track import layout  # noqa: E402
from vehicles import specs  # noqa: E402
from vehicles.carfile import car_text  # noqa: E402
from vehicles.handling import HANDLING  # noqa: E402


def wheelbase(spec):
    zs = [z for _x, z, _steer in spec["wheels"]]
    return max(zs) - min(zs)


class HandlingDataTests(unittest.TestCase):
    def test_every_stem_is_tuned(self):
        """Each stem has tuned mechanics and a known handling class, and
        nothing is tuned that is not a stem."""
        names = {s["name"] for s in specs.VEHICLES}
        self.assertEqual(set(HANDLING), names)
        for spec in specs.VEHICLES:
            self.assertIn(spec["handling"], specs.HANDLING_CLASSES, spec["name"])
            for key in ("accel", "grip", "traction"):
                self.assertIn(key, spec, spec["name"])

    def test_first_gear_stays_inside_the_rear_grip(self):
        """First gear's peak drive (accel * gears) over the traction-scaled
        rear grip stays under 1, or the rear wheels never stop spinning and
        the box never leaves first gear. The grip here is the model's
        static value (2.5 * tan(rear angle) * rear axle share per tonne);
        the game measures about 5% less, which the tuner's 0.85 margin
        covers."""
        for spec in specs.VEHICLES:
            zs = [z for _x, z, steer in spec["wheels"] if steer]
            zr = [z for _x, z, steer in spec["wheels"] if not steer]
            share = (zs[0] - 0.0) / (zs[0] - zr[0])  # centre of mass at z = 0
            grip = 2.5 * math.tan(math.radians(spec["grip"][1])) * share
            ratio = at.first_gear_demand(spec["accel"]) / (spec["traction"] * grip)
            self.assertLess(ratio, 0.95, spec["name"])

    def test_top_speed_is_sensible(self):
        """With the launch setting the power, top speed (model) stays within
        25% of the red-line speed: no stem runs far past its rev limit, and
        none is too weak to reach most of it."""
        for spec in specs.VEHICLES:
            top = at.top_speed(spec, spec["accel"])
            self.assertLess(abs(top / at.redline_speed(spec) - 1.0), 0.25, spec["name"])

    def test_heavier_stems_launch_slower(self):
        """Power per tonne follows the launch targets: the loader is the
        weakest, a car the strongest."""
        accel = {s["name"]: s["accel"] for s in specs.VEHICLES}
        self.assertEqual(min(accel, key=accel.get), "LOADER")
        self.assertIn(max(accel, key=accel.get), ("COUPE", "TESTCAR", "HATCHBACK"))

    def test_grip_split_and_range(self):
        """Rear friction angle = front + the class's rear_bias (understeer at
        the limit); angles stay where tan() is well behaved; the traction
        multiplier only ever adds grip, up to the tuner's cap."""
        for spec in specs.VEHICLES:
            front, rear = spec["grip"]
            bias = specs.HANDLING_CLASSES[spec["handling"]]["rear_bias"]
            self.assertAlmostEqual(rear - front, bias, delta=0.02, msg=spec["name"])
            self.assertTrue(45.0 <= front < rear <= 85.0, spec["name"])
            self.assertTrue(1.0 <= spec["traction"] <= at.MAX_TRACTION, spec["name"])

    def test_turning_radius_follows_the_wheelbase(self):
        """turn is a radius in model units (ReadMechanics: curvature
        1 / (turn * 6.9 m)) set at a 30 degree lock: 2 * wheelbase. Every
        stem fits the tightest bend of the test track."""
        for spec in specs.VEHICLES:
            self.assertAlmostEqual(spec["turn"], 2.0 * wheelbase(spec), places=2, msg=spec["name"])
            self.assertLess(spec["turn"], layout.MIN_RADIUS, spec["name"])

    def test_car_file_carries_the_mechanics(self):
        """car_text writes turn, accel, the per-axle friction angles and the
        traction multiplier in ReadMechanics' order."""
        spec = specs.VEHICLES[0]
        lines = car_text(spec)
        values = [l.split("\t")[0] for l in lines]
        self.assertIn(str(spec["turn"]), values)
        self.assertIn(str(spec["accel"]), values)
        front, rear = spec["grip"]
        angles = [l.split("\t")[0] for l in lines if l.endswith("// friction angles")]
        steer = [w[2] for w in spec["wheels"]]
        self.assertEqual(angles, ["%s,%s" % ((front, front) if s else (rear, rear)) for s in steer])
        traction = [l.split("\t")[0] for l in lines if l.endswith("// traction multiplier")]
        self.assertEqual(traction, [str(spec["traction"])] * 4)


class EngineModelTests(unittest.TestCase):
    def test_torque_and_resistance(self):
        """CalcEngineForce's full-throttle torque is 0.64 at 6000 revs;
        resistance is 0.05 g rolling plus 0.0005 v^2 / M drag."""
        self.assertAlmostEqual(at.TORQUE_AT_REDLINE, 0.64, places=6)
        spec = dict(mass=2.0, speed=90)
        self.assertAlmostEqual(at.resistance(spec, 20.0), 0.5 + 0.0005 * 400 / 2.0)
        self.assertAlmostEqual(at.redline_speed(spec), 40.0)

    def test_gears(self):
        """The box changes up past 6000 revs: at the end of first gear the
        drive is accel * gears * torque(6000); in second it halves the
        multiplier and the revs."""
        spec = dict(mass=1.0, speed=90)  # red line 40 m/s, first gear to 10 m/s
        self.assertAlmostEqual(at.drive_accel(spec, 2.0, 10.0), 2.0 * 4 * 0.64)
        self.assertAlmostEqual(at.drive_accel(spec, 2.0, 10.01), 2.0 * 2 * (1 - 1e-8 * (3003.0) ** 2), places=3)


def row(t, v, phase=2, **kw):
    r = dict(t=t, phase=phase, v_fwd=v, v_lat=0.0, yaw_rate=0.0, heading=0.0, gear=1, wheel_slip=0,
             acc_force=0.0, max_force_rear=1.0, maxcurve=0.1)
    r.update(kw)
    return r


class MetricTests(unittest.TestCase):
    def test_launch_metrics(self):
        """A constant 5 m/s^2 launch reads 0.5 g; the drive at the grip up to
        12 m/s marks the traction-control limit; wheelspin counts only inside
        the 3 -> 10 m/s window; braking 30 -> 0 m/s in 3 s is 1 g."""
        rows = [row(i * 0.01, 5.0 * i * 0.01, acc_force=1.0 if 5.0 * i * 0.01 <= 12.0 else 0.5,
                    wheel_slip=2 if 5.0 * i * 0.01 < 3.0 or 7.0 <= 5.0 * i * 0.01 < 8.0 else 0)
                for i in range(600)]
        rows += [row(6.0 + i * 0.01, 30.0 - 10.0 * i * 0.01, phase=3) for i in range(301)]
        m = at.launch_metrics(rows)
        self.assertAlmostEqual(m["launch_g"], 0.5, places=2)
        self.assertAlmostEqual(m["tc_end"], 12.0, delta=0.06)
        self.assertAlmostEqual(m["brake_g"], 1.0, places=6)
        self.assertAlmostEqual(m["t20"], 4.0, delta=0.02)
        # Slip off the line (below 3 m/s) does not count; 7 -> 8 m/s is a
        # seventh of the 3 -> 10 m/s window.
        self.assertAlmostEqual(m["spin"], 1.0 / 7.0, delta=0.01)

    def test_circle_metrics(self):
        """Speed times yaw rate is the lateral acceleration: 10 m/s at
        1 rad/s is 1 g; that yaw rate is the full-lock rate (maxcurve
        0.1 / m), so the yaw ratio is 1."""
        rows = [row(i * 0.02, 10.0, yaw_rate=1.0) for i in range(100)]
        m = at.circle_metrics(rows)
        self.assertAlmostEqual(m["lat_g"], 1.0, places=6)
        self.assertAlmostEqual(m["yaw_ratio"], 1.0, places=6)
        self.assertFalse(m["spun"])

    def test_step_moves_toward_the_targets(self):
        """Too little grip raises the friction angle (tan scales with the
        lateral-g error to the power GRIP_GAIN); a slow launch scales the drive part of the launch
        (launch + rolling resistance) up; the traction multiplier puts first
        gear's peak drive at 85% of the measured rear grip (scaled to the new
        rear angle), never below 1."""
        spec = dict(specs.VEHICLES[0])
        target = specs.HANDLING_CLASSES[spec["handling"]]
        h = dict(accel=2.0, grip=(70.0, 71.0), traction=1.0)
        m = dict(lat_g=target["lat_g"] / 2, launch_g=0.45, rear_grip=6.0, spin=0.0)
        new = at.step(spec, h, m)
        self.assertAlmostEqual(math.tan(math.radians(new["grip"][0])),
                               2 ** at.GRIP_GAIN * math.tan(math.radians(70.0)), delta=0.05)
        self.assertEqual(new["grip"][1] - new["grip"][0], target["rear_bias"])
        self.assertAlmostEqual(new["accel"], round(2.0 * (target["launch_g"] + 0.05) / 0.5, 3))
        # The rear grip measured at 71 degrees, scaled to the new rear angle.
        grip = 6.0 * math.tan(math.radians(new["grip"][1])) / math.tan(math.radians(71.0))
        self.assertAlmostEqual(new["traction"], round(new["accel"] * 4 / (0.85 * grip), 3))
        # Plenty of grip: no traction multiplier below 1.
        m["rear_grip"] = 100.0
        self.assertEqual(at.step(spec, h, m)["traction"], 1.0)
        # A spinning launch is grip-limited: the power waits, traction moves.
        m.update(rear_grip=6.0, spin=0.9, lat_g=target["lat_g"])
        spun = at.step(spec, h, m)
        self.assertEqual(spun["accel"], 2.0)
        grip = 6.0 * math.tan(math.radians(spun["grip"][1])) / math.tan(math.radians(71.0))
        self.assertAlmostEqual(spun["traction"], round(2.0 * 4 / (0.85 * grip), 3))

    def test_best_iteration(self):
        """The written iteration is the one nearest the targets whose first
        gear stays inside the rear grip; an on-target one that spins its
        wheels loses to a slightly worse one that does not."""
        spec = dict(specs.VEHICLES[0])
        t = specs.HANDLING_CLASSES[spec["handling"]]
        h = dict(accel=2.0, grip=(80.0, 81.0), traction=2.0)
        m = dict(lat_g=t["lat_g"], launch_g=t["launch_g"], rear_grip=6.0, spin=0.0)
        exact = (h, m)
        off = (h, dict(m, lat_g=t["lat_g"] * 0.9))
        spinning = (dict(h, traction=1.0), m)  # 2.0 * 4 / 6.0 > 0.95
        missing = (h, dict(m, launch_g=float("nan")))
        self.assertIs(at.best_iteration(spec, [off, exact, missing]), exact)
        self.assertIs(at.best_iteration(spec, [spinning, off]), off)

    def test_launch_guess(self):
        """The model's first guess for the power gives the launch target:
        mean first-gear drive over 3 -> 10 m/s less rolling resistance."""
        spec = specs.VEHICLES[0]
        a = at.launch_accel_guess(spec, 0.75)
        n = 20
        mean = sum(at.drive_accel(spec, a, 3.0 + 7.0 * (i + 0.5) / n) for i in range(n)) / n
        self.assertAlmostEqual(mean - 0.5, 7.5, places=6)


if __name__ == "__main__":
    unittest.main()
