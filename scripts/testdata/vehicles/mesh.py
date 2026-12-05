"""In-race vehicle body meshes.

Car, pickup and off-road stems keep an open cabin (seats, dash, floor) and an
engine bay in this mesh. The bonnet, trunk or tailgate and side doors are
separate flap actors (``flap_panels``); the body only carries small posts next
to each hinge vertex so the crush loader pins the flap to that edge. The lorry
cab stays on this mesh; its freight is a separate actor in ``lorry_cargo.py``.
"""
import brfile
import meshkit

from vehicles.specs import LIGHT_Y

# How far the lorry cab extends back from the nose (min z), in model units.
# The cargo actors in lorry_cargo.py start just behind this so the freight
# mesh does not intersect the cab that stays on the body crush entry.
LORRY_CAB_LENGTH = 0.25

def vehicle_cabin(spec):
    """(min, max) corners of the vehicle's glass cabin box, by kind."""
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    bx = spec["body_x"]
    return {
        "car": ((-0.1, 0.09, -0.08), (0.1, y1 - 0.015, 0.17)),
        "pickup": ((-0.11, 0.11, -0.17), (0.11, 0.21, 0.02)),
        "offroad": ((-0.12, 0.16, -0.1), (0.12, 0.255, z1 - 0.02)),
        "lorry": ((-bx + 0.01, 0.24, z0 + 0.01), (bx - 0.01, 0.34, z0 + 0.24)),
        # Loader cab: a glass box over the articulation joint.
        "loader": ((-0.085, 0.23, -0.09), (0.085, 0.385, 0.11)),
    }[spec["kind"]]


# Kinds without hinged bonnet / door / rear flap panels.
NO_FLAP_KINDS = ("lorry", "loader")


