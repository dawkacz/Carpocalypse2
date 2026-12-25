#!/usr/bin/env python3
"""Tune the synthetic vehicles' grip and power on the game's own physics.

Usage::

    python3 scripts/testdata/tools/autotune_handling.py --game build/carpocalypse2 \\
        [--work DIR] [--jobs 3] [--vehicles TESTCAR,LORRY] [--iterations 5] \\
        [--fresh] [--measure-only] [--write]

Only the vehicle data is tuned; the engine is used as it is. What it does:

1. Generates the synthetic ``DATA/`` tree once (``make_boot_data``), with the
   test track's race asking for no opponents so nothing runs into the test car, and copies
   it into one directory per parallel job.
2. For each vehicle in ``vehicles/specs.py`` (and each candidate tuning) it
   rewrites the player's car file ``CARS/TESTCAR/TESTCAR.TXT`` with that
   vehicle's mechanics (``car_text``): its mass, collision box, wheels, power,
   grip and turning circle. The body mesh and its wheel actors stay the test
   car's (so the grooves name the test car's wheels), which only changes the
   looks. Sizes are written at the vehicles' game scale (``VEHICLE_SCALE``).
3. Starts the game on the test track (``C2_RACE=TESTTRK.TXT``) under Xvfb with
   the GL renderer, and lets the port's test-drive autopilot drive it
   (``C2_TESTDRIVE``, ``src/mods/devtools/testdrive.c``) while it logs
   telemetry (``C2_TELEMETRY``):

   * ``launch``: full throttle down the start straight holding the heading,
     then full brakes. Gives the launch acceleration (3 to 10 m/s), the rear
     tyres' static grip, wheelspin, the gear reached, the 0-20 m/s time,
     the braking deceleration and how much of the stop the wheels lock.
   * ``circle``: full left lock (the turning radius capped at
     ``CIRCLE_MAX_TURN`` so the circle fits the pad) from the right-hand kerb with the speed
     ramped up until the car slides off its circle. Lateral g is read at the
     onset of understeer (yaw rate first below ``YAW_LIMIT_RATIO`` of the
     full-lock rate), not a peak 0.5 s window that lands in two modes. It is
     run ``CIRCLE_RUNS`` times and the median run counts: the skid pad still
     varies a few percent from run to run.

4. Updates each vehicle toward its class targets (``HANDLING_CLASSES`` in
   ``specs.py``):

   * friction angles: tan(angle) scales with the lateral-g error, damped by
     ``GRIP_GAIN`` (grip is proportional to tan(angle) in ReadMechanics);
   * power (``accel``): once the rear wheels no longer spin through the
     launch, it is engine-limited, so the drive part of the launch
     acceleration scales to the target;
   * traction multiplier: first gear's peak drive (accel * gears) must stay
     under the rear tyres' grip. A stronger first gear launches on the
     traction-control limit with the rear wheels flagged as slipping, and the
     box does not change up while they slip. The multiplier puts that drive
     at ``TRACTION_MARGIN`` of the measured rear grip, so the launch is
     engine-limited and the power shows. It also scales brake grip at the
     rear: when the stop locks for more than ``MAX_BRAKE_LOCK``, the
     multiplier is raised (up to ``MAX_TRACTION``) so a later round can hold
     the brake target without locking (issue #93; the loader after #84).
   * brake multiplier: the stop's deceleration less the rolling resistance
     scales to the braking target, unless the wheels locked for more than
     ``MAX_BRAKE_LOCK`` of it (then the brake only comes down).

   Repeats up to ``--iterations`` times, then measures the result once
   more, and keeps the measured round nearest the targets
   (``best_iteration``). A vehicle whose measurements are all within
   ``TOLERANCE`` of the targets stops early.
   ``--fresh`` starts the power and the brakes from the model's guesses for
   the targets instead of the stem's current values.

``--write`` puts the tuned values into ``vehicles/handling.py``, where the
vehicles that ``--vehicles`` leaves out keep theirs. Without it the tool only
prints the table. ``--measure-only`` measures the current values.

Needs: a built ``carpocalypse2`` (SDL3 port), ``xvfb-run`` and Mesa (llvmpipe is
fine). On Windows it needs only the game: it runs hidden on SDL's offscreen
video driver with the software renderer. One run takes about 30 s, most of it start-up; a measurement is one
launch and three skid-pad runs.
"""
import argparse
import concurrent.futures
import csv
import math
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import time

# Windows runs the game hidden with SDL's offscreen driver instead of xvfb-run.
WINDOWS = os.name == "nt"

HERE = os.path.dirname(os.path.abspath(__file__))
TESTDATA = os.path.dirname(HERE)
sys.path.insert(0, TESTDATA)

from datatree import DataTree  # noqa: E402
from vehicles import specs  # noqa: E402
from vehicles.carfile import car_text  # noqa: E402

