"""Vehicle stems, opponents, and shared colour tables."""
from vehicles.handling import HANDLING

# Metres per game model unit.
WORLD_SCALE = 6.9

# Data directories per graphics mode (gGraf_specs in grafdata.c).
GRAF_DIRS = ("32X20X8", "64X48X8")


# Synthetic opponents: (display name, abbreviation, car name, car file).
# Entry 0 is the player's own car: the new-game state owns opponent 0's car
# (cars_available[0] = 0) and ChooseOpponent never races the player's entry.
# The rest are one per other vehicle kind in VEHICLES; RACE_OPPONENTS races
# them all, so every race shows each kind.
OPPONENTS = [
    ("Test Player", "PLAYER", "Test Car", "TESTCAR.TXT"),  # PLAYER_VEHICLE
    ("Test Driver One", "ONE", "Test Pickup", "PICKUP.TXT"),
    ("Test Driver Two", "TWO", "Test Off-roader", "OFFROAD.TXT"),
    ("Test Driver Three", "THREE", "Test Lorry", "LORRY.TXT"),
    ("Test Driver Four", "FOUR", "Test Coupe", "COUPE.TXT"),
    ("Test Driver Five", "FIVE", "Test Hatchback", "HATCHBACK.TXT"),
    ("Test Driver Six", "SIX", "Test Flatbed", "FLATBED.TXT"),
    ("Test Driver Seven", "SEVEN", "Test Loader", "LOADER.TXT"),
]
# A race on the test track is against as many as these, whoever they are.
# (ChooseOpponent loops forever when a race asks for more opponents than
# there are entries besides the player's.)
RACE_OPPONENTS = len(OPPONENTS) - 1
# The villagers, who race round the lake: by their numbers in the list.
OPPONENTS += [
    ("The Schoolteacher", "TEACHER", "Viator Estate", "ESTATE.TXT"),
    ("The Pensioner", "GRANDPA", "Kropka 650", "MICRO.TXT"),
    ("The Kayaker", "KAYAKER", "Wanderer Camper", "CAMPER.TXT"),
    ("The Painter", "PAINTER", "Lagune Roadster", "ROADSTER.TXT"),
    ("The Fire Chief", "CHIEF", "Lakeside Fire Engine", "FIRETRK.TXT"),
    ("The Farmer", "FARMER", "Bocian 28", "TRACTOR.TXT"),
]
LAKE_OPPONENTS = list(range(RACE_OPPONENTS + 1, len(OPPONENTS)))


def _cabin(low, high):
    """Cabin corners given in metres, in design units."""
    return tuple(tuple(round(q / WORLD_SCALE, 4) for q in p) for p in (low, high))


