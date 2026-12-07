#!/usr/bin/env python3
"""Measure damage programs, car-mounted cameras and suspension travel.

Follow-up harness for GitHub #94 / the ride+damage work in #84. Runs the
port's test-drive autopilot with the new ``crash``, ``ram`` and ``bumps``
manoeuvres (see ``src/carma2/common/testdrive.c``) and summarises the CSV
telemetry columns that those manoeuvres need.

Usage::

    python3 scripts/testdata/tools/playtest_damage.py --game build-sdl3/carpocalypse2 \\
        [--work DIR] [--vehicles TESTCAR] [--runs 2]

Needs a built ``carpocalypse2`` (SDL3), ``xvfb-run`` and Mesa. On Windows it
uses SDL's offscreen driver like ``autotune_handling.py``.

What each manoeuvre does:

* ``crash``: aims the grid at the map cliff wall (yaw 90°, just inside
  ``WALL_INNER``) and accelerates into it. Reports peak speed, which damage
  units rose, last impact side, and the loaded bumper/cockpit camera offsets.
* ``ram``: yaw 90° at the usual grid so the next slot's opponent sits ahead;
  accelerates into them. Needs a race with opponents (generated separately).
* ``bumps``: drives the outer grass verge so the ripple cycles the springs.
  Reports the peak-to-peak travel of each wheel's ``oldd``.

Every run also forces ``C2_CAMERA=internal`` so the Action Replay car-mounted
view is exercised without the replay UI (replay screens are not in the
synthetic test data).
"""
from __future__ import print_function

import argparse
import csv
import math
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import time

WINDOWS = os.name == "nt"

HERE = os.path.dirname(os.path.abspath(__file__))
TESTDATA = os.path.dirname(HERE)
sys.path.insert(0, TESTDATA)

from datatree import DataTree  # noqa: E402
from track import constants  # noqa: E402
from vehicles import specs  # noqa: E402
from vehicles.carfile import car_text, camera_positions  # noqa: E402

PLAYER_CAR = specs.PLAYER_VEHICLE["name"]
DAMAGE_COLS = (
    "dmg_engine", "dmg_transmission", "dmg_driver", "dmg_steering",
    "dmg_lf_brake", "dmg_rf_brake", "dmg_lr_brake", "dmg_rr_brake",
    "dmg_lf_wheel", "dmg_rf_wheel", "dmg_lr_wheel", "dmg_rr_wheel",
)
IMPACT_NAMES = {
    0: "top", 1: "bottom", 2: "left", 3: "right", 4: "front", 5: "back", 7: "unknown",
}
# Left cliff / pine belt is near x = -WALL_INNER; yaw 90° faces -x. A start
# around -25.5 leaves a short run-up that still reaches the scenery; closer
# than that can spawn the car already overlapping the collision and stuck.
CRASH_START = (-(constants.WALL_INNER - 2.5), constants.TRACK_START[1], constants.TRACK_START[2])
CRASH_YAW = 90
# Outer verge of the left straight (centre ~-22, REACH=2): past the kerb so
# elevation.py's verge ripple is on.
BUMPS_START = (-24.8, constants.TRACK_START[1], constants.TRACK_START[2])
BUMPS_YAW = 0
# Ram: face -x (yaw 90°) at the usual grid so the next slot's opponent (one
# unit to -x, slightly +z) sits almost straight ahead. A left-lock circle from
# yaw 0 never closed the gap before the AI drove off.
RAM_START = constants.TRACK_START
RAM_YAW = 90


def generate_base(work, opponents):
    """Writes the synthetic DATA tree into <work>/base with the given opponent count."""
    import generators.races as races
    from generators.registry import GENERATORS

    base = os.path.join(work, "base_opp%d" % opponents)
    if os.path.isdir(os.path.join(base, "DATA")):
        return base
    saved = races.RACE_OPPONENTS
    races.RACE_OPPONENTS = opponents
    try:
        t = DataTree(base)
        for gen in GENERATORS:
            gen(t)
    finally:
        races.RACE_OPPONENTS = saved
    return base


def car_file_for(spec):
    return car_text(dict(spec, name=PLAYER_CAR), body_spec=specs.PLAYER_VEHICLE)


