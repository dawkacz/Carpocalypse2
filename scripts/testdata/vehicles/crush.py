"""Crush (.WAM) text for the vehicles."""
from datatree import v

from vehicles import skinned
from vehicles.specs import game_spec

def crush_text(spec):
    """Lines of CARS/<car>/<car>.WAM, the crush data LoadCarCrush (crush.c)
    reads for a VERSION 4 car: no crush limits, the bend and split positions,
    then one entry per actor. The body actor (the car's own name) is "boring"
    (dents only) - for a lorry that actor is the cab and chassis, not the
    freight. Every other part of the design has its own record
    (``skinned.crush_lines``). LoadCarCrushDataEntry reads a flap as::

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

    ``spec`` is in design units; the bend, split and driver positions are
    written in game units (``specs.game_spec``), like the models. Hinges are
    vertex indices, which scaling does not change.
    """
    game = game_spec(spec)
    (_, _, z0), (_, y1, z1) = game["min"], game["max"]
    count, parts = skinned.crush_lines(spec)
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
        v(1 + count, "number of crush data entries"),
        spec["name"].lower(), "normal", "boring", v(0, "smashable materials"),
    ]
    return lines + parts
