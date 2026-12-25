"""Trees, bushes, reeds and flowers of the lakeside track.

Everything is placed by a seeded generator from ``layout`` and the committed
ground mesh, clear of roads, water and buildings, so the same wood grows every
time and the tests can check it.
"""
import math
import random

from lakeside import assets, layout as L

# Trunk clearance from a road's edge, and the spacing of the woods near a
# road (where they are seen) and deeper in.
ROAD_CLEAR = 0.55
NEAR_SPACING, DEEP_SPACING = 1.9, 3.4
NEAR_ROAD = 7.0


class Clearings:
    """Answers "is there room here?"."""

    def __init__(self):
        self.net = L.RoadNet(L.WAYS)
        self.spots = {}

    def road_gap(self, x, z):
        """Distance to the edge of the nearest road (large when far)."""
        best = 99.0
        for w in L.WAYS:
            p = self.lines.get(w.name)
            d = min((x - q[0]) ** 2 + (z - q[1]) ** 2 for q in p)
            best = min(best, math.sqrt(d) - w.half)
        return best

    @property
    def lines(self):
        if not hasattr(self, "_lines"):
            self._lines = {w.name: w.points[::4] for w in L.WAYS}
        return self._lines

    def building_gap(self, x, z):
        best = 99.0
        for b in L.BUILDINGS:
            best = min(best, L.footprint_distance(b, x, z))
        return best

    def spaced(self, x, z, gap):
        """True (and remembers the spot) when nothing stands within ``gap``."""
        i, k = int(x // 4), int(z // 4)
        for a in (i - 1, i, i + 1):
            for b in (k - 1, k, k + 1):
                for px, pz in self.spots.get((a, b), ()):
                    if (px - x) ** 2 + (pz - z) ** 2 < gap * gap:
                        return False
        self.spots.setdefault((i, k), []).append((x, z))
        return True


def shore_gap(x, z):
    """Distance to the lake or island shore, negative on the water."""
    a = L.outline_distance(L.SHORELINE, x, z) * (-1 if L.inside(L.SHORELINE, x, z) else 1)
    b = L.outline_distance(L.ISLAND_LINE, x, z) * (1 if L.inside(L.ISLAND_LINE, x, z) else -1)
    return max(a, b)


def grow():
    """(solid, soft): placements (model, x, y, z, yaw) of the trees, which cars
    hit, and of the greenery they drive through."""
    r = random.Random(20261224)
    room = Clearings()
    g = assets.ground()
    solid, soft = [], []

    def stand(out, model, x, z, sink=0.0):
        out.append((model, x, g.height(x, z) - sink, z, r.uniform(0, 360)))

    def free(x, z, gap, clear=ROAD_CLEAR, wall=1.2):
        if L.ring(x, z) > L.WALL_RING - 0.8:
            return False
        return (room.road_gap(x, z) > clear and shore_gap(x, z) > 0.35 and room.building_gap(x, z) > wall
                and L.outline_distance(L.STREAM_LINE, x, z, False) > L.STREAM_HALF + 0.5 and room.spaced(x, z, gap))

    # Single trees on purpose: the shore willows, the limes of the square and
    # the birches on the island.
    for model, x, z in L.TREES:
        room.spaced(x, z, 0.5)
        stand(solid, model, x, z)
    # An avenue of limes and birches along the country road.
    for w, step, models in ((L.MAIN, 4.6, ("LIME2", "BIRCH1", "BIRCH2", "LIME1")),):
        for k in range(int(w.length / step)):
            for side in (-1, 1):
                if r.random() < 0.45:
                    continue
                s = k * step + r.uniform(-1, 1)
                if L.STREET[0] - 2 < s < L.STREET[1] + 2:
                    continue
                x, z = w.offset_at(s, side * (w.half + r.uniform(0.75, 1.3)))
                if any(L.inside(p, x, z) for p in L.OPEN) or not free(x, z, 1.7):
                    continue
                stand(solid, r.choice(models), x, z)
    # The woods: pines and spruces, birches along the edges.
    for poly in L.WOODS:
        xs, zs = [p[0] for p in poly], [p[1] for p in poly]
        area = (max(xs) - min(xs)) * (max(zs) - min(zs))
        for _ in range(int(area * 1.1)):
            x, z = r.uniform(min(xs), max(xs)), r.uniform(min(zs), max(zs))
            if not L.inside(poly, x, z):
                continue
            gap = room.road_gap(x, z)
            if not free(x, z, NEAR_SPACING if gap < NEAR_ROAD else DEEP_SPACING):
                continue
            edge = L.outline_distance(poly, x, z)
            if edge < 1.6:
                model = r.choice(("BIRCH1", "BIRCH2", "SPRUCE2", "PINE2", "BIRCH1"))
            else:
                model = r.choice(("PINE1", "PINE1", "PINE2", "SPRUCE1", "SPRUCE1", "BIRCH1"))
            stand(solid, model, x, z)
            if edge < 2.5 and gap < 8 and r.random() < 0.45:
                bx, bz = x + r.uniform(-1, 1), z + r.uniform(-1, 1)
                if room.road_gap(bx, bz) > 0.7 and shore_gap(bx, bz) > 0.3:
                    stand(soft, "BUSH1", bx, bz)
    # Reeds in the shallows of the natural shore.
    for line, sign in ((L.SHORELINE, 1), (L.ISLAND_LINE, -1)):
        n = len(line)
        k = 0.0
        while k < n:
            i = int(k)
            (x0, z0), (x1, z1) = line[i], line[(i + 1) % n]
            k += r.choice((1.0, 1.5, 2.0, 2.0, 5.0, 9.0)) if line is L.SHORELINE else r.choice((1.5, 3.0, 5.0))
            if z0 < -20.4 and L.QUAY_WALL[0] - 1 < x0 < L.QUAY_WALL[1] + 9:
                continue
            if any(math.hypot(x0 - bx, z0 - bz) < br * 1.12 for bx, bz, br in (L.BEACH, L.CAMP)):
                continue
            if room.road_gap(x0, z0) < 1.0 or L.outline_distance(L.STREAM_LINE, x0, z0, False) < 1.6:
                continue
            d = math.hypot(x1 - x0, z1 - z0) or 1
            # The lake lies to the right of the shoreline, left of the island's.
            ox, oz = -(z1 - z0) / d * sign, (x1 - x0) / d * sign
            out = r.uniform(0.10, 0.50)
            x, z = x0 + ox * out, z0 + oz * out
            soft.append((r.choice(("REEDS1", "REEDS1", "REEDS2")), x, -0.02, z, r.uniform(0, 360)))
    # Flowers and long grass on the verges and in the meadows.
    for w in (L.MAIN, L.CHURCH_LANE):
        for k in range(int(w.length / 0.8)):
            s = k * 0.8 + r.uniform(-0.3, 0.3)
            if w is L.MAIN and L.STREET[0] - 1 < s < L.STREET[1] + 1:
                continue
            for side in (-1, 1):
                if r.random() < 0.40:
                    continue
                x, z = w.offset_at(s, side * (w.half + L.VERGE + r.uniform(0.02, 1.1)))
                if room.road_gap(x, z) < 0.30 or shore_gap(x, z) < 0.4 or room.building_gap(x, z) < 0.35:
                    continue
                if L.outline_distance(L.STREAM_LINE, x, z, False) < L.STREAM_HALF + 0.3 or g.at(x, z)[1] in ("SAND", "GRAVEL", "COBBLE"):
                    continue
                stand(soft, "TGRASS1", x, z)
    for _ in range(420):
        x, z = r.uniform(-50, 50), r.uniform(-50, 50)
        if room.road_gap(x, z) > 0.5 and shore_gap(x, z) > 0.5 and g.at(x, z)[1] == "MEADOW":
            stand(soft, "TGRASS1", x, z)
    return solid, soft
