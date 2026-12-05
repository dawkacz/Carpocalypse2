"""Mesh-building helpers on top of ``brfile.Mesh`` and ``geom``.

Vehicle flap panels use ``panel_box``. Track surface generators can use the
loft helpers; those do not change boot data until that stream wires them in.
"""

from typing import List, Optional, Sequence, Tuple, Union

import brfile
from geom import height_at, offset_polyline, sample_arc_road
from geom import Vec2, HeightFn

# hinge0 / hinge1 span the hinge axis; hinge2 lies off that line (LoadCarCrush flap setup).
HingeIndices = Tuple[int, int, int]

# Vertex order matches ``brfile.Mesh.box``: for x, for y, for z (z varies fastest).
# hinge0 and hinge1 are the hinge axis; hinge2 is off that line on the same face.
_BOX_HINGES = {
    # Vertical axis (doors) on the outer face, at the minimum-z edge.
    "-x": (0, 2, 1),
    "+x": (4, 6, 5),
    "-z": (0, 2, 4),
    "+z": (1, 3, 5),
    # Horizontal axis along +X (bonnet, deck lid, tailgate).
    "x-z": (2, 6, 3),  # top edge at z0
    "x+z": (3, 7, 2),  # top edge at z1
    "x-y": (0, 4, 2),  # bottom edge at z0 (folds down)
    "x+y": (2, 6, 0),  # top edge at z0 (swings up)
}


def panel_box(
    mn: Tuple[float, float, float],
    mx: Tuple[float, float, float],
    material: str,
    hinge_edge: str,
) -> Tuple[brfile.Mesh, HingeIndices]:
    """Axis-aligned box plus flap hinge vertex indices for ``.WAM`` ``flap`` lines.

    ``hinge_edge`` is ``-x``, ``+x``, ``-z``, ``+z`` (vertical axis on that face, at the
    minimum-z edge for the x faces) or ``x-z``, ``x+z``, ``x-y``, ``x+y`` (axis along +X:
    top edge at min/max z, bottom edge at min z, top edge at min z).
    Returned indices refer to ``mesh.vertices`` in the same order ``Mesh.box`` uses.
    """
    if hinge_edge not in _BOX_HINGES:
        raise ValueError("hinge_edge must be one of %s" % sorted(_BOX_HINGES))
    mesh = brfile.Mesh()
    mesh.box(mn, mx, material)
    return mesh, _BOX_HINGES[hinge_edge]


def loft_strip(
    centreline: Sequence[Vec2],
    left: Union[float, Sequence[float]],
    right: Union[float, Sequence[float]],
    material: str,
    y_fn: Optional[HeightFn] = None,
) -> brfile.Mesh:
    """Ribbon mesh: quads between left and right offsets from a centre polyline.

    ``left`` and ``right`` are positive distances to the left and right of the
  heading (same side convention as ``track.layout.Road.offset_at``). ``y_fn``
    supplies per-point elevation; default is ``geom.height_at``.
    """
    if len(centreline) < 2:
        raise ValueError("centreline needs at least two points")
    elevate = y_fn or height_at
    left_pts = offset_polyline(centreline, [-l for l in (_scalar_seq(left, len(centreline)))])
    right_pts = offset_polyline(centreline, list(_scalar_seq(right, len(centreline))))
    mesh = brfile.Mesh()
    rows = []
    for k, (c, lpt, rpt) in enumerate(zip(centreline, left_pts, right_pts)):
        y = elevate(c[0], c[1])
        rows.append(
            (
                (lpt[0], y, lpt[1]),
                (rpt[0], y, rpt[1]),
            )
        )
    for k in range(len(rows) - 1):
        l0, r0 = rows[k]
        l1, r1 = rows[k + 1]
        mesh.convex([l0, r0, r1, l1], [(0, 1, 2, 3)], material)
    return mesh


def loft_road_edges(
    road,
    half_width: float,
    material: str,
    spacing: Optional[float] = None,
    y_fn: Optional[HeightFn] = None,
) -> brfile.Mesh:
    """Loft a strip along a ``track.layout.Road`` centreline at ±``half_width``."""
    samples = sample_arc_road(road, spacing=spacing)
    centre = [(x, z) for x, z, _s, _tx, _tz in samples]
    return loft_strip(centre, half_width, half_width, material, y_fn=y_fn)


def extrude_quad_ring(
    bottom: Sequence[Vec2],
    y0: float,
    y1: float,
    material: str,
) -> brfile.Mesh:
    """Vertical walls between two horizontal rings (useful for curb or barrier skirts)."""
    if len(bottom) < 3:
        raise ValueError("need at least three points")
    mesh = brfile.Mesh()
    for k in range(len(bottom)):
        x0, z0 = bottom[k]
        x1, z1 = bottom[(k + 1) % len(bottom)]
        mesh.convex(
            [(x0, y0, z0), (x1, y0, z1), (x1, y1, z1), (x0, y1, z0)],
            [(0, 1, 2, 3)],
            material,
        )
    return mesh


def _scalar_seq(value: Union[float, Sequence[float]], count: int) -> Sequence[float]:
    if isinstance(value, (int, float)):
        return [float(value)] * count
    seq = list(value)
    if len(seq) != count:
        raise ValueError("expected %d lateral values, got %d" % (count, len(seq)))
    return seq