def flap_panels(spec):
    """Flap panels for car, pickup and off-road. Empty for a lorry or loader.

    Each dict is one child actor. ``suffix`` is appended to the lower-case
    car name (``doorl`` / ``doorr`` contain ``door``, which is how
    ``LoadCarCrushDataEntry`` sets ``is_door``). ``ease`` is a single word
    (the loader splits on spaces). Every flap is ``normal``: with
    ``crush_settings.txt`` that threshold sits above a full-speed wall hit
    (~0.26), so the hit swings the panel and leaves it on. Bumpers and glass
    are ``easy`` and come off on that same hit. ``hinge_edge`` is a
    ``meshkit.panel_box`` edge. ``extras`` are further boxes on the same mesh
    (the off-roader's spare); they are drawn
    after the hinged box so hinge indices stay in 0..7.

    The car faces -z. Doors hinge on the front outer edge. The bonnet hinges
    on the scuttle. A deck lid hinges on the cabin side of the lid; an
    upright hatch or off-road tailgate hinges along its top; a pickup
    tailgate hinges along its bottom.
    """
    if spec["kind"] in NO_FLAP_KINDS:
        return []
    n = spec["name"]
    body, dark = n + ".MAT", n + "TYRE.MAT"
    kind = spec["kind"]
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    bx = spec["body_x"]
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    hatch = spec.get("menu_style") == "hatchback"
    door_t = 0.013
    panels = []

    if kind == "car":
        bonnet_y = (0.078, 0.098)
    elif kind == "pickup":
        bonnet_y = (cy0 - 0.018, cy0 + 0.006)
    else:
        bonnet_y = (cy0 - 0.022, cy0 + 0.004)
    panels.append(dict(
        suffix="bonnet", ease="normal", hinge_edge="x+z", material=body, extras=(),
        mn=(-bx + 0.012, bonnet_y[0], z0 + (0.028 if kind == "offroad" else 0.022)),
        mx=(bx - 0.012, bonnet_y[1], cz0 - 0.006),
    ))

    y0d, y1d = cy0 + 0.004, cy1 - 0.004
    z0d, z1d = cz0 + 0.01, cz1 - 0.01
    panels.append(dict(
        suffix="doorl", ease="normal", hinge_edge="-x", material=body, extras=(),
        mn=(cx0 - door_t, y0d, z0d), mx=(cx0 - 0.001, y1d, z1d),
    ))
    panels.append(dict(
        suffix="doorr", ease="normal", hinge_edge="+x", material=body, extras=(),
        mn=(cx1 + 0.001, y0d, z0d), mx=(cx1 + door_t, y1d, z1d),
    ))

    if kind == "pickup":
        panels.append(dict(
            suffix="tailgate", ease="normal", hinge_edge="x-y", material=body, extras=(),
            mn=(-bx + 0.004, 0.112, z1 - 0.016), mx=(bx - 0.004, 0.158, z1 - 0.002),
        ))
    elif kind == "offroad":
        top = min(y1 - 0.012, cy1 + 0.012)
        mn = (-bx + 0.01, cy0 + 0.012, z1 - 0.020)
        mx = (bx - 0.01, top, z1 - 0.006)
        panels.append(dict(
            suffix="tailgate", ease="normal", hinge_edge="x+y", material=body,
            mn=mn, mx=mx,
            # Spare sits on the tailgate, so it leaves with that actor.
            extras=[((-0.05, 0.11, mx[2] - 0.002), (0.05, 0.20, mx[2] + 0.008), dark)],
        ))
    elif hatch:
        panels.append(dict(
            suffix="trunk", ease="normal", hinge_edge="x+y", material=body, extras=(),
            mn=(-bx + 0.01, cy0 + 0.012, cz1 + 0.002),
            mx=(bx - 0.01, y1 - 0.008, cz1 + 0.014),
        ))
    else:
        panels.append(dict(
            suffix="trunk", ease="normal", hinge_edge="x-z", material=body, extras=(),
            mn=(-bx + 0.012, 0.078, cz1 + 0.01),
            mx=(bx - 0.012, 0.098, z1 - 0.014),
        ))
    for panel in panels:
        _require_box(panel["mn"], panel["mx"], spec, panel["suffix"])
        for mn, mx, _mat in panel["extras"]:
            _require_box(mn, mx, spec, panel["suffix"] + " extra")
    return panels


def flap_mesh_and_hinges(panel):
    """``(mesh, (hinge0, hinge1, hinge2))`` for one ``flap_panels`` entry.

    Hinge indices point at the first box. Extras are appended and do not
    change those indices.
    """
    mesh, hinges = meshkit.panel_box(panel["mn"], panel["mx"], panel["material"], panel["hinge_edge"])
    for mn, mx, mat in panel.get("extras", ()):
        mesh.box(mn, mx, mat)
    return mesh, hinges


def _require_box(mn, mx, spec, label):
    """Raise if a generated box is inside-out or outside the collision box.

    ``gen_car`` allows 1 cm of slack past ``spec["min"]`` / ``spec["max"]``
    and rejects any vertex below the ground (y = 0).
    """
    for k in range(3):
        if not (mn[k] < mx[k]):
            raise ValueError("%s box is inside-out on axis %d: %s %s" % (label, k, mn, mx))
        if mn[k] < spec["min"][k] - 0.01 or mx[k] > spec["max"][k] + 0.01:
            raise ValueError("%s sticks out of %s: %s %s" % (label, spec["name"], mn, mx))
    if mn[1] < 0:
        raise ValueError("%s is below the ground: %s" % (label, mn))


def _panel(spec, suffix):
    """The flap panel dict with this suffix (car / pickup / off-road only)."""
    for panel in flap_panels(spec):
        if panel["suffix"] == suffix:
            return panel
    raise KeyError((spec["name"], suffix))


def _step_inboard(x, y, z, dist=0.006):
    """A point ``dist`` model units from (x, y, z) toward the middle of the car."""
    dx, dy, dz = -x, 0.10 - y, -z
    length = (dx * dx + dy * dy + dz * dz) ** 0.5
    if length < 1e-8:
        return x, y, z
    scale = dist / length
    return x + dx * scale, y + dy * scale, z + dz * scale


