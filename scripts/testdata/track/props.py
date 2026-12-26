"""Prop models and mesh bounds for track actors."""
import math

import brfile

from track.constants import SHED_HALF, SHED_HEIGHT

def prop_mesh(kind):
    """The model of one prop kind as a brfile.Mesh, origin on the ground at
    its foot. Hittable non-cars: LAMP (5 m street lamp), SIGN (road sign),
    POLE (striped 2.5 m pole), BIN (1 m trash bin). Breakables: SHOPGLAS (a
    shop window, in the x = 0 plane), PLANKS (a barn's plank wall, in the
    z = 0 plane), FENCE (a 1-unit picket fence section along x).
    Collectibles: COIN and TOOLBOX, floating above their origin."""
    m = brfile.Mesh()
    if kind == "LAMP":
        m.box((-0.015, 0, -0.015), (0.015, 0.7, 0.015), "LAMPPOST.MAT")
        m.box((-0.035, 0.7, -0.035), (0.035, 0.76, 0.035), "LAMPHEAD.MAT")
    elif kind == "SIGN":
        m.box((-0.008, 0, -0.008), (0.008, 0.3, 0.008), "SIGNPOST.MAT")
        m.box((-0.07, 0.3, -0.012), (0.07, 0.44, -0.008), "SIGNFACE.MAT")
        m.box((-0.025, 0.345, -0.014), (0.025, 0.395, -0.012), "SIGNMARK.MAT")
        m.box((-0.07, 0.3, 0.008), (0.07, 0.44, 0.012), "SIGNFACE.MAT")
        m.box((-0.025, 0.345, 0.012), (0.025, 0.395, 0.014), "SIGNMARK.MAT")
    elif kind == "POLE":
        for i in range(4):
            m.box((-0.02, 0.09 * i, -0.02), (0.02, 0.09 * (i + 1), 0.02), ("POLERED.MAT", "POLEWHT.MAT")[i % 2])
    elif kind == "BIN":
        m.box((-0.045, 0, -0.045), (0.045, 0.13, 0.045), "BIN.MAT")
        m.box((-0.05, 0.13, -0.05), (0.05, 0.145, 0.05), "BINLID.MAT")
    elif kind == "SHOPGLAS":
        m.box((-0.01, 0, -SHED_HALF), (0.01, SHED_HEIGHT, SHED_HALF), "SHOPGLAS.MAT")
    elif kind == "PLANKS":
        m.box((-SHED_HALF, 0, -0.015), (SHED_HALF, SHED_HEIGHT, 0.015), "PLANKS.MAT")
    elif kind == "FENCE":
        for x in (-0.45, -0.15, 0.15, 0.45):
            m.box((x - 0.012, 0, -0.008), (x + 0.012, 0.16, 0.008), "FENCE.MAT")
        for y in (0.05, 0.12):
            m.box((-0.5, y, -0.006), (0.5, y + 0.02, 0.006), "FENCE.MAT")
    elif kind == "COIN":
        # Both faces stand out over the edge by a hair. In a coin of one piece the game shuts every edge, and cars go
        # through it (Mesh.open_edges).
        m.cylinder_x((0, 0.1, 0), 0.0493, 0.0075, "COIN.MAT", sides=12)
        for side in (-1, 1):
            ring = [(side * 0.008, 0.1 + 0.05 * math.cos(math.pi * k / 6), 0.05 * math.sin(math.pi * k / 6)) for k in range(12)]
            m.triangles(ring, [(0, k, k + 1)[::side] for k in range(1, 11)], "COIN.MAT")
    elif kind == "TOOLBOX":
        m.box((-0.05, 0.06, -0.03), (0.05, 0.11, 0.03), "TOOLBOX.MAT")
        m.box((-0.02, 0.11, -0.005), (0.02, 0.13, 0.005), "HANDLE.MAT")
    else:
        raise ValueError(kind)
    return m


def mesh_bounds(mesh):
    """(min, max) corners of a mesh's vertices."""
    return (tuple(min(p[k] for p in mesh.vertices) for k in range(3)),
            tuple(max(p[k] for p in mesh.vertices) for k in range(3)))