G = 10.0  # the engine's gravity, m/s^2 (CalcForce: M * 10)
# CalcEngineForce at full keyboard throttle: torque = 1.2 - 0.2 - 1e-8 revs^2.
TORQUE_AT_REDLINE = 1.2 - 0.2 - 1e-8 * 6000.0 ** 2
GEARS = 4  # car_text writes four gears
ROLLING_RESISTANCE = 0.05  # car_text, every wheel: force = load * 0.05
DRAG = 0.0005  # AddDrag: dv/dt = DRAG * v^2 / M (m/s, tonnes)
HANDLING_PATH = os.path.join(TESTDATA, "vehicles", "handling.py")
PLAYER_CAR = specs.PLAYER_VEHICLE["name"]


# ---------------------------------------------------------------------------
# Engine model (closed form; the straight is too short to measure top speed)

def redline_speed(spec):
    """Top-gear red-line speed in m/s. ReadMechanics turns the file's mph
    into m/s with 4/9 (speed_revs_ratio = speed * 4/9 / gears / 6000)."""
    return spec["speed"] * 4.0 / 9.0


def resistance(spec, v):
    """Rolling resistance plus air drag at v m/s, as a deceleration (m/s^2)."""
    return ROLLING_RESISTANCE * G + DRAG * v * v / spec["mass"]


def drive_accel(spec, accel, v):
    """Engine-limited drive (m/s^2) at v m/s in the gear the box picks (it
    changes up past 6000 revs), at full throttle."""
    vr = redline_speed(spec)
    for gear in range(1, GEARS + 1):
        revs = 6000.0 * v * GEARS / (vr * gear)
        if revs <= 6000.0 or gear == GEARS:
            torque = 1.0 - 1e-8 * revs * revs
            return accel * GEARS / gear * torque
    raise AssertionError


def top_speed(spec, accel):
    """Speed (m/s) where top-gear drive meets the resistance."""
    lo, hi = 1.0, 200.0
    for _ in range(60):
        mid = (lo + hi) / 2
        if drive_accel(spec, accel, mid) > resistance(spec, mid):
            lo = mid
        else:
            hi = mid
    return lo


# ---------------------------------------------------------------------------
# Running the game

def generate_base(work):
    """Writes the synthetic DATA tree into <work>/base with no opponents."""
    import generators.races as races
    from generators.registry import GENERATORS

    base = os.path.join(work, "base")
    if os.path.isdir(os.path.join(base, "DATA")):
        return base
    saved = races.RACE_OPPONENTS
    races.RACE_OPPONENTS = 0  # nothing to rear-end the car when it brakes
    try:
        t = DataTree(base)
        for gen in GENERATORS:
            gen(t)
    finally:
        races.RACE_OPPONENTS = saved
    return base


def car_file_for(spec):
    """Lines of the player's car file carrying ``spec``'s mechanics.

    The wheel actors and their grooves stay the player's car's own, because
    the car is loaded with the player's body and wheel models.
    """
    return car_text(dict(spec, name=PLAYER_CAR), body_spec=specs.PLAYER_VEHICLE)


def run_manoeuvre(game, job_dir, display, spec, manoeuvre, timeout=150, attempts=3):
    """Runs one manoeuvre with ``spec`` as the player's car; returns the
    telemetry rows (dicts of floats)."""
    t = DataTree(job_dir)
    t.text("CARS/%s/%s.TXT" % (PLAYER_CAR, PLAYER_CAR), car_file_for(manoeuvre_spec(spec, manoeuvre)))
    set_grid_start(job_dir, CIRCLE_START_X if manoeuvre == "circle" else None)
    log = os.path.join(job_dir, "tel_%s.csv" % manoeuvre)
    env = dict(os.environ, C2_RACE="TESTTRK.TXT", C2_RENDERER="gl", C2_RESOLUTION="320x240",
               SDL_AUDIO_DRIVER="dummy", CARPOCALYPSE2_NO_DIALOG="1",
               C2_TESTDRIVE=manoeuvre, C2_TELEMETRY=log)
    if WINDOWS:
        # No Xvfb on Windows: SDL's offscreen video driver keeps the game
        # windowless, and it has no GL, so the software renderer draws.
        env.update(C2_RENDERER="software", SDL_VIDEO_DRIVER="offscreen")
    for attempt in range(attempts):
        if os.path.exists(log):
            os.remove(log)
        if WINDOWS:
            cmd = [os.path.abspath(game)]
        else:
            clear_display(display)
            cmd = ["xvfb-run", "-n", str(display), "-s", "-screen 0 640x480x24", game]
        with open(os.path.join(job_dir, "run.log"), "w") as out:
            p = subprocess.Popen(cmd, cwd=job_dir, env=env, stdout=out, stderr=subprocess.STDOUT,
                                 start_new_session=not WINDOWS)
            deadline = time.time() + timeout
            done = False
            while time.time() < deadline and p.poll() is None:
                time.sleep(0.5)
                if os.path.exists(log):
                    with open(log) as f:
                        if "# done" in f.read():
                            done = True
                            break
            stop_group(p)
        if done:
            return read_telemetry(log)
        print("  %s/%s: run %d did not finish, retrying" % (spec["name"], manoeuvre, attempt + 1), flush=True)
    raise RuntimeError("%s/%s never finished (see %s)" % (spec["name"], manoeuvre, job_dir))


