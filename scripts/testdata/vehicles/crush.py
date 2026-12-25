"""Crush (.WAM) text for synthetic vehicles."""
from datatree import v

from vehicles import skinned
from vehicles.loader import loader_parts
from vehicles.lorry_cargo import lorry_cargo_parts
from vehicles.mesh import flap_mesh_and_hinges, flap_panels
from vehicles.specs import VEHICLE_PARTS, game_spec

def crush_text(spec):
    """Lines of CARS/<car>/<car>.WAM, the crush data LoadCarCrush (crush.c)
    reads for a VERSION 4 car: no crush limits, the bend and split positions,
    then one entry per actor. The body actor (the car's own name) is "boring"
    (dents only) — for a lorry that actor is the cab and chassis, not the
    freight. Each VEHICLE_PARTS entry is a box-shaped "detach" part with no
    smashable materials.

    A lorry appends the cargo-box and barn-door records from
    ``lorry_cargo_parts``; a loader appends its bucket from ``loader_parts``.
    Car, pickup and off-road stems append one "flap"
    entry per bonnet, trunk or tailgate and side door. Other kinds do not
    get the other set. LoadCarCrushDataEntry reads a flap as::

        actor
        softness
        flap
        hinge0          vertex index in that actor's mesh
        hinge1          other end of the hinge axis
        hinge2          off-axis point (defines the flap plane)
        kev-o-flap      0 = fully detachable; non-zero stays jointed
        ease            one word (the loader splits on spaces)
        box
        smashable count

    Hinge indices come from ``meshkit.panel_box`` and match the mesh written
    for that actor. Kev-o-flap 0 still allocates detach data, so a hard hit
    can tear the panel off after it has hinged.

    A vehicle with a ``skin`` lists the parts of its design
    (``skinned.crush_lines``) in place of all these.

    ``spec`` is in design units; the bend, split and driver positions are
    written in game units (``specs.game_spec``), like the models. Hinges are
    vertex indices, which scaling does not change.
    """
    game = game_spec(spec)
    (_, _, z0), (_, y1, z1) = game["min"], game["max"]
    # Kind-specific detach actors with their own records: lorry freight, loader bucket.
    cargo = lorry_cargo_parts(spec) + loader_parts(spec)
    panels = flap_panels(spec)
    classic = [] if "skin" in spec else VEHICLE_PARTS
    own, own_lines = skinned.crush_lines(spec) if "skin" in spec else (0, [])
    lines = ["VERSION 4"]
    for axis in "XYZ":
        lines += [v(0, "number of %s mins" % axis), v(0, "number of %s maxs" % axis)]
    lines += [
        v(1.5, "bendability factor"),
        v(z0, "bend point z min"),
        v(z1, "bend point z max"),
        v(1.0, "snappability factor"),
        v(y1 * 0.5, "y split position"),
        v("0,%.3f,0" % (y1 * 0.6), "driver position"),
        v(1 + len(classic) + len(cargo) + len(panels) + own, "number of crush data entries"),
        spec["name"].lower(), "normal", "boring", v(0, "smashable materials"),
    ]
    for suffix, ease, kind in classic:
        lines += [spec["name"].lower() + suffix, "soft", "detach", ease, kind, "box", v(0, "smashable materials")]
    for _ident, _mesh, entry in cargo:
        lines += entry
    for panel in panels:
        _mesh, hinges = flap_mesh_and_hinges(panel)
        lines += [
            spec["name"].lower() + panel["suffix"],
            "soft",
            "flap",
            v(hinges[0], "hinge vertex 0"),
            v(hinges[1], "hinge vertex 1"),
            v(hinges[2], "hinge vertex 2"),
            v(0, "kev-o-flap (0 = fully detachable flap)"),
            panel["ease"],
            "box",
            v(0, "smashable materials"),
        ]
    return lines + own_lines
