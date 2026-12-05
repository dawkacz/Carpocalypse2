"""Lorry cargo box and rear barn doors.

Only ``kind == "lorry"`` gets these actors. The cab, chassis, windscreen and
wheels stay on the body mesh and keep that actor's ``boring`` crush entry, so
a hit can still dent the cab after the freight has come off.

Identifiers are the lower-case car name plus a suffix. ``LoadCarCrush`` stores
the actor name in a 16-byte buffer and rejects names shorter than 4 characters.

- ``cargo`` — open-backed shell (floor, roof, sides, front wall) plus a dark
  interior fill. Crush type ``detach`` / ``fully_detach``, softness ``normal``
  (same dent factor as the cab), ease ``difficult`` (twice the normal detach
  force). It is not a flap: the volume leaves as one piece.
- ``ldor`` / ``rdor`` — rear barn doors. The names contain ``dor``, so
  ``LoadCarCrushDataEntry`` sets ``is_door``. Crush type ``flap``, kev-o-flap
  0 (the panel swings; the detach type is still fully detachable), softness
  ``soft``, ease ``normal`` (the normal detach force). A wall hit swings them
  and leaves them on; they tear off above that force, still before the box.

Hinge indices are into that door mesh, in ``brfile.Mesh.box`` order (z varies
fastest). ``panel_box`` gives the left door the ``-x`` edge ``(0, 2, 1)`` and
the right door the ``+x`` edge ``(4, 6, 5)``: hinge 0 and 1 are the vertical
outer edge, hinge 2 sits off that axis on the same face. Handles, lamps and
the cross rail are further boxes, so those eight vertices stay put.

``crush_settings.txt`` sets the normal detach force to 0.30. A wall hit is
about 0.16 to 0.26, so it opens these doors (threshold 0.30) without detaching
them, and the box (``difficult``, 0.60) stays on too. Both sit under the
lightest car's split impulse (1.2 t, softness and snappability 1).
"""
import brfile
import meshkit

from datatree import v
from vehicles.mesh import LORRY_CAB_LENGTH

# Gap between the cab's back face and the cargo front wall, model units.
# Keeps the freight mesh from z-fighting the cab that stays on the body.
CARGO_GAP = 0.03
# Outer half-width and floor height of the old body-baked cargo box.
CARGO_HALF_X = 0.17
CARGO_FLOOR_Y = 0.10
WALL = 0.02
DOOR_THICKNESS = 0.016
# Half the vertical seam between the two barn doors.
DOOR_GAP = 0.002

# Documented flap hinge indices (see module docstring). Extra door hardware
# is appended after the panel, so these stay valid.
LEFT_DOOR_HINGE = (0, 2, 1)
RIGHT_DOOR_HINGE = (4, 6, 5)


def cargo_layout(spec):
    """Corners of the lorry freight volume, in model units (y up, nose at -z).

    ``z_door`` is the plane where the shell ends and the barn doors begin, so
    a closed pair of doors restores the old cargo silhouette. Returns a dict
    of floats; only meaningful for a lorry spec.
    """
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    z_front = z0 + LORRY_CAB_LENGTH + CARGO_GAP
    return {
        "x0": -CARGO_HALF_X,
        "x1": CARGO_HALF_X,
        "y0": CARGO_FLOOR_Y,
        "y1": y1,
        "z_front": z_front,
        "z_door": z1 - DOOR_THICKNESS,
        "z1": z1,
        "cab_back": z0 + LORRY_CAB_LENGTH,
    }


def lorry_cargo_parts(spec):
    """``(identifier, mesh, wam_lines)`` for the lorry's freight, or ``[]``.

    ``wam_lines`` is one ``LoadCarCrushDataEntry`` record (actor name through
    the smashable-material count). Other vehicle kinds get nothing, so their
    ``.WAM`` text stays as it was.
    """
    if spec.get("kind") != "lorry":
        return []
    n = spec["name"].lower()
    layout = cargo_layout(spec)
    shell = _cargo_shell(spec, layout)
    left, right = _barn_doors(spec, layout)
    return [
        (n + "cargo", shell, _detach_lines(n + "cargo")),
        (n + "ldor", left, _flap_lines(n + "ldor", LEFT_DOOR_HINGE)),
        (n + "rdor", right, _flap_lines(n + "rdor", RIGHT_DOOR_HINGE)),
    ]


def nest_lorry_cargo_actors(name, children):
    """Hang the barn doors off the cargo actor.

    ``children`` is the flat list of part actors (each a dict with ``name``
    and ``model``). Doors parented here share the box's transform, so when
    the box is relinked off the car the doors go with it. The cab actor is
    not in this list; it stays the car root.
    """
    prefix = name.lower()
    cargo_name = prefix + "cargo"
    door_names = {prefix + "ldor", prefix + "rdor"}
    doors = [c for c in children if c["name"] in door_names]
    if len(doors) != 2 or not any(c["name"] == cargo_name for c in children):
        raise ValueError("lorry actor list is missing the cargo box or a barn door")
    nested = []
    for child in children:
        if child["name"] in door_names:
            continue
        if child["name"] == cargo_name:
            hung = dict(child)
            hung["children"] = doors
            nested.append(hung)
        else:
            nested.append(child)
    return nested


