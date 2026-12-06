"""Car mechanics/cockpit text files and DATA/CARS writer."""
import brfile
import hud
import sounds

from datatree import v
from vehicles.crush import crush_text
from vehicles.lorry_cargo import nest_lorry_cargo_actors
from vehicles.mesh import vehicle_mesh
from vehicles.parts import vehicle_parts
from vehicles.wheels import groove_text, vehicle_wheels, wheel_actors, wheel_refs
from vehicles.specs import (
    DAMAGE_UNITS,
    GRAF_DIRS,
    HEADUP_SLOTS,
    HEADUP_TOP,
    BRAKE_RAMP,
    VEHICLE_SCALE,
    VEHICLES,
    game_spec,
    vehicle_colours,
)

def car_text(spec, body_spec=None):
    """Lines of CARS/<car>/<car>.TXT, the resolution-independent car file, in
    LoadCar's (loading.c) read order. VERSION 1 adds the crush (.WAM) file
    line after the levels of detail (crush_text). The steering and wheel-spin
    groove refs and the GROOVE section animate the wheel actors
    (``vehicles.wheels``). Other optional lists (damage clauses, suspension
    refs, funk, bounding sub-parts) are empty or -1 (no ref). Sizes, wheels
    and handling come from the VEHICLES entry ``spec`` (design units); every
    length is written in game units (``specs.game_spec``).

    ``body_spec`` is the stem whose body and wheel actors the file is loaded
    with (default ``spec``). The steering and spin refs and the GROOVE
    section name those actors, so they follow ``body_spec``; everything else
    follows ``spec``. The handling tuner puts each stem's mechanics on the
    test car's body, and a lorry's grooves there named IRLWHEEL.ACT /
    IRRWHEEL.ACT, actors the test car does not have: AddGroovidelics then
    crashed in BrModelAdd while loading the car."""
    name = spec["name"] + ".TXT"
    game = game_spec(spec)
    (x0, y0, z0), (x1, y1, z1) = game["min"], game["max"]
    # Wheel actors and their steer/spin grooves (vehicles/wheels.py).
    body_spec = body_spec or spec
    steering, driven_spin, non_driven_spin = wheel_refs(body_spec)
    lines = [
        "VERSION 1",
        name,
        v(1.0, "softness factor"),
        "START OF DRIVABLE STUFF",
        v("0,%.3f,%.3f" % (y1 * 0.6, z0 * 0.2), "driver's head offset"),
        v("60,60", "head turn angles left, right"),
        v("0,%.3f,0,40" % (y1 * 0.65), "mirror camera offset, viewing angle"),
        v("none,none,none,none", "pratcam border images"),
        "END OF DRIVABLE STUFF",
        v("%d,%d,%d" % (sounds.ENGINE_NORMAL, sounds.ENGINE_ENCLOSED, sounds.ENGINE_UNDERWATER),
          "engine noise: normal, enclosed, underwater"),
        v("stealworthy", "can be stolen"),
    ]
    for side in ("top", "bottom", "left", "right", "front", "rear"):
        lines.append(v(0, "damage clauses for %s impacts" % side))
    lines += [
        v("none,none,none", "grid images: opponent, frank, annie"),
        v(0, "extra levels of detail"),
        v(spec["name"] + ".WAM", "crush data file"),
        v("none", "reflective screen material"),
        v(len(steering), "number of steerable wheels"),
    ]
    lines += [v(ref, "steering groove ref") for ref in steering]
    lines += [
        v("-1,-1,-1,-1", "left-front suspension refs"),
        v("-1,-1,-1,-1", "right-front suspension refs"),
        v("-1,-1", "left-rear suspension refs"),
        v("-1,-1", "right-rear suspension refs"),
        v(",".join(map(str, driven_spin)), "driven wheel spin refs"),
        v(",".join(map(str, non_driven_spin)), "non-driven wheel spin refs"),
        v(2 * game["radius"], "driven wheel diameter"),
        v(2 * game["radius"], "non-driven wheel diameter"),
        "START OF FUNK",
        "END OF FUNK",
        "START OF GROOVE",
    ]
    lines += groove_text(body_spec)
    lines += [
        "END OF GROOVE",
        "START OF MECHANICS STUFF",
        v(game["turn"], "minimum turning circle"),
        # ReadMechanics scales both by 12 * mass: full brakes start at
        # brake * 1.2 g of demand and ramp up by the strength per second to
        # (brake + strength) * 1.2 g (CalcEngineForce). The tuned brake sets
        # the stop (autotune_handling.py, brake_g target); the ramp adds half
        # of it again so a held pedal bites harder without locking at once.
        v(spec["brake"], "brake multiplier"),
        v(round(spec["brake"] * BRAKE_RAMP, 4), "braking strength multiplier"),
        v(4, "number of gears"),
        v(spec["speed"], "speed at red line in top gear"),
        v(spec["accel"], "acceleration in top gear"),
        v("part", "root part: type"),
        v("root", "root part: identifier"),
        v(spec["name"] + ".ACT", "root part: actor"),
        v("none", "joint type"),
        v("0,0,0", "centre of mass"),
        v(spec["mass"], "mass"),
        v("%s,%s,%s" % (x1 - x0, y1 - y0, z1 - z0), "angular momentum proportions"),
        v(100, "downforce-to-weight balance speed"),
        v(4, "number of wheels"),
    ]
    front_grip, rear_grip = spec["grip"]
    for i, (x, z, steer) in enumerate(game["wheels"]):
        # ReadMechanics keeps one value per axle: the steered (front) wheels'
        # first friction angle, the driven (rear) wheels' pair (blended by
        # sideways slip speed) and the rear traction multiplier, which divides
        # the longitudinal demand so it only adds drive and brake grip.
        grip = front_grip if steer else rear_grip
        lines += [
            v(0, "wheel %d: type" % i),
            v("wheel%d" % i, "identifier"),
            v("none", "actor"),
            v("%s,0,%s" % (x, z), "position"),
            v(steer, "steerable"),
            v(1 - steer, "driven"),
            v(0.05, "suspension give"),
            v(0.05, "damping"),
            v(0.75, "friction reduction when slipping"),
            v("%s,%s" % (grip, grip), "friction angles"),
            v(spec["traction"], "traction multiplier"),
            v(0.05, "rolling resistance"),
        ]
    lines += [
        v(1, "number of bounding shapes"),
        # A polyhedron, not a "box": InitPhysModCrushData only accepts wheels
        # that lie inside a polyhedron shape.
        "polyhedron",
        v(8, "number of points"),
    ]
    lines += [v("%s,%s,%s" % (x, y, z), "corner") for x in (x0, x1) for y in (y0, y1) for z in (z0, z1)]
    lines += [
        v(0, "number of sub-parts"),
        "END OF MECHANICS STUFF",
        v(1, "number of shrapnel materials"),
        "160,160,160",
    ]
    lines += [v(0, "fire vertex %d" % i) for i in range(12)]
    lines.append("END")
    return lines


