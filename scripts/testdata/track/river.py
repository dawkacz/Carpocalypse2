"""River, bridges and the underwater stretch of the infield shortcut.

The offroad alternative (``layout.BYPASS``) is the road that drives under the
water. The main loop crosses the same river on bridges and stays dry. A short
infield span also crosses above the underwater stretch, so a car can go over
the river there; most of that stretch has only the water sheet overhead.

The bed is a dip in ``elevation.terrain_height`` (``carve``). The water sheet
is a separate, nearly horizontal mesh whose material name starts with ``!``.
The engine treats that prefix as non-solid water: the car drives through the
sheet, and the face sets the water plane (``water_d``) when its normal is
nearly vertical. The second character is not ``!``, so a fully submerged car
is not treated as drowned.

Heights are model units (1 unit = 6.9 m). The bed is 0.54 below the
water, deep enough that a car on it and its chase camera are both under the
sheet, and the banks are wide enough that the grade stays under the 0.12 the
rest of the track uses. ``track.water`` textures the sheet and fills the
river under it with underwater special volumes.
"""
import math

from . import layout

# Water plane and the driving bed. The sheet sits above the bed and below
# the bridge decks. BED_Y is inside the ±0.55 cap the rest of the field uses.
# 0.54 below the sheet is about 3.7 m. The chase camera rides at least
# generators.core.CAMERA_PUSH (0.36) above the bed, so it stays under the
# sheet too; at the old 0.34 depth (and 0.6 push) it sat on the water plane.
WATER_Y = 0.06
BED_Y = -0.48
# Deck surface where the dry road would sit in the channel. High enough that
# a car on the bed clears the deck (~0.7, about 5 m).
DECK_Y = 0.22
# Full depth this close to a deep centre sample; gone by BANK_OUTER.
BED_INNER = 1.55
BANK_OUTER = 5.4
# Water sheet is narrower than the flat bed, so its edges stay on the bed
# instead of cutting the banks.
WATER_HALF = 1.35
# Shortcut stations. Depth is 0 at the outer ends of the ramps and 1 between
# FULL0 and FULL1. The ramps are long so the grade along the shortcut stays
# gentle; the river arms leave from the deep section, not from the junctions.
# 12 units of ramp keep the dip's curvature low enough that no half-unit grass
# triangle pokes through the shortcut's kerb ribbon at the bottom.
RAMP0 = 5.0
FULL0 = 17.0
FULL1 = 31.0
RAMP1 = 45.0
# Where the arms meet the shortcut, and where they end (past the main loop).
UP_JOIN_S = 18.0
UP_FAR = (10.0, -22.8)    # outside the esses
DOWN_JOIN_S = 25.0
# North of the shortcut first, so the arm does not cut back across the
# shortcut's climb out of the river, then out over the bottom straight.
DOWN_WAY = ((0.4, 17.6),)
DOWN_FAR = (15.5, 23.5)   # outside the bottom straight, east of the checkpoint at x = 2
# Infield bridge: one span across the underwater shortcut, not the whole of it.
INFIELD_S = 24.0
INFIELD_ALONG = 1.15   # half-length along the river
INFIELD_DECK_HALF = 3.1
INFIELD_RAMP_END = 6.4
# Main-road deck: the carriageway and kerb, and how far along the loop a
# crossing still counts (so a deck does not follow the river off down the road).
DECK_LATERAL = layout.REACH + 0.45
# The hump is full over the deep water. It then fades out to just past the
# last of the channel, which ``_deck_reach`` measures per crossing: stopping
# the mask while the road is still in the channel drops the carriageway off
# a lip.
DECK_FULL = 3.0
# Rails span the wetted width, not the whole bank.
RAIL_HALF = 4.2
# Sample step for the centreline and the sheets. Short enough that the
# renderer, which drops oversized polygons, keeps every quad.
SAMPLE = 0.8