# The circle turns left from the grid. Starting it on the right-hand kerb
# (road centre x = -22, carriageway +-1, kerbs out to +-2) keeps the circle
# on the flat road and kerbs; the verge past the kerbs ripples, and the
# box-bottomed cars catch on it.
CIRCLE_START_X = -20.4
# Largest full-lock radius (game model units) the skid pad holds: a 1.7 unit
# (11.7 m) circle from CIRCLE_START_X stays inside the left kerb. The lorry's
# own turning circle at VEHICLE_SCALE (2.16 units, 14.9 m) ran onto the verge
# and measured 0.29 g. The circle only steers tighter for that run: at the
# limit the lateral g is the tyres' grip, whatever the radius.
CIRCLE_MAX_TURN = 1.7


def manoeuvre_spec(spec, manoeuvre):
    """``spec`` as driven in ``manoeuvre``: the circle caps the turning
    radius at ``CIRCLE_MAX_TURN`` (design units in, so divided by the scale)."""
    if manoeuvre != "circle":
        return spec
    # Rounded down, so the scaled radius never comes out over the cap.
    return dict(spec, turn=min(spec["turn"], math.floor(CIRCLE_MAX_TURN / specs.VEHICLE_SCALE * 1e4) / 1e4))


def set_grid_start(job_dir, x):
    """Moves the grid start of the job's TESTTRK.TXT to ``x`` (None: the
    generated start)."""
    from track import constants

    path = os.path.join(job_dir, "DATA", "RACES", "TESTTRK", "TESTTRK.TXT")
    with open(path, newline="") as f:
        lines = f.read().split("\r\n")
    sx, sy, sz = constants.TRACK_START
    for i, line in enumerate(lines):
        if line.endswith("// grid start"):
            lines[i] = "%s,%s,%s\t// grid start" % (sx if x is None else x, sy, sz)
            break
    else:
        raise RuntimeError("no grid start line in " + path)
    with open(path, "w", newline="") as f:
        f.write("\r\n".join(lines))


def stop_group(p):
    """Stops xvfb-run, Xvfb and the game: SIGTERM first so Xvfb removes its
    lock files, then SIGKILL whatever is left. On Windows the game is run
    alone (no process group), so it is just killed."""
    if WINDOWS:
        if p.poll() is None:
            p.kill()
        p.wait()
        return
    for sig, wait in ((signal.SIGTERM, 3.0), (signal.SIGKILL, 2.0)):
        try:
            os.killpg(p.pid, sig)
        except ProcessLookupError:
            break
        try:
            p.wait(timeout=wait)
            break
        except subprocess.TimeoutExpired:
            pass
    p.wait()


def clear_display(display):
    """Removes the lock and socket a killed Xvfb left on ``display``, which
    would stop the next one from starting there."""
    for path in ("/tmp/.X%d-lock" % display, "/tmp/.X11-unix/X%d" % display):
        try:
            os.remove(path)
        except OSError:
            pass


def read_telemetry(path):
    with open(path) as f:
        lines = [l for l in f if not l.startswith("#")]
    return [{k: float(v) for k, v in row.items()} for row in csv.DictReader(lines)]


# ---------------------------------------------------------------------------
# Metrics

PHASE_ACCEL, PHASE_BRAKE = 2, 3


def time_to(rows, v):
    """Time the speed first reaches v m/s, interpolated between samples."""
    prev = None
    for r in rows:
        if r["v_fwd"] >= v:
            if prev is None or r["v_fwd"] == prev["v_fwd"]:
                return r["t"]
            return prev["t"] + (r["t"] - prev["t"]) * (v - prev["v_fwd"]) / (r["v_fwd"] - prev["v_fwd"])
        prev = r
    return None


# A longer pause between logged frames means the machine stalled: the
# physics catches up in one go and the trace skips the interesting part.
MAX_FRAME_GAP = 0.3


def frame_gap(rows):
    """Longest time between consecutive driving samples, in seconds."""
    ts = [r["t"] for r in rows if r["phase"] >= PHASE_ACCEL]
    return max((b - a for a, b in zip(ts, ts[1:])), default=0.0)