def _add_hinge_posts(mesh, spec, material):
    """Body posts a few millimetres inboard of every flap hinge vertex.

    ``InitPhysCrushDataCB`` stores the nearest parent vertex to hinge0 (the
    pivot, after it may swap hinge0 with hinge1) and to hinge2 (the closed
    angle). A post that close keeps the panel on its own edge instead of on
    a wheel or a roof corner.
    """
    half = 0.0025
    for panel in flap_panels(spec):
        pmesh, hinges = meshkit.panel_box(panel["mn"], panel["mx"], panel["material"], panel["hinge_edge"])
        for index in hinges:
            x, y, z = _step_inboard(*pmesh.vertices[index])
            mesh.box((x - half, y - half, z - half), (x + half, y + half, z + half), material)


def _add_cabin_interior(mesh, spec, body, dark):
    """Seats, dash and a dark floor, inset so the door skins are not the cabin walls."""
    hub = spec["name"] + "HUB.MAT"
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    inset = 0.022
    # Just above the sill (the sill is built up to the door) so the floor does not z-fight it.
    mesh.box((cx0 + inset, cy0 + 0.004, cz0 + 0.028), (cx1 - inset, cy0 + 0.016, cz1 - 0.028), dark)
    seat_z0 = cz0 + (cz1 - cz0) * 0.38
    seat_z1 = cz0 + (cz1 - cz0) * 0.70
    back_top = min(cy0 + 0.055, cy1 - 0.02)
    cushion_top = min(cy0 + 0.038, back_top - 0.008)
    for side in (-1, 1):
        sx0 = side * 0.018 - 0.038
        sx1 = side * 0.018 + 0.022
        mesh.box((sx0, cy0 + 0.012, seat_z0), (sx1, cushion_top, seat_z1), body)
        mesh.box((sx0, cy0 + 0.012, seat_z1 - 0.016), (sx1, back_top, seat_z1), body)
    dash_top = min(cy0 + 0.042, cy1 - 0.02)
    mesh.box((cx0 + inset, cy0 + 0.016, cz0 + 0.016), (cx1 - inset, dash_top, cz0 + 0.05), hub)
    bulk_top = min(cy1 - 0.018, cy0 + 0.08)
    mesh.box((cx0 + inset, cy0, cz1 - 0.028), (cx1 - inset, bulk_top, cz1 - 0.014), dark)


def _add_pillars(mesh, spec, material):
    """A and C posts in the short gap the doors leave at each end of the cabin."""
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    t = 0.007
    for x0, x1 in ((cx0, cx0 + t), (cx1 - t, cx1)):
        mesh.box((x0, cy0, cz0), (x1, cy1, cz0 + t), material)
        mesh.box((x0, cy0, cz1 - t), (x1, cy1, cz1), material)