# The synthetic vehicles, in design units: model units (WORLD_SCALE: 1 unit =
# 6.9 m) before VEHICLE_SCALE (below), which the car files and models are
# written with. Every size here and in the
# Blender OBJs is a design size. Each faces -z.
# Its design box starts at y = 0: SetInitialPosition puts the actor origin
# on the ground, so anything below it starts inside the ground and the car sticks.
# The car file lifts the collision box's bottom further (RIDE_CLEARANCE).
#   name      vehicle directory, model, actor and material (<name>.MAT)
#   min, max  collision box (a polyhedron in the car file)
#   radius    wheel radius; axles: z of each visible axle
#   wheels    the four physics wheels (x, z, steerable); front wheels are at -z
#   mass (tonnes), speed (red line in top gear, mph: ReadMechanics converts with 4/9)
#   turn      minimum turning radius in model units. ReadMechanics makes it the
#             full-lock path curvature 1 / (turn * 6.9 m), so 6.0 was a 41 m
#             radius. Set from the wheelbase: turn = TURN_WHEELBASES[kind] *
#             wheelbase (0.484 = 3.3 m for a car, 4.3 m at VEHICLE_SCALE).
#   handling  key into HANDLING_CLASSES: the grip and launch the autotuner aims for.
#             The tuned mechanics (accel, grip, traction) are merged in from
#             vehicles/handling.py, which scripts/testdata/tools/autotune_handling.py
#             writes; edit the targets here, not the tuned numbers there.
#   skin      Blender design under assets/vehicles/ that the stem looks like
#             (vehicles/skinned.py; modelled by scripts/testdata/blender/cars).
#   cabin     corners of the space round the driver, for the cockpit camera.
VEHICLES = [
    # Player default: COUPE's car without the stripes.
    dict(name="TESTCAR", skin="coupe", kind="car",
         cabin=_cabin((-0.70, 0.35, -0.75), (0.70, 1.02, 0.80)),
         min=(-0.16, 0.0, -0.3), max=(0.16, 0.16, 0.3), radius=0.045,
         axles=(-0.22, 0.22), wheels=[(-0.13, -0.22, 1), (0.13, -0.22, 1), (-0.13, 0.22, 0), (0.13, 0.22, 0)],
         mass=1.2, speed=150, turn=0.484, handling="car"),
    # Older race opponents.
    dict(name="PICKUP", skin="pickup", kind="pickup",
         cabin=_cabin((-0.80, 0.60, -1.05), (0.80, 1.52, 0.45)),
         min=(-0.17, 0.0, -0.38), max=(0.17, 0.235, 0.38), radius=0.05,
         axles=(-0.25, 0.25), wheels=[(-0.13, -0.25, 1), (0.13, -0.25, 1), (-0.13, 0.25, 0), (0.13, 0.25, 0)],
         mass=1.8, speed=150, turn=0.55, handling="pickup"),
    dict(name="OFFROAD", skin="offroad", kind="offroad",
         cabin=_cabin((-0.88, 0.75, -0.75), (0.88, 1.80, 1.70)),
         min=(-0.19, 0.0, -0.33), max=(0.19, 0.29, 0.33), radius=0.068,
         axles=(-0.21, 0.21), wheels=[(-0.14, -0.21, 1), (0.14, -0.21, 1), (-0.14, 0.21, 0), (0.14, 0.21, 0)],
         mass=2.0, speed=150, turn=0.462, handling="offroad"),
    dict(name="LORRY", skin="lorry", kind="lorry",
         cabin=_cabin((-1.20, 1.25, -3.75), (1.20, 2.65, -2.15)),
         min=(-0.225, 0.0, -0.58), max=(0.225, 0.5, 0.58), radius=0.07,
         axles=(-0.45, 0.3, 0.45), wheels=[(-0.16, -0.45, 1), (0.16, -0.45, 1), (-0.16, 0.38, 0), (0.16, 0.38, 0)],
         mass=5.0, speed=125, turn=1.66, handling="lorry"),
    # Extra stems, kept as separate models from PICKUP / OFFROAD / LORRY.
    # COUPE is TESTCAR's car with two stripes.
    dict(name="COUPE", skin="coupegt", kind="car",
         cabin=_cabin((-0.70, 0.35, -0.75), (0.70, 1.02, 0.80)),
         min=(-0.16, 0.0, -0.3), max=(0.16, 0.16, 0.3), radius=0.045,
         axles=(-0.22, 0.22), wheels=[(-0.13, -0.22, 1), (0.13, -0.22, 1), (-0.13, 0.22, 0), (0.13, 0.22, 0)],
         mass=1.2, speed=155, turn=0.484, handling="sports"),
    dict(name="HATCHBACK", skin="hatchback", kind="car",
         cabin=_cabin((-0.72, 0.38, -0.80), (0.72, 1.18, 1.30)),
         min=(-0.16, 0.0, -0.3), max=(0.16, 0.18, 0.3), radius=0.045,
         axles=(-0.22, 0.22), wheels=[(-0.13, -0.22, 1), (0.13, -0.22, 1), (-0.13, 0.22, 0), (0.13, 0.22, 0)],
         mass=1.3, speed=145, turn=0.484, handling="hatch"),
    dict(name="FLATBED", skin="flatbed", kind="pickup",
         cabin=_cabin((-0.80, 0.60, -1.05), (0.80, 1.52, 0.45)),
         min=(-0.17, 0.0, -0.38), max=(0.17, 0.235, 0.38), radius=0.05,
         axles=(-0.25, 0.25), wheels=[(-0.13, -0.25, 1), (0.13, -0.25, 1), (-0.13, 0.25, 0), (0.13, 0.25, 0)],
         mass=1.8, speed=150, turn=0.55, handling="pickup"),
    # Wheel loader: about 6 m long with the bucket, 1.45 m tyres.
    dict(name="LOADER", skin="loader", kind="loader",
         cabin=_cabin((-0.66, 1.70, -0.46), (0.66, 2.80, 0.76)),
         min=(-0.21, 0.0, -0.47), max=(0.21, 0.47, 0.42), radius=0.105,
         axles=(-0.17, 0.19), wheels=[(-0.15, -0.17, 1), (0.15, -0.17, 1), (-0.15, 0.19, 0), (0.15, 0.19, 0)],
         mass=7.0, speed=95, turn=0.72, handling="loader"),
]