def launch_metrics(rows):
    """launch_g: mean acceleration 3 -> 10 m/s (g); tc_end: highest speed at
    which the rear tyres were the limit (drive >= 97% of their grip);
    rear_grip: the rear tyres' static grip per tonne (m/s^2); spin: share of
    the 3 -> 10 m/s samples with the rear wheels slipping; t20: time
    to 20 m/s from the first input; brake_g: mean deceleration while
    braking; lock: share of braking samples with locked/slipping wheels."""
    acc = [r for r in rows if r["phase"] == PHASE_ACCEL]
    brk = [r for r in rows if r["phase"] == PHASE_BRAKE]
    t3, t10 = time_to(acc, 3.0), time_to(acc, 10.0)
    t0 = acc[0]["t"] if acc else 0.0
    m = {}
    m["launch_g"] = (10.0 - 3.0) / (t10 - t3) / G if t3 is not None and t10 is not None and t10 > t3 else float("nan")
    limited = [r["v_fwd"] for r in acc if r["max_force_rear"] > 0 and r["acc_force"] >= 0.97 * r["max_force_rear"]]
    m["tc_end"] = max(limited) if limited else 0.0
    # Only the launch_g window counts: the rear wheels also slip for a few
    # tenths of a second off the line and just after a gear change, which
    # does not make launch_g grip-limited; spinning through the window does.
    window = [r for r in acc if 3.0 <= r["v_fwd"] <= 10.0]
    m["spin"] = sum(1 for r in window if int(r["wheel_slip"]) & 2) / max(1, len(window))
    t20 = time_to(acc, 20.0)
    m["t20"] = t20 - t0 if t20 is not None else float("nan")
    m["v_end"] = max((r["v_fwd"] for r in acc), default=0.0)
    m["gear_end"] = max((int(r["gear"]) for r in acc), default=0)
    if len(brk) > 2 and brk[-1]["t"] > brk[0]["t"]:
        m["brake_g"] = (brk[0]["v_fwd"] - brk[-1]["v_fwd"]) / (brk[-1]["t"] - brk[0]["t"]) / G
        m["lock"] = sum(1 for r in brk if int(r["wheel_slip"])) / len(brk)
    else:
        m["brake_g"] = m["lock"] = float("nan")
    m["heading_drift"] = max((abs(r["heading"]) for r in acc), default=0.0)
    # Static rear grip per tonne (m/s^2) on the grid, before the first input.
    still = [r for r in rows if r["phase"] < PHASE_ACCEL and int(r["wheels_on_ground"]) == 4 and r["mass"] > 0]
    m["rear_grip"] = still[-1]["max_force_rear"] / still[-1]["mass"] if still else 0.0
    t20, t25 = time_to(acc, 20.0), time_to(acc, 25.0)
    m["a20_25"] = 5.0 / (t25 - t20) if t20 is not None and t25 is not None and t25 > t20 else float("nan")
    return m


def model_a20_25(spec, accel):
    """The model's mean engine-limited acceleration from 20 to 25 m/s:
    drive minus resistance, averaged over time like the measured a20_25.
    Checks the model against the game once the launch is no longer
    grip-limited there."""
    n = 50
    dt = 0.0
    for i in range(n):
        v = 20.0 + 5.0 * (i + 0.5) / n
        dt += (5.0 / n) / max(1e-3, drive_accel(spec, accel, v) - resistance(spec, v))
    return 5.0 / dt


def yaw_ratio(r):
    """Yaw rate over the full-lock yaw rate (speed * maxcurve); 1 = holding
    the turning circle, below YAW_LIMIT_RATIO = washing out."""
    return abs(r["yaw_rate"]) / max(1e-6, r["v_fwd"] * r["maxcurve"])


def peak_window_lat(rows):
    """Peak 0.5 s mean of speed * yaw rate (g). Fallback when the circle
    never washes out below YAW_LIMIT_RATIO (holds full lock to the end)."""
    best, best_i = 0.0, None
    for i, r in enumerate(rows):
        window = [w for w in rows[i:] if w["t"] - r["t"] <= 0.5]
        if len(window) < 3 or rows[-1]["t"] - r["t"] < 0.5:
            break
        a = sum(abs(w["v_fwd"] * w["yaw_rate"]) for w in window) / len(window) / G
        if a > best:
            best, best_i = a, i
    return best, best_i


def circle_metrics(rows):
    """lat_g: lateral acceleration (g) at the onset of understeer — the first
    sample past 3 m/s whose yaw rate drops below YAW_LIMIT_RATIO of the
    full-lock rate. A peak 0.5 s window used to land in two modes (early
    washout ~0.8 yaw / ~1.0 g, or full lock ~1.0 yaw / ~1.3 g); reading at
    the washout threshold measures the same event on both. Falls back to
    the peak window when the car never washes out. yaw_ratio / lat_v are
    taken at that sample; front_slip / rear_slip: shares of samples past
    3 m/s with that axle sliding; spun: the car went more than 45 degrees
    sideways to its path."""
    rows = [r for r in rows if r["phase"] == PHASE_ACCEL]
    limit_i = None
    for i, r in enumerate(rows):
        if r["v_fwd"] < 3.0:
            continue
        if yaw_ratio(r) < YAW_LIMIT_RATIO:
            limit_i = i
            break
    if limit_i is not None:
        r = rows[limit_i]
        m = {"lat_g": abs(r["v_fwd"] * r["yaw_rate"]) / G, "yaw_ratio": yaw_ratio(r), "lat_v": r["v_fwd"]}
    else:
        best, best_i = peak_window_lat(rows)
        m = {"lat_g": best}
        if best_i is not None:
            r = rows[best_i]
            m["yaw_ratio"] = yaw_ratio(r)
            m["lat_v"] = r["v_fwd"]
        else:
            m["yaw_ratio"] = m["lat_v"] = float("nan")
    fast = [r for r in rows if r["v_fwd"] > 3.0]
    m["front_slip"] = sum(1 for r in fast if int(r["wheel_slip"]) & 1) / max(1, len(fast))
    m["rear_slip"] = sum(1 for r in fast if int(r["wheel_slip"]) & 2) / max(1, len(fast))
    m["spun"] = any(abs(r["v_lat"]) > abs(r["v_fwd"]) and math.hypot(r["v_lat"], r["v_fwd"]) > 2.0 for r in rows)
    return m


