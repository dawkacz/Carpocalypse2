#!/usr/bin/env python3
"""Tune the synthetic vehicles' grip and power on the game's own physics.

Usage::

    python3 scripts/testdata/tools/autotune_handling.py --game build/carpocalypse2 \\
        [--work DIR] [--jobs 4] [--vehicles TESTCAR,LORRY] [--iterations 4] \\
        [--measure-only] [--write]

What it does:

1. Generates the synthetic ``DATA/`` tree once (``make_boot_data``), with the
   race asking for no opponents so nothing runs into the test car, and copies
   it into one directory per parallel job.
2. For each vehicle in ``vehicles/specs.py`` (and each candidate tuning) it
   rewrites the player's car file ``CARS/TESTCAR/TESTCAR.TXT`` with that
   vehicle's mechanics (``car_text``): its mass, collision box, wheels, power,
   grip and turning circle. The body mesh stays the test car's, which only
   changes the looks.
3. Starts the game on the test track (``C2_RACE=TESTTRK.TXT``) under Xvfb with
   the GL renderer, and lets the port's test-drive autopilot drive it
   (``C2_TESTDRIVE``, ``src/carma2/common/testdrive.c``) while it logs
   telemetry (``C2_TELEMETRY``):

   * ``launch``: full throttle down the start straight holding the heading,
     then full brakes. Gives the launch acceleration (3 to 10 m/s), the
     speed up to which traction control limits the drive, wheelspin, the
     0-20 m/s time and braking.
   * ``circle``: full right lock on the grass beside the grid with the
     throttle ramped up. Gives the peak steady lateral acceleration and
     whether the car understeers or spins.

4. Updates each vehicle toward its class targets (``HANDLING_CLASSES`` in
   ``specs.py``): the friction angles scale tan(angle) with the lateral-g
   error (grip is proportional to tan(angle) in ReadMechanics), the traction
   multiplier scales with the launch error when the launch is grip-limited,
   and the power (``accel``) is solved in closed form so that top speed in top
   gear is the red-line speed (``top_gear_accel``). Repeats ``--iterations``
   times, then measures the result once more.

``--write`` rewrites ``vehicles/handling.py`` with the tuned values. Without it
the tool only prints the table. ``--measure-only`` measures the current values.

Needs: a built ``carpocalypse2`` (SDL3 port), ``xvfb-run`` and Mesa (llvmpipe is
fine). One run takes about 30 s, most of it start-up.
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


def top_gear_accel(spec):
    """The 'acceleration in top gear' that puts top speed at the red line:
    there the drive, accel * torque(6000 revs), equals the resistance.
    (CalcEngineForce: acc_force = M * accel * gears * torque / gear.)"""
    return resistance(spec, redline_speed(spec)) / TORQUE_AT_REDLINE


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
    """Lines of the player's car file carrying ``spec``'s mechanics."""
    return car_text(dict(spec, name=PLAYER_CAR))


def run_manoeuvre(game, job_dir, display, spec, manoeuvre, timeout=150, attempts=3):
    """Runs one manoeuvre with ``spec`` as the player's car; returns the
    telemetry rows (dicts of floats)."""
    t = DataTree(job_dir)
    t.text("CARS/%s/%s.TXT" % (PLAYER_CAR, PLAYER_CAR), car_file_for(spec))
    set_grid_start(job_dir, CIRCLE_START_X if manoeuvre == "circle" else None)
    log = os.path.join(job_dir, "tel_%s.csv" % manoeuvre)
    env = dict(os.environ, C2_RACE="TESTTRK.TXT", C2_RENDERER="gl", C2_RESOLUTION="320x240",
               SDL_AUDIO_DRIVER="dummy", CARPOCALYPSE2_NO_DIALOG="1",
               C2_TESTDRIVE=manoeuvre, C2_TELEMETRY=log)
    for attempt in range(attempts):
        if os.path.exists(log):
            os.remove(log)
        clear_display(display)
        cmd = ["xvfb-run", "-n", str(display), "-s", "-screen 0 640x480x24", game]
        with open(os.path.join(job_dir, "run.log"), "w") as out:
            p = subprocess.Popen(cmd, cwd=job_dir, env=env, stdout=out, stderr=subprocess.STDOUT,
                                 start_new_session=True)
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
# (road centre x = -22, carriageway +-1, kerbs out to +-2) keeps even the
# lorry's 11.5 m circle on the flat road and kerbs; the verge past the kerbs
# ripples, and the box-bottomed cars catch on it.
CIRCLE_START_X = -20.4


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
    lock files, then SIGKILL whatever is left."""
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
    spin: share of driving samples with the rear wheels slipping; t20: time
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
    moving = [r for r in acc if r["v_fwd"] > 1.0]
    m["spin"] = sum(1 for r in moving if int(r["wheel_slip"]) & 2) / max(1, len(moving))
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


