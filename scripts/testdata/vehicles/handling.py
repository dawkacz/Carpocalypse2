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
    "PICKUP": dict(accel=2.405, grip=(80.08, 81.08), traction=1.501, brake=0.454),
    # top 229 km/h (red line 240)
    "OFFROAD": dict(accel=2.108, grip=(79.58, 80.58), traction=1.391, brake=0.437),
    # top 223 km/h (red line 240)
    "LORRY": dict(accel=1.184, grip=(79.76, 81.26), traction=1.0, brake=0.33),
    # top 193 km/h (red line 200)
    "COUPE": dict(accel=3.428, grip=(81.56, 82.56), traction=1.778, brake=0.523),
    # top 237 km/h (red line 248)
    "HATCHBACK": dict(accel=3.21, grip=(80.75, 81.75), traction=1.848, brake=0.475),
    # top 230 km/h (red line 232)
    "FLATBED": dict(accel=2.418, grip=(81.03, 82.03), traction=1.347, brake=0.464),
    # top 229 km/h (red line 240)
    "LOADER": dict(accel=0.922, grip=(77.68, 79.18), traction=1.0, brake=0.325),
    # top 146 km/h (red line 152)
}

MEASURED = {
    "TESTCAR": dict(lat_g=1.188, launch_g=0.764, brake_g=1.167, lock=0.00, first_gear=0.85),
    "PICKUP": dict(lat_g=0.964, launch_g=0.589, brake_g=1.034, lock=0.00, first_gear=0.85),
    "OFFROAD": dict(lat_g=0.913, launch_g=0.533, brake_g=0.962, lock=0.00, first_gear=0.85),
    "LORRY": dict(lat_g=0.798, launch_g=0.302, brake_g=0.754, lock=0.00, first_gear=0.57),
    "COUPE": dict(lat_g=1.218, launch_g=0.776, brake_g=1.245, lock=0.00, first_gear=0.85),
    "HATCHBACK": dict(lat_g=1.023, launch_g=0.703, brake_g=1.150, lock=0.00, first_gear=0.85),
    "FLATBED": dict(lat_g=0.970, launch_g=0.591, brake_g=1.067, lock=0.00, first_gear=0.85),
    "LOADER": dict(lat_g=0.783, launch_g=0.197, brake_g=0.698, lock=0.00, first_gear=0.63),
}
