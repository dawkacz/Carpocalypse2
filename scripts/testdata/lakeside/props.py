"""Buildings and loose things on the lakeside track: what stands where, and
what happens when a car hits it.

Three kinds, told apart by the names of their actors and models:

- solid things (buildings, boats, jetties) only stop cars;
- non-cars (``NON_CARS``) are knocked over: "&NNx####", NN the type;
- breakables (``SMASHABLES``) fly into shards: their model's name ends ".DAT".

A placement is (model, x, y, z, yaw); yaw 0 faces south (+z), 90 east.
"""
import math
import random

from lakeside import assets, bridges, layout as L, paths
from lakeside.constants import METRE

# Knocked over by cars. mass in tonnes; torque (kN m) is what it takes to
# move it; colour of the chips that fly off. The number is the type's index.
NON_CARS = {
    "LAMP": dict(index=1, mass=0.25, torque=9.0, colour=0x2A2928),
    "BENCH": dict(index=2, mass=0.06, torque=0.5, colour=0x9A8468),
    "BIN": dict(index=3, mass=0.03, torque=0.3, colour=0x8A6A4A),
    "TABLE": dict(index=4, mass=0.03, torque=0.3, colour=0xA82C22),
    "CHAIR": dict(index=5, mass=0.006, torque=0.0, colour=0x9A8468),
    "HAY": dict(index=6, mass=0.25, torque=0.0, colour=0xC9A862),
    "BARREL": dict(index=7, mass=0.05, torque=0.0, colour=0x8A6A4A),
    "CRATE": dict(index=8, mass=0.012, torque=0.0, colour=0x8A6A4A),
    "SGSPEED": dict(index=9, mass=0.04, torque=2.0, colour=0x777B7E),
    "SGPRIOR": dict(index=10, mass=0.04, torque=2.0, colour=0x777B7E),
    "SGBEND": dict(index=11, mass=0.04, torque=2.0, colour=0x777B7E),
    "SGBUS": dict(index=12, mass=0.04, torque=2.0, colour=0xE2B72A),
    "SGPLACE": dict(index=13, mass=0.06, torque=2.5, colour=0xF2F1EC),
    "SGBEACH": dict(index=14, mass=0.06, torque=2.0, colour=0x8A6A4A),
    "MENU": dict(index=15, mass=0.012, torque=0.0, colour=0x8A6A4A),
    "POSTBOX": dict(index=16, mass=0.08, torque=2.0, colour=0xA82C22),
    "TENTBLUE": dict(index=17, mass=0.015, torque=0.0, colour=0x3B6B92),
    "TENTYELL": dict(index=18, mass=0.015, torque=0.0, colour=0xD9A92E),
    "TENTGRN": dict(index=19, mass=0.015, torque=0.0, colour=0x35573F),
}
# Broken by cars: how hard a hit it takes, and the material of the shards.
SMASHABLES = {
    "FENCE": dict(threshold=0.005, shard="WHITE"),
    "BRAIL": dict(threshold=0.010, shard="BOARDS"),
    "FENCE2": dict(threshold=0.005, shard="WHITE"),
    "BRAIL2": dict(threshold=0.010, shard="BOARDS"),
    "RAIL2": dict(threshold=0.030, shard="BLACK"),
    "PANE": dict(threshold=0.004, shard="GLASS"),
}
# Collectibles and their numbers in POWERUP.TXT (credits and a repair).
COLLECTIBLES = {"COIN": 66, "TOOLBOX": 67}

FENCE_M, RAIL_M, BRAIL_M = 2.4, 2.8, 3.8          # lengths of a fence and the railing sections
# Two sections in one, to draw long runs with fewer actors: (section, length).
DOUBLES = {"FENCE2": ("FENCE", FENCE_M), "RAIL2": ("RAIL", RAIL_M), "BRAIL2": ("BRAIL", BRAIL_M)}


def shape(model):
    """The triangles of a model by texture (``assets.read_model``)."""
    if model not in DOUBLES:
        return assets.read_model(model)
    single, length = DOUBLES[model]
    return {t: [tuple(((p[0] + dx, p[1], p[2]), uv) for p, uv in tri) for dx in (-length / 2, length / 2) for tri in tris]
            for t, tris in assets.read_model(single).items()}