def set_grid(job_dir, xyz, yaw_deg):
    """Writes the job's TESTTRK grid start and yaw."""
    path = os.path.join(job_dir, "DATA", "RACES", "TESTTRK", "TESTTRK.TXT")
    with open(path, newline="") as f:
        lines = f.read().split("\r\n")
    found_start = found_yaw = False
    for i, line in enumerate(lines):
        if line.endswith("// grid start"):
            lines[i] = "%s,%s,%s\t// grid start" % xyz
            found_start = True
        elif line.endswith("// grid direction (yaw, degrees)"):
            lines[i] = "%s\t// grid direction (yaw, degrees)" % yaw_deg
            found_yaw = True
    if not found_start or not found_yaw:
        raise RuntimeError("grid start/yaw missing in " + path)
    with open(path, "w", newline="") as f:
        f.write("\r\n".join(lines))


def stop_group(p):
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
    for path in ("/tmp/.X%d-lock" % display, "/tmp/.X11-unix/X%d" % display):
        try:
            os.remove(path)
        except OSError:
            pass


def read_telemetry(path):
    with open(path) as f:
        lines = [l for l in f if not l.startswith("#")]
    return [{k: float(v) for k, v in row.items()} for row in csv.DictReader(lines)]


def run_manoeuvre(game, job_dir, display, spec, manoeuvre, xyz, yaw, timeout=120, attempts=3):
    """Runs one manoeuvre; returns telemetry rows."""
    t = DataTree(job_dir)
    t.text("CARS/%s/%s.TXT" % (PLAYER_CAR, PLAYER_CAR), car_file_for(spec))
    set_grid(job_dir, xyz, yaw)
    log = os.path.join(job_dir, "tel_%s.csv" % manoeuvre)
    env = dict(os.environ, C2_RACE="TESTTRK.TXT", C2_RENDERER="gl", C2_RESOLUTION="320x240",
               SDL_AUDIO_DRIVER="dummy", CARPOCALYPSE2_NO_DIALOG="1",
               C2_TESTDRIVE=manoeuvre, C2_TELEMETRY=log, C2_CAMERA="internal")
    if WINDOWS:
        env.update(C2_RENDERER="software", SDL_VIDEO_DRIVER="offscreen")
    for attempt in range(attempts):
        if os.path.exists(log):
            os.remove(log)
        if WINDOWS:
            cmd = [os.path.abspath(game)]
        else:
            clear_display(display)
            cmd = ["xvfb-run", "-n", str(display), "-s", "-screen 0 640x480x24", game]
        with open(os.path.join(job_dir, "run_%s.log" % manoeuvre), "w") as out:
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


def infer_impact_from_damage(delta):
    """Guess the hit side from which systems rose.

    ``last_impact_location`` is only latched on car-to-car hits in the original
    (DamageCarInDirection), so wall crashes leave it at ``unknown``. The damage
    programs still name the side: engine is front-only, driver is top/side, a
    lone transmission rise is rear/bottom.
    """
    if not delta:
        return "unknown"
    if delta.get("dmg_engine"):
        return "front"
    if delta.get("dmg_driver") and not any(k.endswith(("_wheel", "_brake")) for k in delta):
        return "top/side"
    if delta.get("dmg_transmission") and not delta.get("dmg_engine"):
        return "rear/bottom"
    if any(k.startswith("dmg_l") and k.endswith(("_wheel", "_brake")) for k in delta):
        return "leftish"
    if any(k.startswith("dmg_r") and k.endswith(("_wheel", "_brake")) for k in delta):
        return "rightish"
    return "unknown"


def damage_summary(rows):
    """Peak damage per unit and which systems rose from the first sample."""
    if not rows:
        return {"peak": {}, "delta": {}, "last_impact": "none", "impact_inferred": "none",
                "v_peak": 0.0, "dmg_sum_end": 0}
    first, last = rows[0], rows[-1]
    peak = {c: max(int(r[c]) for r in rows) for c in DAMAGE_COLS}
    delta = {k: v for k, v in ((c, int(last[c]) - int(first[c])) for c in DAMAGE_COLS) if v}
    impact = IMPACT_NAMES.get(int(last.get("last_impact", 7)), "other")
    # Prefer the impact side at the frame where damage first rose (car-car only).
    for r in rows:
        if int(r["dmg_sum"]) > int(first["dmg_sum"]):
            impact = IMPACT_NAMES.get(int(r.get("last_impact", 7)), impact)
            break
    return {
        "peak": peak,
        "delta": delta,
        "last_impact": impact,
        "impact_inferred": impact if impact != "unknown" else infer_impact_from_damage(delta),
        "v_peak": max(r["v_fwd"] for r in rows),
        "dmg_sum_end": int(last["dmg_sum"]),
    }


