"""Arched road and pavement strips for the synthetic track.

The grass field stays a half-unit grid (``track.mesh``). Carriageway, kerb
and finish paint are ribbons sampled along each ``track.layout.Road``, so a
bend is a circular arc instead of a stair-step of painted squares.

Ribbons use ``geom.height_at`` plus ``SURFACE_LIFT``. The lift is a z-bias,
not terrain: ``SetInitialPosition`` drops the car onto the ground face, and
the bias keeps the arc above any grass tile that still tucks under its edge.
``track.elevation`` installs the height function, so the ribbons and the grass
grid rise and fall together. ``track.river`` cuts a bed into that field: the
shortcut ribbon follows it under the water sheet, and the main-loop ribbon
stays up where the river crosses, which is the bridge deck.
"""
import math

import geom
from track import layout

# Model units (1 unit = 6.9 m). About 7 cm: enough that the software renderer
# orders the ribbon in front of a coplanar grass tile, small next to a wheel
# (~0.05). Not a kerb height and not the elevation pass.
SURFACE_LIFT = 0.01
# Along-road sample step. Chord sagitta on the tightest bend (radius 4) is
# spacing^2 / (8 * radius) ≈ 0.005 units (~3 cm), far under the old half-unit tiles.
SAMPLE_SPACING = 0.4
# A grass tile is dropped only when every corner is this far inside the
# carriageway (not merely inside the wider pavement). Kerb ribbons sit on
# top of the grass, so a crack where two roads meet still has a floor.
# The racing line has no second surface under it.
CARRIAGE_INSET = 0.15
# How far a shortcut ribbon is pushed back into the main carriageway at a
# junction. Overlaps the main road (same ROAD colour) so the join has no crack
# even when the nearest-sample distance is a tenth off the true foot.
JUNCTION_OVERLAP = 0.35

# Materials the ribbons own. The grid must not keep these colours: a tile
# centre inside the road still has corners that stick out past the arc, and
# those corners were the stair-steps.
RIBBON_MATERIALS = frozenset(("ROAD.MAT", "KERBRED.MAT", "KERBWHT.MAT", "FINISH.MAT"))


def tile_covered(corners):
    """True when a grass tile's corners all lie inside the carriageway.

    ``corners`` are (x, z) pairs. Those tiles are omitted so the road ribbon
    is the only floor on the racing line. Pavement tiles stay: the kerb
    ribbon is drawn above them, and they close any crack at a junction.
    """
    limit = layout.ROAD_HALF_WIDTH - CARRIAGE_INSET
    for x, z in corners:
        if layout.NET.road_distance(x, z, layout.ROAD_HALF_WIDTH) > limit:
            return False
    return True


def add_road_surface(mesh):
    """Append road, kerb and finish ribbons for the main loop and the shortcut.

    Quads are wound so their normals point up (+y), matching the grass grid
    and the engine's floor test. Each quad is at most ``SAMPLE_SPACING`` long
    so the renderer, which drops oversized polygons, keeps them.
    """
    _add_road(mesh, layout.MAIN, layout.MAIN_INDEX)
    _add_road(mesh, layout.BYPASS, layout.BYPASS_INDEX)
    _add_finish(mesh, layout.MAIN)


def _y(x, z):
    """Ribbon height: terrain sample plus the z-bias."""
    return geom.height_at(x, z) + SURFACE_LIFT


def _quad(mesh, corners, material):
    """Add one upward quad. ``corners`` are CCW from above: near-left, near-right, far-right, far-left."""
    if material not in mesh.materials:
        mesh.materials.append(material)
    mat = mesh.materials.index(material) + 1
    base = len(mesh.vertices)
    mesh.vertices += [(x, _y(x, z), z) for x, z in corners]
    # Same winding as the grass grid: (a, c, b) style split, normal +y.
    mesh.faces += [(base, base + 1, base + 2), (base, base + 2, base + 3)]
    mesh.face_materials += [mat, mat]


def _ribbon(mesh, road, s0, s1, lat0, lat1, material):
    """Quad between two distances along ``road`` and two rightward laterals.

    ``lat0 < lat1`` (left to right). Skips a sliver so a clipped junction
    cannot emit a zero-area cap.
    """
    if s1 - s0 < 1e-3 or lat1 - lat0 < 1e-3:
        return
    corners = (
        road.offset_at(s0, lat0),
        road.offset_at(s0, lat1),
        road.offset_at(s1, lat1),
        road.offset_at(s1, lat0),
    )
    _quad(mesh, corners, material)


def _dist_to_main(x, z):
    """Distance from (x, z) to the nearest main-loop centre sample."""
    s = layout.MAIN.closest_s(x, z)
    px, pz = layout.MAIN.point_at(s)
    return math.hypot(x - px, z - pz)