def _real(name, skin, kind, handling, width, height, front, rear, radius, axles, track, cabin, mass, speed, **more):
    """A realistic vehicle (``vehicles/skinned.py``), given in metres.

    ``width`` and ``height`` are those of its bodywork, without mirrors;
    ``front`` and ``rear`` the z of its bumpers, ``track`` the x of its
    wheels and ``cabin`` the corners of the space round the driver.
    ``front_radius`` and ``front_track`` are given when the front wheels are
    smaller and closer together.
    """
    m = lambda q: round(q / WORLD_SCALE, 4)
    tracks = more.get("front_track", track), track
    wheels = [(sign * m(tracks[k]), m(z), int(k == 0)) for k, z in enumerate(axles) for sign in (-1, 1)]
    spec = dict(name=name, skin=skin, kind=kind, handling=handling,
                min=(-m(width / 2), 0.0, m(front)), max=(m(width / 2), m(height), m(rear)), radius=m(radius),
                axles=tuple(map(m, axles)), wheels=wheels, cabin=tuple(tuple(map(m, p)) for p in cabin), mass=mass, speed=speed,
                turn=round(TURN_WHEELBASES[kind] * m(axles[1] - axles[0]), 3))
    if "front_radius" in more:
        spec["front_radius"] = m(more["front_radius"])
    return spec


# Full-lock turning radius in wheelbases, by kind (the "turn" spec field).
# The engine's own road cars turn about as tight as their wheelbase, so light
# vehicles get 1.1; the heavy ones keep the wide 2.0 (a 30 degree lock).
TURN_WHEELBASES = {"car": 1.1, "pickup": 1.1, "offroad": 1.1, "lorry": 2.0, "loader": 2.0, "van": 1.1, "truck": 1.2, "tractor": 1.1}

# The realistic vehicles, raced round the lakeside village. Their shapes are
# in scripts/testdata/blender/cars, one module per ``skin``.
VEHICLES += [
    _real("ESTATE", "estate", "car", "hatch", 1.74, 1.52, -2.32, 2.32, 0.315, (-1.40, 1.30), 0.73, ((-0.70, 0.40, -0.90), (0.70, 1.38, 1.90)),
          1.3, 145),
    _real("MICRO", "micro", "car", "hatch", 1.40, 1.33, -1.53, 1.56, 0.258, (-0.98, 0.90), 0.58, ((-0.60, 0.32, -0.55), (0.60, 1.24, 1.00)),
          0.7, 140),
    _real("CAMPER", "camper", "van", "pickup", 1.79, 2.24, -2.34, 2.28, 0.325, (-1.30, 1.12), 0.74, ((-0.80, 0.45, -1.90), (0.80, 1.66, 1.90)),
          1.7, 135),
    _real("ROADSTER", "roadster", "car", "sports", 1.53, 1.14, -2.11, 2.05, 0.302, (-1.18, 1.12), 0.62, ((-0.55, 0.28, -0.40), (0.55, 1.08, 0.66)),
          1.0, 155),
    _real("FIRETRK", "firetrk", "truck", "lorry", 2.31, 2.80, -3.42, 3.42, 0.470, (-2.05, 1.55), 0.96, ((-1.05, 1.06, -3.00), (1.05, 2.30, -0.80)),
          6.0, 120),
    _real("TRACTOR", "tractor", "tractor", "lorry", 1.72, 1.78, -1.58, 1.47, 0.655, (-1.12, 0.74), 0.68, ((-0.30, 0.85, -0.10), (0.30, 1.60, 0.90)),
          1.9, 100, front_radius=0.310, front_track=0.56),
]

# Design units -> game model units for every synthetic vehicle. Next to the
# retail cars the real-size designs looked small: the chase camera's distance
# and height are fixed in the engine (gCamera_zoom, gMin_camera_car_distance),
# so a car's size is the only thing that sets how much of the screen it fills.
# The scale lives here, in the DATA the generator writes (car file, crush file,
# models), not in the engine, so the retail cars still load at their own size.
# 1.3 makes the default car a 5.5 m long, 2.3 m wide coupe.
VEHICLE_SCALE = 1.3
# Spec fields that are lengths (scalars, tuples of scalars, or for "wheels"
# (x, z, steerable) triples whose x and z are lengths).
LENGTH_KEYS = ("min", "max", "radius", "axles", "turn", "front_radius")


