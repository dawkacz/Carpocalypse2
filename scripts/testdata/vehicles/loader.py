"""Wheel-loader bucket actor.

Only ``kind == "loader"`` gets this. The bucket is modelled in Blender with
the rest of the loader (``scripts/testdata/blender/build_vehicles.py``,
``design_loader``) and exported to its own OBJ,
``assets/vehicles/loader/loader_bckt.obj``, because it is its own actor:
a separate crushable model with its own 0x400-vertex limit, and its own
``.WAM`` record so it can come off in a big crash while the lift arms, cab
and wheels stay on the body.

Crush record: softness ``hard`` (it is thick steel; dents half as much as
the body), type ``detach`` / ``fully_detach``, ease ``normal``.
``crush_settings.txt`` sets the normal detach force to 0.30, above a light
wall hit (about 0.16 to 0.26), so the bucket survives ordinary knocks and
only a hard crash tears it off. It is not a flap: there is no hinge.

The identifier is the lower-case car name plus ``bckt`` (``loaderbckt``):
``LoadCarCrushDataEntry`` rejects names shorter than 4 characters and copies
the name into a 16-byte buffer, so it must stay under 16.
"""
from datatree import v
from vehicles.body_asset import actor_asset_mesh

BUCKET_SUFFIX = "bckt"


def loader_parts(spec):
    """``(identifier, mesh, wam_lines)`` for a loader's bucket, or ``[]``.

    ``mesh`` is the Blender bucket (``brfile.Mesh`` with ``tris`` parts) and
    ``wam_lines`` one ``LoadCarCrushDataEntry`` record (actor name through
    the smashable-material count). Other kinds get nothing, so their
    ``.WAM`` text stays as it was.
    """
    if spec.get("kind") != "loader":
        return []
    ident = spec["name"].lower() + BUCKET_SUFFIX
    return [(ident, actor_asset_mesh(spec, BUCKET_SUFFIX), bucket_lines(ident))]


def bucket_lines(identifier):
    """One ``detach`` crush record for the bucket (see the module docstring)."""
    return [
        identifier,
        "hard",
        "detach",
        "normal",
        "fully_detach",
        "box",
        v(0, "smashable materials"),
    ]