def suspension_summary(rows):
    """Peak-to-peak oldd travel per wheel and the loaded susp heights."""
    if not rows:
        return {}
    out = {}
    for i in range(4):
        col = "oldd%d" % i
        vals = [r[col] for r in rows]
        out["oldd%d_pp" % i] = max(vals) - min(vals)
    out["susp_h_f"] = rows[-1]["susp_h_f"]
    out["susp_h_r"] = rows[-1]["susp_h_r"]
    out["ride_height"] = rows[-1]["ride_height"]
    return out


def camera_summary(rows, spec):
    """Loaded bumper/cockpit offsets vs the car file, and whether internal mode stuck."""
    expect_b, expect_c = camera_positions(spec)
    if not rows:
        return {"ok": False, "reason": "no telemetry"}
    r = rows[-1]
    loaded_b = (r["cam_bump_x"], r["cam_bump_y"], r["cam_bump_z"])
    loaded_c = (r["cam_cock_x"], r["cam_cock_y"], r["cam_cock_z"])
    mode = int(r["camera_mode"])
    match = (
        all(abs(a - b) < 1e-3 for a, b in zip(loaded_b, expect_b))
        and all(abs(a - b) < 1e-3 for a, b in zip(loaded_c, expect_c))
    )
    # Camera world position should not sit on the car origin once Internal is on.
    cam_off = math.hypot(r["cam_world_x"] - r["x"], r["cam_world_z"] - r["z"])
    return {
        "ok": match and mode == 8,
        "camera_mode": mode,
        "loaded_bumper": loaded_b,
        "loaded_cockpit": loaded_c,
        "expected_bumper": expect_b,
        "expected_cockpit": expect_c,
        "cam_planar_offset": cam_off,
        "match_file": match,
    }


def format_damage(delta):
    if not delta:
        return "(no damage units rose — player hits are chance-gated)"
    return ", ".join("%s+%d" % (k.replace("dmg_", ""), v) for k, v in sorted(delta.items()))


