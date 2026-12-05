"""Gentle terrain for the synthetic track.

``install`` points ``geom.height_at`` at ``terrain_height``. The grass grid and
the arched ribbons already sample that function, so one field lifts both.
Props, gates, path nodes and scenery bases sample it too, and stay on the
surface.

Heights are in model units (1 unit = 6.9 m). The field stays inside about
±0.5 (a few metres): long hills, camber on bends (outer kerb higher, tighter
bends more), and a smaller ripple on the grass verges. Two masks keep the
pieces the engine already assumes:

* the start grid is flat, so the cars are not parked on a slope;
* the field is exactly zero from ring 26.2 outward, so the cliff (which is
  built from y = 0 up to ``WALL_HEIGHT``) still meets the ground. A valley
  under that wall, or a lip above it, would open a gap around the map.

The racing line itself is hills plus camber. Verge ripple starts once that
camber has faded, past the pavement, so the carriageway is not corrugated.
``track.river`` then cuts the river bed and holds the bridge decks up: the
shortcut drives the bed, the main loop crosses on the decks.
"""
import math

import geom
from . import layout
from . import river

# Long-wave hills. The two frequencies are incommensurate so the lap does not
# sit on one contour. Peak of each term is its amplitude; they rarely add in
# full, and the masks below scale the sum down.
HILL_A = 0.23
HILL_B = 0.12
# Camber: height = -lateral * curvature * BANK_SCALE on the road.
# At the hairpin (curvature 1/4) the carriageway crossfall is about 0.07
# (under 5 degrees). The kerb is already in the fade, so it banks less.
BANK_SCALE = 0.28
# Camber is full on the carriageway and fades across the kerb to here. The
# fade is wide so a half-unit grass tile does not chord above the ribbon, and
# it ends before the inside of a hairpin (radius 4), where the nearest
# centre-line sample flips from one arm of the bend to the other.
BANK_FADE_END = 3.2
# Where the two roads are nearly equidistant, camber is blended across this
# gap in distance. A hard "nearest road" switch creases the field by more
# than SURFACE_LIFT, and the grass grid then pokes through the kerb.
CAMBER_BLEND = 2.0
# Verge ripple, applied only outside the kerb.
VERGE_A = 0.08
VERGE_B = 0.045
# Start straight, x = -22. The segment covers the grid (z ≈ 8 and the row
# behind it) and the finish gate just up the road (z ≈ 13). Inside
# SPAWN_FLAT of that segment the field is exactly zero; it blends back by
# SPAWN_FULL so the slope leaving the grid stays gentle.
SPAWN_X = -22.0
SPAWN_Z0 = 0.0
SPAWN_Z1 = 16.5
SPAWN_FLAT = 3.4
SPAWN_FULL = 8.0
# Ring distance (max(|x|, |z|)). Full height inside the start of the fade,
# exactly zero at and beyond PERIMETER_ZERO, which is inside the woods
# (WOODS_INNER is 27) and well clear of the cliff at 28.
PERIMETER_FADE_START = 23.0
PERIMETER_ZERO = 26.2
# How far a curvature sample looks along the road. A hard step at the
# tangent point would kink the mesh; this window blends the camber in.
CURVATURE_WINDOW = 2.5


def _smoothstep(edge0, edge1, x):
    """0 at and below ``edge0``, 1 at and above ``edge1``, smooth in between."""
    if x <= edge0:
        return 0.0
    if x >= edge1:
        return 1.0
    t = (x - edge0) / (edge1 - edge0)
    return t * t * (3.0 - 2.0 * t)


def _signed_curvature(road, s):
    """Signed heading change per unit at distance ``s``.

    Positive is a right turn (clockwise on the map, x right and z down),
    matching ``Road.bends``. On a circular bend this is ``1 / radius``.
    """
    d = CURVATURE_WINDOW
    if road.closed:
        t0 = road.tangent_at(s - d)
        t1 = road.tangent_at(s + d)
        span = 2.0 * d
    else:
        a = max(0.0, s - d)
        b = min(road.length, s + d)
        t0 = road.tangent_at(a)
        t1 = road.tangent_at(b)
        span = max(b - a, 1e-3)
    cross = t0[0] * t1[1] - t0[1] * t1[0]
    dot = max(-1.0, min(1.0, t0[0] * t1[0] + t0[1] * t1[1]))
    return math.atan2(cross, dot) / span


def _curvature_table(road, step=0.5):
    """Curvature sampled along ``road`` so each height query is a lerp."""
    n = max(1, int(math.ceil(road.length / step)))
    samples = [_signed_curvature(road, road.length * k / n) for k in range(n + 1)]
    return n, samples


def _curvature_at(table, road, s):
    n, samples = table
    if road.closed:
        s %= road.length
    else:
        s = max(0.0, min(road.length, s))
    if road.length <= 0.0:
        return 0.0
    f = s / road.length * n
    i = int(f)
    if i >= n:
        return samples[-1]
    t = f - i
    return samples[i] * (1.0 - t) + samples[i + 1] * t


def _road_index(road, cell=2.0):
    """Grid of centre-line samples for a fast nearest query on one road."""
    cells = {}
    for (x, z), s in zip(road.points, road.s):
        key = (int(math.floor(x / cell)), int(math.floor(z / cell)))
        cells.setdefault(key, []).append((x, z, s))
    return cell, cells


