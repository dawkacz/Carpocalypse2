"""Perimeter blockers and per-tile ground materials."""
import math

from track import layout as track_layout

from track.constants import (
    PINE_HOUSE_CLEARANCE,
    PINE_ROWS,
    PINE_SPACING,
    PINE_TREE_CLEARANCE,
    PEAK_DEPTH,
    PEAK_HEIGHTS,
    PEAK_STEP,
    PEAK_WIDTH,
    TRACK_BARNS,
    TRACK_HOUSES,
    TRACK_SHOPS,
    TRACK_TREES,
    WALL_HEIGHT,
    WALL_INNER,
    WALL_OUTER,
    WALL_SEGMENT,
    WOODS_INNER,
)

def track_ground_material(x, z, i, j):
    """Ground material for the tile centred at (x, z), tile indices (i, j).

    Rock under the cliff and mountains, forest floor under the woods; inside
    that ring the v2 track layout in ``track_layout.ground_material`` (road,
    kerbs, finish line, grass checkerboard) wins."""
    ring = max(abs(x), abs(z))
    if ring >= WALL_INNER:
        return "ROCKGND.MAT"
    if ring >= WOODS_INNER:
        return "FOREST.MAT"
    return track_layout.ground_material(x, z, i, j)


def ring_points(distance, step, offset=0.0):
    """Points spaced ``step`` apart around the square ring ``distance`` from
    the centre, as (x, z). Each side runs from one corner (exclusive) to the
    next, so no point is listed twice; ``offset`` shifts the pattern along
    the ring's sides."""
    count = int(round(2 * distance / step))
    pts = []
    for k in range(count):
        a = -distance + (k * 2 * distance / count + offset) % (2 * distance)
        pts += [(a, -distance), (distance, a), (-a, distance), (-distance, -a)]
    return pts


def perimeter_pines():
    """(x, z) of every pine in the woods: PINE_ROWS rings of PINE_SPACING,
    each ring shifted half a step from the one before, minus the spots that
    a house, tree, shop or barn already occupies."""
    pines = []
    # Shops / barns sit near the edge of the v2 track (ring ~26.8); their
    # footprints reach into the woods band, so leave the same gap as for houses.
    sheds = list(TRACK_SHOPS) + list(TRACK_BARNS)
    for row, distance in enumerate(PINE_ROWS):
        for x, z in ring_points(distance, PINE_SPACING, row * PINE_SPACING / 2):
            near_house = any(abs(x - hx) < PINE_HOUSE_CLEARANCE and abs(z - hz) < PINE_HOUSE_CLEARANCE
                             for hx, hz, _ in TRACK_HOUSES)
            near_tree = any(abs(x - tx) < PINE_TREE_CLEARANCE and abs(z - tz) < PINE_TREE_CLEARANCE
                            for tx, tz in TRACK_TREES)
            near_shed = any(abs(x - sx) < PINE_HOUSE_CLEARANCE and abs(z - sz) < PINE_HOUSE_CLEARANCE
                            for sx, sz in sheds)
            if not (near_house or near_tree or near_shed):
                pines.append((x, z))
    return pines


def add_pyramid(mesh, centre, half_x, half_z, y0, y1, material):
    """A four-sided pyramid with a rectangular base at height ``y0`` and its
    apex at height ``y1`` over ``centre`` (x, z)."""
    cx, cz = centre
    base = [(cx + sx * half_x, y0, cz + sz * half_z) for sx, sz in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    mesh.convex(base + [(cx, y1, cz)], [(0, 1, 2, 3)] + [(k, (k + 1) % 4, 4) for k in range(4)], material)


def add_perimeter(mesh):
    """Close the ground square with the perimeter blockers (see WOODS_INNER):
    the rock wall as boxes of at most WALL_SEGMENT, mountain peaks with snow
    caps on it, and the pines in front. The east / west walls stop at the
    ends of the north / south ones, so the ring has no overlaps and no gap."""
    n = int(math.ceil(2 * WALL_OUTER / WALL_SEGMENT))
    for k in range(n):
        a0 = -WALL_OUTER + 2 * WALL_OUTER * k / n
        a1 = -WALL_OUTER + 2 * WALL_OUTER * (k + 1) / n
        for sign in (-1, 1):
            lo, hi = sorted((sign * WALL_INNER, sign * WALL_OUTER))
            mesh.box((a0, 0, lo), (a1, WALL_HEIGHT, hi), "CLIFF.MAT")
    n = int(math.ceil(2 * WALL_INNER / WALL_SEGMENT))
    for k in range(n):
        a0 = -WALL_INNER + 2 * WALL_INNER * k / n
        a1 = -WALL_INNER + 2 * WALL_INNER * (k + 1) / n
        for sign in (-1, 1):
            lo, hi = sorted((sign * WALL_INNER, sign * WALL_OUTER))
            mesh.box((lo, 0, a0), (hi, WALL_HEIGHT, a1), "CLIFF.MAT")
    mid = (WALL_INNER + WALL_OUTER) / 2
    peaks = []  # (centre x, centre z, half x, half z)
    steps = int(WALL_INNER // PEAK_STEP)
    for k in range(-steps, steps + 1):
        a = k * PEAK_STEP
        peaks += [(a, -mid, PEAK_WIDTH / 2, PEAK_DEPTH / 2), (a, mid, PEAK_WIDTH / 2, PEAK_DEPTH / 2),
                  (-mid, a, PEAK_DEPTH / 2, PEAK_WIDTH / 2), (mid, a, PEAK_DEPTH / 2, PEAK_WIDTH / 2)]
    peaks += [(sx * mid, sz * mid, PEAK_DEPTH / 2, PEAK_DEPTH / 2) for sx in (-1, 1) for sz in (-1, 1)]
    for i, (px, pz, hx, hz) in enumerate(peaks):
        top = PEAK_HEIGHTS[i % len(PEAK_HEIGHTS)]
        add_pyramid(mesh, (px, pz), hx, hz, WALL_HEIGHT, top, "ROCK.MAT")
        # The snow cap is the top third of the same pyramid, grown a little
        # so its faces do not fight the rock's for the same pixels.
        f = 2.0 / 3.0
        add_pyramid(mesh, (px, pz), hx * (1 - f) * 1.04, hz * (1 - f) * 1.04,
                    WALL_HEIGHT + f * (top - WALL_HEIGHT) - 0.02, top + 0.01, "SNOW.MAT")
    for x, z in perimeter_pines():
        add_pyramid(mesh, (x, z), 0.3, 0.3, 0.0, 0.55, "PINE.MAT")
        add_pyramid(mesh, (x, z), 0.2, 0.2, 0.4, 0.85, "PINE.MAT")
