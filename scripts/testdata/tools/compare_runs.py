#!/usr/bin/env python3
"""Drive the same drives in two builds of the game and compare them frame by frame.

A mod may change how the game looks, but not how it plays (docs/source-layout-plan.md, "Protecting how the game plays").
This checks it: the test drive (``src/mods/devtools/testdrive.c``) does each manoeuvre once in either build, with
``C2_FRAME_TIME`` so that every run has the same clock and the same random numbers, and the telemetry has to be the same
to the last digit. Its ``world`` column covers everything that moves: the other cars, loose objects and pedestrians.

Usage::

    cmake --preset enhanced && cmake --build build-enhanced --target carpocalypse2
    cmake --preset classic -DCARPOCALYPSE2_DEVTOOLS=ON && cmake --build build-classic --target carpocalypse2
    python3 scripts/testdata/tools/compare_runs.py build-classic/carpocalypse2 build-enhanced/carpocalypse2

With one build it compares that build with every mod switched off (``C2_CLASSIC=1``) against the same build with all
mods on. The exit code is 0 when all drives are the same, and 1 when one differs or does not come to its end. It needs
no display: the game draws with the software renderer unless ``--renderer`` names another.
"""
from __future__ import print_function

import argparse
import csv
import os
import shutil
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import playtest_damage as playtest  # noqa: E402

# Where each manoeuvre starts: (grid position, direction in degrees). The straight for the first two.
MANOEUVRES = {
    "launch": (playtest.RAM_START, 0),
    "circle": (playtest.RAM_START, 0),
    "crash": (playtest.CRASH_START, playtest.CRASH_YAW),
    "ram": (playtest.RAM_START, playtest.RAM_YAW),
    "bumps": (playtest.BUMPS_START, playtest.BUMPS_YAW),
}
FRAME_TIME_MS = 33
OPPONENTS = 3


def drive(game, folder, manoeuvre, switches, renderer, timeout):
    """Runs one manoeuvre in a copy of the data. Returns the lines of its telemetry, or None if it did not finish."""
    log = os.path.join(folder, "telemetry.csv")
    env = {name: value for name, value in os.environ.items() if not name.startswith("C2_")}
    env.update(C2_RACE="TESTTRK.TXT", C2_TESTDRIVE=manoeuvre, C2_TELEMETRY=log, C2_FRAME_TIME=str(FRAME_TIME_MS),
               C2_TEST_FPS="0", C2_RENDERER=renderer, C2_RESOLUTION="320x240", SDL_VIDEO_DRIVER="offscreen",
               SDL_AUDIO_DRIVER="dummy", CARPOCALYPSE2_NO_DIALOG="1", **switches)
    playtest.set_grid(folder, *MANOEUVRES[manoeuvre])
    with open(os.path.join(folder, "run.log"), "w") as out:
        process = subprocess.Popen([game], cwd=folder, env=env, stdout=out, stderr=subprocess.STDOUT)
        deadline = time.time() + timeout
        lines = []
        while time.time() < deadline and process.poll() is None:
            time.sleep(0.2)
            if os.path.exists(log):
                with open(log) as f:
                    lines = f.read().split("\n")
                if "# done" in lines:
                    break
        process.kill()
        process.wait()
    return [line for line in lines if line and line[0] != "#"] if "# done" in lines else None


def first_difference(lines_a, lines_b):
    """What differs first between two telemetries: None, or a line of text that names the frame and the columns."""
    header = lines_a[0].split(",")
    if lines_a[0] != lines_b[0]:
        return "the columns differ: these are different versions of the test drive"
    for number, (row_a, row_b) in enumerate(zip(csv.reader(lines_a[1:]), csv.reader(lines_b[1:]))):
        columns = [i for i in range(len(header)) if row_a[i] != row_b[i]]
        if columns:
            shown = ", ".join("%s %s / %s" % (header[i], row_a[i], row_b[i]) for i in columns[:6])
            return "frame %d (%s s): %s%s" % (number, row_a[0], shown, ", ..." if len(columns) > 6 else "")
    if len(lines_a) != len(lines_b):
        return "one is longer: %d and %d frames" % (len(lines_a) - 1, len(lines_b) - 1)
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("games", nargs="+", metavar="game", help="one or two builds of carpocalypse2 with the test drive")
    parser.add_argument("--manoeuvres", default=",".join(MANOEUVRES), help="which to drive (default: all)")
    parser.add_argument("--renderer", default="software", help="software (default), gl or sdl3gpu")
    parser.add_argument("--work", help="folder for the data and the telemetry (kept); default: a temporary one")
    parser.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 1), help="games to run at a time")
    parser.add_argument("--timeout", type=float, default=300, help="seconds for one drive")
    args = parser.parse_args()
    if len(args.games) > 2:
        parser.error("one or two builds")
    games = [os.path.abspath(game) for game in args.games]
    if len(games) == 1:
        sides = [("mods off", games[0], {"C2_CLASSIC": "1"}), ("mods on", games[0], {})]
    else:
        sides = [("first", games[0], {}), ("second", games[1], {})]
    manoeuvres = args.manoeuvres.split(",")
    unknown = [name for name in manoeuvres if name not in MANOEUVRES]
    if unknown:
        parser.error("no such manoeuvre: " + ", ".join(unknown))

    work = os.path.abspath(args.work) if args.work else tempfile.mkdtemp(prefix="c2-compare-")
    base = playtest.generate_base(work, OPPONENTS)

    def job(manoeuvre, side):
        name, game, switches = side
        folder = os.path.join(work, "%s-%s" % (manoeuvre, name.replace(" ", "-")))
        if os.path.isdir(folder):
            shutil.rmtree(folder)
        shutil.copytree(base, folder)
        return drive(game, folder, manoeuvre, switches, args.renderer, args.timeout)

    with ThreadPoolExecutor(args.jobs) as pool:
        runs = {name: [pool.submit(job, name, side) for side in sides] for name in manoeuvres}
        failed = False
        for name in manoeuvres:
            lines = [run.result() for run in runs[name]]
            missing = [side[0] for side, result in zip(sides, lines) if result is None]
            if missing:
                verdict = "did not finish: " + ", ".join(missing)
            else:
                verdict = first_difference(*lines)
            failed = failed or verdict is not None
            print("%-7s %s" % (name, verdict or "the same, %d frames" % (len(lines[0]) - 1)), flush=True)
    if args.work or failed:
        print("telemetry: " + work)
    else:
        shutil.rmtree(work)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
