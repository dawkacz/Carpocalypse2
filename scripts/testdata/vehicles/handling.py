"""Tuned vehicle mechanics, merged into VEHICLES by vehicles/specs.py.

Written by scripts/testdata/tools/autotune_handling.py --write: edit the
targets (HANDLING_CLASSES in specs.py) and rerun it rather than editing these.
  accel     acceleration in top gear (m/s^2), set by the launch target
  grip      friction angles (degrees), front (steered) and rear (driven) wheels
  traction  rear traction multiplier (scales drive and brake grip only), sized
            so first gear's drive stays under the rear tyres' grip, and raised
            when a stop locks more than MAX_BRAKE_LOCK (up to MAX_TRACTION)
  brake     brake multiplier (the braking strength is BRAKE_RAMP of it), set
            by the braking target
MEASURED holds what the game measured with these values: lat_g = skid-pad
lateral g at understeer onset (median of the skid-pad runs), launch_g = 3-10 m/s acceleration,
brake_g = full-brake deceleration, lock = share of the stop with locked or
sliding wheels, first_gear = first gear's peak drive over the traction-scaled
rear grip. Comments: model top speed and red line.
"""

HANDLING = {
    "TESTCAR": dict(accel=3.227, grip=(81.17, 82.17), traction=1.769, brake=0.496),
    # top 228 km/h (red line 240)
    "PICKUP": dict(accel=2.318, grip=(79.88, 80.88), traction=1.408, brake=0.472),
    # top 225 km/h (red line 240)
    "OFFROAD": dict(accel=2.108, grip=(79.58, 80.58), traction=1.391, brake=0.437),
    # top 223 km/h (red line 240)
    "LORRY": dict(accel=1.035, grip=(75.28, 76.78), traction=1.0, brake=0.36),
    # top 177 km/h (red line 200)
    "COUPE": dict(accel=3.428, grip=(81.56, 82.56), traction=1.778, brake=0.523),
    # top 237 km/h (red line 248)
    "HATCHBACK": dict(accel=3.087, grip=(80.65, 81.65), traction=1.714, brake=0.475),
    # top 227 km/h (red line 232)
    "FLATBED": dict(accel=2.341, grip=(80.35, 81.35), traction=1.348, brake=0.464),
    # top 226 km/h (red line 240)
    "ESTATE": dict(accel=3.087, grip=(80.65, 81.65), traction=1.714, brake=0.475),
    "MICRO": dict(accel=3.087, grip=(80.65, 81.65), traction=1.714, brake=0.475),
    "CAMPER": dict(accel=2.341, grip=(80.35, 81.35), traction=1.348, brake=0.464),
    "ROADSTER": dict(accel=3.428, grip=(81.56, 82.56), traction=1.778, brake=0.523),
    "FIRETRK": dict(accel=1.035, grip=(75.28, 76.78), traction=1.0, brake=0.36),
    "TRACTOR": dict(accel=1.035, grip=(75.28, 76.78), traction=1.0, brake=0.36),
    "LOADER": dict(accel=0.786, grip=(73.19, 74.69), traction=2.0, brake=0.35),
    # top 127 km/h (red line 152)
}

MEASURED = {
    "TESTCAR": dict(lat_g=1.179, launch_g=0.749, brake_g=1.188, lock=0.00, first_gear=0.81),
    "PICKUP": dict(lat_g=1.016, launch_g=0.608, brake_g=1.048, lock=0.03, first_gear=0.85),
    "OFFROAD": dict(lat_g=0.965, launch_g=0.549, brake_g=0.973, lock=0.07, first_gear=0.81),
    "LORRY": dict(lat_g=0.795, launch_g=0.297, brake_g=0.754, lock=0.06, first_gear=0.72),
    "COUPE": dict(lat_g=1.228, launch_g=0.791, brake_g=1.221, lock=0.00, first_gear=0.81),
    "HATCHBACK": dict(lat_g=1.109, launch_g=0.723, brake_g=1.139, lock=0.01, first_gear=0.85),
    "FLATBED": dict(lat_g=1.061, launch_g=0.603, brake_g=1.047, lock=0.04, first_gear=0.85),
    "ESTATE": dict(lat_g=1.109, launch_g=0.723, brake_g=1.139, lock=0.01, first_gear=0.85),
    "LOADER": dict(lat_g=0.730, launch_g=0.200, brake_g=0.690, lock=0.00, first_gear=0.37),
}
