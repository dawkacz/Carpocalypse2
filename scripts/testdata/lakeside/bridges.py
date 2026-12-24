"""The plank bridge over the lake and the stone bridge over its outflow.

Both are part of the track columns' own models, in world units, because cars
drive on them. ``build(add)`` hands every triangle to ``add(tri, texture)``;
a triangle is three (point, (u, v)).
"""
import math

from lakeside import layout as L, paths
from lakeside.assets import ground
from lakeside.constants import METRE

BAY = 0.72                    # units between the pairs of posts (3.8 m)
DECK_THICK, BEAM = 0.016, 0.055
KERB_W, KERB_H = 0.022, 0.024     # timber edge of the deck
PLANKS_M, BOARDS_M, BARK_M = 3.0, 3.0, 2.0


def quad(add, a, b, c, d, texture, uvs):
    """Two triangles; the corners anticlockwise seen from the front."""
    add(((a, uvs[0]), (b, uvs[1]), (c, uvs[2])), texture)
    add(((a, uvs[0]), (c, uvs[2]), (d, uvs[3])), texture)


def _cross_section(s, lat, y):
    x, z = L.BRIDGE.offset_at(s, lat)
    return (x, y, z)


def _post(add, x, z, y0, y1, r, sides=6):
    """An upright log with a flat top."""
    ring = [(x + r * math.cos(2 * math.pi * k / sides), z - r * math.sin(2 * math.pi * k / sides)) for k in range(sides)]
    v = (y1 - y0) / (BARK_M * METRE)
    for k in range(sides):
        (ax, az), (bx, bz) = ring[k], ring[(k + 1) % sides]
        u0, u1 = 0.7 * k / sides, 0.7 * (k + 1) / sides
        quad(add, (ax, y0, az), (bx, y0, bz), (bx, y1, bz), (ax, y1, az), "BARK", [(u0, v), (u1, v), (u1, 0), (u0, 0)])
    for k in range(1, sides - 1):
        add(tuple(((ring[j][0], y1, ring[j][1]), (0.1 + ring[j][0] % 0.1, 0.1 + ring[j][1] % 0.1)) for j in (0, k, k + 1)), "BOARDS")


def bays():
    """Distances along BRIDGE of its pairs of posts."""
    n = round((paths.DECK[1] - paths.DECK[0]) / BAY)
    return [paths.DECK[0] + (paths.DECK[1] - paths.DECK[0]) * k / n for k in range(n + 1)]


