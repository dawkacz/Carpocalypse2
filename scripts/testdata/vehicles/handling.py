"""Tuned vehicle mechanics, merged into VEHICLES by vehicles/specs.py.

Placeholder with the pre-tuning values; scripts/testdata/tools/autotune_handling.py
--write regenerates this file.
"""

HANDLING = {
    "TESTCAR": dict(accel=8.0, grip=(80.0, 80.0), traction=1.0),
    "PICKUP": dict(accel=7.0, grip=(80.0, 80.0), traction=1.0),
    "OFFROAD": dict(accel=7.0, grip=(80.0, 80.0), traction=1.0),
    "LORRY": dict(accel=5.0, grip=(80.0, 80.0), traction=1.0),
    "COUPE": dict(accel=8.5, grip=(80.0, 80.0), traction=1.0),
    "HATCHBACK": dict(accel=7.5, grip=(80.0, 80.0), traction=1.0),
    "FLATBED": dict(accel=7.0, grip=(80.0, 80.0), traction=1.0),
    "LOADER": dict(accel=4.0, grip=(80.0, 80.0), traction=1.0),
}