def _car_body(mesh, spec, body, dark):
    """Chassis with an open nose (engine) and an open cabin. Lids are actors."""
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    bx, r = spec["body_x"], spec["radius"]
    (cx0, _cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    bonnet = _panel(spec, "bonnet")
    rail_top = bonnet["mn"][1] - 0.004
    mesh.box((-bx, r * 0.6, z0), (-0.065, rail_top, cz0 - 0.01), body)
    mesh.box((0.065, r * 0.6, z0), (bx, rail_top, cz0 - 0.01), body)
    mesh.box((-bx, r * 0.6, z0), (bx, rail_top - 0.012, z0 + 0.018), body)
    mesh.box((-0.05, r * 0.85, z0 + 0.05), (0.05, rail_top - 0.008, bonnet["mx"][2] - 0.012), dark)
    # Cowl in the gap between the bonnet's trailing edge and the cabin.
    mesh.box((-bx, r * 0.6, bonnet["mx"][2]), (bx, bonnet["mx"][1] - 0.004, cz0), body)
    # Sill up to the door skins so the side of the car is not an open slot.
    sill = _panel(spec, "doorl")["mn"][1] - 0.002
    mesh.box((-bx, r * 0.6, cz0), (bx, sill, cz1), body)
    if spec.get("menu_style") == "hatchback":
        hatch = _panel(spec, "trunk")
        mesh.box((-bx, r * 0.6, cz1), (bx, hatch["mn"][1] - 0.002, z1), body)
    else:
        rear = _panel(spec, "trunk")
        mesh.box((-bx, r * 0.6, cz1), (-bx + 0.02, rail_top, z1), body)
        mesh.box((bx - 0.02, r * 0.6, cz1), (bx, rail_top, z1), body)
        mesh.box((-bx, r * 0.6, rear["mx"][2]), (bx, rail_top - 0.012, z1), body)
        mesh.box((-bx + 0.025, r * 0.9, cz1 + 0.016), (bx - 0.025, rail_top - 0.01, rear["mx"][2] - 0.008), dark)
    _add_cabin_interior(mesh, spec, body, dark)
    _add_pillars(mesh, spec, body)
    mesh.box((cx0 - 0.006, cy1, cz0 - 0.004), (cx1 + 0.006, y1, cz1), body)


def _pickup_body(mesh, spec, body, dark):
    """Cab shell and an open bed. The tailgate and cab doors are actors."""
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    bx = spec["body_x"]
    (cx0, _cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    bonnet = _panel(spec, "bonnet")
    rail_top = bonnet["mn"][1] - 0.004
    mesh.box((-bx, 0.035, z0), (-0.065, rail_top, cz0 - 0.008), body)
    mesh.box((0.065, 0.035, z0), (bx, rail_top, cz0 - 0.008), body)
    mesh.box((-bx, 0.035, z0), (bx, rail_top - 0.012, z0 + 0.02), body)
    mesh.box((-0.05, 0.045, z0 + 0.06), (0.05, rail_top - 0.008, bonnet["mx"][2] - 0.012), dark)
    mesh.box((-bx, 0.035, bonnet["mx"][2]), (bx, bonnet["mx"][1] - 0.004, cz0), body)
    sill = _panel(spec, "doorl")["mn"][1] - 0.002
    mesh.box((-bx, 0.035, cz0), (bx, sill, cz1), body)
    mesh.box((-bx, 0.035, cz1), (bx, 0.108, z1 - 0.018), body)
    for side in (-1, 1):
        mesh.box((side * bx - (0.015 if side > 0 else 0), 0.108, cz1 + 0.012),
                 (side * bx + (0.015 if side < 0 else 0), 0.158, z1 - 0.018), body)
    mesh.box((-bx, 0.108, cz1 + 0.008), (bx, 0.158, cz1 + 0.02), body)
    _add_cabin_interior(mesh, spec, body, dark)
    _add_pillars(mesh, spec, body)
    mesh.box((cx0 - 0.006, cy1, cz0 - 0.006), (cx1 + 0.006, y1, cz1 + 0.004), body)


def _offroad_body(mesh, spec, body, dark):
    """High tub, bull bar and roof bars. The spare rides on the tailgate actor."""
    (_, _, z0), (_, y1, _) = spec["min"], spec["max"]
    bx = spec["body_x"]
    (cx0, _cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    bonnet = _panel(spec, "bonnet")
    rail_top = bonnet["mn"][1] - 0.004
    mesh.box((-0.12, 0.03, z0), (0.12, 0.08, z0 + 0.012), dark)
    mesh.box((-bx, 0.05, z0 + 0.012), (-0.065, rail_top, cz0 - 0.008), body)
    mesh.box((0.065, 0.05, z0 + 0.012), (bx, rail_top, cz0 - 0.008), body)
    mesh.box((-0.05, 0.06, z0 + 0.05), (0.05, rail_top - 0.008, bonnet["mx"][2] - 0.012), dark)
    mesh.box((-bx, 0.05, bonnet["mx"][2]), (bx, bonnet["mx"][1] - 0.004, cz0), body)
    sill = _panel(spec, "doorl")["mn"][1] - 0.002
    tail = _panel(spec, "tailgate")
    # Tub and roof meet the tailgate so the rear of the cabin is not an open slot.
    mesh.box((-bx, 0.05, cz0), (bx, sill, tail["mn"][2]), body)
    _add_cabin_interior(mesh, spec, body, dark)
    _add_pillars(mesh, spec, body)
    mesh.box((cx0 - 0.006, cy1, cz0 - 0.006), (cx1 + 0.006, 0.275, tail["mn"][2]), body)
    for z in (-0.05, 0.2):
        mesh.box((-0.11, 0.275, z - 0.01), (0.11, y1, z + 0.01), dark)


def vehicle_mesh(spec):
    """The body actor's mesh for ``spec``.

    A stem with ``body_asset`` gets its Blender-authored body
    (``vehicles.body_asset.body_asset_mesh``, from ``assets/vehicles/``);
    any other stem gets the procedural boxes of ``procedural_vehicle_mesh``.
    Either way the flaps, bumpers, panes and lorry freight stay separate
    procedural actors (``vehicles/parts.py``).
    """
    if spec.get("body_asset"):
        from vehicles.body_asset import body_asset_mesh
        return body_asset_mesh(spec)
    return procedural_vehicle_mesh(spec)


def procedural_vehicle_mesh(spec):
    """The visible vehicle as one brfile.Mesh, roughly inside its collision
    box: a body shaped by its kind, two headlights at the front (-z) and an
    octagonal tyre with a hub at both ends of each axle, touching the ground
    (y = 0) and sticking out of the body sides. Lengths in model units.

    Car, pickup and off-road bodies leave the bonnet, the rear panel and the
    side doors to ``flap_panels`` and keep the cabin interior in this mesh.
    The lorry body is the cab, glass and chassis; the cargo box is not in it."""
    n = spec["name"]
    body, glass, dark = n + ".MAT", n + "GLASS.MAT", n + "TYRE.MAT"
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    bx, r = spec["body_x"], spec["radius"]
    mesh = brfile.Mesh()
    kind = spec["kind"]
    if kind == "car":
        _car_body(mesh, spec, body, dark)
    elif kind == "pickup":
        _pickup_body(mesh, spec, body, dark)
    elif kind == "offroad":
        _offroad_body(mesh, spec, body, dark)
    else:  # lorry
        # Dark chassis and a cab with a windscreen band. The white cargo
        # volume is not part of this mesh: it is a child actor (lorry_cargo)
        # so it can detach without removing the cab's boring crush entry.
        cab_back = z0 + LORRY_CAB_LENGTH
        mesh.box((-0.15, 0.05, z0), (0.15, 0.1, z1), dark)
        mesh.box((-bx, 0.06, z0), (bx, 0.24, cab_back), body)
        mesh.box(*vehicle_cabin(spec), glass)
        mesh.box((-bx, 0.34, z0), (bx, 0.38, cab_back), body)
    for side in (-1, 1):
        mesh.box((side * 0.09 - 0.02, LIGHT_Y[kind], z0 - 0.005), (side * 0.09 + 0.02, LIGHT_Y[kind] + 0.02, z0), n + "LIGHTS.MAT")
    half_w = r * 0.45  # tyre half width grows with the wheel
    for z in spec["axles"]:
        for side in (-1, 1):
            mesh.cylinder_x((side * (bx + half_w), r, z), r, half_w, dark)
            mesh.cylinder_x((side * (bx + 2 * half_w), r, z), r * 0.45, 0.006, n + "HUB.MAT")
    if kind not in NO_FLAP_KINDS:
        _add_hinge_posts(mesh, spec, body)
    return mesh
