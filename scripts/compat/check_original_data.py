#!/usr/bin/env python3
"""Check that the engine still runs on a game data tree, normally the original retail data.

The original game's data cannot go into the repository or CI, so this is the check you run on your own
machine to make sure engine changes keep the port compatible with it. It:

1. copies the DATA folder into a scratch directory (the game writes options, saves and link files next
   to its data, so it never runs in your original folder),
2. starts the game headless (SDL's offscreen video driver, dummy audio, no error dialog) once per stage,
3. lets each stage draw a number of frames (C2_CHECK_FRAMES, see src/carma2/common/checkrun.h), after
   which the game logs ``C2_CHECK: ...`` and exits with status 0,
4. reports each stage as passed or failed, with the FATAL ERROR from DIAGNOST.TXT, the crash status or
   the timeout.

Stages: ``boot`` reaches the front end; ``race:<FILE>`` loads that race directly (C2_RACE) and drives
its first frames. By default one race is loaded; ``--races all`` loads every race listed in RACES.TXT,
NETRACES.TXT and PEDRACES.TXT.

Exit status: 0 every stage passed, 1 a stage failed, 2 usage error, 77 no data given (CTest's skip code,
so the CTest entry is skipped on machines without the original data).

Examples::

    python3 scripts/compat/check_original_data.py --game build/carpocalypse2 --data "C:/Games/Carma2"
    C2_ORIGINAL_DATA=~/carma2 python3 scripts/compat/check_original_data.py --game build/carpocalypse2 --races all
    C2_ORIGINAL_DATA=~/carma2 C2_ORIGINAL_RACES=all ctest --test-dir build -R original_data --output-on-failure

Only the standard library is used, so it runs wherever Python 3.8+ does (Windows, Linux, macOS).
"""

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time

SKIP = 77
MARKER = "C2_CHECK:"
# DIAGNOST.TXT lines that mean the run failed even if the process was still alive.
FAILURE_PATTERNS = ("FATAL ERROR", "BRender FAILURE")
RACE_LISTS = ("RACES.TXT", "NETRACES.TXT", "PEDRACES.TXT")


def find_child(folder, name):
    """Return the entry of folder whose name equals name ignoring case (the data uses mixed casing and
    Linux file systems are case-sensitive), or None."""
    try:
        entries = os.listdir(folder)
    except OSError:
        return None
    for entry in entries:
        if entry.lower() == name.lower():
            return os.path.join(folder, entry)
    return None


def find_data_dir(root):
    """The DATA folder for a game root, or root itself when it already is the DATA folder."""
    data = find_child(root, "DATA")
    if data and os.path.isdir(data):
        return data
    if find_child(root, "GENERAL.TXT"):
        return root
    return None


def race_files_from_lists(data_dir):
    """Race file names ("NAME.TXT") the game's race lists refer to, in list order, without duplicates.

    Each race record in RACES.TXT and friends has a line whose first field is the race file name; it is
    the only field in those files that ends in .TXT, so that is enough to pick them out without
    reimplementing the record parser."""
    names = []
    for list_name in RACE_LISTS:
        path = find_child(data_dir, list_name)
        if not path:
            continue
        with open(path, "r", encoding="latin-1") as f:
            for line in f:
                field = re.split(r"[\s,/]+", line.strip(), maxsplit=1)[0]
                if field.upper().endswith(".TXT") and field.upper() not in (n.upper() for n in names):
                    names.append(field)
    return names


def race_files_on_disk(data_dir):
    """Race file names for every race folder or pack under DATA/RACES (fallback when no list names any)."""
    races = find_child(data_dir, "RACES")
    if not races or not os.path.isdir(races):
        return []
    names = set()
    for entry in os.listdir(races):
        stem, ext = os.path.splitext(entry)
        full = os.path.join(races, entry)
        if os.path.isdir(full) and find_child(full, entry + ".TXT"):
            names.add(entry + ".TXT")
        elif ext.upper() == ".TWT":
            names.add(stem + ".TXT")
    return sorted(names, key=str.upper)