def car_screen_text():
    """Lines of CARS/<car>/<mode>/<car>.TXT, the resolution-dependent cockpit
    file LoadCar reads for the player's car: three cockpit views (image,
    render rectangle), digital speedo, analogue tacho, gear display (each with an
    ignored internal-view line), no hands frames, mirror and pratcam
    rectangles, the damage diagram (one line per damage unit except the
    driver, flash periods in Hz and an image), its offsets and no dimmed
    areas. Images are loaded by name from <mode>/PIXELMAP."""
    lines = []
    for view in ("forward", "left", "right"):
        lines += [v("none", "cockpit %s image" % view), v("0,0,640,480", "render rectangle")]
    # The hardware HUD paints the speedo digits and the gear into the rev
    # dial texture (DoInstruments), so these positions are rev-dial pixels.
    speedo = "d,%d,%d,SPEEDO.PIX,%d" % (hud.SPEEDO_X, hud.SPEEDO_Y, hud.SPEEDO_PITCH)
    gears = "%d,%d,GEARS.PIX" % (hud.GEAR_X, hud.GEAR_Y)
    lines += [
        v(speedo, "speedo: digital, x, y, image, x-pitch"),
        v(speedo, "speedo (internal, ignored)"),
        # The tacho must be analogue: the digital branch of DoInstruments
        # indexes gRevs with revs / 11 unclamped and runs off the array. The
        # analogue branch just picks one of the rev dial frames.
        v("a,560,400,TACHO.PIX,20,20,4,18,225,-45,1", "tacho: analogue, x, y, image, centre, radii, angles, needle colour"),
        v("a,560,400,TACHO.PIX,20,20,4,18,225,-45,1", "tacho (internal, ignored)"),
        v(gears, "gear display x, y, image"),
        v(gears, "gear display (internal, ignored)"),
        v(0, "number of hands frames"),
        v("480,8,632,64", "mirror rectangle"),
        v("8,380,104,472", "pratcam rectangle"),
    ]
    # Damage lights sit on the car outline in greytop5.tif (DoDamageScreen
    # paints them into the damage texture).
    for i in range(DAMAGE_UNITS):
        if i == 2:
            continue
        lines.append(v("%d,%d,2,3,4,6,8,DAMAGE.PIX" % hud.DAMAGE_UNIT_POS[i],
                       "damage unit %d: x, y, flash rates, image" % i))
    lines += [
        v("0,0,0,0,none", "damage diagram offset, background offset, background"),
        v(0, "number of dimmed areas"),
    ]
    return lines


