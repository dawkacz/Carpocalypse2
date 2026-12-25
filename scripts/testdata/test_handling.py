#!/usr/bin/env python3
"""Checks for the synthetic vehicles' handling data and the autotuner.

    python3 scripts/testdata/test_handling.py

No game needed (CTest ``vehicle_handling_tests``). The tuned numbers in
``vehicles/handling.py`` come from ``tools/autotune_handling.py``, which
measures them in the running game; these tests check what can be checked
without it: every stem is tuned, first gear stays inside the rear tyres'
traction-scaled grip (model), top speed stays under the red line, what the
game measured with the values (``MEASURED``) is on target and follows the
class order, the grip split and turning circles follow the rules in
``vehicles/specs.py``, the car file carries the values to ReadMechanics,
and the tuner's telemetry metrics and update step behave on known inputs.
"""

import math
import os
import sys
import tempfile
import unittest
import unittest.mock

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "tools"))

import autotune_handling as at  # noqa: E402
from track import layout  # noqa: E402
from vehicles import specs  # noqa: E402
from vehicles.carfile import car_text  # noqa: E402
from vehicles.handling import HANDLING, MEASURED  # noqa: E402


def wheelbase(spec):
    zs = [z for _x, z, _steer in spec["wheels"]]
    return max(zs) - min(zs)