def plank_bridge(add):
    """Deck, timber edges, beams and posts."""
    half, w = L.BRIDGE_HALF, L.BRIDGE
    stops = bays()
    fine = []
    for a, b in zip(stops, stops[1:]):
        parts = 2 if w.radius_at((a + b) / 2) is not None or abs(paths.deck_height((a + b) / 2) - (paths.deck_height(a) + paths.deck_height(b)) / 2) > 0.003 else 1
        fine += [a + (b - a) * k / parts for k in range(parts)]
    fine.append(stops[-1])
    tile, wide = PLANKS_M * METRE, 2 * half / (PLANKS_M * METRE)
    for a, b in zip(fine, fine[1:]):
        ya, yb = paths.deck_height(a), paths.deck_height(b)
        va, vb = a / tile, b / tile
        at = _cross_section
        # Seen from above along the way, + lateral is right.
        quad(add, at(a, -half, ya), at(a, half, ya), at(b, half, yb), at(b, -half, yb), "PLANKS", [(0, -va), (wide, -va), (wide, -vb), (0, -vb)])
        low = DECK_THICK + BEAM
        quad(add, at(a, half, ya - low), at(a, -half, ya - low), at(b, -half, yb - low), at(b, half, yb - low), "BOARDS", [(0, va), (1, va), (1, vb), (0, vb)])
        for side in (-1, 1):
            o, i = side * (half + 0.004), side * (half - KERB_W)
            face = [at(a, o, ya - low), at(b, o, yb - low), at(b, o, yb + KERB_H), at(a, o, ya + KERB_H)]
            uv = [(0.0, va), (0.0, vb), (0.18, vb), (0.18, va)]
            quad(add, *(face if side > 0 else face[::-1]), "BOARDS", uv if side > 0 else uv[::-1])
            top = [at(a, i, ya + KERB_H), at(a, o, ya + KERB_H), at(b, o, yb + KERB_H), at(b, i, yb + KERB_H)]
            uv = [(0.3, va), (0.35, va), (0.35, vb), (0.3, vb)]
            quad(add, *(top if side > 0 else top[::-1]), "BOARDS", uv if side > 0 else uv[::-1])
            back = [at(b, i, yb), at(a, i, ya), at(a, i, ya + KERB_H), at(b, i, yb + KERB_H)]
            uv = [(0.4, vb), (0.4, va), (0.45, va), (0.45, vb)]
            quad(add, *(back if side > 0 else back[::-1]), "BOARDS", uv if side > 0 else uv[::-1])
    g = ground()
    for s in stops[1:-1]:
        y = paths.deck_height(s)
        for side in (-1, 1):
            x, z = w.offset_at(s, side * (half + 0.024))
            foot = g.height(x, z)
            if y - foot < 0.09:
                continue                    # the boardwalk lies on the ground
            _post(add, x, z, max(foot, -0.45) - 0.05, y + 0.030, 0.024)


def railing():
    """Placements (model, x, y, z, yaw) of the railing: both sides of every
    bay that hangs over water, two bays to a section where the deck is
    straight enough."""
    g, stops, out = ground(), bays(), []

    def over_water(k):
        if k + 1 >= len(stops):
            return False
        m = (stops[k] + stops[k + 1]) / 2
        return paths.deck_height(m) - g.height(*L.BRIDGE.point_at(m)) > 0.30
    k = 0
    while k < len(stops) - 1:
        if not over_water(k):
            k += 1
            continue
        level = lambda j: paths.deck_height(stops[min(j, len(stops) - 1)])
        two = over_water(k + 1) and abs(level(k) - 2 * level(k + 1) + level(k + 2)) < 0.01
        a, b = stops[k], stops[k + 2 if two else k + 1]
        for side in (-1, 1):
            lat = side * (L.BRIDGE_HALF - 0.011)
            (x0, z0), (x1, z1) = L.BRIDGE.offset_at(a, lat), L.BRIDGE.offset_at(b, lat)
            y = (paths.deck_height(a) + paths.deck_height(b)) / 2 + KERB_H
            out.append(("BRAIL2" if two else "BRAIL", (x0 + x1) / 2, y, (z0 + z1) / 2, math.degrees(math.atan2(-(z1 - z0), x1 - x0)) % 360))
        k += 2 if two else 1
    return out


# The stone bridge: where MAIN crosses the outflow, and how far its parapets go.
STONE_REACH = 1.9


def crossing():
    """Distance along MAIN of the middle of the stream."""
    s0 = L.MAIN.closest_s(43.0, 4.0)
    return min((s0 + k / 20 for k in range(-60, 61)), key=lambda s: L.outline_distance(L.STREAM_LINE, *L.MAIN.point_at(s), False))