def game_spec(spec):
    """A copy of the design ``spec`` with its lengths in game model units.

    Multiplies every ``LENGTH_KEYS`` field and the wheel positions by
    ``VEHICLE_SCALE``; mass, speed, handling and the rest are kept. The car
    file (``carfile.car_text``) and crush file (``crush.crush_text``) write
    these values, and ``carfile.gen_car`` scales the models the same way,
    so collision box, wheels and visible mesh stay in step. The copy carries
    ``"scale"`` so it cannot be scaled twice.
    """
    if "scale" in spec:
        raise ValueError("%s is already in game units" % spec["name"])

    def scale(c):
        # Rounded to 1e-6 units (7 microns) so the text files read 0.208,
        # not 0.20800000000000002.
        return round(VEHICLE_SCALE * c, 6)
    out = dict(spec, scale=VEHICLE_SCALE)
    for key in LENGTH_KEYS:
        if key in spec:
            value = spec[key]
            out[key] = tuple(scale(c) for c in value) if isinstance(value, (tuple, list)) else scale(value)
    out["wheels"] = [(scale(x), scale(z), steer) for x, z, steer in spec["wheels"]]
    return out


# Handling targets per class, measured on the real physics by
# scripts/testdata/tools/autotune_handling.py (C2_TESTDRIVE manoeuvres):
#   lat_g      lateral acceleration (g) at understeer onset on the full-lock
#              skid pad (yaw rate first below YAW_LIMIT_RATIO of full lock;
#              circle manoeuvre). Sets the tyre friction angles (all four
#              wheels; the rear gets rear_bias more).
#   launch_g   mean acceleration (g) from 3 to 10 m/s at full throttle from the
#              grid (launch manoeuvre). Sets the engine power (accel). The
#              classes are listed from the quickest launch to the slowest, and
#              the tuned stems must launch in that order (test_handling.py).
#   brake_g    mean deceleration (g) of a full-brake stop from the end of the
#              launch (launch manoeuvre). Sets the brake multiplier, as long
#              as no more than MAX_BRAKE_LOCK of the stop is spent with locked
#              or sliding wheels.
#   rear_bias  rear minus front friction angle (degrees): a little more grip at
#              the back keeps the car understeering at the limit, which is
#              forgiving on a keyboard.
# The traction multiplier is not a target: the tuner sizes it so that first
# gear's peak drive (accel * gears, CalcEngineForce) stays under the rear
# tyres' grip, and raises it (up to MAX_TRACTION) when a stop locks more than
# MAX_BRAKE_LOCK of the wheels — the multiplier also scales rear brake grip
# (issue #93). A stronger first gear launches on the traction-control limit,
# which hides the power. (Before issue #63 was fixed, the port's traction
# control also left the wheels over their grip, which kept the car spinning in
# first; the old values asked for up to 3.2 g against 0.6 g of rear grip and
# stalled the cars at about 100 km/h.) Top speed then follows from the power,
# rolling resistance (0.05 g) and air drag (AddDrag: 0.0005 v^2 / mass). The
# engine has no hard rev limit (the torque just fades past the red line), so
# each stem's red line (speed) is set at or above the top speed its launch
# power gives (issue #67); test_handling.py checks it on the model.
HANDLING_CLASSES = {
    "sports": dict(lat_g=1.20, launch_g=0.80, brake_g=1.25, rear_bias=1.0),
    "car": dict(lat_g=1.15, launch_g=0.75, brake_g=1.20, rear_bias=1.0),
    "hatch": dict(lat_g=1.10, launch_g=0.70, brake_g=1.15, rear_bias=1.0),
    "pickup": dict(lat_g=1.00, launch_g=0.60, brake_g=1.05, rear_bias=1.0),
    "offroad": dict(lat_g=0.95, launch_g=0.55, brake_g=1.00, rear_bias=1.0),
    "lorry": dict(lat_g=0.80, launch_g=0.30, brake_g=0.75, rear_bias=1.5),
    "loader": dict(lat_g=0.75, launch_g=0.20, brake_g=0.70, rear_bias=1.5),
}

# Share of a full-brake stop the wheels may spend locked or sliding (the
# wheel_slip telemetry flags) before the brakes count as too strong for the
# tyres: past it the stop is grip-limited and the car will not steer.
MAX_BRAKE_LOCK = 0.35

# Braking strength multiplier as a share of the brake multiplier (car_text):
# full brakes ramp from brake to brake * (1 + BRAKE_RAMP) over one second.
BRAKE_RAMP = 0.5

