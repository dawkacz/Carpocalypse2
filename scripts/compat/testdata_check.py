#!/usr/bin/env python3
"""CTest driver for the synthetic test data (scripts/testdata): generate it, then check it.

``formats``: generate the DATA tree into a temporary folder and fingerprint it (fingerprint.py). Every
file must parse; when scripts/compat/original_fingerprint.json exists (a fingerprint of the original
data, made on a machine that has it), the synthetic data must use no format or feature the original
never does.

``boot --game EXE``: generate the data and run the engine on it until the front end has drawn its
frames (check_original_data.py with --races none). Exits 77 (CTest skip) when the game executable was
not built, e.g. in a job that only builds the test suites.

Exit status: 0 pass, 1 fail, 77 skipped.
"""

import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
GENERATOR = os.path.join(REPO, "scripts", "testdata", "make_boot_data.py")
ORIGINAL_FINGERPRINT = os.path.join(HERE, "original_fingerprint.json")
SKIP = 77

sys.path.insert(0, HERE)
import check_original_data  # noqa: E402
import fingerprint  # noqa: E402


def generate(root):
    """Generate the synthetic tree into root (root/DATA)."""
    subprocess.run([sys.executable, GENERATOR, "--clean", root], check=True, stdout=subprocess.DEVNULL)


def check_formats(root):
    result = fingerprint.scan(os.path.join(root, "DATA"))
    for err in result["errors"]:
        print("parse error: %s: %s" % (err["path"], err["error"]))
    failed = bool(result["errors"])
    total = sum(k["files"] for k in result["kinds"].values())
    print("synthetic data: %d files, %d parse error(s)" % (total, len(result["errors"])))
    if not os.path.exists(ORIGINAL_FINGERPRINT):
        print("no %s yet: format comparison with the original data skipped "
              "(see scripts/compat/README.md to create it)" % os.path.relpath(ORIGINAL_FINGERPRINT, REPO))
        return 1 if failed else 0
    with open(ORIGINAL_FINGERPRINT, encoding="utf-8") as f:
        reference = json.load(f)
    findings = fingerprint.compare(result, reference)
    for severity, text in findings:
        print("%-5s %s" % (severity, text))
    errors = sum(1 for s, _ in findings if s == "error")
    print("compared with the original data: %d difference(s)" % errors)
    return 1 if failed or errors else 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("mode", choices=("formats", "boot"))
    parser.add_argument("--game", help="carpocalypse2 executable (boot)")
    args = parser.parse_args(argv)

    if args.mode == "boot" and (not args.game or not os.path.isfile(args.game)):
        print("boot check SKIPPED: the game executable was not built (%s)" % args.game)
        return SKIP

    root = tempfile.mkdtemp(prefix="c2_testdata_")
    try:
        generate(root)
        if args.mode == "formats":
            return check_formats(root)
        work = tempfile.mkdtemp(prefix="c2_testdata_run_")
        try:
            return check_original_data.main(["--game", args.game, "--data", root, "--races", "none",
                                             "--work", work, "--timeout", "120"])
        finally:
            shutil.rmtree(work, ignore_errors=True)
    finally:
        shutil.rmtree(root, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