WATER_MATERIAL = "!WATER.MAT"
BED_MATERIAL = "RIVERBED.MAT"
BRIDGE_MATERIAL = "BRIDGE.MAT"


def _smoothstep(edge0, edge1, x):
    """0 at and below ``edge0``, 1 at and above ``edge1``, smooth in between."""
    if x <= edge0:
        return 0.0
    if x >= edge1:
        return 1.0
    t = (x - edge0) / (edge1 - edge0)
    return t * t * (3.0 - 2.0 * t)


def _fillet(points, radius):
    """Open polyline with a circular fillet of ``radius`` at each interior point.

    A sharp corner narrower than the water sheet folds the ribbon into a
    bowtie, and one of the triangles then points down. The fillet keeps the
    inner edge from crossing.
    """
    if len(points) < 3:
        return list(points)
    out = [points[0]]
    for i in range(1, len(points) - 1):
        ax, az = points[i - 1]
        bx, bz = points[i]
        cx, cz = points[i + 1]
        v1x, v1z = ax - bx, az - bz
        v2x, v2z = cx - bx, cz - bz
        l1 = math.hypot(v1x, v1z) or 1.0
        l2 = math.hypot(v2x, v2z) or 1.0
        u1 = (v1x / l1, v1z / l1)
        u2 = (v2x / l2, v2z / l2)
        cos_phi = max(-1.0, min(1.0, u1[0] * u2[0] + u1[1] * u2[1]))
        phi = math.acos(cos_phi)
        if phi < 0.15 or phi > math.pi - 0.15:
            out.append(points[i])
            continue
        tangent = min(radius / math.tan(phi / 2.0), l1 * 0.45, l2 * 0.45)
        used_r = tangent * math.tan(phi / 2.0)
        t_in = (bx + u1[0] * tangent, bz + u1[1] * tangent)
        t_out = (bx + u2[0] * tangent, bz + u2[1] * tangent)
        bisx, bisz = u1[0] + u2[0], u1[1] + u2[1]
        bl = math.hypot(bisx, bisz) or 1.0
        centre = (bx + bisx / bl * used_r / math.sin(phi / 2.0),
                  bz + bisz / bl * used_r / math.sin(phi / 2.0))
        a0 = math.atan2(t_in[1] - centre[1], t_in[0] - centre[0])
        a1 = math.atan2(t_out[1] - centre[1], t_out[0] - centre[0])
        sweep = (a1 - a0 + math.pi) % (2.0 * math.pi) - math.pi
        steps = max(2, int(math.ceil(abs(used_r * sweep) / SAMPLE)))
        out.append(t_in)
        for k in range(1, steps):
            a = a0 + sweep * k / steps
            out.append((centre[0] + used_r * math.cos(a), centre[1] + used_r * math.sin(a)))
        out.append(t_out)
    out.append(points[-1])
    return out


def _append_line(pts, x0, z0, x1, z1, w):
    """Add weighted samples from (x0, z0) up to but not including (x1, z1)."""
    span = math.hypot(x1 - x0, z1 - z0)
    n = max(1, int(math.ceil(span / SAMPLE)))
    for k in range(n):
        t = k / n
        pts.append((x0 + (x1 - x0) * t, z0 + (z1 - z0) * t, w))


def _dedupe(pts):
    """Drop samples that sit on the previous one (joins are emitted twice)."""
    out = []
    for p in pts:
        if not out or math.hypot(p[0] - out[-1][0], p[1] - out[-1][1]) > 1e-3:
            out.append(p)
    return out


def _depth_along(s):
    """Bed weight along the shortcut: 0 outside the ramps, 1 on the underwater run."""
    if s <= RAMP0 or s >= RAMP1:
        return 0.0
    down = _smoothstep(RAMP0, FULL0, s)
    up = 1.0 - _smoothstep(FULL1, RAMP1, s)
    return down * up


