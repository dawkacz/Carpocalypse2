"""Road-wheel actors and the grooves that steer and spin them.

The engine animates a car's wheels through actors it finds by name
(``gWheel_actor_names`` / ``gPivot_actor_names`` in loading.c):

- ``FLWHEEL.ACT`` ... ``RRWHEEL.ACT`` (plus ``IRLWHEEL.ACT`` /
  ``IRRWHEEL.ACT`` for a second rear axle) carry the tyre models. LoadCar
  recentres each wheel model on its bounding box and moves the actor there,
  so a "spin" groove about the x axis turns the tyre about its own hub.
- ``FLPIVOT.ACT`` / ``FRPIVOT.ACT`` are model-less parents of the steered
  wheels. LoadCar moves the pivot to its wheel's position, so a "rock"
  groove about the y axis swings the wheel about its kingpin.

Every frame MungeCarGraphics (car.c) writes the car's steering angle
(degrees) into each steering ref with ControlBoundFunkGroove, and adds the
wheel rotation (fractions of a turn) to each spin ref with
ControlBoundFunkGroovePlus. "controlled" grooves read those values:
a rock turns by ``max angle * value`` degrees, a spin by ``value * 360``.
Each ref binds one groove (AddFunkGrooveBinding keeps one pointer per
slot), so every wheel has its own ref number.

Without these actors and grooves the tyres were part of the body mesh and
neither turned with the steering nor rolled.

Suspension: each frame MungeCarGraphics also writes every corner's spring
travel (model units, wheel up = positive; the physics wheels' rest length
minus their current length) into that corner's suspension refs. A
"straight" path in "absolute" mode along y adds the value to its actor's
centre height, and a centre of 0,0,0 is the actor's own position when the
grooves are read, which LoadCar has already moved to the hub. So the
steered wheels' pivots and the unsteered wheels slide up and down with
their springs (``suspension_refs``).
"""
from vehicles import skinned
from vehicles.body_asset import body_wheel_meshes

# Actor-name prefix of each axle, front to back. The engine has names for
# one front and two rear axles (FL/FR, RL/RR, IRL/IRR).
AXLE_PREFIXES = ("F", "R", "IR")

# A steered wheel turns by ``ROCK_SCALE * steering angle`` degrees: the
# engine's steering angle is already the front wheels' angle.
ROCK_SCALE = 1


def wheel_layout(spec):
    """The visible road wheels of ``spec``, front axle first, left before right.

    Each entry is a dict: ``corner`` (``"FL"``, ``"RR"``, ``"IRL"`` ...),
    ``axle`` index and ``side`` of the Blender object, ``steer`` (the axle
    carries a steerable physics wheel in ``spec["wheels"]``) and ``driven``
    (the engine's driven/non-driven split: every unsteered axle is driven,
    which is how ``carfile.car_text`` marks the physics wheels).
    """
    axles = spec["axles"]
    if len(axles) > len(AXLE_PREFIXES):
        raise ValueError("%s has %d axles; the engine names wheels on at most %d"
                         % (spec["name"], len(axles), len(AXLE_PREFIXES)))
    steered_z = [z for _x, z, steer in spec["wheels"] if steer]
    layout = []
    for axle, z in enumerate(axles):
        steer = any(abs(z - sz) < 1e-6 for sz in steered_z)
        for side in ("L", "R"):
            layout.append(dict(corner=AXLE_PREFIXES[axle] + side, axle=axle, side=side,
                               steer=steer, driven=not steer))
    return layout


def wheel_model_name(corner):
    """Model and actor stem of a wheel (``"FLWHEEL"``).

    LinkCrushModel pairs an actor with the car's model whose identifier
    matches the actor's up to the extension, so the model must be named
    exactly like ``gWheel_actor_names`` without ``.ACT``.
    """
    return corner + "WHEEL"


def vehicle_wheels(spec):
    """``{model name: brfile.Mesh}`` of ``spec``'s wheel models (``FLWHEEL`` ...)."""
    meshes = skinned.wheel_meshes(spec) if "skin" in spec else body_wheel_meshes(spec)
    out = {}
    for w in wheel_layout(spec):
        key = (w["axle"], w["side"])
        if key not in meshes:
            raise ValueError("%s: the Blender body has no wheel_%d%s object" % (spec["name"], w["axle"], w["side"]))
        out[wheel_model_name(w["corner"])] = meshes[key]
    return out


def wheel_actors(spec):
    """Actor dicts (``brfile.actor_chunks`` arguments) for the car's wheels.

    A steered wheel hangs off its ``<corner>PIVOT.ACT`` (no model; LoadCar
    moves it to the wheel); an unsteered wheel is a direct child of the body
    actor. Every one has an identity matrix transform (see below).
    """
    actors = []
    for w in wheel_layout(spec):
        name = wheel_model_name(w["corner"])
        # An explicit (identity) matrix transform, not none: an actor
        # loaded without a TRANSFORM chunk is BR_TRANSFORM_IDENTITY, and the
        # renderer ignores t.t.mat for those. LoadCar's recentring and the
        # rock/spin grooves all write the matrix, so without this the
        # wheels sat unturned at the car's origin, hidden inside the body.
        wheel = dict(name=name + ".ACT", model=name, translation=(0.0, 0.0, 0.0))
        if w["steer"]:
            actors.append(dict(name=w["corner"] + "PIVOT.ACT", translation=(0.0, 0.0, 0.0), children=[wheel]))
        else:
            actors.append(wheel)
    return actors