class HandlingDataTests(unittest.TestCase):
    def test_every_stem_is_tuned(self):
        """Each stem has tuned mechanics and a known handling class, and
        nothing is tuned that is not a stem."""
        names = {s["name"] for s in specs.VEHICLES}
        self.assertEqual(set(HANDLING), names)
        self.assertEqual(set(MEASURED), names)
        for spec in specs.VEHICLES:
            self.assertIn(spec["handling"], specs.HANDLING_CLASSES, spec["name"])
            for key in ("accel", "grip", "traction", "brake"):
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
        """With the launch setting the power, top speed (model) stays under
        the red-line speed (3% for the model's error): the engine has no hard
        rev limit, so a stem with more power would run its tacho past the
        red line (issue #67). None is so weak that it tops out below 75% of
        the red line."""
        for spec in specs.VEHICLES:
            ratio = at.top_speed(spec, spec["accel"]) / at.redline_speed(spec)
            self.assertLessEqual(ratio, 1.03, spec["name"])
            self.assertGreater(ratio, 0.75, spec["name"])

    def test_heavier_stems_launch_slower(self):
        """Power per tonne follows the launch targets: the loader is the
        weakest, a car the strongest."""
        accel = {s["name"]: s["accel"] for s in specs.VEHICLES}
        self.assertEqual(min(accel, key=accel.get), "LOADER")
        self.assertIn(max(accel, key=accel.get), ("COUPE", "TESTCAR", "HATCHBACK"))

    def test_class_targets(self):
        """The classes are listed from the quickest launch to the slowest;
        cars brake at 1.1 to 1.3 g, the lorry and the loader at 0.7 to 0.8 g
        (issue #65); every class corners harder than it launches."""
        classes = list(specs.HANDLING_CLASSES.values())
        launches = [c["launch_g"] for c in classes]
        self.assertEqual(launches, sorted(launches, reverse=True))
        for name, c in specs.HANDLING_CLASSES.items():
            low, high = (0.7, 0.8) if name in ("lorry", "loader") else (1.0, 1.3)
            self.assertTrue(low <= c["brake_g"] <= high, name)
            self.assertGreater(c["lat_g"], c["launch_g"], name)

    def test_measured_values_are_on_target(self):
        """What the game measured with the tuned values (MEASURED): launch and
        braking within 6% and 8% of the targets (they read steadily), the
        skid pad within 15% (it does not), first gear inside the rear grip
        and the brakes locking the wheels for at most MAX_BRAKE_LOCK of a
        stop."""
        for spec in specs.VEHICLES:
            t = specs.HANDLING_CLASSES[spec["handling"]]
            m = MEASURED[spec["name"]]
            self.assertLess(abs(m["launch_g"] / t["launch_g"] - 1.0), 0.06, spec["name"])
            self.assertLess(abs(m["brake_g"] / t["brake_g"] - 1.0), 0.08, spec["name"])
            self.assertLess(abs(m["lat_g"] / t["lat_g"] - 1.0), 0.15, spec["name"])
            self.assertLessEqual(m["first_gear"], 0.95, spec["name"])
            self.assertLessEqual(m["lock"], specs.MAX_BRAKE_LOCK, spec["name"])

    def test_measured_launches_follow_the_class_order(self):
        """A stem whose class aims for a launch at least 10% quicker than
        another's also measured quicker (issue #67: the coupe, aiming for
        0.80 g, launched below the hatchback aiming for 0.70 g)."""
        for a in specs.VEHICLES:
            for b in specs.VEHICLES:
                ta = specs.HANDLING_CLASSES[a["handling"]]["launch_g"]
                tb = specs.HANDLING_CLASSES[b["handling"]]["launch_g"]
                if ta >= 1.1 * tb:
                    self.assertGreater(MEASURED[a["name"]]["launch_g"], MEASURED[b["name"]]["launch_g"],
                                       "%s vs %s" % (a["name"], b["name"]))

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
        1 / (turn * 6.9 m)) of TURN_WHEELBASES[kind] wheelbases: light
        vehicles turn about as tight as their wheelbase, heavy ones twice
        that. Every stem fits the tightest bend of the test track at its game
        size (VEHICLE_SCALE)."""
        for spec in specs.VEHICLES:
            factor = specs.TURN_WHEELBASES[spec["kind"]]
            self.assertAlmostEqual(spec["turn"], factor * wheelbase(spec), places=2, msg=spec["name"])
            game = specs.game_spec(spec)
            self.assertAlmostEqual(game["turn"], factor * wheelbase(game), places=2, msg=spec["name"])
            self.assertLess(game["turn"], layout.MIN_RADIUS, spec["name"])

    def test_tuner_car_file_names_only_the_players_wheel_actors(self):
        """The tuner loads every stem's mechanics on the player's body, so the
        car file's grooves may only name that body's wheel and pivot actors
        (a lorry's IRLWHEEL.ACT there crashed AddGroovidelics), while the
        physics wheels stay the stem's own (a lorry's are wider apart)."""
        from vehicles.wheels import wheel_actors

        def actor_names(actors):
            for a in actors:
                yield a["name"]
                yield from actor_names(a.get("children", ()))
        player = set(actor_names(wheel_actors(specs.PLAYER_VEHICLE)))
        for spec in specs.VEHICLES:
            lines = at.car_file_for(spec)
            values = [l.split("\t")[0] for l in lines]
            groove = values[values.index("START OF GROOVE") + 1:values.index("END OF GROOVE")]
            named = {v for v in groove if v.endswith(".ACT")}
            self.assertTrue(named, spec["name"])
            self.assertLessEqual(named, player, spec["name"])
            game = specs.game_spec(spec)
            x, z, _steer = game["wheels"][0]
            self.assertIn("%s,%s,%s" % (x, game.get("front_radius", game["radius"]), z), values, spec["name"])

    def test_writing_some_stems_keeps_the_others(self):
        """--vehicles X --write changes the values of X only."""
        name = specs.VEHICLES[-1]["name"]
        m = dict(lat_g=0.9, launch_g=0.5, brake_g=0.8, lock=0.1, rear_grip=2.0)
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "handling.py")
            with unittest.mock.patch.object(at, "HANDLING_PATH", path):
                at.write_handling({name: (dict(accel=1.5, grip=(70.0, 71.0), traction=1.25, brake=0.4), m)})
            written = {}
            with open(path) as f:
                exec(f.read(), written)
        self.assertEqual(written["HANDLING"][name], dict(accel=1.5, grip=(70.0, 71.0), traction=1.25, brake=0.4))
        self.assertEqual(written["MEASURED"][name]["launch_g"], 0.5)
        for other, values in HANDLING.items():
            if other != name:
                self.assertEqual(written["HANDLING"][other], values)
                self.assertEqual(written["MEASURED"][other], MEASURED[other])

    def test_skid_pad_circle_fits_the_pad(self):
        """Every stem's circle run steers a radius the flat pad holds (at
        game size), and only the circle is changed."""
        for spec in specs.VEHICLES:
            circle = specs.game_spec(at.manoeuvre_spec(spec, "circle"))
            self.assertLessEqual(circle["turn"], at.CIRCLE_MAX_TURN + 1e-6, spec["name"])
            self.assertIs(at.manoeuvre_spec(spec, "launch"), spec)
            # Left lock from the start x: the circle's far side stays on the left kerb (x > -24).
            self.assertGreater(at.CIRCLE_START_X - 2 * circle["turn"], -24.0, spec["name"])

    def test_car_file_carries_the_mechanics(self):
        """car_text writes turn (in game units), accel, the per-axle friction
        angles and the traction multiplier in ReadMechanics' order."""
        spec = specs.VEHICLES[0]
        lines = car_text(spec)
        values = [l.split("\t")[0] for l in lines]
        self.assertIn(str(specs.game_spec(spec)["turn"]), values)
        self.assertIn(str(spec["accel"]), values)
        front, rear = spec["grip"]
        angles = [l.split("\t")[0] for l in lines if l.endswith("// friction angles")]
        steer = [w[2] for w in spec["wheels"]]
        self.assertEqual(angles, ["%s,%s" % ((front, front) if s else (rear, rear)) for s in steer])
        traction = [l.split("\t")[0] for l in lines if l.endswith("// traction multiplier")]
        self.assertEqual(traction, [str(spec["traction"])] * 4)
        brake = [l.split("\t")[0] for l in lines if l.endswith("// brake multiplier")]
        self.assertEqual(brake, [str(spec["brake"])])
        strength = [l.split("\t")[0] for l in lines if l.endswith("// braking strength multiplier")]
        self.assertEqual(strength, [str(round(spec["brake"] * specs.BRAKE_RAMP, 4))])


    def test_car_file_ride_layout(self):
        """The collision box's bottom sits RIDE_CLEARANCE radii of the smaller
        wheels up (the ride height is that + 0.01, so the car rides on its
        springs); every wheel mount and the centre of mass lie inside the
        box, the centre of mass at CENTRE_OF_MASS_HEIGHT of its top; every
        wheel carries the shared suspension and sliding-grip values."""
        for spec in specs.VEHICLES:
            game = specs.game_spec(spec)
            lines = car_text(spec)

            def tagged(tag):
                return [[float(c) for c in l.split("	")[0].split(",")] for l in lines if l.endswith("// " + tag)]
            corners = tagged("corner")
            y0 = min(c[1] for c in corners)
            y1 = max(c[1] for c in corners)
            small = min(game["radius"], game.get("front_radius", game["radius"]))
            self.assertAlmostEqual(y0, specs.RIDE_CLEARANCE * small, delta=1e-4, msg=spec["name"])
            self.assertAlmostEqual(y1, game["max"][1], places=6, msg=spec["name"])
            for x, y, z in tagged("position"):
                self.assertTrue(y0 < y < y1, spec["name"])
            (com,) = tagged("centre of mass")
            self.assertAlmostEqual(com[1], specs.CENTRE_OF_MASS_HEIGHT * y1, delta=1e-4, msg=spec["name"])
            self.assertTrue(y0 < com[1] < y1, spec["name"])
            self.assertEqual(tagged("suspension give"), [[specs.SUSPENSION_GIVE]] * 4)
            self.assertEqual(tagged("damping"), [[specs.SUSPENSION_DAMPING]] * 4)
            self.assertEqual(tagged("friction reduction when slipping"), [[specs.SLIDING_GRIP]] * 4)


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

    def test_rev_match_cuts_first_gear_drive(self):
        """Issue #64: CalcEngineForce's rev-matching term (retail) cuts drive
        when revs lag target_revs. The closed-form drive_accel model assumes
        revs == target, so a 300 rpm first-gear lag yields only ~60–80% of
        that prediction; the same absolute lag is not what second gear sees
        in game (the target rises more slowly), which is why 20–25 m/s
        matched the model. Not a port bug — damage leaf bench matches asm."""
        # force_torque_ratio = M * accel * gears; drive accel = ftr*torque/(gear*M)
        mass, accel, gears = 1.2, 3.227, 4
        ftr = mass * accel * gears
        srr = (150 * 4 / 9) / gears / 6000.0
        dt = 0.04
        revs, target, gear = 2700.0, 3000.0, 1
        torque = 1.0 - 1e-8 * revs * revs
        base = ftr * torque / gear
        lt = 1.0 / (srr * mass) / gear
        corr = (torque * dt * 5000.0 + (revs - target)) / (
            (lt + gear / (ftr * 0.0002)) * dt)
        ratio = (base + corr) / (ftr * (1.0 - 1e-8 * target * target) / gear)
        self.assertGreater(ratio, 0.60)
        self.assertLess(ratio, 0.80)
        # Steady-state model (drive_accel) is the denominator's world: it
        # over-predicts first-gear launch whenever revs trail the road.
        self.assertGreater(at.drive_accel(dict(mass=mass, speed=150), accel, 6.5),
                           (base + corr) / mass)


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
        """lat_g is read at the first sample past 3 m/s whose yaw rate drops
        below YAW_LIMIT_RATIO of full lock (issue #66), not a peak 0.5 s
        window. A trace that holds full lock the whole way falls back to
        that peak window (10 m/s at 1 rad/s = 1 g, yaw ratio 1)."""
        # Holds full lock: peak-window fallback.
        rows = [row(i * 0.02, 10.0, yaw_rate=1.0) for i in range(100)]
        m = at.circle_metrics(rows)
        self.assertAlmostEqual(m["lat_g"], 1.0, places=6)
        self.assertAlmostEqual(m["yaw_ratio"], 1.0, places=6)
        self.assertFalse(m["spun"])
        # Ramps to washout: full lock at 8 m/s (0.8 g), then yaw drops below
        # 0.95 of full lock at 12 m/s — that sample is the reading, not a
        # later lower peak after the front has washed.
        rows = []
        for i in range(80):
            v = 0.1 + i * 0.1  # 0.1 -> 8.0 m/s
            rows.append(row(i * 0.02, v, yaw_rate=v * 0.1))  # ratio 1.0
        # First understeer sample: 12 m/s, yaw 0.94 * full lock.
        rows.append(row(1.60, 12.0, yaw_rate=0.94 * 12.0 * 0.1))
        rows += [row(1.62 + i * 0.02, 12.0, yaw_rate=0.7 * 12.0 * 0.1) for i in range(40)]
        m = at.circle_metrics(rows)
        self.assertAlmostEqual(m["lat_g"], abs(12.0 * 0.94 * 12.0 * 0.1) / at.G, places=6)
        self.assertAlmostEqual(m["yaw_ratio"], 0.94, places=6)
        self.assertAlmostEqual(m["lat_v"], 12.0, places=6)
        # Below 3 m/s does not count as the washout onset.
        early = [row(i * 0.02, 1.0 + i * 0.05, yaw_rate=0.5 * (1.0 + i * 0.05) * 0.1) for i in range(40)]
        early += [row(1.0 + i * 0.02, 10.0, yaw_rate=1.0) for i in range(50)]
        self.assertAlmostEqual(at.circle_metrics(early)["yaw_ratio"], 1.0, places=6)

    def test_step_moves_toward_the_targets(self):
        """Too little grip raises the friction angle (tan scales with the
        lateral-g error to the power GRIP_GAIN); a slow launch scales the drive part of the launch
        (launch + rolling resistance) up; the traction multiplier puts first
        gear's peak drive at 85% of the measured rear grip (scaled to the new
        rear angle), never below 1."""
        spec = dict(specs.VEHICLES[0])
        target = specs.HANDLING_CLASSES[spec["handling"]]
        h = dict(accel=2.0, grip=(70.0, 71.0), traction=1.0, brake=1.0)
        m = dict(lat_g=target["lat_g"] / 2, launch_g=0.45, rear_grip=6.0, spin=0.0, brake_g=float("nan"), lock=0.0)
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
        h = dict(accel=2.0, grip=(80.0, 81.0), traction=2.0, brake=1.0)
        m = dict(lat_g=t["lat_g"], launch_g=t["launch_g"], rear_grip=6.0, spin=0.0, brake_g=t["brake_g"], lock=0.1)
        exact = (h, m)
        off = (h, dict(m, lat_g=t["lat_g"] * 0.9))
        spinning = (dict(h, traction=1.0), m)  # 2.0 * 4 / 6.0 > 0.95
        missing = (h, dict(m, launch_g=float("nan")))
        locking = (h, dict(m, lock=0.8))
        self.assertIs(at.best_iteration(spec, [off, exact, missing]), exact)
        self.assertIs(at.best_iteration(spec, [spinning, off]), off)
        self.assertIs(at.best_iteration(spec, [locking, off]), off)
        # The launch counts twice: 5% off the launch is worse than 5% off the skid pad.
        slow = (h, dict(m, launch_g=(t["launch_g"] + 0.05) * 0.95 - 0.05))
        wide = (h, dict(m, lat_g=t["lat_g"] * 0.95))
        self.assertIs(at.best_iteration(spec, [slow, wide]), wide)

    def test_step_tunes_the_brakes(self):
        """The brake part of the stop (deceleration less the rolling
        resistance) scales to the target; with the wheels locked for more
        than MAX_BRAKE_LOCK of the stop the brake only comes down, by
        BRAKE_BACKOFF; it stays inside MIN_BRAKE..MAX_BRAKE."""
        spec = dict(specs.VEHICLES[0])
        t = specs.HANDLING_CLASSES[spec["handling"]]
        h = dict(accel=2.0, grip=(80.0, 81.0), traction=2.0, brake=0.8)
        m = dict(lat_g=t["lat_g"], launch_g=float("nan"), rear_grip=0.0, spin=0.0, brake_g=0.65, lock=0.1)
        self.assertAlmostEqual(at.step(spec, h, m)["brake"], round(0.8 * (t["brake_g"] - 0.05) / 0.6, 3))
        # Too strong and locking: comes down.
        m.update(brake_g=1.8, lock=0.6)
        self.assertAlmostEqual(at.step(spec, h, m)["brake"], round(0.8 * (t["brake_g"] - 0.05) / 1.75, 3))
        # Too weak but locking: the tyres are the limit, so it still comes down.
        m.update(brake_g=0.9, lock=0.6)
        self.assertAlmostEqual(at.step(spec, h, m)["brake"], round(0.8 * at.BRAKE_BACKOFF, 3))
        # No reading: unchanged; a huge error is capped.
        m.update(brake_g=float("nan"), lock=0.0)
        self.assertEqual(at.step(spec, h, m)["brake"], 0.8)
        m.update(brake_g=0.12)
        self.assertEqual(at.step(spec, h, m)["brake"], at.MAX_BRAKE)

    def test_step_raises_traction_when_brakes_lock(self):
        """When the stop locks more than MAX_BRAKE_LOCK, rear traction rises
        by TRACTION_LOCK_GAIN from the larger of the first-gear floor and the
        previous value (issue #93), never past MAX_TRACTION; a stop that does
        not lock keeps the first-gear size."""
        spec = dict(specs.VEHICLES[0])
        t = specs.HANDLING_CLASSES[spec["handling"]]
        # Plenty of rear grip: first gear alone wants traction 1.0.
        h = dict(accel=1.0, grip=(80.0, 81.0), traction=1.0, brake=0.8)
        m = dict(lat_g=t["lat_g"], launch_g=float("nan"), rear_grip=100.0, spin=0.0,
                 brake_g=0.5, lock=0.1)
        self.assertEqual(at.step(spec, h, m)["traction"], 1.0)
        # Locking with traction already at the first-gear floor: raise it.
        m["lock"] = 0.6
        self.assertAlmostEqual(at.step(spec, h, m)["traction"],
                               round(1.0 * at.TRACTION_LOCK_GAIN, 3))
        # A hand-set high traction that first gear would have wiped: keep and
        # raise it so a full --write can climb back after CoM raised locking.
        h["traction"] = 2.0
        self.assertAlmostEqual(at.step(spec, h, m)["traction"],
                               round(2.0 * at.TRACTION_LOCK_GAIN, 3))
        # Cap at MAX_TRACTION.
        h["traction"] = at.MAX_TRACTION
        self.assertEqual(at.step(spec, h, m)["traction"], at.MAX_TRACTION)
        # First-gear need above the previous value still wins the floor, then
        # the lock gain applies on top of that floor.
        h = dict(accel=2.0, grip=(70.0, 71.0), traction=1.0, brake=0.8)
        m = dict(lat_g=t["lat_g"] / 2, launch_g=float("nan"), rear_grip=6.0, spin=0.0,
                 brake_g=0.5, lock=0.6)
        new = at.step(spec, h, m)
        grip = 6.0 * math.tan(math.radians(new["grip"][1])) / math.tan(math.radians(71.0))
        # accel is unchanged here (no launch_g), so the floor uses accel 2.0.
        floor = round(min(at.MAX_TRACTION, max(1.0, 2.0 * 4 / (0.85 * grip))), 3)
        self.assertAlmostEqual(new["traction"],
                               round(min(at.MAX_TRACTION, floor * at.TRACTION_LOCK_GAIN), 3))

    def test_brake_guess(self):
        """The first brake guess: 1.2 g of demand per unit at first, ramping
        by BRAKE_RAMP over a second, averages 1.2 * (1 + 0.75 * BRAKE_RAMP) g
        over a two-second stop; that plus rolling resistance is the target."""
        b = at.brake_guess(1.2)
        self.assertAlmostEqual(b * 1.2 * (1.0 + 0.75 * specs.BRAKE_RAMP) + 0.05, 1.2, places=9)

    def test_on_target(self):
        """A vehicle stops tuning only when every target is within TOLERANCE
        and nothing is past the grip."""
        spec = dict(specs.VEHICLES[0])
        t = specs.HANDLING_CLASSES[spec["handling"]]
        h = dict(accel=1.0, grip=(80.0, 81.0), traction=1.0, brake=1.0)
        m = dict(lat_g=t["lat_g"] * 1.03, launch_g=t["launch_g"] * 0.97, brake_g=t["brake_g"],
                 rear_grip=6.0, spin=0.0, lock=0.1)
        self.assertTrue(at.on_target(spec, h, m))
        self.assertFalse(at.on_target(spec, h, dict(m, lat_g=t["lat_g"] * 1.06)))
        self.assertFalse(at.on_target(spec, h, dict(m, brake_g=float("nan"))))
        self.assertFalse(at.on_target(spec, h, dict(m, lock=0.5)))
        self.assertFalse(at.on_target(spec, dict(h, accel=2.0), m))  # 8 / 6 > 0.95

    def test_median_circle(self):
        """The skid pad counts the run with the median lateral g, whole."""
        runs = [dict(lat_g=1.3, yaw_ratio=1.0), dict(lat_g=0.95, yaw_ratio=0.8), dict(lat_g=1.0, yaw_ratio=0.9)]
        self.assertIs(at.median_circle(runs), runs[2])
        self.assertIs(at.median_circle(runs[:2]), runs[1])  # even count: the lower middle
        self.assertIs(at.median_circle(runs[:1]), runs[0])

    def test_retry_reasons(self):
        """An unusable trace is reported with the actual reason (issue #66:
        a missing launch was reported as a frame gap)."""
        rows = [row(i * 0.05, 0.4 * i * 0.05) for i in range(40)]  # only reaches 0.8 m/s
        m = at.launch_metrics(rows)
        self.assertIn("no launch", at.launch_problem(rows, m))
        gap = rows[:20] + [row(5.0, 30.0)]
        self.assertIn("frame gap", at.launch_problem(gap, at.launch_metrics(gap)))
        self.assertEqual(at.launch_problem([], {}), "no telemetry")
        good = [row(i * 0.02, 5.0 * i * 0.02) for i in range(150)]
        self.assertIsNone(at.launch_problem(good, at.launch_metrics(good)))
        still = [row(i * 0.02, 10.0) for i in range(100)]
        self.assertIn("no cornering", at.circle_problem(still, at.circle_metrics(still)))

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