def circle_metrics(rows):
    """lat_g: peak 0.5 s mean of speed * yaw rate (g) on the skid pad;
    yaw_ratio: yaw rate over the full-lock yaw rate (speed * maxcurve) at
    that point, < 1 = understeer; front_slip / rear_slip: shares of samples
    past 3 m/s with that axle sliding; spun: the car went more than 45
    degrees sideways to its path."""
    rows = [r for r in rows if r["phase"] == PHASE_ACCEL]
    best, best_i = 0.0, None
    for i, r in enumerate(rows):
        window = [w for w in rows[i:] if w["t"] - r["t"] <= 0.5]
        if len(window) < 3 or rows[-1]["t"] - r["t"] < 0.5:
            break
        a = sum(abs(w["v_fwd"] * w["yaw_rate"]) for w in window) / len(window) / G
        if a > best:
            best, best_i = a, i
    m = {"lat_g": best}
    if best_i is not None:
        r = rows[best_i]
        m["yaw_ratio"] = abs(r["yaw_rate"]) / max(1e-6, r["v_fwd"] * r["maxcurve"])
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


def initial_handling(spec):
    return dict(accel=spec["accel"], grip=tuple(spec["grip"]), traction=spec["traction"])


def step(spec, handling, m):
    """One update toward the class targets from measurements ``m``."""
    target = specs.HANDLING_CLASSES[spec["handling"]]
    new = dict(handling)
    front, rear = handling["grip"]
    # Grip scales with tan(friction angle) (ReadMechanics: mu = tan(angle) / 4 * ...).
    if m["lat_g"] > 0.05:
        k = target["lat_g"] / m["lat_g"]
        front = math.degrees(math.atan(math.tan(math.radians(front)) * k))
    front = min(84.0, max(45.0, front))
    rear = min(85.0, front + target["rear_bias"])
    new["grip"] = (round(front, 2), round(rear, 2))
    # The traction multiplier only matters while the launch is grip-limited;
    # a launch the engine limits keeps it.
    if m["launch_g"] == m["launch_g"] and m["tc_end"] >= 10.0:
        new["traction"] = round(min(2.0, max(0.5, handling["traction"] * target["launch_g"] / m["launch_g"])), 3)
    new["accel"] = round(top_gear_accel(spec), 3)
    return new


def measure(game, job, spec, attempts=3):
    """Launch and circle metrics for ``spec``. A run whose trace makes no
    sense (no launch to 10 m/s, no cornering at all: a pedestrian in the way,
    a start-up hiccup) is run again."""
    job_dir, display = job
    for _ in range(attempts):
        rows = run_manoeuvre(game, job_dir, display, spec, "launch")
        launch = launch_metrics(rows)
        if launch["launch_g"] == launch["launch_g"] and frame_gap(rows) <= MAX_FRAME_GAP:
            break
        print("  %s: launch trace unusable (gap %.2fs), running it again" % (spec["name"], frame_gap(rows)), flush=True)
    for _ in range(attempts):
        rows = run_manoeuvre(game, job_dir, display, spec, "circle")
        circle = circle_metrics(rows)
        if circle["lat_g"] > 0.2 and frame_gap(rows) <= MAX_FRAME_GAP:
            break
        print("  %s: circle trace unusable (gap %.2fs), running it again" % (spec["name"], frame_gap(rows)), flush=True)
    return dict(launch, **circle)


