"""Vehicle body layout: cabin boxes, flap panels and their hinge posts.

The body actor itself is modelled in Blender (``vehicle_mesh`` reads it from
``assets/vehicles/`` through ``vehicles/body_asset.py``). What stays here is
the gameplay layout the Blender script and the part actors are built around:
the glass cabin box per kind, the hinged bonnet, trunk or tailgate and side
door panels (``flap_panels``), and the small posts next to each hinge vertex
(``_add_hinge_posts``) that the Blender body copies so the crush loader pins
each flap to its own edge. The lorry cab stays on the body; its freight is a
separate actor in ``lorry_cargo.py``.
"""
import meshkit

from vehicles import skinned
from vehicles.body_asset import body_asset_mesh

# How far the lorry cab extends back from the nose (min z), in model units.
# The cargo actors in lorry_cargo.py start just behind this so the freight
# mesh does not intersect the cab that stays on the body crush entry.
LORRY_CAB_LENGTH = 0.25

def vehicle_cabin(spec):
    """(min, max) corners of the vehicle's glass cabin box: its own
    (``cabin``), or the one of its kind."""
    if "cabin" in spec:
        return spec["cabin"]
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
    """Flap panels for car, pickup and off-road. Empty for a lorry or loader,
    and for a vehicle with a ``skin``, whose flaps are modelled in Blender.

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
    if spec["kind"] in NO_FLAP_KINDS or "skin" in spec:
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


def vehicle_mesh(spec):
    """The body actor's mesh for ``spec``: its Blender-authored body.

    ``spec["body_asset"]`` names the design under ``assets/vehicles/``
    (``vehicles.body_asset.body_asset_mesh``; modelled by
    ``scripts/testdata/blender/build_vehicles.py``). The flaps, bumpers,
    panes and lorry freight stay separate procedural actors
    (``vehicles/parts.py``) because their boxes and hinges are crush data.
    Raises ``ValueError`` for a stem without a design. A ``skin`` has its
    own body (``vehicles/skinned.py``).
    """
    if "skin" in spec:
        return skinned.part_mesh(spec, "body")
    if not spec.get("body_asset"):
        raise ValueError("%s has no body_asset; model its body in scripts/testdata/blender/build_vehicles.py"
                         % spec["name"])
    return body_asset_mesh(spec)