def stone_bridge(add):
    """Parapets of fieldstone with a slab coping, and the arch's mouth on both
    faces of the road's embankment."""
    s0, g = crossing(), ground()
    tw, th = 3.2 * METRE, 1.6 * METRE
    inner, outer, high = L.ROAD_HALF + 0.31, L.ROAD_HALF + 0.38, 0.15
    n = 8
    for side in (-1, 1):
        def at(s, lat, y):
            x, z = L.MAIN.offset_at(s, side * lat)
            return (x, y, z)

        def put(q, texture, uv):
            quad(add, *(q if side > 0 else q[::-1]), texture, uv if side > 0 else uv[::-1])
        foot = -0.35
        for k in range(n):
            a, b = (s0 + STONE_REACH * (2 * j / n - 1) for j in (k, k + 1))
            ya, yb = (g.height(*L.MAIN.point_at(s)) + high for s in (a, b))
            ua, ub = a / tw, b / tw
            put([at(a, outer, foot), at(b, outer, foot), at(b, outer, yb), at(a, outer, ya)], "FIELDSTONE",
                [(ua, (ya - foot) / th), (ub, (yb - foot) / th), (ub, 0), (ua, 0)])
            put([at(b, inner, yb - high - 0.1), at(a, inner, ya - high - 0.1), at(a, inner, ya), at(b, inner, yb)], "FIELDSTONE",
                [(ub, (high + 0.1) / th), (ua, (high + 0.1) / th), (ua, 0), (ub, 0)])
            c = 0.025
            i, o = inner - 0.018, outer + 0.018
            v = lambda s: s / (3 * METRE)
            put([at(a, i, ya + c), at(a, o, ya + c), at(b, o, yb + c), at(b, i, yb + c)], "SLABS", [(0, v(a)), (0.2, v(a)), (0.2, v(b)), (0, v(b))])
            put([at(a, o, ya), at(b, o, yb), at(b, o, yb + c), at(a, o, ya + c)], "SLABS", [(0, v(a)), (0, v(b)), (0.05, v(b)), (0.05, v(a))])
            put([at(b, i, yb), at(a, i, ya), at(a, i, ya + c), at(b, i, yb + c)], "SLABS", [(0, v(b)), (0, v(a)), (0.05, v(a)), (0.05, v(b))])
        for end, sgn in ((s0 - STONE_REACH, -1), (s0 + STONE_REACH, 1)):
            y = g.height(*L.MAIN.point_at(end)) + high + 0.025
            q = [at(end, inner - 0.018, y - high - 0.2), at(end, outer + 0.018, y - high - 0.2), at(end, outer + 0.018, y), at(end, inner - 0.018, y)]
            uv = [(0, 0.8), (0.15, 0.8), (0.15, 0), (0, 0)]
            put(q if sgn < 0 else q[::-1], "FIELDSTONE", uv if sgn < 0 else uv[::-1])
        # The arch: dark water-level mouth ringed with dressed stone.
        r, mid, m = 0.36, 0.02, 10
        lat = outer + 0.006
        arc = [(r * math.cos(math.pi * k / m), r * math.sin(math.pi * k / m)) for k in range(m + 1)]
        rim = [(1.22 * p, 1.22 * q) for p, q in arc]
        for k in range(m):
            (p0, q0), (p1, q1) = arc[k], arc[k + 1]
            tri = [at(s0 + p0, lat, mid + q0), at(s0 + p1, lat, mid + q1), at(s0, lat, mid)]
            uv = [(0.5, 0.5)] * 3
            order = (0, 1, 2) if side < 0 else (0, 2, 1)
            add(tuple((tri[j], uv[j]) for j in order), "BLACK")
            (e0, f0), (e1, f1) = rim[k], rim[k + 1]
            q = [at(s0 + p0, lat, mid + q0), at(s0 + e0, lat, mid + f0), at(s0 + e1, lat, mid + f1), at(s0 + p1, lat, mid + q1)]
            uv = [(0, k * 0.33), (0.12, k * 0.33), (0.12, k * 0.33 + 0.3), (0, k * 0.33 + 0.3)]
            put(q, "SLABS", uv)
        # And down to the stream's bed.
        q = [at(s0 + r, lat, -0.35), at(s0 - r, lat, -0.35), at(s0 - r, lat, mid), at(s0 + r, lat, mid)]
        put(q[::-1], "BLACK", [(0.5, 0.5)] * 4)


def build(add):
    plank_bridge(add)
    stone_bridge(add)