def centreline():
    """Deep-river centre as (x, z), the up arm, the underwater shortcut, then the down arm.

    The chains meet at the joins. Callers that draw a ribbon should use
    ``water_chains`` so a join in the middle of the shortcut is not drawn as
    a chord back along the road.
    """
    pts = []
    for chain in water_chains():
        pts.extend(chain)
    return _dedupe(pts)


def water_chains():
    """Each water-sheet chain as (x, z) samples. The shortcut chain is only the deep run."""
    up, bypass, down = _polylines()
    return (
        [(x, z) for x, z, _w in up],
        [(x, z) for x, z, w in bypass if w >= 0.92],
        [(x, z) for x, z, _w in down],
    )


_CACHE = {}


def _polylines():
    """The up arm, the weighted shortcut and the down arm, as separate chains.

    Kept separate so a nearest-segment query cannot take a shortcut across
    the gap between an arm and the dry end of a ramp.
    """
    if "lines" not in _CACHE:
        up = []
        join = layout.BYPASS.point_at(UP_JOIN_S)
        _append_line(up, UP_FAR[0], UP_FAR[1], join[0], join[1], 1.0)
        up.append((join[0], join[1], 1.0))
        bypass = []
        s = RAMP0
        while s < RAMP1 - 1e-6:
            x, z = layout.BYPASS.point_at(s)
            bypass.append((x, z, _depth_along(s)))
            s += SAMPLE
        x, z = layout.BYPASS.point_at(RAMP1)
        bypass.append((x, z, 0.0))
        down = []
        join = layout.BYPASS.point_at(DOWN_JOIN_S)
        rounded = _fillet((join,) + DOWN_WAY + (DOWN_FAR,), radius=3.6)
        cursor = rounded[0]
        down.append((cursor[0], cursor[1], 1.0))
        for way in rounded[1:]:
            _append_line(down, cursor[0], cursor[1], way[0], way[1], 1.0)
            cursor = way
        down.append((cursor[0], cursor[1], 1.0))
        _CACHE["lines"] = (_dedupe(up), _dedupe(bypass), _dedupe(down))
    return _CACHE["lines"]


def _cached_centreline():
    if "pts" not in _CACHE:
        _CACHE["pts"] = centreline()
    return _CACHE["pts"]


def _segment_hit(x, z, x0, z0, w0, x1, z1, w1):
    """``(distance, weight)`` of the closest point of one weighted segment."""
    vx, vz = x1 - x0, z1 - z0
    length2 = vx * vx + vz * vz
    if length2 <= 1e-8:
        return math.hypot(x - x0, z - z0), w0
    t = ((x - x0) * vx + (z - z0) * vz) / length2
    if t < 0.0:
        t = 0.0
    elif t > 1.0:
        t = 1.0
    d = math.hypot(x - (x0 + vx * t), z - (z0 + vz * t))
    return d, w0 * (1.0 - t) + w1 * t


def river_distance(x, z):
    """Distance from (x, z) to the nearest deep-river or ramp sample."""
    best = 1e9
    for line in _polylines():
        for a, b in zip(line, line[1:]):
            d, _w = _segment_hit(x, z, a[0], a[1], a[2], b[0], b[1], b[2])
            if d < best:
                best = d
    return best


def depression(x, z):
    """0 outside the banks, 1 on the flat bed.

    The nearest channel segment wins, and its own weight is faded by the
    distance to it. Taking the deepest segment instead lets the flat bed of
    the underwater run cover the later centreline where the shortcut curves
    out of that bed, and the climb then follows the bank's cross-slope
    (about 0.13) rather than the ramp.
    """
    best_d = 1e9
    best_w = 0.0
    for line in _polylines():
        for a, b in zip(line, line[1:]):
            d, w = _segment_hit(x, z, a[0], a[1], a[2], b[0], b[1], b[2])
            if d < best_d - 1e-6 or (abs(d - best_d) <= 1e-6 and w > best_w):
                best_d = d
                best_w = w
    if best_d >= BANK_OUTER or best_w <= 0.0:
        return 0.0
    lat = 1.0 - _smoothstep(BED_INNER, BANK_OUTER, best_d)
    return best_w * lat