def _cargo_shell(spec, layout):
    """Open-backed cargo box: five walls and a dark interior, one model."""
    n = spec["name"]
    shell_mat = n + "CARGO.MAT"
    dark = n + "TYRE.MAT"
    x0, x1 = layout["x0"], layout["x1"]
    y0, y1 = layout["y0"], layout["y1"]
    z0, z1 = layout["z_front"], layout["z_door"]
    mesh = brfile.Mesh()
    mesh.box((x0, y0, z0), (x1, y0 + WALL, z1), shell_mat)          # floor
    mesh.box((x0, y1 - WALL, z0), (x1, y1, z1), shell_mat)          # roof
    mesh.box((x0, y0, z0), (x0 + WALL, y1, z1), shell_mat)          # left
    mesh.box((x1 - WALL, y0, z0), (x1, y1, z1), shell_mat)          # right
    mesh.box((x0, y0, z0), (x1, y1, z0 + WALL), shell_mat)          # front (cab side)
    # Fill sits just inside the walls and stops short of the door plane so
    # the open rear reads as a dark cavity rather than the chassis.
    mesh.box((x0 + WALL, y0 + WALL, z0 + WALL), (x1 - WALL, y1 - WALL, z1 - 0.004), dark)
    return mesh


def _barn_doors(spec, layout):
    """Left and right rear doors, hinged on their outer vertical edges.

    The first eight vertices of each mesh are the ``panel_box`` panel. The
    rail, lamp and handle are appended and must not be inserted before it.
    """
    n = spec["name"]
    door_mat = n + "BARN.MAT"
    x0, x1 = layout["x0"], layout["x1"]
    y0, y1 = layout["y0"], layout["y1"]
    z0, z1 = layout["z_door"], layout["z1"]
    left, left_hinge = meshkit.panel_box((x0, y0, z0), (-DOOR_GAP, y1, z1), door_mat, "-x")
    right, right_hinge = meshkit.panel_box((DOOR_GAP, y0, z0), (x1, y1, z1), door_mat, "+x")
    if left_hinge != LEFT_DOOR_HINGE or right_hinge != RIGHT_DOOR_HINGE:
        raise RuntimeError("panel_box hinge contract changed: %s %s" % (left_hinge, right_hinge))
    _door_hardware(left, n, side=-1, z1=z1)
    _door_hardware(right, n, side=1, z1=z1)
    return left, right


def _door_hardware(mesh, name, side, z1):
    """Cross rail, tail lamp and handle on the outer face of one barn door.

    ``side`` is -1 for the left door and +1 for the right. Hardware is added
    after the hinge panel so vertex indices 0..7 stay the flap hinge.
    Sticks out by a few millimetres; ``gen_car`` allows 1 cm past the
    collision box.
    """
    rail_y0, rail_y1 = 0.292, 0.308
    # Rail runs from near the hinge toward the centre seam.
    if side < 0:
        rail_x0, rail_x1 = -CARGO_HALF_X + 0.012, -DOOR_GAP - 0.008
        lamp_x0, lamp_x1 = -CARGO_HALF_X + 0.012, -CARGO_HALF_X + 0.05
        handle_x0, handle_x1 = -0.028, -0.010
    else:
        rail_x0, rail_x1 = DOOR_GAP + 0.008, CARGO_HALF_X - 0.012
        lamp_x0, lamp_x1 = CARGO_HALF_X - 0.05, CARGO_HALF_X - 0.012
        handle_x0, handle_x1 = 0.010, 0.028
    mesh.box((rail_x0, rail_y0, z1 - 0.002), (rail_x1, rail_y1, z1 + 0.003), name + "TYRE.MAT")
    mesh.box((lamp_x0, 0.12, z1 - 0.002), (lamp_x1, 0.18, z1 + 0.004), name + "LIGHTS.MAT")
    mesh.box((handle_x0, 0.26, z1), (handle_x1, 0.30, z1 + 0.006), name + "HUB.MAT")


def _detach_lines(identifier):
    """One ``detach`` crush record: the whole cargo volume, harder than a door."""
    return [
        identifier,
        "normal",
        "detach",
        "difficult",
        "fully_detach",
        "box",
        v(0, "smashable materials"),
    ]


def _flap_lines(identifier, hinges):
    """One ``flap`` crush record. Hinge ints are vertex indices in this mesh."""
    h0, h1, h2 = hinges
    return [
        identifier,
        "soft",
        "flap",
        v(h0, "hinge vertex 0 (outer edge, bottom)"),
        v(h1, "hinge vertex 1 (outer edge, top)"),
        v(h2, "hinge vertex 2 (off the hinge axis)"),
        v(0, "kev-o-flap: 0 swings, and the door can still detach"),
        "normal",
        "box",
        v(0, "smashable materials"),
    ]