def tune_vehicle(game, job, spec, iterations, measure_only):
    handling = initial_handling(spec)
    history = []
    for it in range(iterations + 1):
        m = measure(game, job, tuned_spec(spec, handling))
        history.append((dict(handling), m))
        print("  %-9s it%d %s" % (spec["name"], it, fmt_row(handling, m, spec)), flush=True)
        if measure_only or it == iterations:
            break
        handling = step(spec, handling, m)
    return history


def fmt_row(h, m, spec):
    t = specs.HANDLING_CLASSES[spec["handling"]]
    return ("accel %5.2f grip %5.2f/%5.2f trac %4.2f | lat %.2fg (%.2f) yaw %.2f slip f%.2f r%.2f%s | "
            "launch %.2fg (%.2f) tc<%4.1f spin %.2f t20 %4.1fs a20-25 %.2f (model %.2f) | brake %.2fg lock %.2f | "
            "top %3.0f km/h (red %3.0f)" % (
                h["accel"], h["grip"][0], h["grip"][1], h["traction"], m["lat_g"], t["lat_g"], m["yaw_ratio"],
                m["front_slip"], m["rear_slip"], " SPUN" if m["spun"] else "", m["launch_g"], t["launch_g"],
                m["tc_end"], m["spin"], m["t20"], m["a20_25"], model_a20_25(spec, h["accel"]), m["brake_g"], m["lock"],
                top_speed(spec, h["accel"]) * 3.6, redline_speed(spec) * 3.6))


def write_handling(results):
    lines = [
        '"""Tuned vehicle mechanics, merged into VEHICLES by vehicles/specs.py.',
        "",
        "Written by scripts/testdata/tools/autotune_handling.py --write: edit the",
        "targets (HANDLING_CLASSES in specs.py) and rerun it rather than editing these.",
        "  accel     acceleration in top gear (m/s^2): top speed = red-line speed",
        "  grip      friction angles (degrees), front (steered) and rear (driven) wheels",
        "  traction  rear traction multiplier (scales drive and brake grip only)",
        "Measured on the game's physics: lat_g = skid-pad lateral g, launch_g = 3-10 m/s",
        "acceleration (g), top = model top speed.",
        '"""',
        "",
        "HANDLING = {",
    ]
    for spec in specs.VEHICLES:
        h, m = results[spec["name"]]
        lines.append('    "%s": dict(accel=%s, grip=(%s, %s), traction=%s),  # lat %.2fg, launch %.2fg, top %.0f km/h' % (
            spec["name"], h["accel"], h["grip"][0], h["grip"][1], h["traction"], m["lat_g"], m["launch_g"],
            top_speed(spec, h["accel"]) * 3.6))
    lines.append("}")
    with open(HANDLING_PATH, "w") as f:
        f.write("\n".join(lines) + "\n")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--game", required=True, help="path to the carpocalypse2 binary")
    ap.add_argument("--work", help="work directory (default: a temporary one, deleted afterwards)")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--vehicles", help="comma-separated stems (default: all)")
    ap.add_argument("--iterations", type=int, default=3)
    ap.add_argument("--measure-only", action="store_true", help="measure the current values only")
    ap.add_argument("--write", action="store_true", help="rewrite vehicles/handling.py")
    args = ap.parse_args(argv)

    game = os.path.abspath(args.game)
    work = args.work or tempfile.mkdtemp(prefix="c2autotune.")
    os.makedirs(work, exist_ok=True)
    names = args.vehicles.split(",") if args.vehicles else [s["name"] for s in specs.VEHICLES]
    todo = [s for s in specs.VEHICLES if s["name"] in names]
    if args.write and len(todo) != len(specs.VEHICLES):
        ap.error("--write needs every vehicle")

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
                futures[pool.submit(tune_vehicle, game, job, spec, args.iterations, args.measure_only)] = (spec, job)
            done, _ = concurrent.futures.wait(futures, return_when=concurrent.futures.FIRST_COMPLETED)
            for f in done:
                spec, job = futures.pop(f)
                free.append(job)
                results[spec["name"]] = f.result()[-1]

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