def _road_hit(road, x, z):
    """``(distance, s)`` of the nearest centre sample of ``road``."""
    s = road.closest_s(x, z)
    px, pz = road.point_at(s)
    return math.hypot(px - x, pz - z), s


def main_crossings():
    """Where the river crosses the main loop: ``(s, x, z)`` on that centreline.

    A crossing is a run of centreline samples that come within the carriageway
    of the loop. The two ends of the river are built to do that once each.
    """
    hits = []
    for line in _polylines():
        run = []
        for x, z, w in line:
            # Ramps have a low weight and end on the main loop. Only the deep
            # channel (the arms and the underwater shortcut) can be a bridge.
            if w < 0.85:
                if run:
                    hits.append(min(run))
                    run = []
                continue
            dist, s = _road_hit(layout.MAIN, x, z)
            if dist < layout.ROAD_HALF_WIDTH + 0.35:
                run.append((dist, s, x, z))
            elif run:
                hits.append(min(run))
                run = []
        if run:
            hits.append(min(run))
    # min() is on distance, then s. Return the road station of each run.
    found = [(s, layout.MAIN.point_at(s)[0], layout.MAIN.point_at(s)[1]) for _d, s, _x, _z in hits]
    return found


def _crossings():
    if "cross" not in _CACHE:
        _CACHE["cross"] = main_crossings()
    return _CACHE["cross"]


def _along_main(s, s_cross):
    """Shortest distance along the closed main loop between two stations."""
    d = abs(s - s_cross)
    return min(d, layout.MAIN.length - d)


def _deck_reach(s_cross):
    """How far along the loop the hump must run so it outlasts the channel."""
    if "reach" not in _CACHE:
        _CACHE["reach"] = {}
    if s_cross in _CACHE["reach"]:
        return _CACHE["reach"][s_cross]
    reach = DECK_FULL + 2.0
    for sign in (-1.0, 1.0):
        walked = 0.0
        while walked < 22.0:
            walked += 0.5
            x, z = layout.MAIN.point_at(s_cross + sign * walked)
            if depression(x, z) < 0.04:
                break
        reach = max(reach, walked + 1.5)
    _CACHE["reach"][s_cross] = reach
    return reach


def bridge_deck_weight(x, z):
    """1 on a main-road bridge deck, 0 once the road has left the river.

    The deck is the loop's carriageway and kerb where a deep arm passes
    underneath. The shortcut is not a deck: it is the bed. The weight fades
    with the channel, so the hump is the width of the river rather than a
    step at the end of a long span.
    """
    dist, s = _road_hit(layout.MAIN, x, z)
    if dist > DECK_LATERAL:
        return 0.0
    best = 0.0
    for s_cross, _cx, _cz in _crossings():
        along = _along_main(s, s_cross)
        reach = _deck_reach(s_cross)
        if along >= reach:
            continue
        along_w = 1.0 - _smoothstep(DECK_FULL, reach, along)
        lat_w = 1.0 - _smoothstep(layout.REACH, DECK_LATERAL, dist)
        best = max(best, along_w * lat_w)
    return best


def carve(x, z, base, mask=1.0):
    """``base`` with the river bed cut in, and bridge decks held up.

    ``base`` is the dry terrain (hills, camber, verge). ``mask`` is 0 on the
    start grid and at the woods, so the channel cannot open a gap under the
    cliff or park the grid on a slope. On the bed the result is ``BED_Y``
    (or ``base`` when that is already lower). On a bridge deck the river is
    not cut, and the surface is lifted to at least ``DECK_Y`` so the deck
    stays above the water with room for a car underneath.
    """
    if mask <= 0.0:
        return base
    deck = bridge_deck_weight(x, z)
    # On the deck the road is not cut at all: an oblique crossing would
    # otherwise drop the carriageway off the end of the hump into the bed.
    if deck > 0.0:
        lifted = base if base > DECK_Y else DECK_Y
        return base * (1.0 - deck) + lifted * deck
    dep = depression(x, z) * mask
    if dep <= 0.0:
        return base
    bed = base if base < BED_Y else BED_Y
    return base * (1.0 - dep) + bed * dep


