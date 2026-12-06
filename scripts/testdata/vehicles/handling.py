"""Tuned vehicle mechanics, merged into VEHICLES by vehicles/specs.py.

Written by scripts/testdata/tools/autotune_handling.py --write: edit the
targets (HANDLING_CLASSES in specs.py) and rerun it rather than editing these.
  accel     acceleration in top gear (m/s^2), set by the launch target
  grip      friction angles (degrees), front (steered) and rear (driven) wheels
  traction  rear traction multiplier (scales drive and brake grip only), sized
            so first gear's drive stays under the rear tyres' grip
  brake     brake multiplier (the braking strength is BRAKE_RAMP of it), set
            by the braking target
MEASURED holds what the game measured with these values: lat_g = skid-pad
lateral g (median of the skid-pad runs), launch_g = 3-10 m/s acceleration,
brake_g = full-brake deceleration, lock = share of the stop with locked or
sliding wheels, first_gear = first gear's peak drive over the traction-scaled
rear grip. Comments: model top speed and red line.
"""

HANDLING = {
    "TESTCAR": dict(accel=3.227, grip=(81.17, 82.17), traction=1.769, brake=0.496),
    # top 228 km/h (red line 240)
    "PICKUP": dict(accel=2.397, grip=(80.26, 81.26), traction=1.458, brake=0.452),
    # top 228 km/h (red line 240)
    "OFFROAD": dict(accel=2.218, grip=(79.28, 80.28), traction=1.512, brake=0.431),
    # top 228 km/h (red line 240)
    "LORRY": dict(accel=1.189, grip=(79.02, 80.52), traction=1.0, brake=0.331),
    # top 193 km/h (red line 200)
    "COUPE": dict(accel=3.65, grip=(81.15, 82.15), traction=2.006, brake=0.52),
    # top 243 km/h (red line 248)
    "HATCHBACK": dict(accel=3.151, grip=(80.79, 81.79), traction=1.811, brake=0.486),
    # top 229 km/h (red line 232)
    "FLATBED": dict(accel=2.514, grip=(80.99, 81.99), traction=1.399, brake=0.448),
    # top 233 km/h (red line 240)
    "LOADER": dict(accel=0.922, grip=(77.68, 79.18), traction=1.0, brake=0.325),
    # top 146 km/h (red line 152)
}

MEASURED = {
    "TESTCAR": dict(lat_g=1.186, launch_g=0.722, brake_g=1.192, lock=0.00, first_gear=0.85),
    "PICKUP": dict(lat_g=0.979, launch_g=0.588, brake_g=1.037, lock=0.00, first_gear=0.85),
    "OFFROAD": dict(lat_g=0.905, launch_g=0.555, brake_g=0.976, lock=0.00, first_gear=0.85),
    "LORRY": dict(lat_g=0.883, launch_g=0.300, brake_g=0.751, lock=0.00, first_gear=0.62),
    "COUPE": dict(lat_g=1.040, launch_g=0.800, brake_g=1.272, lock=0.00, first_gear=0.85),
    "HATCHBACK": dict(lat_g=1.087, launch_g=0.713, brake_g=1.163, lock=0.00, first_gear=0.85),
    "FLATBED": dict(lat_g=0.967, launch_g=0.618, brake_g=1.048, lock=0.00, first_gear=0.85),
    "LOADER": dict(lat_g=0.734, launch_g=0.199, brake_g=0.704, lock=0.00, first_gear=0.63),
}