def car_actor_children(spec, meshes):
    """Child model actors of the car, in ``meshes`` key order.

    Every part is a direct child of the body actor, except a lorry's barn
    doors, which hang off the cargo actor so they leave when the box does,
    and the steered wheels, which hang off their steering pivots
    (``vehicles.wheels.wheel_actors``).
    The body key (``spec["name"]``) is the root and is not included.
    ``meshes`` is the dict ``gen_car`` writes into the model file.
    """
    n = spec["name"]
    wheels = set(vehicle_wheels(spec))
    children = [dict(name=k, model=k) for k in meshes if k != n and k not in wheels]
    if spec["kind"] == "lorry":
        children = nest_lorry_cargo_actors(n, children)
    # Wheel actors carry the engine's fixed names (FLWHEEL.ACT, FLPIVOT.ACT ...).
    return children + wheel_actors(spec)


def gen_car(t):
    """DATA/CARS/<name>/ for every vehicle in VEHICLES (the player's car and
    the cars the opponents in OPPONENTS drive), plus the cockpit images and
    HEADUP.TXT that LoadCar (loading.c) reads for the player's car.

    Every model is built in design units and written ``VEHICLE_SCALE``
    times bigger (``specs.game_spec``), so the scale is in the DATA and the
    engine loads it like any car. Each model <name> (vehicle_mesh) has its
    materials in <name>.MAT. Its
    actor <name>.ACT is a model actor with the same identifier, which is how
    LinkCrushModel attaches the model as detail level 0 ("main car model").
    The model keeps its vertices (KEEP_ORIGINAL) because crush damage
    deforms them at run time. Car, pickup and off-road actors also parent
    the flap panels (bonnet, doors, trunk or tailgate). A lorry's barn doors
    hang off the cargo actor (``nest_lorry_cargo_actors``); the cab stays
    the body mesh."""
    for spec in VEHICLES:
        n = spec["name"]
        d = "CARS/" + n
        # Built in design units, written VEHICLE_SCALE times bigger about the
        # actor origin (on the ground), like the car file's box and wheels.
        meshes = {k: m.scaled(VEHICLE_SCALE) for k, m in
                  {n: vehicle_mesh(spec), **vehicle_parts(spec), **vehicle_wheels(spec)}.items()}
        game = game_spec(spec)
        # The visible model must stay inside the collision box (1 cm of design
        # slack for the headlight faces) and never below y = 0, where the car
        # would spawn stuck.
        slack = 0.01 * VEHICLE_SCALE + 1e-6  # + rounding in game_spec
        for mesh in meshes.values():
            for p in mesh.vertices:
                assert all(game["min"][k] - slack <= p[k] <= game["max"][k] + slack for k in range(3)) and p[1] >= 0, (n, p)
        t.binary("%s/%s.DAT" % (d, n), brfile.file_info(brfile.FILE_TYPE_MODEL)
                 + b"".join(m.chunks(k, flags=brfile.BR_MODF_KEEP_ORIGINAL) for k, m in meshes.items()))
        t.binary("%s/%s.MAT" % (d, n), brfile.material_file(
            [dict(name=k, colour=c, flags=brfile.BR_MATF_LIGHT, ka=0.7, kd=0.5) for k, c in vehicle_colours(spec).items()]))
        # Each part is a model actor named like its model: LinkCrushModel
        # pairs them by identifier, LinkCarCrushData pairs them with the
        # .WAM entry of the same name.
        t.binary("%s/%s.ACT" % (d, n), brfile.actor_file(dict(
            name=n, model=n, children=car_actor_children(spec, meshes))))
        t.text("%s/%s.WAM" % (d, n), crush_text(spec))
        t.text("%s/%s.TXT" % (d, n), car_text(spec))
        for g in GRAF_DIRS:
            t.text("%s/%s/%s.TXT" % (d, g, n), car_screen_text())
    for g in GRAF_DIRS:
        headups = [v(HEADUP_SLOTS, "number of headups (external)")]
        headups += [v("1,8,%d,1,l,-1" % (HEADUP_TOP + 14 * i), "slot %d" % i) for i in range(HEADUP_SLOTS)]
        headups.append(v(HEADUP_SLOTS, "number of headups (internal)"))
        headups += [v("1,8,%d,1,l,-1" % (HEADUP_TOP + 14 * i), "slot %d" % i) for i in range(HEADUP_SLOTS)]
        t.text("%s/HEADUP.TXT" % g, headups)
        pix = "%s/PIXELMAP" % g
        # Painted into the RGBA_4444 rev dial and damage textures byte for
        # byte, so they are RGBA_4444 too. TACHO is loaded but not drawn by
        # the hardware HUD's analogue tacho.
        for name, (w, h, px) in (("SPEEDO", hud.speedo_image()), ("GEARS", hud.gears_image()),
                                 ("DAMAGE", hud.damage_lights())):
            t.image(pix, name, w, h, rgb=px, argb4444=True)
        t.image(pix, "TACHO", 40, 40, fill="dark_grey")