def _quad(mesh, corners, material, uv=None):
    """One upward quad. ``corners`` are CCW from above.

    ``uv`` maps a corner's world (x, z) to its texture coordinates; without
    it the quad is untextured (flat colour).
    """
    if material not in mesh.materials:
        mesh.materials.append(material)
    mat = mesh.materials.index(material) + 1
    base = len(mesh.vertices)
    mesh.vertices += [(x, y, z) for x, y, z in corners]
    if uv is not None:
        for k, (x, _y, z) in enumerate(corners):
            mesh.vertex_uvs[base + k] = uv(x, z)
    mesh.faces += [(base, base + 1, base + 2), (base, base + 2, base + 3)]
    mesh.face_materials += [mat, mat]


def _ribbon(mesh, samples, half, y, material, uv=None):
    """A horizontal strip of quads along ``samples`` (x, z), half-width ``half``.

    ``uv`` is passed to ``_quad`` (texture coordinates from world x, z).
    """
    frames = []
    for i, (x, z) in enumerate(samples):
        if i + 1 < len(samples):
            nx, nz = samples[i + 1]
            tx, tz = nx - x, nz - z
        else:
            px, pz = samples[i - 1]
            tx, tz = x - px, z - pz
        n = math.hypot(tx, tz) or 1.0
        rx, rz = -tz / n, tx / n  # right of the heading
        frames.append((x, z, rx, rz))
    for i in range(len(frames) - 1):
        x0, z0, rx0, rz0 = frames[i]
        x1, z1, rx1, rz1 = frames[i + 1]
        _quad(mesh, (
            (x0 - rx0 * half, y, z0 - rz0 * half),
            (x0 + rx0 * half, y, z0 + rz0 * half),
            (x1 + rx1 * half, y, z1 + rz1 * half),
            (x1 - rx1 * half, y, z1 - rz1 * half),
        ), material, uv)


def _wall(mesh, samples, y0, y1, material):
    """A vertical strip. ``samples`` are (x, y_ignored, z) foot points; y comes from the arguments.

    Both sides are emitted so the rail is visible and solid from the road.
    """
    if material not in mesh.materials:
        mesh.materials.append(material)
    mat = mesh.materials.index(material) + 1
    for i in range(len(samples) - 1):
        x0, z0 = samples[i][0], samples[i][1]
        x1, z1 = samples[i + 1][0], samples[i + 1][1]
        base = len(mesh.vertices)
        mesh.vertices += [(x0, y0, z0), (x1, y0, z1), (x1, y1, z1), (x0, y1, z0)]
        mesh.faces += [(base, base + 1, base + 2), (base, base + 2, base + 3),
                       (base, base + 2, base + 1), (base, base + 3, base + 2)]
        mesh.face_materials += [mat, mat, mat, mat]


def _main_rail_samples(s_cross, lateral):
    """Foot samples of one rail across a main-road crossing, at ``lateral``."""
    n = max(2, int(math.ceil(2.0 * RAIL_HALF / SAMPLE)))
    pts = []
    for k in range(n + 1):
        s = s_cross - RAIL_HALF + 2.0 * RAIL_HALF * k / n
        x, z = layout.MAIN.offset_at(s, lateral)
        pts.append((x, z))
    return pts