# ---------------------------------------------------------------------------
# Tuning

def tuned_spec(spec, handling):
    return dict(spec, **handling)


def initial_handling(spec, fresh=False):
    """The stem's current mechanics, or (fresh) a model-based first guess:
    the launch power, the brake for the braking target and no extra
    traction."""
    h = dict(accel=spec["accel"], grip=tuple(spec["grip"]), traction=spec["traction"], brake=spec["brake"])
    if fresh:
        target = specs.HANDLING_CLASSES[spec["handling"]]
        h["accel"] = round(launch_accel_guess(spec, target["launch_g"]), 3)
        h["brake"] = round(brake_guess(target["brake_g"]), 3)
    return h


def step(spec, handling, m):
    """One update toward the class targets from measurements ``m``."""
    target = specs.HANDLING_CLASSES[spec["handling"]]
    new = dict(handling)
    front, rear = handling["grip"]
    # Grip scales with tan(friction angle) (ReadMechanics: mu = tan(angle) / 4 * ...).
    # Lateral g grows faster than tan(angle) near 80 degrees and the skid
    # pad reads +-6% from run to run, so only GRIP_GAIN of the step is taken
    # (as a power of the ratio) to keep the angle from swinging.
    if m["lat_g"] > 0.05:
        k = (target["lat_g"] / m["lat_g"]) ** GRIP_GAIN
        front = math.degrees(math.atan(math.tan(math.radians(front)) * k))
    front = min(84.0, max(45.0, front))
    rear = min(85.0, front + target["rear_bias"])
    new["grip"] = (round(front, 2), round(rear, 2))
    # Power: once the wheels do not spin, the launch is engine-limited, so its
    # acceleration is drive minus resistance; scale the drive part to the
    # target. A spinning launch only shows the tyres' sliding grip, so the
    # power waits until the traction multiplier below has stopped the spin.
    if m["launch_g"] == m["launch_g"] and m["launch_g"] > 0.02 and m["spin"] <= MAX_LAUNCH_SPIN:
        roll = ROLLING_RESISTANCE
        k = (target["launch_g"] + roll) / (m["launch_g"] + roll)
        new["accel"] = round(handling["accel"] * k, 3)
    # Traction: the drive must stay inside the rear tyres' grip. A first gear
    # stronger than the grip launches on CalcForce's traction-control limit,
    # where the launch shows the grip rather than the power. Size the
    # multiplier so first gear's peak drive is TRACTION_MARGIN of the static
    # rear grip.
    if m["rear_grip"] > 0.1:
        # rear_grip is the tyres' own grip, measured at the old rear angle:
        # it scales with tan(angle) to the new one. The multiplier divides
        # the drive before CalcForce compares it with that grip.
        grip = m["rear_grip"] * math.tan(math.radians(rear)) / math.tan(math.radians(handling["grip"][1]))
        need = first_gear_demand(new["accel"]) / (TRACTION_MARGIN * grip)
        new["traction"] = round(min(MAX_TRACTION, max(1.0, need)), 3)
    # The same multiplier scales brake grip at the rear. Wheels locked for
    # more than MAX_BRAKE_LOCK of the stop mean the braking demand is past
    # the tyres: raise traction (from the larger of the first-gear floor and
    # the previous value) so a later round can hold the brake target. Without
    # this, a stem whose braking target sits above its cornering grip
    # (loader after #84) resets to traction 1.0 on a full --write.
    if m["lock"] == m["lock"] and m["lock"] > specs.MAX_BRAKE_LOCK:
        raised = max(new["traction"], handling["traction"]) * TRACTION_LOCK_GAIN
        new["traction"] = round(min(MAX_TRACTION, raised), 3)
    # Brakes: below the tyres' grip the stop's deceleration is the brake
    # demand plus the rolling resistance, so scale the brake part to the
    # target. Wheels locked or sliding for more than MAX_BRAKE_LOCK of the
    # stop mean the demand is past the grip: the deceleration then shows the
    # sliding tyres, not the brakes, so the brake only comes down.
    if m["brake_g"] == m["brake_g"] and m["brake_g"] > 0.1:
        roll = ROLLING_RESISTANCE
        k = (target["brake_g"] - roll) / max(0.05, m["brake_g"] - roll)
        if m["lock"] > specs.MAX_BRAKE_LOCK:
            k = min(k, BRAKE_BACKOFF)
        new["brake"] = round(min(MAX_BRAKE, max(MIN_BRAKE, handling["brake"] * k)), 3)
    return new