def _nearest_on(index, x, z, limit):
    """``(distance, s)`` of the nearest sample within ``limit``, or None."""
    cell, cells = index
    cx = int(math.floor(x / cell))
    cz = int(math.floor(z / cell))
    reach = int(math.ceil(limit / cell))
    best = None
    best_d2 = limit * limit
    for gx in range(cx - reach, cx + reach + 1):
        for gz in range(cz - reach, cz + reach + 1):
            for sx, sz, s in cells.get((gx, gz), ()):
                d2 = (sx - x) ** 2 + (sz - z) ** 2
                if d2 <= best_d2:
                    best_d2 = d2
                    best = (math.sqrt(d2), s)
    return best


_MAIN_CURVATURE = _curvature_table(layout.MAIN)
_BYPASS_CURVATURE = _curvature_table(layout.BYPASS)
_MAIN_GRID = _road_index(layout.MAIN)
_BYPASS_GRID = _road_index(layout.BYPASS)
_ROADS = (
    (layout.MAIN, _MAIN_CURVATURE, _MAIN_GRID),
    (layout.BYPASS, _BYPASS_CURVATURE, _BYPASS_GRID),
)


def _base_hill(x, z):
    """Long hills over the whole arena, independent of which road is nearest.

    A road-parameter sine would crease where the shortcut meets the loop,
    because the two distances disagree. World space does not.
    """
    return (HILL_A * math.sin(0.102 * x + 0.55) * math.cos(0.088 * z - 0.65)
            + HILL_B * math.sin(0.067 * z + 0.04 * x + 0.9))


def _verge_ripple(x, z):
    """Shorter undulation for the grass beside the road."""
    return (VERGE_A * math.sin(0.55 * x + 1.3) * math.sin(0.47 * z + 0.4)
            + VERGE_B * math.cos(0.31 * x - 0.36 * z))


def _spawn_weight(x, z):
    """0 on the start grid, 1 once the road has left it."""
    if z < SPAWN_Z0:
        dz = SPAWN_Z0 - z
    elif z > SPAWN_Z1:
        dz = z - SPAWN_Z1
    else:
        dz = 0.0
    return _smoothstep(SPAWN_FLAT, SPAWN_FULL, math.hypot(x - SPAWN_X, dz))


def _perimeter_weight(x, z):
    """1 in the arena, exactly 0 by the woods so the cliff still starts at y = 0."""
    ring = max(abs(x), abs(z))
    if ring >= PERIMETER_ZERO:
        return 0.0
    return 1.0 - _smoothstep(PERIMETER_FADE_START, PERIMETER_ZERO, ring)


def _road_camber(x, z, road, table, s):
    """Camber from one road at the centre-line sample ``s``.

    ``lateral`` is to the right of the heading. Curvature is positive for a
    right turn, so ``-lateral * curvature`` is positive on the outside.
    """
    px, pz = road.point_at(s)
    tx, tz = road.tangent_at(s)
    lateral = (x - px) * (-tz) + (z - pz) * tx
    dist = math.hypot(x - px, z - pz)
    influence = 1.0 - _smoothstep(layout.ROAD_HALF_WIDTH, BANK_FADE_END, dist)
    curv = _curvature_at(table, road, s)
    return dist, -lateral * curv * BANK_SCALE * influence


def _camber_and_clearance(x, z):
    """``(camber height, distance to the nearest centre line)``.

    Both roads contribute. The weights slide from one road to the other as
    their distances cross, so the seam is a ramp instead of a step. Distance
    is to the nearest centre sample (within half a sample of the true foot).
    """
    samples = []
    for road, table, index in _ROADS:
        hit = _nearest_on(index, x, z, BANK_FADE_END)
        if hit is None:
            continue
        dist, bank = _road_camber(x, z, road, table, hit[1])
        samples.append((dist, bank))
    if not samples:
        # Far from both roads: no camber, and the verge ripple is fully on.
        return 0.0, BANK_FADE_END + 1.0
    samples.sort(key=lambda item: item[0])
    if len(samples) == 1:
        return samples[0][1], samples[0][0]
    (d0, b0), (d1, b1) = samples[0], samples[1]
    share = _smoothstep(0.0, CAMBER_BLEND, d1 - d0)
    weight = 0.5 + 0.5 * share
    return b0 * weight + b1 * (1.0 - weight), d0


def terrain_height(x, z):
    """Ground height at ``(x, z)`` in model units.

    Zero on the start grid and from the woods outward. Elsewhere: long hills,
    bend camber near a road, and a grass ripple outside the kerb. The river
    bed is cut into that field, except on the main-loop bridge decks, which
    stay at least ``river.DECK_Y`` so the loop crosses above the water.
    """
    spawn = _spawn_weight(x, z)
    edge = _perimeter_weight(x, z)
    if spawn == 0.0 or edge == 0.0:
        return 0.0
    bank, dist = _camber_and_clearance(x, z)
    # Ripple starts once the camber has finished fading. Stacking the two
    # ramps on one half-unit tile chords the grass up through the kerb ribbon.
    verge_w = _smoothstep(BANK_FADE_END, BANK_FADE_END + 2.0, dist)
    base = (_base_hill(x, z) + bank + _verge_ripple(x, z) * verge_w) * spawn * edge
    # spawn * edge is already in ``base``. Passing it again keeps the channel
    # from digging back through the flat grid or the woods fade.
    return river.carve(x, z, base, spawn * edge)


def install():
    """Point ``geom.height_at`` at this track's terrain. Safe to call again."""
    geom.set_height_fn(terrain_height)
