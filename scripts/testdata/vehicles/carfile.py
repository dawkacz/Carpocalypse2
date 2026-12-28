"""Car mechanics/cockpit text files and DATA/CARS writer."""
import functools

import brfile
import hud
import sounds

from datatree import v
from vehicles.crush import crush_text
from vehicles.skinned import nest_barn_doors, vehicle_mesh, vehicle_parts
from vehicles.wheels import groove_text, suspension_refs, vehicle_wheels, wheel_actors, wheel_refs
from vehicles.specs import (
    DAMAGE_UNITS,
    GRAF_DIRS,
    BRAKE_RAMP,
    CENTRE_OF_MASS_HEIGHT,
    DAMAGE_PROGRAMS,
    DOWNFORCE_SPEED,
    RIDE_CLEARANCE,
    SLIDING_GRIP,
    SUSPENSION_DAMPING,
    SUSPENSION_GIVE,
    VEHICLE_SCALE,
    VEHICLES,
    game_spec,
)
from vehicles.images import (
    COCKPIT_RENDER,
    COCKPIT_VIEWS,
    grid_image_line,
    reflective_material_name,
    write_car_view_pixelmaps,
    write_cockpit_pixelmaps,
)
from vehicles.lod import lod_and_shell_meshes, lod_car_text_lines
from vehicles.textures import funk_lines, vehicle_paint_materials, write_vehicle_pixelmaps

def damage_text():
    """Lines of the six damage programs (``specs.DAMAGE_PROGRAMS``) in
    GetDamageProgram's format: per side a clause count, then per clause its
    condition line, its effect count and one "system,weakness" line each.

    Every condition line ends in "// condition". GetDamageProgram splits it
    on tabs, spaces, commas, "/" and "&" and reads up to two tests, stopping
    at the first word not starting with x, y or z. After a single test there
    is no word left and it dereferences the NULL from strtok (the game
    crashed loading such a car); "condition" is that stopping word. A comment
    word starting with x, y or z would read as another test, so the comment
    is fixed."""
    lines = []
    for side in ("top", "bottom", "left", "right", "front", "rear"):
        clauses = DAMAGE_PROGRAMS[side]
        lines.append(v(len(clauses), "damage clauses for %s impacts" % side))
        for condition, effects in clauses:
            lines.append(v(condition, "condition"))
            lines.append(v(len(effects), "systems"))
            lines += ["%s,%s" % (system, weakness) for system, weakness in effects]
    return lines


# Where a car smokes and burns when a part of it is damaged, for each of the game's twelve damage units (tDamage_type):
# across (-1 left .. 1 right) and along (0 nose .. 1 tail) the body.
FIRE_POINTS = (
    ("engine", (0.0, 0.14)), ("transmission", (0.0, 0.88)), ("driver", (-0.4, 0.45)), ("steering", (-0.45, 0.16)),
    ("left front brake", (-0.8, 0.18)), ("right front brake", (0.8, 0.18)),
    ("left rear brake", (-0.8, 0.82)), ("right rear brake", (0.8, 0.82)),
    ("left front wheel", (-0.7, 0.10)), ("right front wheel", (0.7, 0.10)),
    ("left rear wheel", (-0.7, 0.90)), ("right rear wheel", (0.7, 0.90)),
)


@functools.lru_cache(maxsize=None)
def _fire_vertices(name):
    points = vehicle_mesh(next(s for s in VEHICLES if s["name"] == name)).vertices
    (x0, x1), (z0, z1) = ((min(p[k] for p in points), max(p[k] for p in points)) for k in (0, 2))
    reach = 0.12 * (x1 - x0)
    # The upper side of the body: no vertex is higher near it.
    top = [i for i, (x, y, z) in enumerate(points)
           if i and not any(q[1] > y + 0.15 * reach and abs(q[0] - x) < reach and abs(q[2] - z) < reach for q in points)]
    out = []
    for _, (across, along) in FIRE_POINTS:
        x, z = (x0 + x1) / 2 + across * (x1 - x0) / 2, z0 + along * (z1 - z0)
        out.append(min(top, key=lambda i: (points[i][0] - x) ** 2 + (points[i][2] - z) ** 2))
    return tuple(out)