def _heading(w, s):
    """Yaw of a thing beside a way that faces the oncoming traffic."""
    tx, tz = w.tangent_at(s)
    return math.degrees(math.atan2(-tx, -tz)) % 360


class Yard:
    """Collects placements on the ground."""

    def __init__(self, ground):
        self.ground, self.out = ground, []

    def put(self, model, x, z, yaw=0.0, y=None):
        self.out.append((model, x, self.ground.height(x, z) if y is None else y, z, yaw % 360))

    def beside(self, model, w, s, lat, yaw=None):
        x, z = w.offset_at(s, lat)
        self.put(model, x, z, _heading(w, s) if yaw is None else yaw)

    def local(self, building, u, v):
        """Building coordinates (units right of the middle and out in front
        of the front wall) to the world."""
        _, bx, bz, yaw, _, depth = building
        a = math.radians(yaw)
        v += depth * METRE / 2
        return bx + u * math.cos(a) + v * math.sin(a), bz - u * math.sin(a) + v * math.cos(a)

    def fence(self, p, q, model="FENCE", length=FENCE_M):
        """A straight fence of whole sections, centred between two points."""
        d = math.dist(p, q)
        step = length * METRE
        n = int(d / step + 0.15)
        yaw = math.degrees(math.atan2(-(q[1] - p[1]), q[0] - p[0]))

        def spot(k):
            t = 0.5 + (k - n / 2) * step / d
            return p[0] + (q[0] - p[0]) * t, p[1] + (q[1] - p[1]) * t
        clear = [not self.blocked(*spot(k + 0.5)) for k in range(n)]
        k = 0
        while k < n:
            two = k + 1 < n and clear[k] and clear[k + 1]
            if two:
                self.put(model + "2", *spot(k + 1), yaw)
            elif clear[k]:
                self.put(model, *spot(k + 0.5), yaw)
            k += 2 if two else 1

    @staticmethod
    def blocked(x, z):
        """No fences on roads or inside houses."""
        return (any(math.dist(w.point_at(w.closest_s(x, z)), (x, z)) < w.half + 0.30 for w in L.WAYS)
                or any(L.footprint_distance(b, x, z) < 0.20 for b in L.BUILDINGS))


def buildings(yard):
    for b in L.BUILDINGS:
        yard.put(b[0], b[1], b[2], b[3])


def street(yard):
    """Lamps, signs, benches and the square."""
    for side in (-1, 1):
        s = L.STREET[0] + (2.0 if side < 0 else 4.4)
        while s < L.STREET[1]:
            x, z = L.MAIN.offset_at(s, side * (L.STREET_HALF + 0.14))
            if all(math.dist(w.point_at(w.closest_s(x, z)), (x, z)) > w.half + 0.05 for w in L.WAYS if w is not L.MAIN):
                yard.put("LAMP", x, z, _heading(L.MAIN, s) + 90)
            s += 5.2
    for s, model in ((L.STREET[0] - 1.2, "SGPLACE"), (L.STREET[0] + 1.0, "SGSPEED"), (L.STREET[0] - 7, "SGPRIOR")):
        yard.beside(model, L.MAIN, s, L.ROAD_HALF + 0.62)
    # Bend signs ahead of the bends out in the country.
    for first, _, _, _ in L.MAIN.bends:
        s = (first - 4.5) % L.MAIN.length
        if not L.STREET[0] - 6 < s < L.STREET[1] + 1:
            yard.beside("SGBEND", L.MAIN, s, L.ROAD_HALF + 0.62)
    yard.beside("SGBEACH", L.MAIN, L.MAIN.closest_s(-43.6, 21.0), L.ROAD_HALF + 0.75)
    # The square: well, benches under the limes, map, bus stop.
    yard.put("WELL", 6.6, -34.2, 15)
    for x, z, yaw in ((-5.9, -33.9, 90), (9.9, -33.6, 270), (4.9, -35.9, 0), (-1.0, -35.9, 0)):
        yard.put("BENCH", x, z, yaw)
    yard.put("INFO", -4.4, -35.9, 10)
    yard.put("BIN", 4.3, -35.95)
    yard.put("BIN", -5.9, -33.2)
    yard.put("POSTBOX", *yard.local(next(b for b in L.BUILDINGS if b[0] == "SHOP"), -0.95, 0.10), 90)
    s = L.MAIN.closest_s(-3.6, -30.4)
    x, z = L.MAIN.offset_at(s, -(L.STREET_HALF + 0.72))
    yaw = _heading(L.MAIN, s) + 90
    yard.put("SHELTER", x, z, yaw)
    a = math.radians(yaw)
    yard.put("PANE", x - 0.70 * METRE * math.sin(a), z - 0.70 * METRE * math.cos(a), yaw, yard.ground.height(x, z) + 0.45 * METRE)
    yard.beside("SGBUS", L.MAIN, s + 0.65, -(L.STREET_HALF + 0.16), yaw - 90)