def _clip_bypass(s0, s1):
    """Parts of a shortcut segment that are not already the main carriageway.

    The shortcut's ends sit on the main centre line. Emitting those quads
    would stack a second ROAD face on the main ribbon; dropping the whole
    segment would leave a crack. Keep the part outside the main half-width,
    pushed ``JUNCTION_OVERLAP`` back in so the cap tucks under the main road.
    """
    def dist(s):
        x, z = layout.BYPASS.point_at(s)
        return _dist_to_main(x, z)

    w = layout.ROAD_HALF_WIDTH
    d0, d1 = dist(s0), dist(s1)
    if d0 >= w and d1 >= w:
        return [(s0, s1)]
    if d0 < w and d1 < w:
        return []
    lo, hi = s0, s1
    inside_is_lo = d0 < w
    for _ in range(18):
        mid = 0.5 * (lo + hi)
        if (dist(mid) < w) == inside_is_lo:
            lo = mid
        else:
            hi = mid
    cut = 0.5 * (lo + hi)
    if inside_is_lo:
        return [(max(s0, cut - JUNCTION_OVERLAP), s1)]
    return [(s0, min(s1, cut + JUNCTION_OVERLAP))]


def _finish_cuts():
    """Distances along the main loop covered by the finish band, in [0, length].

    The band is ``FINISH_LINE_HALF`` either side of the last gate and wraps
    if that gate sits near the sample origin.
    """
    length = layout.MAIN.length
    half = layout.FINISH_LINE_HALF
    # Modulo folds a gate near the sample origin into two spans on [0, length].
    a = (layout.FINISH_S - half) % length
    b = (layout.FINISH_S + half) % length
    if a <= b:
        return [(a, b)]
    return [(a, length), (0.0, b)]


def _subtract(s0, s1, cuts):
    """Pieces of [s0, s1] that lie outside ``cuts`` (pairs of distances)."""
    parts = [(s0, s1)]
    for c0, c1 in cuts:
        nxt = []
        for a, b in parts:
            if b <= c0 or a >= c1:
                nxt.append((a, b))
                continue
            if a < c0:
                nxt.append((a, c0))
            if b > c1:
                nxt.append((c1, b))
        parts = nxt
    return [(a, b) for a, b in parts if b - a > 1e-3]


def _kerb_material(road, s_mid, lateral):
    """Kerb colour at the middle of a pavement quad, or None to skip it.

    ``ground_material`` is the same rule as the minimap: red/white by distance
    along the nearest road, and no kerb where a junction mouth is carriageway
    (the other road is closer than ``ROAD_HALF_WIDTH``). Only the nearest road
    emits the quad, so the two ribbons do not paint different stripes on one spot.
    """
    x, z = road.offset_at(s_mid, lateral)
    material = layout.ground_material(x, z, 0, 0)
    if material not in ("KERBRED.MAT", "KERBWHT.MAT"):
        return None
    hit = layout.NET.nearest(x, z, layout.REACH)
    if hit is None or hit[1] != (layout.MAIN_INDEX if road is layout.MAIN else layout.BYPASS_INDEX):
        return None
    return material


def _add_road(mesh, road, road_index):
    """Carriageway and both pavements along one road."""
    samples = geom.sample_arc_road(road, spacing=SAMPLE_SPACING)
    cuts = _finish_cuts() if road_index == layout.MAIN_INDEX else []
    half = layout.ROAD_HALF_WIDTH
    reach = layout.REACH
    for k in range(len(samples) - 1):
        s0, s1 = samples[k][2], samples[k + 1][2]
        if s1 <= s0:
            continue
        if road_index == layout.BYPASS_INDEX:
            spans = _clip_bypass(s0, s1)
        else:
            spans = _subtract(s0, s1, cuts)
        for a, b in spans:
            _ribbon(mesh, road, a, b, -half, half, "ROAD.MAT")
        sm = 0.5 * (s0 + s1)
        # Four bands per side. A whole kerb quad is a unit wide, and at a
        # junction one half of it belongs to the other road; classifying the
        # centre of that quad dropped the inner half and left a gap.
        bands = 4
        band = (reach - half) / bands
        for side in (-1.0, 1.0):
            for i in range(bands):
                lat_a = side * (half + band * i)
                lat_b = side * (half + band * (i + 1))
                lat0, lat1 = (lat_a, lat_b) if lat_a < lat_b else (lat_b, lat_a)
                material = _kerb_material(road, sm, 0.5 * (lat0 + lat1))
                if material is not None:
                    _ribbon(mesh, road, s0, s1, lat0, lat1, material)


def _add_finish(mesh, road):
    """Checkered band across the carriageway at the last gate.

    Four squares across the road and two along it, alternating ``FINISH``
    and white. The carriageway ribbon leaves this interval empty so the
    checker is the only face on that patch.
    """
    half_s = layout.FINISH_LINE_HALF
    half_w = layout.ROAD_HALF_WIDTH
    cols, rows = 4, 2
    s_base = layout.FINISH_S - half_s
    for row in range(rows):
        for col in range(cols):
            s0 = s_base + 2 * half_s * row / rows
            s1 = s_base + 2 * half_s * (row + 1) / rows
            lat0 = -half_w + 2 * half_w * col / cols
            lat1 = -half_w + 2 * half_w * (col + 1) / cols
            material = "FINISH.MAT" if (row + col) % 2 == 0 else "KERBWHT.MAT"
            _ribbon(mesh, road, s0, s1, lat0, lat1, material)
