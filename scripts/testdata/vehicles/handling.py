"""Tuned vehicle mechanics, merged into VEHICLES by vehicles/specs.py.

Written by scripts/testdata/tools/autotune_handling.py --write: edit the
targets (HANDLING_CLASSES in specs.py) and rerun it rather than editing these.
  accel     acceleration in top gear (m/s^2), set by the launch target
  grip      friction angles (degrees), front (steered) and rear (driven) wheels
  traction  rear traction multiplier (scales drive and brake grip only), sized
            so first gear's drive stays under the rear tyres' grip
Measured on the game's physics: lat = skid-pad lateral g, launch = 3-10 m/s
acceleration (g), 1st/grip = first gear's peak drive over the traction-scaled
rear grip, top = model top speed.
"""

HANDLING = {
    "TESTCAR": dict(accel=3.498, grip=(81.36, 82.36), traction=1.869, brake=0.7),
    # lat 1.05g, launch 0.77g, 1st/grip 0.85, top 236 km/h (red line 240)
    "PICKUP": dict(accel=2.463, grip=(79.82, 80.82), traction=1.573, brake=0.7),
    # lat 0.98g, launch 0.60g, 1st/grip 0.85, top 224 km/h (red line 224)
    "OFFROAD": dict(accel=3.26, grip=(79.51, 80.51), traction=2.17, brake=0.7),
    # lat 0.95g, launch 0.66g, 1st/grip 0.85, top 244 km/h (red line 208)
    "LORRY": dict(accel=1.428, grip=(78.81, 80.31), traction=1.0, brake=0.7),
    # lat 0.77g, launch 0.33g, 1st/grip 0.76, top 195 km/h (red line 176)
    "COUPE": dict(accel=2.958, grip=(81.22, 82.22), traction=1.611, brake=0.7),
    # lat 1.23g, launch 0.73g, 1st/grip 0.85, top 223 km/h (red line 248)
    "HATCHBACK": dict(accel=3.155, grip=(80.84, 81.84), traction=1.802, brake=0.7),
    # lat 0.95g, launch 0.71g, 1st/grip 0.85, top 229 km/h (red line 232)
    "FLATBED": dict(accel=2.616, grip=(79.86, 80.86), traction=1.663, brake=0.7),
    # lat 1.01g, launch 0.61g, 1st/grip 0.85, top 229 km/h (red line 224)
    "LOADER": dict(accel=1.237, grip=(78.06, 79.56), traction=1.0, brake=0.7),
    # lat 0.71g, launch 0.26g, 1st/grip 0.81, top 150 km/h (red line 128)
}

MEASURED = {}