def quay(yard):
    """The promenade: railing along the wall, lamps, benches, the inn's
    terrace, fish crates."""
    z = L.QUAY_Z - 0.14
    step = RAIL_M * METRE
    n = int((L.QUAY_WALL[1] - L.QUAY_WALL[0] - 0.4) / (2 * step))
    for k in range(n):
        x = L.QUAY_WALL[0] + 0.2 + step * (2 * k + 1)
        if abs(x - 2.0) > 1.2 and k not in (13, 30):          # gaps for the bridge and to drive through
            yard.put("RAIL2", x, z)
    for k in range(9):
        x = -17.6 + 4.55 * k
        if abs(x - 2.0) > 1.2:
            yard.put("LAMP", x, z - 0.12, 0)
    for x in (-15.2, -11.0, -8.6, -3.4, 5.4, 9.3, 14.4, 17.8):
        yard.put("BENCH", x, z - 0.16, 0)
    for x in (-10.4, 4.8, 15.0):
        yard.put("BIN", x, z - 0.16)
    inn = next(b for b in L.BUILDINGS if b[0] == "INN")
    for k, u in enumerate((-1.35, -0.72, 0.72, 1.35)):
        x, zz = yard.local(inn, u, 0.42)
        yard.put("TABLE", x, zz, 25 * k)
        for a in ((40, 200) if k % 2 else (80, 170, 300)):
            r = math.radians(a + 13 * k)
            yard.put("CHAIR", x + 0.155 * math.sin(r), zz + 0.155 * math.cos(r), a + 13 * k + 180)
    yard.put("MENU", *yard.local(inn, -0.30, 0.52), 8)
    for dx, dz, yaw in ((0, 0, 10), (0.17, 0.02, 80), (0.05, 0.15, -20)):
        yard.put("CRATE", 13.2 + dx, z - 0.25 + dz, yaw)
    for dx, dz in ((0, 0), (0.14, 0.05), (0.03, 0.15), (3.4, 0.1)):
        yard.put("BARREL", 25.6 + dx, -23.2 + dz)
    for dx, dz, yaw in ((0, 0, 0), (0.18, 0.03, 30)):
        yard.put("CRATE", 27.0 + dx, -22.4 + dz, yaw)


def gardens(yard):
    """Picket fences round the cottages, wood stacked at their walls."""
    for i, b in enumerate(L.BUILDINGS):
        if not b[0].startswith("COTTAGE"):
            continue
        front, half, back = 0.56, 1.42, -b[5] * METRE - 0.25
        loc = lambda u, v: yard.local(b, u, v)
        yard.fence(loc(-half, front), loc(-0.42, front))
        yard.fence(loc(0.42, front), loc(half, front))
        for u in (-half, half):
            yard.fence(loc(u, front), loc(u, back))
        x, z = loc((-1) ** i * 0.62, -b[5] * METRE - 0.10)
        yard.put("WOODPILE", x, z, b[3] + 180)


def farmland(yard):
    """Round bales in the meadows, farmyard clutter."""
    r = random.Random(41)
    for cx, cz, n, spread in ((-29.5, -33.6, 4, 1.6), (-20.8, 46.4, 6, 2.6), (47.8, 25.5, 5, 2.0), (33.0, 37.6, 4, 2.4), (-32.0, -26.2, 2, 0.8)):
        for _ in range(n * 6):
            x, z = cx + r.uniform(-spread, spread), cz + r.uniform(-spread, spread)
            clear = (all(math.dist(p[1:4:2], (x, z)) > 0.42 for p in yard.out if p[0] == "HAY")
                     and all(math.dist(w.point_at(w.closest_s(x, z)), (x, z)) > w.half + 0.6 for w in L.WAYS)
                     and all(L.footprint_distance(b, x, z) > 0.45 for b in L.BUILDINGS)
                     and yard.ground.at(x, z)[1] != "FOREST")
            if clear and n:
                yard.put("HAY", x, z, r.uniform(0, 360))
                n -= 1
    for x, z in ((-26.0, -35.6), (-25.85, -35.5), (-25.95, -35.35)):
        yard.put("BARREL", x, z)