def _add_infield_bridge(mesh):
    """Deck, ramps and rails across the shortcut, above the underwater bed.

    The deck is only an upward sheet, so a car on the bed passes under it
    and a car on the deck drives on it. The ramps meet the dry banks.
    """
    import geom

    x, z = layout.BYPASS.point_at(INFIELD_S)
    tx, tz = layout.BYPASS.tangent_at(INFIELD_S)
    rx, rz = -tz, tx  # right
    deck_y = DECK_Y

    def at(along, lateral, y):
        return (x + tx * along + rx * lateral, y, z + tz * along + rz * lateral)

    def grid(a0, a1, lat0, lat1, y0, y1, nu, nv):
        """Quads from (a0, lat0, y0) to (a1, lat1, y1). y follows the lateral."""
        for iu in range(nu):
            for iv in range(nv):
                ta, tb = iu / nu, (iu + 1) / nu
                pa, pb = iv / nv, (iv + 1) / nv
                aa, ab = a0 + (a1 - a0) * ta, a0 + (a1 - a0) * tb
                la, lb = lat0 + (lat1 - lat0) * pa, lat0 + (lat1 - lat0) * pb
                ya, yb = y0 + (y1 - y0) * pa, y0 + (y1 - y0) * pb
                corners = (at(aa, la, ya), at(ab, la, ya), at(ab, lb, yb), at(aa, lb, yb))
                ux = corners[1][0] - corners[0][0]
                uz = corners[1][2] - corners[0][2]
                vx = corners[3][0] - corners[0][0]
                vz = corners[3][2] - corners[0][2]
                if ux * vz - uz * vx < 0.0:
                    corners = (corners[0], corners[3], corners[2], corners[1])
                _quad(mesh, corners, BRIDGE_MATERIAL)

    for side in (-1.0, 1.0):
        lat0 = side * INFIELD_DECK_HALF
        lat1 = side * INFIELD_RAMP_END
        foot = geom.height_at(at(0.0, lat1, 0.0)[0], at(0.0, lat1, 0.0)[2])
        grid(-INFIELD_ALONG, INFIELD_ALONG, lat0, lat1, deck_y, foot, 2, 2)
    grid(-INFIELD_ALONG, INFIELD_ALONG, -INFIELD_DECK_HALF, INFIELD_DECK_HALF, deck_y, deck_y, 2, 3)
    rail_y0, rail_y1 = deck_y, deck_y + 0.18
    for side in (-1.0, 1.0):
        lat = side * (INFIELD_DECK_HALF - 0.12)
        _wall(mesh, [at(-INFIELD_ALONG, lat, 0.0), at(INFIELD_ALONG, lat, 0.0)],
              rail_y0, rail_y1, BRIDGE_MATERIAL)


def add_river(mesh):
    """Water sheet, river bed under the bridges, bridge rails and the infield span.

    The grass grid and the shortcut ribbon already follow ``carve``, so they
    are the banks and the underwater road. Carriageway tiles are omitted, so
    the bed under a main-road bridge is added here or the river would be a hole.
    """
    # Imported here: track.water reads this module's heights and chains.
    from . import water
    for chain in water_chains():
        if len(chain) < 2:
            continue
        # World-planar UVs: the ripple texture runs on across the chains.
        _ribbon(mesh, chain, WATER_HALF, WATER_Y, WATER_MATERIAL, uv=water.sheet_uv)
        # Carriageway tiles are omitted, so the bed under a bridge is a
        # ribbon or the river is a hole under the deck.
        bed = []
        for x, z in chain:
            dist, _s = _road_hit(layout.MAIN, x, z)
            if dist < layout.REACH + 0.2:
                bed.append((x, z))
            elif len(bed) >= 2:
                _ribbon(mesh, bed, WATER_HALF, BED_Y, BED_MATERIAL)
                bed = []
            else:
                bed = []
        if len(bed) >= 2:
            _ribbon(mesh, bed, WATER_HALF, BED_Y, BED_MATERIAL)
    for s_cross, _x, _z in _crossings():
        deck = DECK_Y
        for lateral in (-layout.REACH - 0.12, layout.REACH + 0.12):
            _wall(mesh, _main_rail_samples(s_cross, lateral), deck, deck + 0.18, BRIDGE_MATERIAL)
    _add_infield_bridge(mesh)