# Ride layout written into the car file (car_text), in the engine's own cars'
# proportions. ReadMechanics ignores the wheels' y and puts the suspension
# mounts at the ride height, the collision box's bottom + 0.01, and the springs
# settle with the model origin on the ground. A box from y = 0 therefore
# scrapes the ground at the slightest dip (the skid pad's rippled verge caught
# it), so its bottom is lifted to RIDE_CLEARANCE wheel radii.
RIDE_CLEARANCE = 0.65
# Centre of mass height as a share of the collision box's top: a body's mass
# sits low but above the ground, so the car leans and weight shifts in turns.
CENTRE_OF_MASS_HEIGHT = 0.3
# Suspension give (travel in model units) and damping factor for every wheel:
# SetCarSuspGiveAndHeight makes the spring rate mass * 5 / give and scales
# critical-like damping by the factor, so 0.01 / 1.0 is a firm, settled car.
SUSPENSION_GIVE = 0.01
SUSPENSION_DAMPING = 1.0
# Grip kept while a tyre slides (1.0: no extra loss once it breaks away).
SLIDING_GRIP = 1.0
# Downforce-to-weight balance speed: downforce matches the weight at this
# speed and grows with its square, so a lower value presses harder at speed.
DOWNFORCE_SPEED = 50

# Tuned mechanics: accel (m/s^2 in top gear), grip (front, rear friction angles
# in degrees), traction (rear traction multiplier) and brake (brake multiplier)
# per stem. MEASURED (also written by the tuner) holds what the game measured
# with them; it is kept apart so it never reaches the car files.
for _spec in VEHICLES:
    _spec.update(HANDLING[_spec["name"]])

PLAYER_VEHICLE = VEHICLES[0]
assert OPPONENTS[0][3] == PLAYER_VEHICLE["name"] + ".TXT", "opponent 0 must drive the player's car"
def vehicle_colours(spec):
    """Material name -> RGB for one vehicle: its photographs (on the body and,
    under a name of their own, on the headlamps), its glass and its rear lamps.
    Each car has its own copies, so per-car material changes (damage, wasting)
    stay on that car."""
    return {spec["name"] + part + ".MAT": 0xFFFFFF for part in ("", "LIT", "WINDOW", "TAIL")}


DAMAGE_UNITS = 12  # tCar_spec.damage_units; unit 2 (driver) has no image line

# Which systems an impact damages, per side of the collision box, in the car
# file order GetDamageProgram reads them: top, bottom, left, right, front, rear.
# Each side is a list of clauses (conditions, effects):
#   conditions  "always", or up to two "<axis><op><share>" tests joined by "&".
#               ApplyDamage measures the hit point as a share of the box:
#               x 0 at the left (-x) side, z 0 at the front (-z). Front and rear
#               hits only test x, side hits only z, bottom hits both (the
#               other axis is not a share there).
#   effects     up to four (system, weakness): the damage is the impact
#               strength times the weakness. Systems are gDamage_names.
# The front hits the engine, the rear the gearbox, the sides and roof the
# driver, and each corner its own wheel and brake (and the front ones the
# steering).
def _corner(side, extra=()):
    return [(side + "_wheel", 0.45), (side + "_brake", 0.4)] + list(extra)


DAMAGE_PROGRAMS = {
    "top": [("always", [("driver", 1.2)])],
    "bottom": [
        ("always", [("transmission", 0.25)]),
        ("z<0.3&x<0.3", _corner("lf", [("steering", 0.25)])),
        ("z<0.3&x>0.7", _corner("rf", [("steering", 0.25)])),
        ("z>0.7&x<0.3", _corner("lr")),
        ("z>0.7&x>0.7", _corner("rr")),
    ],
    "left": [
        ("z>0.3&z<0.7", [("driver", 0.9)]),
        ("z<0.3", _corner("lf", [("steering", 0.3)])),
        ("z>0.7", _corner("lr")),
    ],
    "right": [
        ("z>0.3&z<0.7", [("driver", 0.9)]),
        ("z<0.3", _corner("rf", [("steering", 0.3)])),
        ("z>0.7", _corner("rr")),
    ],
    "front": [
        ("always", [("engine", 0.9), ("transmission", 0.25)]),
        ("x<0.3", _corner("lf", [("steering", 0.45)])),
        ("x>0.7", _corner("rf", [("steering", 0.45)])),
    ],
    "rear": [
        ("always", [("transmission", 0.45)]),
        ("x<0.3", _corner("lr")),
        ("x>0.7", _corner("rr")),
    ],
}

# HUD message slots (LoadHeadups, loading.c), external then internal view:
# 15 slots each, stacked down the left side below the rev dial (hud.py,
# 128 px tall at the top left), left-justified, no dimmed box.
HEADUP_SLOTS = 15
HEADUP_TOP = 136

# Helmet colour per driver portrait (cycled).
PORTRAIT_COLOURS = [(64, 200, 120), (250, 150, 40), (200, 90, 220), (240, 220, 60), (80, 150, 250)]