# Share of the 3 -> 10 m/s samples with spinning rear wheels above which the
# launch is grip-limited and says nothing about the power. A first gear past
# the grip spins through the whole window (1.0); one inside it still slips
# for a sample or two at 3 m/s (about 0.05), which barely moves launch_g.
MAX_LAUNCH_SPIN = 0.25

# Share (as an exponent) of the lateral-g error the friction angle step
# corrects per iteration.
GRIP_GAIN = 0.6

# First gear's peak drive as a share of the rear tyres' traction-scaled
# grip, and the cap on the multiplier.
TRACTION_MARGIN = 0.85
MAX_TRACTION = 3.0
# Traction step when the wheels lock too much under braking: raise the
# multiplier (it also scales rear brake grip) so a later round can hold the
# brake target without locking. Caps at MAX_TRACTION.
TRACTION_LOCK_GAIN = 1.2

# Brake multiplier step when the wheels lock too much, and its range.
BRAKE_BACKOFF = 0.85
MIN_BRAKE, MAX_BRAKE = 0.2, 2.0

# Relative error from each target within which a vehicle counts as tuned
# (on_target); tuning stops early there, which saves most of the run time.
TOLERANCE = dict(lat_g=0.04, launch_g=0.04, brake_g=0.05)

# Skid-pad runs per measurement. Even with lat_g taken at the understeer
# onset (YAW_LIMIT_RATIO), spoiled starts still scatter a few percent; the
# median of three is steadier than one run.
CIRCLE_RUNS = 3

# Share of the full-lock yaw rate (speed * maxcurve) below which the front
# is washing out. circle_metrics reads lat_g at the first sample past 3 m/s
# that drops below this, so early-washout and full-lock traces measure the
# same event instead of a peak 0.5 s window (issue #66).
YAW_LIMIT_RATIO = 0.95


def first_gear_demand(accel):
    """Peak first-gear drive per tonne (m/s^2) at full keyboard throttle:
    CalcEngineForce's accel * gears * torque, torque 1.2 - 0.2 at 0 revs."""
    return accel * GEARS * 1.0


def launch_accel_guess(spec, target_g):
    """Starting power for a launch_g target: the model's mean first-gear
    drive over 3 -> 10 m/s, less the resistance, set to the target."""
    n = 20
    torque = sum(drive_accel(spec, 1.0, 3.0 + 7.0 * (i + 0.5) / n) for i in range(n)) / n
    return (target_g * G + ROLLING_RESISTANCE * G) / torque


def brake_guess(target_g):
    """Starting brake multiplier for a brake_g target. ReadMechanics makes
    the demand brake * 12 m/s^2 per tonne (1.2 g) at first, ramping up by
    BRAKE_RAMP of that per second for one second (car_text). Over a stop of
    about two seconds it averages 1.2 * (1 + 0.75 * BRAKE_RAMP) g per unit of
    brake (1.65 g); the rolling resistance does the rest."""
    return (target_g - ROLLING_RESISTANCE) / (1.2 * (1.0 + 0.75 * specs.BRAKE_RAMP))


def launch_problem(rows, m):
    """Why a launch trace cannot be used, or None: no samples, a stalled
    frame (the physics then jumps over the window), or no launch to 10 m/s."""
    if not rows:
        return "no telemetry"
    gap = frame_gap(rows)
    if gap > MAX_FRAME_GAP:
        return "a %.2f s frame gap" % gap
    if m["launch_g"] != m["launch_g"]:
        return "no launch through 3 -> 10 m/s (top %.1f m/s)" % m["v_end"]
    return None


def circle_problem(rows, m):
    """Why a skid-pad trace cannot be used, or None."""
    if not rows:
        return "no telemetry"
    gap = frame_gap(rows)
    if gap > MAX_FRAME_GAP:
        return "a %.2f s frame gap" % gap
    if m["lat_g"] <= 0.2:
        return "no cornering (peak %.2f g)" % m["lat_g"]
    return None