def run_stage(game, work, name, env_extra, frames, timeout):
    """Run the game once in work; return a result dict (stage, ok, reason, seconds, diagnostics tail)."""
    env = dict(os.environ)
    env.update({
        "C2_CHECK_FRAMES": str(frames),
        "CARPOCALYPSE2_NO_DIALOG": "1",
    })
    env.pop("C2_RACE", None)
    env.update(env_extra)
    diag = os.path.join(work, "DIAGNOST.TXT")
    if os.path.exists(diag):
        os.remove(diag)
    start = time.monotonic()
    try:
        proc = subprocess.run([game], cwd=work, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              timeout=timeout)
        output = proc.stdout.decode("latin-1", "replace")
        status = proc.returncode
        timed_out = False
    except subprocess.TimeoutExpired as e:
        output = (e.stdout or b"").decode("latin-1", "replace")
        status = None
        timed_out = True
    seconds = time.monotonic() - start

    diag_lines = []
    if os.path.exists(diag):
        with open(diag, "r", encoding="latin-1") as f:
            diag_lines = [l.rstrip() for l in f if l.strip()]
    failure_at = next((i for i, l in enumerate(diag_lines) if any(p in l for p in FAILURE_PATTERNS)), None)
    failure = diag_lines[failure_at].strip() if failure_at is not None else None
    # What the game was doing when it failed is more useful than the shutdown chatter that follows.
    context = diag_lines[max(0, failure_at - 7):failure_at + 1] if failure_at is not None else diag_lines[-8:]

    if timed_out:
        ok, reason = False, "timed out after %ds (hang, or raise --timeout for a slow machine)" % timeout
    elif failure:
        ok, reason = False, failure
    elif status == 0 and MARKER in output:
        ok, reason = True, next(l.strip() for l in output.splitlines() if MARKER in l)
    elif status == 0:
        ok, reason = False, "exited before drawing %d frames of the stage (no %s line)" % (frames, MARKER)
    else:
        ok, reason = False, "crashed or exited with status %s" % status
    return {"stage": name, "ok": ok, "reason": reason, "seconds": round(seconds, 1),
            "diagnostics": context, "output_tail": output.splitlines()[-8:]}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--game", required=True, help="path to the carpocalypse2 executable")
    parser.add_argument("--data", help="game folder (containing DATA) or the DATA folder itself; "
                                       "default: $C2_ORIGINAL_DATA")
    parser.add_argument("--races", default=os.environ.get("C2_ORIGINAL_RACES", "first"),
                        help="'first' (default, or $C2_ORIGINAL_RACES), 'all', 'none', or a comma-separated "
                             "list of race files")
    parser.add_argument("--frames", type=int, default=120, help="frames each stage must draw (default 120)")
    parser.add_argument("--timeout", type=int, default=180, help="seconds allowed per stage (default 180)")
    parser.add_argument("--renderer", default="software",
                        help="C2_RENDERER for the runs (default software, which needs no GPU)")
    parser.add_argument("--visible", action="store_true",
                        help="open a real window instead of SDL's offscreen driver")
    parser.add_argument("--work", help="scratch folder for the copy (default: a new temporary folder)")
    parser.add_argument("--keep", action="store_true", help="keep the scratch copy afterwards")
    parser.add_argument("--report", help="also write the results as JSON to this file")
    args = parser.parse_args(argv)

    root = args.data or os.environ.get("C2_ORIGINAL_DATA")
    if not root:
        print("original data check SKIPPED: pass --data or set C2_ORIGINAL_DATA to the game folder")
        return SKIP
    root = os.path.abspath(os.path.expanduser(root))
    data_dir = find_data_dir(root)
    if not data_dir:
        print("no DATA folder (with GENERAL.TXT) found in %s" % root)
        return 2
    game = os.path.abspath(args.game)
    if not os.path.isfile(game):
        print("no game executable at %s" % game)
        return 2

    if args.races == "none":
        races = []
    elif args.races in ("first", "all"):
        races = race_files_from_lists(data_dir) or race_files_on_disk(data_dir)
        if not races:
            print("no races found in the race lists or DATA/RACES")
            return 2
        if args.races == "first":
            races = races[:1]
    else:
        races = [r.strip() for r in args.races.split(",") if r.strip()]

    work = os.path.abspath(args.work) if args.work else tempfile.mkdtemp(prefix="c2_original_check_")
    # The copy is what the game may write to; refuse anything that would make it the original itself.
    try:
        overlap = os.path.commonpath([work, data_dir]) in (work, data_dir)
    except ValueError:  # different drives on Windows: no overlap
        overlap = False
    if overlap:
        print("the scratch folder must not contain, or be inside, the data folder: %s" % work)
        return 2
    work_data = os.path.join(work, "DATA")
    if os.path.exists(work_data):
        shutil.rmtree(work_data)
    os.makedirs(work, exist_ok=True)
    print("copying %s -> %s" % (data_dir, work_data))
    shutil.copytree(data_dir, work_data)

    env = {"C2_RENDERER": args.renderer, "SDL_AUDIO_DRIVER": "dummy"}
    if not args.visible:
        env["SDL_VIDEODRIVER"] = "offscreen"
    stages = [("boot", {})] + [("race:" + r, {"C2_RACE": r}) for r in races]

    results = []
    for name, extra in stages:
        merged = dict(env)
        merged.update(extra)
        result = run_stage(game, work, name, merged, args.frames, args.timeout)
        results.append(result)
        print("%-4s %-28s %6.1fs  %s" % ("ok" if result["ok"] else "FAIL", name, result["seconds"],
                                         result["reason"]))
        if not result["ok"]:
            for line in result["diagnostics"][-4:]:
                print("       | " + line)

    failed = [r for r in results if not r["ok"]]
    print("%d of %d stage(s) passed" % (len(results) - len(failed), len(results)))
    if args.report:
        with open(args.report, "w", encoding="utf-8") as f:
            json.dump({"data": data_dir, "game": game, "results": results}, f, indent=2)
    if args.keep or failed:
        print("scratch copy kept: %s" % work)
    elif not args.work:
        shutil.rmtree(work, ignore_errors=True)
    else:
        shutil.rmtree(work_data, ignore_errors=True)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