def run_vehicle(game, work, display, spec, runs):
    """crash + bumps on a no-opponent base; ram on a one-opponent base."""
    results = {"name": spec["name"]}
    solo = os.path.join(work, "solo_%s" % spec["name"])
    if os.path.isdir(solo):
        shutil.rmtree(solo)
    shutil.copytree(generate_base(work, 0), solo)
    display_solo = display

    def better(candidate, current):
        """Prefer more damage, then a latched car-car impact side."""
        if current is None:
            return True
        c, cur = damage_summary(candidate), damage_summary(current)
        if c["dmg_sum_end"] != cur["dmg_sum_end"]:
            return c["dmg_sum_end"] > cur["dmg_sum_end"]
        return cur["last_impact"] == "unknown" and c["last_impact"] != "unknown"

    def keep_best(job_dir, manoeuvre, rows, best_rows):
        if not better(rows, best_rows):
            return best_rows
        src = os.path.join(job_dir, "tel_%s.csv" % manoeuvre)
        dst = os.path.join(job_dir, "tel_%s_best.csv" % manoeuvre)
        if os.path.exists(src):
            shutil.copy2(src, dst)
        return rows

    crash_rows = None
    for attempt in range(runs):
        rows = run_manoeuvre(game, solo, display_solo, spec, "crash", CRASH_START, CRASH_YAW)
        d = damage_summary(rows)
        print("  %s crash #%d: v_peak=%.1f m/s impact=%s (latched=%s) dmg_sum=%d %s" % (
            spec["name"], attempt + 1, d["v_peak"], d["impact_inferred"], d["last_impact"],
            d["dmg_sum_end"], format_damage(d["delta"])), flush=True)
        crash_rows = keep_best(solo, "crash", rows, crash_rows)
    results["crash"] = damage_summary(crash_rows)
    results["crash_camera"] = camera_summary(crash_rows, spec)
    results["crash_suspension"] = suspension_summary(crash_rows)

    bumps_rows = run_manoeuvre(game, solo, display_solo, spec, "bumps", BUMPS_START, BUMPS_YAW)
    results["bumps"] = suspension_summary(bumps_rows)
    results["bumps_camera"] = camera_summary(bumps_rows, spec)
    print("  %s bumps: oldd peak-to-peak %s" % (
        spec["name"],
        ", ".join(("%.4f" % results["bumps"]["oldd%d_pp" % i]) for i in range(4))), flush=True)


    duo = os.path.join(work, "duo_%s" % spec["name"])
    if os.path.isdir(duo):
        shutil.rmtree(duo)
    shutil.copytree(generate_base(work, 1), duo)
    ram_rows = None
    for attempt in range(runs):
        rows = run_manoeuvre(game, duo, display + 1, spec, "ram",
                             RAM_START, RAM_YAW)
        d = damage_summary(rows)
        print("  %s ram #%d: v_peak=%.1f m/s impact=%s (latched=%s) dmg_sum=%d %s" % (
            spec["name"], attempt + 1, d["v_peak"], d["impact_inferred"], d["last_impact"],
            d["dmg_sum_end"], format_damage(d["delta"])), flush=True)
        ram_rows = keep_best(duo, "ram", rows, ram_rows)
    results["ram"] = damage_summary(ram_rows)
    # Also record whether any sample latched a car-car impact during the best run.
    results["ram_latched_sides"] = sorted({
        pt_impact for pt_impact in (
            IMPACT_NAMES.get(int(r["last_impact"]), None) for r in ram_rows
        ) if pt_impact and pt_impact != "unknown"
    })
    return results


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--game", required=True, help="path to carpocalypse2")
    ap.add_argument("--work", default=None, help="work directory (kept)")
    ap.add_argument("--vehicles", default=PLAYER_CAR,
                    help="comma-separated stem names (default: player car)")
    ap.add_argument("--runs", type=int, default=6,
                    help="crash/ram repeats (player damage is PercentageChance-gated)")
    ap.add_argument("--display", type=int, default=99, help="first Xvfb display number")
    args = ap.parse_args()
    game = os.path.abspath(args.game)
    if not os.path.isfile(game):
        sys.exit("game not found: " + game)
    names = [n.strip() for n in args.vehicles.split(",") if n.strip()]
    by_name = {s["name"]: s for s in specs.VEHICLES}
    missing = [n for n in names if n not in by_name]
    if missing:
        sys.exit("unknown vehicles: " + ", ".join(missing))
    work = args.work or tempfile.mkdtemp(prefix="c2-playtest-damage-")
    os.makedirs(work, exist_ok=True)
    print("work: %s" % work, flush=True)

    all_results = []
    for i, name in enumerate(names):
        print("== %s ==" % name, flush=True)
        all_results.append(run_vehicle(game, work, args.display + 10 * i, by_name[name], args.runs))

    print("\nSummary")
    for r in all_results:
        print("%s:" % r["name"])
        print("  wall crash: impact=%s dmg_sum=%d %s" % (
            r["crash"]["impact_inferred"], r["crash"]["dmg_sum_end"], format_damage(r["crash"]["delta"])))
        print("  car ram:    impact=%s dmg_sum=%d latched_during=%s %s" % (
            r["ram"]["impact_inferred"], r["ram"]["dmg_sum_end"],
            ",".join(r.get("ram_latched_sides") or []) or "-",
            format_damage(r["ram"]["delta"])))
        cam = r["crash_camera"]
        print("  camera: mode=%s file_match=%s planar_offset=%.3f" % (
            cam["camera_mode"], cam["match_file"], cam["cam_planar_offset"]))
        print("  bumps oldd pp: %s (susp_h f/r=%.4f/%.4f)" % (
            ", ".join("%.4f" % r["bumps"]["oldd%d_pp" % i] for i in range(4)),
            r["bumps"]["susp_h_f"], r["bumps"]["susp_h_r"]))
    print("work kept at %s" % work)
    return 0


if __name__ == "__main__":
    sys.exit(main() or 0)