def wheel_refs(spec):
    """Groove ref numbers for the car file.

    Returns ``(steering, driven_spin, non_driven_spin)``: ``steering`` lists
    one ref per steered wheel; both spin lists have exactly four entries
    (the file format's fixed count), ``-1`` where there is no wheel. Refs
    are numbered from 0 in ``wheel_layout`` order, steering refs first.
    """
    layout = wheel_layout(spec)
    steering = list(range(sum(1 for w in layout if w["steer"])))
    ref = len(steering)
    driven, non_driven = [], []
    for w in layout:
        (driven if w["driven"] else non_driven).append(ref)
        ref += 1
    if len(driven) > 4 or len(non_driven) > 4:
        raise ValueError("%s: the car file has four spin refs per kind" % spec["name"])
    pad = lambda refs: refs + [-1] * (4 - len(refs))
    return steering, pad(driven), pad(non_driven)


def suspension_corners(spec):
    """``{corner: engine corner}`` of the wheels whose actor follows its
    spring: ``"lf"``, ``"rf"``, ``"lr"`` or ``"rr"``. An end of the car with
    one axle moves it; an end with two (the lorry's rear) stays fixed: the
    car file gives each rear corner one usable ref (its second slot is driven
    with the sign flipped, for parts that move the other way) and a ref
    binds one groove."""
    layout = wheel_layout(spec)
    out = {}
    for steer, end in ((True, "f"), (False, "r")):
        axles = {w["axle"] for w in layout if w["steer"] == steer}
        if len(axles) != 1:
            continue
        for w in layout:
            if w["steer"] == steer:
                out[w["corner"]] = w["side"].lower() + end
    return out


def suspension_refs(spec):
    """``{"lf": [...4 refs], "rf": [...4], "lr": [...2], "rr": [...2]}`` for
    the car file's suspension lines. Each moving corner's ref sits in slot 0
    (driven with the travel as it is; odd slots get it negated); refs follow
    the spin refs (``wheel_refs``) so every groove keeps its own number."""
    layout = wheel_layout(spec)
    ref = sum(1 for w in layout if w["steer"]) + len(layout)
    corners = suspension_corners(spec)
    out = {"lf": [-1] * 4, "rf": [-1] * 4, "lr": [-1] * 2, "rr": [-1] * 2}
    for w in layout:
        if w["corner"] in corners:
            out[corners[w["corner"]]][0] = ref
            ref += 1
    return out


def _spin_refs_by_corner(spec):
    """``{corner: spin ref}``, the same numbering as ``wheel_refs``."""
    layout = wheel_layout(spec)
    first = sum(1 for w in layout if w["steer"])
    return {w["corner"]: first + i for i, w in enumerate(layout)}


def groove_text(spec):
    """Lines between ``START OF GROOVE`` and ``END OF GROOVE`` (exclusive).

    One rock groove per steering pivot (y axis, controlled by its steering
    ref) and one spin groove per wheel (x axis, controlled by its spin ref),
    separated by ``NEXT GROOVE``, in the field order AddGroovidelics
    (world.c) reads: actor, lollipop mode, nature, path type, object type,
    object mode, ref, centre (0,0,0: the actor's own position), axis and,
    for a rock, the angle scale. "no path" and "not a lollipop" are not
    command names, so the reader maps them to none. The actors that follow
    the suspension (``suspension_corners``) have a "straight" path instead:
    "absolute" mode, centre 0,0,0 (the hub), their suspension ref and the y
    direction, before their rock or spin.
    """
    entries = []
    steer_ref = 0
    spin_refs = _spin_refs_by_corner(spec)
    corners = suspension_corners(spec)
    sus = suspension_refs(spec)

    def path(w):
        if w["corner"] not in corners:
            return ["no path"]
        return ["straight", "absolute", "0,0,0", str(sus[corners[w["corner"]]][0]), "0,1,0"]

    for w in wheel_layout(spec):
        if w["steer"]:
            entries.append([w["corner"] + "PIVOT.ACT", "not a lollipop", "constant"] + path(w) + [
                "rock", "controlled", str(steer_ref), "0,0,0", "y", str(ROCK_SCALE),
            ])
            steer_ref += 1
    for w in wheel_layout(spec):
        # A steered wheel rides on its pivot's path, so it has none itself.
        own_path = ["no path"] if w["steer"] else path(w)
        entries.append([wheel_model_name(w["corner"]) + ".ACT", "not a lollipop", "constant"] + own_path + [
            "spin", "controlled", str(spin_refs[w["corner"]]), "0,0,0", "x",
        ])
    lines = []
    for i, entry in enumerate(entries):
        if i:
            lines.append("NEXT GROOVE")
        lines += entry
    return lines