def median_circle(circles):
    """The skid-pad metrics of the run with the median lateral g (all of one
    run, so yaw ratio and slip shares stay consistent with it)."""
    ordered = sorted(circles, key=lambda c: c["lat_g"])
    return ordered[(len(ordered) - 1) // 2]


def measure(game, job, spec, attempts=3, circles=CIRCLE_RUNS):
    """Launch and circle metrics for ``spec``. A run whose trace makes no
    sense (no launch to 10 m/s, no cornering at all: a pedestrian in the way,
    a start-up hiccup) is run again. The circle is the median of ``circles``
    usable runs."""
    job_dir, display = job
    for _ in range(attempts):
        rows = run_manoeuvre(game, job_dir, display, spec, "launch")
        launch = launch_metrics(rows)
        problem = launch_problem(rows, launch)
        if problem is None:
            break
        print("  %s: launch trace unusable (%s), running it again" % (spec["name"], problem), flush=True)
    found = []
    for _ in range(circles + attempts - 1):
        rows = run_manoeuvre(game, job_dir, display, spec, "circle")
        circle = circle_metrics(rows)
        problem = circle_problem(rows, circle)
        if problem is None:
            found.append(circle)
            if len(found) == circles:
                break
        else:
            print("  %s: circle trace unusable (%s), running it again" % (spec["name"], problem), flush=True)
    if not found:
        found.append(circle)
    return dict(launch, **median_circle(found))


def on_target(spec, h, m):
    """True when every measured target is within TOLERANCE and the launch,
    first gear and brakes stay inside the grip: nothing left to tune."""
    t = specs.HANDLING_CLASSES[spec["handling"]]
    for key, tol in TOLERANCE.items():
        if not abs(m[key] / t[key] - 1.0) <= tol:
            return False
    return (m["spin"] <= MAX_LAUNCH_SPIN and m["lock"] <= specs.MAX_BRAKE_LOCK
            and first_gear_ratio(h, m) <= 0.95)


def tune_vehicle(game, job, spec, iterations, measure_only, fresh=False):
    """Measures and steps one vehicle up to ``iterations`` times; stops early
    once it is on target. Returns the (handling, metrics) history."""
    handling = initial_handling(spec, fresh and not measure_only)
    history = []
    for it in range(iterations + 1):
        m = measure(game, job, tuned_spec(spec, handling))
        history.append((dict(handling), m))
        print("  %-9s it%d %s" % (spec["name"], it, fmt_row(handling, m, spec)), flush=True)
        if measure_only or it == iterations or on_target(spec, handling, m):
            break
        handling = step(spec, handling, m)
    return history


def first_gear_ratio(h, m):
    """First gear's peak drive over the measured traction-scaled rear grip."""
    return first_gear_demand(h["accel"]) / max(1e-6, h["traction"] * m["rear_grip"])


def target_error(spec, h, m):
    """How far one measured iteration is from the class targets: the sum of
    the log errors of lateral g, of the launch's drive part (launch plus
    rolling resistance) and of the braking, the last two counted twice as
    they read much steadier than the skid pad. A heavy penalty when first
    gear leaves the rear grip (ratio over 0.95), the launch spins or a
    number is missing; a lighter one when the brakes lock too much."""
    t = specs.HANDLING_CLASSES[spec["handling"]]
    try:
        err = abs(math.log(m["lat_g"] / t["lat_g"]))
        err += 2.0 * abs(math.log((m["launch_g"] + ROLLING_RESISTANCE) / (t["launch_g"] + ROLLING_RESISTANCE)))
        err += 2.0 * abs(math.log(m["brake_g"] / t["brake_g"]))
    except (ValueError, ZeroDivisionError):
        return float("inf")
    if err != err:
        return float("inf")
    if first_gear_ratio(h, m) > 0.95 or m["spin"] > MAX_LAUNCH_SPIN:
        err += 10.0
    if m["lock"] > specs.MAX_BRAKE_LOCK:
        err += 1.0
    return err


def best_iteration(spec, history):
    """The measured (handling, metrics) pair of ``history`` closest to the
    targets (target_error). The skid pad reads a few percent differently
    from run to run, so the last iteration is not always the best one."""
    return min(history, key=lambda hm: target_error(spec, hm[0], hm[1]))


def fmt_row(h, m, spec):
    t = specs.HANDLING_CLASSES[spec["handling"]]
    return ("accel %5.2f grip %5.2f/%5.2f trac %4.2f brake %4.2f | lat %.2fg (%.2f) yaw %.2f slip f%.2f r%.2f%s | "
            "launch %.2fg (%.2f) spin %.2f gear %d 1st/grip %.2f t20 %4.1fs a20-25 %.2f (model %.2f) | "
            "brake %.2fg (%.2f) lock %.2f | top %3.0f km/h (red %3.0f)" % (
                h["accel"], h["grip"][0], h["grip"][1], h["traction"], h["brake"], m["lat_g"], t["lat_g"],
                m["yaw_ratio"], m["front_slip"], m["rear_slip"], " SPUN" if m["spun"] else "", m["launch_g"],
                t["launch_g"], m["spin"], m["gear_end"], first_gear_ratio(h, m), m["t20"], m["a20_25"],
                model_a20_25(spec, h["accel"]), m["brake_g"], t["brake_g"], m["lock"],
                top_speed(spec, h["accel"]) * 3.6, redline_speed(spec) * 3.6))


def write_handling(results):
    """Rewrites vehicles/handling.py: HANDLING (the tuned mechanics, merged
    into the stems) and MEASURED (what the game measured with them, for the
    data checks in test_handling.py). Stems that are not in ``results`` keep
    what the file has for them."""
    from vehicles.handling import HANDLING, MEASURED

    tuned, measured = dict(HANDLING), dict(MEASURED)
    for name, (h, m) in results.items():
        tuned[name] = h
        measured[name] = dict({k: m[k] for k in ("lat_g", "launch_g", "brake_g", "lock")}, first_gear=first_gear_ratio(h, m))
    lines = [
        '"""Tuned vehicle mechanics, merged into VEHICLES by vehicles/specs.py.',
        "",
        "Written by scripts/testdata/tools/autotune_handling.py --write: edit the",
        "targets (HANDLING_CLASSES in specs.py) and rerun it rather than editing these.",
        "  accel     acceleration in top gear (m/s^2), set by the launch target",
        "  grip      friction angles (degrees), front (steered) and rear (driven) wheels",
        "  traction  rear traction multiplier (scales drive and brake grip only), sized",
        "            so first gear's drive stays under the rear tyres' grip, and raised",
        "            when a stop locks more than MAX_BRAKE_LOCK (up to MAX_TRACTION)",
        "  brake     brake multiplier (the braking strength is BRAKE_RAMP of it), set",
        "            by the braking target",
        "MEASURED holds what the game measured with these values: lat_g = skid-pad",
        "lateral g at understeer onset (median of the skid-pad runs), launch_g = 3-10 m/s acceleration,",
        "brake_g = full-brake deceleration, lock = share of the stop with locked or",
        "sliding wheels, first_gear = first gear's peak drive over the traction-scaled",
        "rear grip. Comments: model top speed and red line.",
        '"""',
        "",
        "HANDLING = {",
    ]
    for spec in specs.VEHICLES:
        h = tuned[spec["name"]]
        lines.append('    "%s": dict(accel=%s, grip=(%s, %s), traction=%s, brake=%s),' % (
            spec["name"], h["accel"], h["grip"][0], h["grip"][1], h["traction"], h["brake"]))
        lines.append("    # top %.0f km/h (red line %.0f)" % (
            top_speed(spec, h["accel"]) * 3.6, redline_speed(spec) * 3.6))
    lines += ["}", "", "MEASURED = {"]
    for spec in specs.VEHICLES:
        m = measured[spec["name"]]
        lines.append('    "%s": dict(lat_g=%.3f, launch_g=%.3f, brake_g=%.3f, lock=%.2f, first_gear=%.2f),' % (
            spec["name"], m["lat_g"], m["launch_g"], m["brake_g"], m["lock"], m["first_gear"]))
    lines.append("}")
    with open(HANDLING_PATH, "w") as f:
        f.write("\n".join(lines) + "\n")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--game", required=True, help="path to the carpocalypse2 binary")
    ap.add_argument("--work", help="work directory (default: a temporary one, deleted afterwards)")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--vehicles", help="comma-separated stems (default: all)")
    ap.add_argument("--iterations", type=int, default=5)
    ap.add_argument("--measure-only", action="store_true", help="measure the current values only")
    ap.add_argument("--write", action="store_true", help="put the measured vehicles' values into vehicles/handling.py")
    ap.add_argument("--fresh", action="store_true",
                    help="start the power from the model's launch guess instead of the current value")
    args = ap.parse_args(argv)

    game = os.path.abspath(args.game)
    work = args.work or tempfile.mkdtemp(prefix="c2autotune.")
    os.makedirs(work, exist_ok=True)
    names = args.vehicles.split(",") if args.vehicles else [s["name"] for s in specs.VEHICLES]
    todo = [s for s in specs.VEHICLES if s["name"] in names]

    print("generating the test data in %s" % work, flush=True)
    base = generate_base(work)
    jobs = []
    for i in range(min(args.jobs, len(todo))):
        d = os.path.join(work, "job%d" % i)
        if not os.path.isdir(d):
            shutil.copytree(base, d)
        jobs.append((d, 90 + i))

    results = {}
    with concurrent.futures.ThreadPoolExecutor(len(jobs)) as pool:
        free = list(jobs)
        futures = {}
        pending = list(todo)
        while pending or futures:
            while pending and free:
                spec = pending.pop(0)
                job = free.pop(0)
                futures[pool.submit(tune_vehicle, game, job, spec, args.iterations, args.measure_only,
                                    args.fresh)] = (spec, job)
            done, _ = concurrent.futures.wait(futures, return_when=concurrent.futures.FIRST_COMPLETED)
            for f in done:
                spec, job = futures.pop(f)
                free.append(job)
                results[spec["name"]] = f.result()[-1] if args.measure_only else best_iteration(spec, f.result())

    print("\nresult (target in brackets):")
    for spec in todo:
        h, m = results[spec["name"]]
        print("  %-9s %s" % (spec["name"], fmt_row(h, m, spec)))
    if args.write:
        write_handling(results)
        print("wrote %s" % HANDLING_PATH)
    if not args.work:
        shutil.rmtree(work, ignore_errors=True)


if __name__ == "__main__":
    main()