def fire_vertices(spec):
    """The vertices of the body model at FIRE_POINTS, each on the upper side: LoadCar (loading.c) takes any twelve
    vertices of the body when the file has only zeros, and flames inside the bodywork or under the floor are not seen."""
    return _fire_vertices(spec["name"])


def car_text(spec, body_spec=None):
    """Lines of CARS/<car>/<car>.TXT, the resolution-independent car file, in
    LoadCar's (loading.c) read order. VERSION 1 adds the crush (.WAM) file
    line after the levels of detail (crush_text). The steering and wheel-spin
    groove refs and the GROOVE section animate the wheel actors
    (``vehicles.wheels``); the damage clauses come from ``damage_text``.
    The suspension refs slide the wheel actors with their springs
    (``vehicles.wheels.suspension_refs``). The FUNK section animates the
    TAIL lamp material between off / brake / reverse / both frames
    (``vehicles.textures.funk_lines``). Bounding sub-parts stay empty.
    Sizes, wheels and handling come from the VEHICLES entry ``spec``
    (design units); every length is written in game units
    (``specs.game_spec``). The collision box's bottom, the wheel mounts,
    the centre of mass and the suspension follow the ride layout in
    ``specs`` (``RIDE_CLEARANCE`` and on), not the design box, which
    starts at the ground.

    ``body_spec`` is the stem whose body and wheel actors the file is loaded
    with (default ``spec``). The steering and spin refs and the GROOVE
    section name those actors, so they follow ``body_spec``; everything else
    follows ``spec``. The handling tuner puts each stem's mechanics on the
    test car's body, and a lorry's grooves there named IRLWHEEL.ACT /
    IRRWHEEL.ACT, actors the test car does not have: AddGroovidelics then
    crashed in BrModelAdd while loading the car."""
    name = spec["name"] + ".TXT"
    game = game_spec(spec)
    (x0, _, z0), (x1, y1, z1) = game["min"], game["max"]
    # The ride height is the box bottom + 0.01 (ReadMechanics): lift it off
    # the ground so the car rides on its springs, not on its floor.
    front_radius = game.get("front_radius", game["radius"])
    y0 = round(RIDE_CLEARANCE * min(front_radius, game["radius"]), 4)
    # Wheel mounts at the axle: InitPhysModCrushData drops wheels that lie
    # outside the polyhedron, and the axle sits above the lifted bottom.
    # Wheel actors and their steer/spin grooves (vehicles/wheels.py).
    body_spec = body_spec or spec
    steering, driven_spin, non_driven_spin = wheel_refs(body_spec)
    sus = suspension_refs(body_spec)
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
    lines += damage_text()
    lines += [
        v(grid_image_line(spec), "grid images: opponent, frank, annie"),
    ]
    lines += lod_car_text_lines(spec)
    lines += [
        v(spec["name"] + ".WAM", "crush data file"),
        v(reflective_material_name(spec), "reflective screen material"),
        v(len(steering), "number of steerable wheels"),
    ]
    lines += [v(ref, "steering groove ref") for ref in steering]
    lines += [
        v(",".join(map(str, sus["lf"])), "left-front suspension refs"),
        v(",".join(map(str, sus["rf"])), "right-front suspension refs"),
        v(",".join(map(str, sus["lr"])), "left-rear suspension refs"),
        v(",".join(map(str, sus["rr"])), "right-rear suspension refs"),
        v(",".join(map(str, driven_spin)), "driven wheel spin refs"),
        v(",".join(map(str, non_driven_spin)), "non-driven wheel spin refs"),
        v(2 * game["radius"], "driven wheel diameter"),
        v(2 * front_radius, "non-driven wheel diameter"),
        "START OF FUNK",
    ]
    lines += funk_lines(spec)
    lines += [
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
        v("0,%s,0" % round(CENTRE_OF_MASS_HEIGHT * y1, 4), "centre of mass"),
        v(spec["mass"], "mass"),
        v("%s,%s,%s" % tuple(round(d, 6) for d in (x1 - x0, y1 - y0, z1 - z0)), "angular momentum proportions"),
        v(DOWNFORCE_SPEED, "downforce-to-weight balance speed"),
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
            v("%s,%s,%s" % (x, front_radius if steer else game["radius"], z), "position"),
            v(steer, "steerable"),
            v(1 - steer, "driven"),
            v(SUSPENSION_GIVE, "suspension give"),
            v(SUSPENSION_DAMPING, "damping"),
            v(SLIDING_GRIP, "friction reduction when slipping"),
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
    lines += [v(i, "smokes and burns here: %s" % name) for (name, _), i in zip(FIRE_POINTS, fire_vertices(body_spec))]
    bumper, cockpit = camera_positions(spec)
    lines += [
        # LoadCar's keyword loop: without this block the car-mounted camera
        # (PositionCarMountedCamera) sits at the car's origin, on the ground.
        "CAMERA_POSITIONS",
        v("%s,%s,%s" % bumper, "bumper position"),
        v("%s,%s,%s" % cockpit, "cockpit position"),
        "END",
    ]
    return lines


def camera_positions(spec):
    """(bumper, cockpit) car-mounted camera offsets in game model units, in
    the car's frame (facing -z). The cockpit camera is the driver's eye in
    the glass cabin (``spec["cabin"]``): on the centre line, 60% up the
    cabin and a little behind its middle. The bumper camera keeps that
    height and moves to just inside the nose, so it looks over the bonnet;
    PositionCarMountedCamera slides between the two."""
    (cx0, cy0, cz0), (cx1, cy1, cz1) = spec["cabin"]
    z_front, z_rear = spec["min"][2], spec["max"][2]
    eye_y = cy0 + 0.6 * (cy1 - cy0)
    cockpit = (0, eye_y, cz0 + 0.45 * (cz1 - cz0))
    bumper = (0, eye_y, z_front + 0.06 * (z_rear - z_front))
    return tuple(tuple(round(VEHICLE_SCALE * c, 4) for c in p) for p in (bumper, cockpit))


def car_screen_text():
    """Lines of CARS/<car>/<mode>/<car>.TXT, the resolution-dependent cockpit
    file LoadCar reads for the player's car: three cockpit views (image,
    render rectangle), digital speedo, analogue tacho, gear display (each with an
    ignored internal-view line), no hands frames, mirror and pratcam
    rectangles, the damage diagram (one line per damage unit except the
    driver, flash periods in Hz and an image), its offsets and no dimmed
    areas. Cockpit overlays are the shared ``COCKPIT_*`` maps in
    <mode>/PIXELMAP (#88); other HUD images load from the same tree."""
    lines = []
    # Scale the authored hole up to the 640x480 render-rect space the file uses.
    l, t, r, b = COCKPIT_RENDER
    sx, sy = 640 / 320.0, 480 / 200.0
    rect = "%d,%d,%d,%d" % (int(l * sx), int(t * sy), int(r * sx), int(b * sy))
    for view, label in zip(COCKPIT_VIEWS, ("forward", "left", "right")):
        lines += [v(view, "cockpit %s image" % label), v(rect, "render rectangle")]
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
    # The parts of the car in greytop5.tif that show their damage
    # (DoDamageScreen paints them into the damage texture).
    for i in range(DAMAGE_UNITS):
        if i == 2:
            continue
        lines.append(v("%d,%d,2,3,4,6,8,%s.PIX" % hud.DAMAGE_DIAGRAM[i],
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
    children = nest_barn_doors(n, children)
    # Wheel actors carry the engine's fixed names (FLWHEEL.ACT, FLPIVOT.ACT ...).
    return children + wheel_actors(spec)


def headup_text():
    """Lines of HEADUP.TXT (LoadHeadups, loading.c): where each kind of text goes on the race screen
    (``hud.HEADUP_SLOTS``), from outside the car and then from inside. No slot dims its background."""
    lines = []
    for view in ("external", "internal"):
        lines.append(v(len(hud.HEADUP_SLOTS), "number of headups (%s)" % view))
        lines += [v("1,%d,%d,1,%s,-1" % slot, "slot %d" % i) for i, slot in enumerate(hud.HEADUP_SLOTS)]
    return lines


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
    deforms them at run time. The body actor also parents the parts that
    hinge or come off; a lorry's barn doors hang off the cargo actor
    (``nest_barn_doors``), and the cab stays the body mesh."""
    for spec in VEHICLES:
        n = spec["name"]
        d = "CARS/" + n
        # Built in design units, written VEHICLE_SCALE times bigger about the
        # actor origin (on the ground), like the car file's box and wheels.
        # LOD (``<name>.1``) and ``SHELL`` are extra models in the same DAT;
        # they are not actor children (LinkCrushModel / shell_model look them
        # up by identifier).
        part_meshes = {n: vehicle_mesh(spec), **vehicle_parts(spec), **vehicle_wheels(spec)}
        extra_meshes = lod_and_shell_meshes(spec)
        meshes = {k: m.scaled(VEHICLE_SCALE) for k, m in {**part_meshes, **extra_meshes}.items()}
        game = game_spec(spec)
        # The visible model must stay inside the collision box (with slack
        # for mirrors, lamps and aerials) and never below y = 0, where the car
        # would spawn stuck.
        slack = 0.035 * VEHICLE_SCALE + 1e-6  # + rounding in game_spec
        for mesh in meshes.values():
            for p in mesh.vertices:
                assert all(game["min"][k] - slack <= p[k] <= game["max"][k] + slack for k in range(3)) and p[1] >= 0, (n, p)
        t.binary("%s/%s.DAT" % (d, n), brfile.file_info(brfile.FILE_TYPE_MODEL)
                 + b"".join(m.chunks(k, flags=brfile.BR_MODF_KEEP_ORIGINAL) for k, m in meshes.items()))
        # BODY materials carry a paint colour_map; LoadCar resolves it after
        # write_vehicle_pixelmaps drops the PIX under this car directory.
        t.binary("%s/%s.MAT" % (d, n), brfile.material_file(vehicle_paint_materials(spec)))
        write_vehicle_pixelmaps(t, spec)
        write_car_view_pixelmaps(t, spec)
        # Each part is a model actor named like its model: LinkCrushModel
        # pairs them by identifier, LinkCarCrushData pairs them with the
        # .WAM entry of the same name. Only the part hierarchy becomes
        # children; LOD/SHELL stay as free models in the DAT.
        actor_meshes = {k: meshes[k] for k in part_meshes}
        t.binary("%s/%s.ACT" % (d, n), brfile.actor_file(dict(
            name=n, model=n, children=car_actor_children(spec, actor_meshes))))
        t.text("%s/%s.WAM" % (d, n), crush_text(spec))
        t.text("%s/%s.TXT" % (d, n), car_text(spec))
        for g in GRAF_DIRS:
            t.text("%s/%s/%s.TXT" % (d, g, n), car_screen_text())
    write_cockpit_pixelmaps(t)
    for g in GRAF_DIRS:
        t.text("%s/HEADUP.TXT" % g, headup_text())
        pix = "%s/PIXELMAP" % g
        # Painted into the RGBA_4444 rev dial and damage textures byte for
        # byte, so they are RGBA_4444 too. TACHO is loaded but not drawn by
        # the hardware HUD's analogue tacho.
        for name, (w, h, px) in hud.cockpit_images().items():
            t.image(pix, name, w, h, rgb=px, argb4444=True)
        t.image(pix, "TACHO", 40, 40, fill="dark_grey")