def shore(yard):
    """Jetties, boats, swans, tents and the island's summer house."""
    # (foot of the jetty, yaw it runs along, boats beside it: (model, along, across, yaw))
    for x, z, yaw, boats in ((-38.6, 15.0, 90, (("BOATBLUE", 1.7, 0.42, 90), ("BOATGRN", 2.6, -0.46, 275), ("BOATRED", 0.95, -0.40, 80))),
                             (39.6, 22.3, 262, (("BOATRED", 1.8, 0.42, 268), ("BOATBLUE", 2.5, -0.48, 85))),
                             (28.4, -21.4, 4, (("BOATGRN", 2.1, 0.42, 6), ("YACHT", 2.0, -0.62, 3)))):
        a = math.radians(yaw)
        yard.put("JETTY", x, z, yaw, 0.02)
        for model, along, across, turn in boats:
            yard.put(model, x + along * math.sin(a) + across * math.cos(a), z + along * math.cos(a) - across * math.sin(a), turn, 0.0)
    for model, x, z, yaw in (("YACHT", -12.5, -21.2, 91), ("BOATBLUE", -8.0, -21.35, 88), ("YACHT", 11.0, -21.2, 270), ("BOATRED", 15.6, -21.4, 93),
                             ("YACHT", -21.0, -6.0, 40), ("YACHT", 21.0, 6.0, 205), ("BOATGRN", -10.6, 5.4, 20), ("BOATBLUE", 16.0, 27.0, 130),
                             ("SWAN", -4.6, -20.6, 70), ("SWAN", -4.1, -20.3, 95), ("SWAN", -5.0, -20.2, 40), ("SWAN", 5.6, -19.8, 250),
                             ("SWAN", 2.6, 4.6, 300), ("SWAN", 12.0, 30.4, 180), ("SWAN", 12.5, 30.7, 150)):
        yard.put(model, x, z, yaw, 0.0)
    yard.put("GAZEBO", -6.2, 4.3, 22.5)
    for model, x, z, yaw in (("TENTBLUE", 40.6, 24.0, 60), ("TENTYELL", 40.9, 25.4, 95), ("TENTGRN", 40.0, 26.8, 130), ("TENTYELL", -41.3, 9.4, 80), ("TENTBLUE", -41.6, 11.0, 100)):
        yard.put(model, x, z, yaw)
    for x, z, yaw in ((-40.2, 10.6, 90), (-40.3, 14.0, 90), (39.6, 25.3, 270), (-7.0, 3.0, 200)):
        yard.put("BENCH", x, z, yaw)
    # Boats pulled up on the sand.
    yard.put("BOATRED", -39.6, 18.0, 70)
    yard.put("BOATGRN", 39.3, 28.2, 240)


def bridge_rails(yard):
    for model, x, y, z, yaw in bridges.railing():
        yard.put(model, x, z, yaw, y)


def collectibles(yard):
    """Coins along the ways worth exploring, tool boxes at the yards."""
    for w, spots in ((L.BRIDGE, (6, 12, 18, 42, 48, 54)), (L.CHURCH_LANE, (12, 18, 24, 36, 42, 48)), (L.QUAY, (14, 20, 30, 42, 48))):
        for s in spots:
            x, z = w.point_at(s)
            yard.put("COIN", x, z, math.degrees(math.atan2(*w.tangent_at(s))) + 90, paths.deck_height(s) if w is L.BRIDGE else None)
    for x, z in ((24.4, -36.2), (-28.6, -34.6), (-3.6, 2.6), (26.6, -22.0), (-39.6, 12.4)):
        yard.put("TOOLBOX", x, z, 20)


def standing(ground):
    """Every placement on the track except trees and greenery."""
    yard = Yard(ground)
    for part in (buildings, street, quay, gardens, farmland, shore, bridge_rails, collectibles):
        part(yard)
    return yard.out
