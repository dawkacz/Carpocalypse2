"""The houses of the lakeside village: low-poly shells with baked facades.

    python scripts/testdata/blender/lakeside/buildings.py [NAME ...]

Writes one facade sheet (textures/<NAME>.png) and one model
(models/<NAME>.obj) per building. Yaw 0 looks south (+z). Walls reach
FOOTING metres into the ground, so that a house can stand on a slope.
``--models`` skips the baking and only rewrites the models.
"""
import math
import sys

import common as c
import facade
import modelkit

FOOTING = 1.2
BAKE = True


class House:
    """A house under construction: its sheet, its model and its sizes."""

    def __init__(self, name, width, depth, eaves, rise, ridge="x", seed=1):
        self.name, self.w, self.d, self.h, self.rise, self.ridge = name, width, depth, eaves, rise, ridge
        self.sheet = facade.Sheet(seed)
        self.m = modelkit.Model()
        self.size = None

    # -- the sheet --
    def layout(self, sizes, res=(1024, 1024)):
        """Pack the facades {name: (w, h)}, tallest first, each as low as it
        fits; the sheet becomes as small as that allows. Returns {name: lower
        left corner}."""
        gap = 2 * facade.GAP
        span = 4.0
        while True:
            span += 0.1
            tall = span * res[1] / res[0]
            at = {}
            for name, (w, h) in sorted(sizes.items(), key=lambda q: (-q[1][1], q[0])):
                w, h = w + gap, h + gap
                done = [(x, z, sizes[n][0] + gap, sizes[n][1] + gap) for n, (x, z) in at.items()]
                free = [(z, x) for x in [0.0] + [q[0] + q[2] for q in done] for z in [0.0] + [q[1] + q[3] for q in done]
                        if x + w <= span and z + h <= tall
                        and not any(x < q[0] + q[2] - 1e-6 and q[0] < x + w - 1e-6 and z < q[1] + q[3] - 1e-6 and q[1] < z + h - 1e-6 for q in done)]
                if not free:
                    break
                at[name] = min(free)[::-1]
            if len(at) == len(sizes):
                self.size, self.res = (span, tall), res
                return {n: (x + gap / 2, z + gap / 2) for n, (x, z) in at.items()}

    def uv(self, part, fx, fz):
        """Texture coordinates of a point on a facade."""
        x0, z0, _, _ = self.sheet.rects[part]
        return (x0 + fx) / self.size[0], 1 - (z0 + fz) / self.size[1]

    # -- the shell --
    def at(self, side, fx, fz, out=0.0):
        """A facade point in the model; ``out`` metres in front of the wall."""
        w, d = self.w / 2, self.d / 2
        return {"front": (fx - w, fz, d + out), "back": (w - fx, fz, -d - out),
                "right": (w + out, fz, d - fx), "left": (-w - out, fz, fx - d)}[side]

    def wall(self, side, part=None, flip=False):
        """One wall with its gable, if it has one, and its footing."""
        part = part or side
        length = self.w if side in ("front", "back") else self.d
        pts = [(0, 0), (length, 0), (length, self.h)]
        if (side in ("front", "back")) == (self.ridge == "z"):
            pts.append((length / 2, self.h + self.rise))
        pts.append((0, self.h))
        uvs = [self.uv(part, length - x if flip else x, z) for x, z in pts]
        self.m.add([self.at(side, *p) for p in pts], uvs, [(0, k, k + 1) for k in range(1, len(pts) - 1)], self.name)
        # A little proud of the wall, so the two never fight for the same depth.
        a, b = self.at(side, -0.04, 0, 0.04), self.at(side, length + 0.04, 0, 0.04)
        top = 0.12
        q = [(a[0], -FOOTING, a[2]), (b[0], -FOOTING, b[2]), (b[0], top, b[2]), (a[0], top, a[2])]
        tw, th = facade.TILE["FIELDSTONE"]
        self.m.quad(*q, "FIELDSTONE", [(0, (FOOTING + top) / th), (length / tw, (FOOTING + top) / th), (length / tw, 0), (0, 0)])

    def map(self, a, b):
        """(along the ridge, across it) to (x, z)."""
        return (a, b) if self.ridge == "x" else (b, -a)

    def roof(self, texture, over=0.45, gable=0.35, thick=0.16, half=None, gutter=True):
        """A gable roof with eaves, gable boards and gutters."""
        length = (self.w if self.ridge == "x" else self.d) / 2 + gable
        half = half or (self.d if self.ridge == "x" else self.w) / 2
        slope = self.rise / half
        top = self.h + self.rise + thick
        eave_b, eave_y = half + over, self.h - slope * over + thick
        s = math.hypot(eave_b, top - eave_y)
        tw, th = facade.TILE[texture]
        for side in (1, -1):
            def p(a, b, y):
                x, z = self.map(a * side, b * side)
                return (x, y, z)
            a0, a1 = -length, length
            u = 2 * length / tw
            self.m.quad(p(a0, eave_b, eave_y), p(a1, eave_b, eave_y), p(a1, 0, top), p(a0, 0, top), texture,
                        [(0, s / th), (u, s / th), (u, 0), (0, 0)])
            under = [(0, 0), (2 * length / 3, 0), (2 * length / 3, s / 3), (0, s / 3)]
            self.m.quad(p(a1, eave_b, eave_y - thick), p(a0, eave_b, eave_y - thick), p(a0, 0, top - thick), p(a1, 0, top - thick), "BOARDS", under)
            edge = [(0, thick / th), (u, thick / th), (u, 0), (0, 0)]
            self.m.quad(p(a0, eave_b, eave_y - thick), p(a1, eave_b, eave_y - thick), p(a1, eave_b, eave_y), p(a0, eave_b, eave_y), texture, edge)
            for a, order in ((a1, 1), (a0, -1)):
                q = [p(a, eave_b, eave_y - thick), p(a, 0, top - thick), p(a, 0, top), p(a, eave_b, eave_y)]
                t = [(0, 0), (0, s / 3), (0.08, s / 3), (0.08, 0)]
                self.m.quad(*(q if order > 0 else q[::-1]), "BOARDS", t if order > 0 else t[::-1])
            if gutter:
                y = eave_y - thick * 0.6
                self.m.tube([p(a0, eave_b + 0.06, y), p(a1, eave_b + 0.06, y)], [0.075, 0.075], 5, "ZINC", 1, 1.0)
                for a in (a0 + gable - 0.05, a1 - gable + 0.05):
                    self.m.tube([p(a, half + 0.09, 0.1), p(a, half + 0.09, self.h - 0.35), p(a, eave_b + 0.02, y - 0.05)], [0.05] * 3, 4, "ZINC", 1, 1.0)
        # Ridge tiles.
        a = [self.map(-length, 0), self.map(length, 0)]
        self.m.tube([(a[0][0], top - 0.02, a[0][1]), (a[1][0], top - 0.02, a[1][1])], [0.14, 0.14], 6, texture, 0.3, tw)
        self.top, self.slope, self.half = top, slope, half

    def roof_y(self, x, z):
        """Height of the roof's surface."""
        b = z if self.ridge == "x" else x
        return self.top - abs(b) * self.slope

    def chimney(self, x, z, w=0.75, d=0.55, up=1.0):
        y0, y1 = self.roof_y(x, z) - 0.8, self.top + up
        self.m.box((x - w / 2, y0, z - d / 2), (x + w / 2, y1, z + d / 2), "BRICK", 2.6, skip=("y-", "y+"))
        self.m.box((x - w / 2 - 0.07, y1, z - d / 2 - 0.07), (x + w / 2 + 0.07, y1 + 0.12, z + d / 2 + 0.07), "SLABS", 3.0)
        self.m.tube([(x, y1 + 0.1, z), (x, y1 + 0.42, z)], [0.13, 0.10], 6, "BRICK", 0.3, 2.6, cap=True)

    def dormer(self, x, part, w, h, rise, z_front, texture, side=1):
        """A gabled dormer on a slope of a ridge-x roof."""
        y0 = self.roof_y(x, z_front) - 0.05
        pts = [(0, 0), (w, 0), (w, h), (w / 2, h + rise), (0, h)]
        co = [((x + (fx - w / 2) * side), y0 + fz, z_front * side) for fx, fz in pts]
        self.m.add(co, [self.uv(part, *p) for p in pts], [(0, 1, 2), (0, 2, 3), (0, 3, 4)], self.name)
        z_back = (self.top - (y0 + h)) / self.slope       # where its eaves meet the slope
        for s in (1, -1):
            q = [(x + s * w / 2 * side, y0, z_front * side), (x + s * w / 2 * side, y0 + h, z_front * side), (x + s * w / 2 * side, y0 + h, z_back * side)]
            uv = [(p[2] / 3, -p[1] / 3) for p in q]
            self.m.add(q, uv, [(0, 2, 1) if s * 1 > 0 else (0, 1, 2)], "BOARDS")
        tw, th = facade.TILE[texture]
        ov, t = 0.22, 0.08
        zr = max((self.top - (y0 + h + rise + t)) / self.slope, 0.02)
        ze = (self.top - (y0 + h - rise / (w / 2) * ov + t)) / self.slope
        front = z_front + 0.25
        for s in (1, -1):
            e = (w / 2 + ov) * s * side
            ye, yr = y0 + h - rise / (w / 2) * ov + t, y0 + h + rise + t
            q = [(x + e, ye, front * side), (x + e, ye, ze * side), (x, yr, zr * side), (x, yr, front * side)]
            sl = math.hypot(w / 2 + ov, yr - ye)
            uv = [(front / tw, sl / th), (ze / tw, sl / th), (zr / tw, 0), (front / tw, 0)]
            self.m.quad(*(q if s > 0 else q[::-1]), texture, uv if s > 0 else uv[::-1])
            f = [(x + e, ye - t, front * side), (x + e, ye, front * side), (x, yr, front * side), (x, yr - t, front * side)]
            uv = [(0, 0), (0.05, 0), (0.05, 0.5), (0, 0.5)]
            self.m.quad(*(f if s > 0 else f[::-1]), "BOARDS", uv if s > 0 else uv[::-1])

    def steps(self, x, side="front", w=1.6, n=2, rise=0.16):
        """Stone steps in front of a door at facade x."""
        for k in range(n):
            out = 0.32 * (n - k) + 0.12
            a, b = self.at(side, x - w / 2 - 0.1 * (n - k), 0, 0.0), self.at(side, x + w / 2 + 0.1 * (n - k), 0, out)
            lo = [min(a[i], b[i]) for i in (0, 2)]
            hi = [max(a[i], b[i]) for i in (0, 2)]
            self.m.box((lo[0], rise * k - (0.8 if k == 0 else 0.0), lo[1]), (hi[0], rise * (k + 1), hi[1]), "SLABS", 3.0, skip=("y-",))

    def finish(self, note):
        if BAKE:
            self.sheet.bake(self.name, self.size, self.res)
        self.m.save(self.name, note)


HOUSES = {}


def building(name, *args, **kwargs):
    """Register a design under a model name with its parameters."""
    def wrap(fn):
        HOUSES[name] = (fn, args, kwargs)
        return fn
    return wrap


def holes(windows, doors=()):
    return [(x, z, x + w, z + h) for x, z, w, h in [*windows, *doors]]


@building("HOUSE1", 0xDDB878, 0x3E5A3A, "TILES", 0xEDE8DC, 1)
@building("HOUSE1B", 0xA9BCC4, 0xF0EDE4, "SLATE", 0xF0EDE4, 2)
def village_house(name, plaster, shutter, tiles, trim, seed):
    """One storey and an attic with a dormer, long side to the street."""
    b = House(name, 11.4, 8.8, 3.35, 4.3, "x", seed)
    s = b.sheet
    at = b.layout({"front": (11.4, 3.4), "back": (11.4, 3.4), "side": (8.8, 7.65), "dormer": (2.0, 2.4)})
    wins = [(1.2, 1.0, 1.05, 1.45), (3.3, 1.0, 1.05, 1.45), (7.15, 1.0, 1.05, 1.45), (9.2, 1.0, 1.05, 1.45)]
    door = (5.15, 0.32, 1.1, 2.45)
    s.facade("front", 11.4, 3.4, "PLASTER", at["front"], holes(wins, [door]), plaster, 0.42)
    for k, w in enumerate(wins):
        s.window(*w, seed * 10 + k, surround=trim, shutters=shutter, flowers=k in (1, 2))
    s.door(*door, shutter if shutter != 0xF0EDE4 else 0x4F6E86, surround=trim, light=0.42)
    s.box(s.paint(trim, 0.8), -0.25, 3.05, 11.65, 3.2, -0.05, 0.02)
    s.box(s.paint(0x24201C, 0.4, 0.7), 6.62, 2.05, 6.80, 2.40, -0.20, 0.0)          # lamp
    s.box(s.paint(0x2F4F8A, 0.4), 4.62, 1.85, 4.92, 2.05, -0.03, 0.0)               # number plate
    s.text("%d" % (seed * 6 + 1), 4.77, 1.95, 0.16, 0xF4F2EA, -0.03)
    wins = [(1.6, 1.0, 1.05, 1.4), (4.2, 1.35, 0.7, 0.9), (8.6, 1.0, 1.05, 1.4)]
    door = (6.4, 0.32, 1.0, 2.1)
    s.facade("back", 11.4, 3.4, "PLASTER", at["back"], holes(wins, [door]), plaster, 0.42)
    for k, w in enumerate(wins):
        s.window(*w, seed * 10 + 5 + k, surround=trim)
    s.door(*door, 0x6B4A30, "boards")
    wins = [(1.7, 1.0, 1.05, 1.4), (6.0, 1.0, 1.05, 1.4), (3.05, 4.05, 1.05, 1.3), (4.75, 4.05, 1.05, 1.3), (4.15, 6.1, 0.5, 0.5)]
    s.facade("side", 8.8, 7.65, "PLASTER", at["side"], holes(wins), plaster, 0.42)
    for k, w in enumerate(wins):
        s.window(*w, seed * 10 + 8 + k, surround=trim, bars=(2, 3) if k < 4 else (2, 1), sill=0xB9B2A4 if k < 4 else None)
    s.facade("dormer", 2.0, 2.4, "BOARDS", at["dormer"], holes([(0.45, 0.30, 1.1, 1.05)]), low=None)
    s.window(0.45, 0.30, 1.1, 1.05, seed + 3, surround=trim)
    for side, part, flip in (("front", None, False), ("back", None, False), ("left", "side", False), ("right", "side", True)):
        b.wall(side, part, flip)
    b.roof(tiles)
    b.chimney(2.6, -0.5)
    for x in (-2.6, 2.6):
        b.dormer(x, "dormer", 2.0, 1.55, 0.8, 3.3, tiles)
    b.steps(5.7)
    b.finish("a village house with dormers")


@building("HOUSE2", 0xEAE4D6, 0x7B5134, "TILES", 0xB9A98C, 3)
@building("HOUSE2B", 0xD9A79A, 0xEFEBE2, "SLATE", 0xEFEBE2, 4)
def town_house(name, plaster, frame, tiles, trim, seed):
    """Two storeys, gable to the street."""
    b = House(name, 8.6, 11.0, 5.95, 3.9, "z", seed)
    s = b.sheet
    top = 9.85
    at = b.layout({"front": (8.6, top), "back": (8.6, top), "side": (11.0, 5.95)})
    low = [(3.2, 1.05, 1.25, 1.55), (6.1, 1.05, 1.25, 1.55)]
    high = [(0.95, 3.85, 1.15, 1.5), (3.72, 3.85, 1.15, 1.5), (6.5, 3.85, 1.15, 1.5), (3.8, 6.75, 1.0, 1.2)]
    door = (0.95, 0.32, 1.25, 2.6)
    s.facade("front", 8.6, top, "PLASTER", at["front"], holes(low + high, [door]), plaster, 0.45)
    for k, w in enumerate(low + high):
        s.window(*w, seed * 10 + k, frame=frame, surround=trim, flowers=k in (2, 4))
    s.door(*door, frame if frame != 0xEFEBE2 else 0x6E2F2A, surround=trim, light=0.5)
    m = s.paint(trim, 0.8)
    s.box(m, -0.25, 3.20, 8.85, 3.42, -0.07, 0.02)
    s.box(m, -0.25, 5.90, 8.85, 6.08, -0.09, 0.02)
    for x in (0.0, 8.15):
        for k in range(18):                       # quoins
            w = 0.55 if k % 2 else 0.38
            s.box(m, (x if x == 0 else 8.6 - w), 0.47 + k * 0.30, (w if x == 0 else 8.6), 0.74 + k * 0.30, -0.035, 0.02)
    wins = [(1.0, 1.05, 1.1, 1.4), (6.3, 1.05, 1.1, 1.4), (1.0, 3.85, 1.1, 1.4), (6.3, 3.85, 1.1, 1.4), (3.8, 6.75, 1.0, 1.2)]
    door = (3.7, 0.32, 1.05, 2.15)
    s.facade("back", 8.6, top, "PLASTER", at["back"], holes(wins, [door]), plaster, 0.45)
    for k, w in enumerate(wins):
        s.window(*w, seed * 10 + 6 + k, frame=frame)
    s.door(*door, 0x6B4A30, "boards")
    wins = [(1.4, 1.05, 1.05, 1.4), (7.6, 1.05, 1.05, 1.4), (1.4, 3.85, 1.05, 1.4), (4.6, 3.85, 1.05, 1.4), (7.6, 3.85, 1.05, 1.4)]
    s.facade("side", 11.0, 5.95, "PLASTER", at["side"], holes(wins), plaster, 0.45)
    for k, w in enumerate(wins):
        s.window(*w, seed * 10 + 11 + k, frame=frame)
    for side, part, flip in (("front", None, False), ("back", None, False), ("left", "side", False), ("right", "side", True)):
        b.wall(side, part, flip)
    b.roof(tiles)
    b.chimney(-1.1, 1.5)
    b.chimney(1.3, -3.4)
    b.steps(1.57, w=1.8)
    b.finish("a two-storey house, gable to the street")


@building("HOUSE3")
def brick_house():
    """Red brick, two storeys, white windows."""
    b = House("HOUSE3", 10.6, 8.6, 5.9, 3.3, "x", 5)
    s = b.sheet
    at = b.layout({"front": (10.6, 5.95), "back": (10.6, 5.95), "side": (8.6, 9.2)})
    low = [(1.0, 1.1, 1.3, 1.55), (6.0, 1.1, 1.3, 1.55), (8.3, 1.1, 1.3, 1.55)]
    high = [(1.05, 3.9, 1.2, 1.45), (3.65, 3.9, 1.2, 1.45), (6.05, 3.9, 1.2, 1.45), (8.35, 3.9, 1.2, 1.45)]
    door = (3.7, 0.32, 1.15, 2.6)
    s.facade("front", 10.6, 5.95, "BRICK", at["front"], holes(low + high, [door]), None, 0.45)
    for k, w in enumerate(low + high):
        s.window(*w, 50 + k, lintel="brick", flowers=k in (3, 6))
    s.door(*door, 0x2F5D57, light=0.5)
    br = s.tiled("BRICK")
    s.box(br, -0.25, 3.25, 10.85, 3.42, -0.05, 0.02)
    for k in range(40):                             # dentils under the eaves
        s.box(br, 0.05 + k * 0.265, 5.62, 0.18 + k * 0.265, 5.78, -0.09, 0.0)
    s.box(br, -0.25, 5.78, 10.85, 5.98, -0.11, 0.02)
    wins = [(1.0, 1.1, 1.2, 1.45), (4.6, 1.1, 1.2, 1.45), (1.0, 3.9, 1.2, 1.45), (4.6, 3.9, 1.2, 1.45), (8.0, 3.9, 1.2, 1.45)]
    door = (7.9, 0.32, 1.05, 2.15)
    s.facade("back", 10.6, 5.95, "BRICK", at["back"], holes(wins, [door]), None, 0.45)
    for k, w in enumerate(wins):
        s.window(*w, 60 + k, lintel="brick")
    s.door(*door, 0x2F5D57, "boards")
    wins = [(1.5, 1.1, 1.1, 1.45), (6.0, 1.1, 1.1, 1.45), (1.5, 3.9, 1.1, 1.45), (6.0, 3.9, 1.1, 1.45), (3.75, 6.6, 1.1, 1.2)]
    s.facade("side", 8.6, 9.2, "BRICK", at["side"], holes(wins), None, 0.45)
    for k, w in enumerate(wins):
        s.window(*w, 70 + k, lintel="brick")
    for side, part, flip in (("front", None, False), ("back", None, False), ("left", "side", False), ("right", "side", True)):
        b.wall(side, part, flip)
    b.roof("TILES")
    b.chimney(-3.4, 0.0)
    b.chimney(3.4, 0.0)
    b.steps(4.27, w=1.7)
    # A slated porch roof on brackets.
    x, z = 4.27 - 5.3, 4.3
    m = b.m
    m.quad((x - 1.1, 2.98, z + 1.0), (x + 1.1, 2.98, z + 1.0), (x + 1.1, 3.4, z), (x - 1.1, 3.4, z), "SLATE", [(0, 0.45), (0.9, 0.45), (0.9, 0), (0, 0)])
    m.quad((x + 1.1, 2.90, z + 1.0), (x - 1.1, 2.90, z + 1.0), (x - 1.1, 3.32, z), (x + 1.1, 3.32, z), "BOARDS", [(0, 0.4), (0.7, 0.4), (0.7, 0), (0, 0)])
    m.quad((x - 1.1, 2.86, z + 1.0), (x + 1.1, 2.86, z + 1.0), (x + 1.1, 3.0, z + 1.0), (x - 1.1, 3.0, z + 1.0), "WHITE")
    for dx in (-1.0, 1.0):
        m.tube([(x + dx, 2.3, z), (x + dx, 2.9, z + 0.8)], [0.05, 0.05], 4, "WHITE")
    b.finish("a brick house")


@building("COTTAGE", 0x6F5138, 0x4C7FA0, 6)
@building("COTTAGEB", 0x8C6B49, 0x8E3B2E, 7)
def cottage(name, wood, shutter, seed):
    """A wooden cottage under thatch, with a porch."""
    b = House(name, 11.0, 7.4, 2.75, 4.4, "x", seed)
    s = b.sheet
    at = b.layout({"front": (11.0, 2.8), "side": (7.4, 7.15), "porch": (2.8, 1.8)}, (1024, 512))
    white = 0xECE8DC
    wins = [(0.9, 0.95, 0.95, 1.25), (2.9, 0.95, 0.95, 1.25), (7.15, 0.95, 0.95, 1.25), (9.15, 0.95, 0.95, 1.25)]
    door = (4.95, 0.32, 1.1, 2.1)
    s.facade("front", 11.0, 2.8, "PLANKS", at["front"], holes(wins, [door]), wood, 0.40)
    for k, w in enumerate(wins):
        s.window(*w, seed * 10 + k, frame=white, surround=white, shutters=shutter, flowers=k in (1, 2))
    s.door(*door, shutter, surround=white)
    for x in (-0.05, 10.75):
        s.box(s.tiled("BOARDS", 0x9A8468), x, 0.4, x + 0.3, 2.8, -0.06, 0.02)
    wins = [(1.4, 0.95, 0.95, 1.25), (5.05, 0.95, 0.95, 1.25), (3.2, 3.6, 1.0, 1.1)]
    s.facade("side", 7.4, 7.15, "PLANKS", at["side"], holes(wins), wood, 0.40)
    bd = s.tiled("BOARDS", wood)
    for k in range(37):                             # upright boards in the gable
        s.box(bd, 0.2 * k + 0.008, 2.80, 0.2 * k + 0.192, 7.15, -0.03, 0.0)
    s.box(s.paint(white, 0.8), -0.2, 2.72, 7.6, 2.86, -0.07, 0.0)
    s.rect(s.picture("pane12", facade.pane(52, False)), 3.2, 3.6, 4.2, 4.7, -0.035, uv=[(0, 0), (1, 0), (1, 1), (0, 1)])
    for k, w in enumerate(wins):
        if k < 2:
            s.window(*w, seed * 10 + 5 + k, frame=white, surround=white, shutters=shutter)
        else:
            x, z, ww, h = w
            for q in ((x - 0.12, z - 0.12, x + ww + 0.12, z), (x - 0.12, z + h, x + ww + 0.12, z + h + 0.12), (x - 0.12, z, x, z + h), (x + ww, z, x + ww + 0.12, z + h),
                      (x + ww / 2 - 0.03, z, x + ww / 2 + 0.03, z + h), (x, z + h * 0.6, x + ww, z + h * 0.6 + 0.05)):
                s.box(s.paint(white), *q, -0.08, -0.02)
    s.facade("porch", 2.8, 1.8, "BOARDS", at["porch"], (), wood, low=None)
    for k in range(9):                              # a carved sun in the porch's gable
        a = math.pi * k / 8
        s.beam(s.paint(white), 1.4, 0.35, 1.4 + 0.9 * math.cos(a) * 0.9, 0.35 + 0.85 * math.sin(a) * 0.9, 0.05, -0.05, 0.0)
    for side, part, flip in (("front", None, False), ("back", "front", True), ("left", "side", False), ("right", "side", True)):
        b.wall(side, part, flip)
    b.roof("THATCH", 0.75, 0.6, 0.34, gutter=False)
    b.chimney(-0.9, -0.4, 0.9, 0.7, 0.8)
    b.steps(5.5, w=2.6, n=2)
    m, z0, z1 = b.m, b.d / 2, b.d / 2 + 2.0
    for x in (-1.25, 1.25):
        m.box((x - 0.08, 0.1, z1 - 0.24), (x + 0.08, 2.45, z1 - 0.08), "BOARDS", 3.0, skip=("y-", "y+"))
        m.box((min(x, x * 1.0) - 0.04, 0.85, z0), (x + 0.04, 0.95, z1 - 0.2), "BOARDS", 3.0)
        for k in range(6):
            m.box((x - 0.03, 0.25, z0 + 0.2 + 0.27 * k), (x + 0.03, 0.85, z0 + 0.3 + 0.27 * k), "BOARDS", 3.0, skip=("y-", "y+"))
    m.box((-1.6, -0.6, z0), (1.6, 0.26, z1), "PLANKS", 3.0, skip=("y-", "z-"))
    pts = [(0, 0), (2.8, 0), (1.4, 1.5)]
    m.add([(p[0] - 1.4, 2.45 + p[1], z1) for p in pts], [b.uv("porch", *p) for p in pts], [(0, 1, 2)], name)
    for sgn in (1, -1):
        q = [(sgn * 1.75, 2.12, z1 + 0.25), (sgn * 1.75, 2.12, z0 - 0.1), (0, 4.05, z0 - 1.2), (0, 4.05, z1 + 0.25)]
        t = [(0, 0.85), (0.8, 0.85), (1.1, 0), (0, 0)]
        m.quad(*(q if sgn > 0 else q[::-1]), "THATCH", t if sgn > 0 else t[::-1])
        q = [(sgn * 1.75, 1.95, z1 + 0.25), (sgn * 1.75, 2.12, z1 + 0.25), (0, 4.05, z1 + 0.25), (0, 3.88, z1 + 0.25)]
        t = [(0, 0), (0.1, 0), (0.1, 1), (0, 1)]
        m.quad(*(q if sgn > 0 else q[::-1]), "THATCH", t if sgn > 0 else t[::-1])
    b.finish("a wooden cottage under thatch")


@building("SHOP")
def shop():
    """The village shop: a big window under an awning, a flat above."""
    b = House("SHOP", 11.0, 9.4, 6.1, 3.6, "x", 8)
    s = b.sheet
    at = b.layout({"front": (11.0, 6.15), "back": (11.0, 6.15), "side": (9.4, 9.7), "awning": (5.6, 1.7)})
    plaster, trim, red = 0xE6D9BC, 0xF0ECE2, 0x9C2F27
    show = (1.0, 0.75, 5.2, 2.05)
    door = (7.0, 0.30, 1.6, 2.5)
    side = (9.1, 1.1, 1.1, 1.5)
    high = [(1.2, 4.1, 1.2, 1.45), (3.9, 4.1, 1.2, 1.45), (6.6, 4.1, 1.2, 1.45), (9.0, 4.1, 1.2, 1.45)]
    s.facade("front", 11.0, 6.15, "PLASTER", at["front"], holes(high + [side], [show, door]), plaster, 0.45)
    for k, w in enumerate(high + [side]):
        s.window(*w, 80 + k, frame=0xF2F0EA, surround=trim, flowers=k in (0, 2))
    # The shop window: shelves of goods behind glass.
    s.rect(s.picture("shelves", shelves()), show[0], show[1], show[0] + show[2], show[1] + show[3], 0.14, uv=[(0, 0), (1, 0), (1, 1), (0, 1)])
    fr = s.paint(0x2E4A3C, 0.4)
    for q in ((1.0, 0.75, 6.2, 0.87), (1.0, 2.70, 6.2, 2.80), (1.0, 0.75, 1.1, 2.8), (6.1, 0.75, 6.2, 2.8), (3.55, 0.75, 3.65, 2.8)):
        s.box(fr, *q, 0.04, 0.16)
    s.box(fr, 0.9, 0.45, 6.3, 0.75, -0.06, 0.02)
    s.door(*door, 0x2E4A3C, light=0.45)
    s.sign(0.8, 3.02, 8.8, 3.62, 0x2E4A3C, "SKLEP  SPOŻYWCZY", 0xEFE3BC, 0.42, 0xCDB46A)
    s.box(s.paint(trim, 0.8), -0.25, 3.72, 11.25, 3.88, -0.06, 0.02)
    s.box(s.paint(trim, 0.8), -0.25, 5.85, 11.25, 6.15, -0.10, 0.02)
    for x, colour in ((8.72, 0xC94A32), (8.72, 0x3A6EA5)):          # posters
        z = 1.25 if colour == 0xC94A32 else 1.95
        s.box(s.paint(0xF2EFE6), x - 0.0, z, x + 0.34, z + 0.5, -0.012, 0.0)
        s.box(s.paint(colour), x + 0.03, z + 0.2, x + 0.31, z + 0.46, -0.016, 0.0)
    wins = [(1.2, 4.1, 1.1, 1.4), (4.8, 4.1, 1.1, 1.4), (8.4, 4.1, 1.1, 1.4), (1.2, 1.3, 1.1, 1.0)]
    doors = [(7.6, 0.3, 2.0, 2.4)]
    s.facade("back", 11.0, 6.15, "PLASTER", at["back"], holes(wins, doors), plaster, 0.45)
    for k, w in enumerate(wins):
        s.window(*w, 90 + k, frame=0xF2F0EA, curtains=k < 3)
    s.big_doors(*doors[0], 0x55605A)
    wins = [(1.6, 4.1, 1.1, 1.4), (6.6, 4.1, 1.1, 1.4), (4.1, 7.0, 1.1, 1.1)]
    s.facade("side", 9.4, 9.7, "PLASTER", at["side"], holes(wins), plaster, 0.45)
    for k, w in enumerate(wins):
        s.window(*w, 95 + k, frame=0xF2F0EA, surround=trim)
    s.box(s.paint(0xF3EFE4, 0.7), 2.2, 1.1, 7.2, 3.3, -0.03, 0.0)              # a painted board
    s.box(s.paint(red, 0.6), 2.3, 1.2, 7.1, 3.2, -0.04, 0.0)
    s.text("LODY", 4.7, 2.55, 0.95, 0xF6F0DC, -0.04)
    s.text("kawa · ciasto", 4.7, 1.62, 0.46, 0xF6F0DC, -0.04)
    s.facade("awning", 5.6, 1.7, "PLASTER", at["awning"], (), 0xF0ECE2, low=None)
    for k in range(9):
        s.box(s.paint(red, 0.8), -0.25 + 0.68 * k, -0.25, 0.09 + 0.68 * k, 1.95, -0.01, 0.0)
    for w, part, flip in (("front", None, False), ("back", None, False), ("left", "side", False), ("right", "side", True)):
        b.wall(w, part, flip)
    b.roof("TILES")
    b.chimney(3.0, -1.0)
    b.steps(7.8, w=2.2)
    m, x0, x1, z = b.m, -5.5 + 0.8, -5.5 + 6.4, 4.7
    uv = b.uv
    top = [(x0, 2.55, z + 1.5), (x1, 2.55, z + 1.5), (x1, 3.0, z), (x0, 3.0, z)]
    t = [uv("awning", 0, 0.35), uv("awning", 5.6, 0.35), uv("awning", 5.6, 1.7), uv("awning", 0, 1.7)]
    m.quad(*top, "SHOP", t)
    m.quad(top[1], top[0], top[3], top[2], "SHOP", [t[1], t[0], t[3], t[2]])
    fall = [(x0, 2.32, z + 1.5), (x1, 2.32, z + 1.5), (x1, 2.55, z + 1.5), (x0, 2.55, z + 1.5)]
    t = [uv("awning", 0, 0.1), uv("awning", 5.6, 0.1), uv("awning", 5.6, 0.35), uv("awning", 0, 0.35)]
    m.quad(*fall, "SHOP", t)
    m.quad(fall[1], fall[0], fall[3], fall[2], "SHOP", [t[1], t[0], t[3], t[2]])
    b.finish("the village shop")


def shelves():
    """Shop shelves seen through glass, [256, 640, 3] linear."""
    import numpy as np
    r = c.rng(77)
    h, w = 256, 640
    im = np.zeros((h, w, 3)) + np.array([0.10, 0.085, 0.07])
    y = np.arange(h)[:, None] / h
    im *= (0.6 + 0.9 * (1 - y))[..., None]
    for base in (92, 156, 220):
        x = 6
        while x < w - 14:
            bw, bh = int(r.integers(6, 17)), int(r.integers(18, 46))
            n = int(r.integers(1, 5))
            col = c.srgb(int(r.choice([0xB3372C, 0xD9B44A, 0x3E6E3A, 0x2F5C93, 0xE4DCC6, 0x8E5A2E, 0xC9742B, 0x7C8C94, 0xF0F0EC, 0x5A2F4E])))
            for _ in range(n):
                if x + bw >= w - 6:
                    break
                shade = np.sin(np.linspace(0.35, 2.8, bw))[None, :, None]
                im[base - bh:base, x:x + bw] = col * shade * 0.75
                im[base - int(bh * 0.65):base - int(bh * 0.3), x + 1:x + bw - 1] = np.array([0.6, 0.58, 0.5]) * shade[:, 1:-1] * 0.8
                x += bw + 1
            x += int(r.integers(2, 10))
        im[base:base + 6] = np.array([0.36, 0.24, 0.13])
        im[base + 6:base + 12] *= 0.35
    fresh = c.fft_noise((h, w), 78, 1.0, 1, 12)
    glare = c.smoothstep(0.0, 1.4, fresh + 1.2 * (0.6 - y))[..., None] * 0.16
    band = c.smoothstep(0.02, 0.0, np.abs((np.arange(w)[None] / w + 0.35 * y) % 0.55 - 0.2) - 0.05)[..., None] * 0.05
    return im * 0.9 + (glare + band) * np.array([0.75, 0.85, 1.0])


@building("INN")
def inn():
    """The inn: plaster below, timber framing above, seats at the lake."""
    b = House("INN", 17.6, 10.4, 6.2, 5.0, "x", 9)
    s = b.sheet
    at = b.layout({"front": (17.6, 6.25), "side": (10.4, 11.2), "dormer": (2.2, 2.6)})
    cream, oak, green = 0xEDE4CC, 0x4A3524, 0x3C5B45
    o = s.tiled("BOARDS", 0x6A543E)

    def frame(w, z0, z1, posts, holes_):
        """Timber frame of one storey: rails, posts and braces."""
        for z in (z0 + 0.12, (z0 + z1) / 2 - 0.35, z1 - 0.12):
            for a, e in spans(0, w, [(q[0] - 0.05, q[0] + q[2] + 0.05) for q in holes_ if q[1] < z < q[1] + q[3]]):
                s.beam(o, a, z, e, z, 0.22)
        for x in posts:
            s.beam(o, x, z0 + 0.1, x, z1 - 0.1, 0.20, -0.035)
        for a, e in zip(posts, posts[1:]):
            if not any(a < q[0] + q[2] / 2 < e for q in holes_):
                s.beam(o, a + 0.1, z0 + 0.2, e - 0.1, z1 - 0.2, 0.16, -0.025)

    low = [(1.0, 1.05, 1.5, 1.55), (3.7, 1.05, 1.5, 1.55), (6.0, 1.05, 1.0, 1.55), (10.6, 1.05, 1.0, 1.55), (12.4, 1.05, 1.5, 1.55), (15.1, 1.05, 1.5, 1.55)]
    door = (7.95, 0.32, 1.7, 2.65)
    high = [(1.2, 4.05, 1.1, 1.35), (3.9, 4.05, 1.1, 1.35), (6.6, 4.05, 1.1, 1.35), (9.9, 4.05, 1.1, 1.35), (12.6, 4.05, 1.1, 1.35), (15.3, 4.05, 1.1, 1.35)]
    s.facade("front", 17.6, 6.25, "PLASTER", at["front"], holes(low + high, [door]), cream, 0.5)
    frame(17.6, 3.45, 6.2, [0.1, 1.0, 2.5, 3.7, 5.2, 6.4, 7.9, 9.7, 11.2, 12.4, 13.9, 15.1, 16.6, 17.5], high)
    for k, w in enumerate(low + high):
        s.window(*w, 100 + k, frame=0xE9E3D2 if k > 5 else green, bars=(2, 3) if w[2] < 1.4 else (3, 2), surround=None if k > 5 else 0xCDBF9F, flowers=k > 5)
    s.door(*door, 0x5B3A22, light=0.5, surround=0xCDBF9F)
    s.sign(5.6, 3.02, 12.0, 3.52, 0x3B2A1C, "GOSPODA  POD  WIERZBĄ", 0xE8C979, 0.36, 0x7A5A36)
    wins = [(1.6, 1.05, 1.2, 1.5), (7.6, 1.05, 1.2, 1.5), (1.7, 4.05, 1.1, 1.35), (4.65, 4.05, 1.1, 1.35), (7.6, 4.05, 1.1, 1.35),
            (3.2, 7.0, 1.0, 1.25), (6.2, 7.0, 1.0, 1.25)]
    s.facade("side", 10.4, 11.2, "PLASTER", at["side"], holes(wins), cream, 0.5)
    frame(10.4, 3.45, 6.2, [0.1, 1.5, 3.0, 4.45, 5.95, 7.4, 8.9, 10.3], wins[2:5])
    frame(10.4, 6.2, 8.9, [0.4, 1.7, 3.0, 4.4, 6.0, 7.4, 8.7, 10.0], wins[5:])
    s.beam(o, 0.0, 9.1, 10.4, 9.1, 0.22)
    s.beam(o, 5.2, 9.1, 5.2, 11.0, 0.20)
    for k, w in enumerate(wins):
        s.window(*w, 120 + k, frame=0xE9E3D2 if k > 1 else green, surround=None if k > 1 else 0xCDBF9F, flowers=k in (2, 3, 4))
    s.facade("dormer", 2.2, 2.6, "BOARDS", at["dormer"], holes([(0.5, 0.35, 1.2, 1.1)]), 0x6A543E, low=None)
    s.window(0.5, 0.35, 1.2, 1.1, 5, frame=0xE9E3D2, surround=0xE9E3D2)
    for side, part, flip in (("front", None, False), ("back", "front", True), ("left", "side", False), ("right", "side", True)):
        b.wall(side, part if side != "back" else "front", flip)
    b.roof("TILES", 0.6, 0.45)
    b.chimney(-5.0, 0.0)
    b.chimney(4.2, -0.6)
    for x in (-5.6, -1.9, 1.9, 5.6):
        b.dormer(x, "dormer", 2.2, 1.7, 0.85, 4.0, "TILES")
    b.steps(8.8, w=2.6, n=2)
    b.finish("the inn, timber-framed above")


def spans(a, b, cuts):
    """[a, b] without the ``cuts``."""
    out, x = [], a
    for lo, hi in sorted(cuts):
        if lo > x:
            out.append((x, lo))
        x = max(x, hi)
    return out + ([(x, b)] if x < b else [])


@building("BARN")
def barn():
    """A barn: boards on a fieldstone base."""
    b = House("BARN", 15.0, 9.6, 4.2, 4.9, "x", 11)
    s = b.sheet
    at = b.layout({"front": (15.0, 4.25), "side": (9.6, 9.1)}, (1024, 512))
    wood = 0x8A705A
    doors = [(5.6, 0.1, 3.8, 3.7)]
    s.facade("front", 15.0, 4.25, "BOARDS", at["front"], holes([(2.2, 2.0, 0.9, 0.8), (11.9, 2.0, 0.9, 0.8)], doors), wood, 0.9)
    s.big_doors(*doors[0], 0x5E3A2A)
    for x in (2.2, 11.9):
        s.window(x, 2.0, 0.9, 0.8, 3, frame=0x6A5644, bars=(2, 2), sill=None, curtains=False)
    m = s.tiled("BOARDS", 0x6A5644)
    for x in (0.1, 3.8, 5.4, 9.6, 11.2, 14.9):
        s.beam(m, x, 0.9, x, 4.2, 0.2)
    doors = [(3.6, 4.6, 2.4, 2.3)]
    s.facade("side", 9.6, 9.1, "BOARDS", at["side"], holes([(1.6, 1.9, 0.9, 0.8), (7.1, 1.9, 0.9, 0.8)], doors), wood, 0.9)
    s.big_doors(*doors[0], 0x5E3A2A)
    for x in (1.6, 7.1):
        s.window(x, 1.9, 0.9, 0.8, 3, frame=0x6A5644, bars=(2, 2), sill=None, curtains=False)
    s.beam(m, 0, 4.2, 9.6, 4.2, 0.24)
    s.beam(m, 4.8, 7.6, 4.8, 9.0, 0.18)
    for side, part, flip in (("front", None, False), ("back", "front", False), ("left", "side", False), ("right", "side", False)):
        b.wall(side, part, flip)
    b.roof("TILES", 0.55, 0.45, gutter=False)
    b.finish("a barn")


@building("BOATHSE")
def boathouse():
    """The boat shed, gable to the water."""
    b = House("BOATHSE", 6.4, 9.4, 3.0, 2.7, "z", 12)
    s = b.sheet
    at = b.layout({"front": (6.4, 5.75), "side": (9.4, 3.05)}, (1024, 512))
    wood, white = 0x9C5442, 0xEDE9DD
    doors = [(1.5, 0.12, 3.4, 2.75)]
    s.facade("front", 6.4, 5.75, "BOARDS", at["front"], holes([(2.65, 3.75, 1.1, 0.8)], doors), wood, 0.25)
    s.big_doors(*doors[0], 0xD8D2C2, windows=True)
    s.window(2.65, 3.75, 1.1, 0.8, 2, frame=white, surround=white, bars=(2, 2))
    w = s.paint(white, 0.8)
    for x in (-0.05, 6.25):
        s.box(w, x, 0.2, x + 0.2, 3.1, -0.05, 0.02)
    s.sign(1.7, 3.02, 4.7, 3.42, 0xEDE9DD, "PRZYSTAŃ", 0x2F4F70, 0.32)
    wins = [(1.3, 1.1, 1.1, 1.1), (4.15, 1.1, 1.1, 1.1), (7.0, 1.1, 1.1, 1.1)]
    s.facade("side", 9.4, 3.05, "BOARDS", at["side"], holes(wins), wood, 0.25)
    for k, q in enumerate(wins):
        s.window(*q, k, frame=white, surround=white, bars=(2, 2), curtains=False)
    s.ring(w, [(3.4 + 0.33 * math.cos(a / 8 * math.pi), 1.7 + 0.33 * math.sin(a / 8 * math.pi)) for a in range(16)],
           [(3.4 + 0.19 * math.cos(a / 8 * math.pi), 1.7 + 0.19 * math.sin(a / 8 * math.pi)) for a in range(16)], -0.09, 0.0)      # life ring
    for a in (45, 135, 225, 315):
        x, z = 3.4 + 0.26 * math.cos(math.radians(a)), 1.7 + 0.26 * math.sin(math.radians(a))
        s.box(s.paint(0xC23B28), x - 0.08, z - 0.08, x + 0.08, z + 0.08, -0.10, 0.0)
    for side, part, flip in (("front", None, False), ("back", "front", False), ("left", "side", False), ("right", "side", True)):
        b.wall(side, part, flip)
    b.roof("SLATE", 0.4, 0.4)
    b.finish("the boat shed")


@building("FIRESTN")
def fire_station():
    """The volunteer fire station with its hose tower."""
    b = House("FIRESTN", 15.4, 10.0, 4.9, 3.0, "x", 13)
    s = b.sheet
    at = b.layout({"front": (15.4, 4.95), "side": (10.0, 7.9), "tower": (3.2, 11.5)})
    white, red = 0xEFE9DC, 0xA3221C
    doors = [(1.0, 0.05, 3.7, 3.5), (5.5, 0.05, 3.7, 3.5)]
    entry = (10.3, 0.32, 1.2, 2.4)
    wins = [(12.3, 1.1, 1.3, 1.4)]
    s.facade("front", 15.4, 4.95, "PLASTER", at["front"], holes(wins, doors + [entry]), white, 0.35)
    for d in doors:
        s.big_doors(*d, red, windows=True)
        br = s.tiled("BRICK")
        for q in ((d[0] - 0.25, 0.35, d[0], d[1] + d[3] + 0.25), (d[0] + d[2], 0.35, d[0] + d[2] + 0.25, d[1] + d[3] + 0.25), (d[0], d[1] + d[3], d[0] + d[2], d[1] + d[3] + 0.25)):
            s.box(br, *q, -0.04, 0.02)
    s.door(*entry, red, light=0.4)
    s.window(*wins[0], 2, frame=0xF4F2EA, surround=0xC9BFA9)
    s.sign(1.0, 4.02, 9.2, 4.62, red, "STRAŻ  POŻARNA", 0xF6F1E2, 0.46, 0xE9D9A0)
    s.box(s.paint(0xC9BFA9, 0.8), -0.25, 4.72, 15.65, 4.95, -0.08, 0.02)
    wins = [(1.4, 1.1, 1.2, 1.4), (4.4, 1.1, 1.2, 1.4), (7.4, 1.1, 1.2, 1.4), (4.45, 5.4, 1.1, 1.2)]
    s.facade("side", 10.0, 7.9, "PLASTER", at["side"], holes(wins), white, 0.35)
    for k, w in enumerate(wins):
        s.window(*w, 4 + k, frame=0xF4F2EA, surround=0xC9BFA9)
    wins = [(1.05, 6.6, 1.1, 1.3), (1.2, 3.0, 0.8, 1.0)]
    s.facade("tower", 3.2, 11.5, "PLASTER", at["tower"], holes(wins), white, 0.35)
    for k, w in enumerate(wins):
        s.window(*w, 8 + k, frame=0xF4F2EA, surround=0xC9BFA9, curtains=False)
    lv = s.paint(0x5A4636)
    for k in range(12):
        s.box(lv, 0.7, 9.0 + k * 0.13, 2.5, 9.09 + k * 0.13, -0.05, 0.0, tilt=0.03)
    for side, part, flip in (("front", None, False), ("back", "front", True), ("left", "side", False), ("right", "side", True)):
        b.wall(side, part, flip)
    b.roof("TILES")
    m, x, z, w, h = b.m, 5.6, -3.2, 1.6, 11.5
    for (ax, az), (bx, bz) in zip([(-1, 1), (1, 1), (1, -1), (-1, -1)], [(1, 1), (1, -1), (-1, -1), (-1, 1)]):
        q = [(x + ax * w, 0, z + az * w), (x + bx * w, 0, z + bz * w), (x + bx * w, h, z + bz * w), (x + ax * w, h, z + az * w)]
        m.quad(*q, b.name, [b.uv("tower", *p) for p in ((0, 0), (3.2, 0), (3.2, h), (0, h))])
        e = 2.05
        q = [(x + ax * e, h - 0.1, z + az * e), (x + bx * e, h - 0.1, z + bz * e), (x, h + 2.6, z)]
        m.add(q, [(0, 1.1), (1.4, 1.1), (0.7, 0)], [(0, 1, 2)], "TILES")
        m.add([(q[1][0], q[1][1], q[1][2]), (q[0][0], q[0][1], q[0][2]), (x, h - 0.1, z)], [(0, 0), (1.4, 0), (0.7, 0.7)], [(0, 1, 2)], "BOARDS")
    b.finish("the fire station")


def arch(x, z, w, h, d=0.0, n=8):
    """Outline of a pointed-arch opening, anticlockwise from lower left, moved
    out by ``d`` all round. Each side's arc is centred on the other's foot."""
    top = z + h - w * math.sin(math.pi / 3)
    end = math.acos(w / 2 / (w + d))
    right = [((w + d) * math.cos(end * k / n), (w + d) * math.sin(end * k / n)) for k in range(n + 1)]
    return ([(x - d, z - d), (x + w + d, z - d)] + [(x + px, top + pz) for px, pz in right]
            + [(x + w - px, top + pz) for px, pz in right[-2::-1]])


def leaded():
    """Stained glass from outside: dark, small panes, [256, 128, 3]."""
    import numpy as np
    r = c.rng(5)
    h, w = 256, 128
    y, x = np.mgrid[0:h, 0:w]
    a, b = (x + y / 1.6) / 14.0, (x - y / 1.6) / 14.0
    ids = (np.floor(a).astype(int) * 31 + np.floor(b).astype(int) * 17) % 97
    colours = np.array([c.srgb(q) for q in (0x3B4650, 0x46525C, 0x2F3A46, 0x4A4236, 0x37463E, 0x54333A, 0x5A6872)])
    im = colours[r.integers(0, len(colours), 97)[ids]] * 0.9
    lead = np.minimum(np.abs(a - np.round(a)), np.abs(b - np.round(b))) < 0.06
    im[lead] = 0.015
    return im


@building("CHURCH")
def church():
    """The brick church: nave, tower and a green copper spire."""
    b = House("CHURCH", 11.0, 20.0, 7.6, 6.4, "z", 14)
    s = b.sheet
    at = b.layout({"front": (11.0, 14.0), "side": (20.0, 7.65), "tower": (6.0, 19.0), "towerf": (6.0, 19.0)})
    trim = 0xD8CDB4
    brick, plain = s.tiled("BRICK"), s.paint(trim, 0.85)
    glass = s.picture("leaded", leaded())

    def lancet(x, z, w, h, deep=True):
        o = arch(x, z, w, h)
        n = len(o)
        v = [(px, -0.005, pz) for px, pz in o]
        s.faces(glass, v, [((px - x) / w, (pz - z) / 2.0) for px, _, pz in v], [tuple(range(n))])
        s.ring(plain, arch(x, z, w, h, 0.16), o, -0.07, 0.02)
        s.ring(brick, arch(x, z, w, h, 0.40), arch(x, z, w, h, 0.16), -0.05, 0.02)
        s.box(plain, x + w / 2 - 0.035, z, x + w / 2 + 0.035, z + h - w * 0.35, -0.05, 0.0)
        for k in range(1, int(h / 0.9)):
            s.box(s.paint(0x3A3632), x, z + 0.9 * k, x + w, z + 0.9 * k + 0.03, -0.03, 0.0)
        s.box(plain, x - 0.25, z - 0.14, x + w + 0.25, z, -0.14, 0.0)
        s.streaks.append((s.o[0] + x - 0.2, s.o[0] + x + w + 0.2, s.o[1] + z - 0.14, 1.4))

    def buttress(x, h):
        s.box(brick, x - 0.35, 0, x + 0.35, h, -0.22, 0.02)
        s.box(plain, x - 0.42, h, x + 0.42, h + 0.16, -0.28, 0.02)

    s.facade("front", 11.0, 14.0, "BRICK", at["front"], (), None, 0.8)
    for x in (1.3, 8.5):
        lancet(x, 2.2, 1.2, 4.2)
    lancet(4.9, 9.0, 1.2, 2.6)
    for k in range(9):                             # stepped arcading up the gable
        for sx in (1, -1):
            x = 5.5 + sx * (0.9 + 0.55 * k)
            z = 14.0 - (0.9 + 0.55 * k) * 6.4 / 5.5 - 1.0
            if z > 8.6:
                s.box(plain, x - 0.16, z - 0.9, x + 0.16, z, -0.02, 0.01)
    s.box(plain, -0.25, 7.35, 11.25, 7.6, -0.08, 0.02)
    s.facade("side", 20.0, 7.65, "BRICK", at["side"], (), None, 0.8)
    for k in range(5):
        lancet(1.55 + 3.9 * k, 2.0, 1.3, 4.6)
        buttress(0.35 + 3.9 * k if k else 0.4, 5.6)
    buttress(19.6, 5.6)
    for k in range(50):
        s.box(brick, 0.1 + 0.4 * k, 7.1, 0.3 + 0.4 * k, 7.35, -0.1, 0.0)
    s.box(plain, -0.25, 7.35, 20.25, 7.6, -0.12, 0.02)
    for part in ("tower", "towerf"):
        s.facade(part, 6.0, 19.0, "BRICK", at[part], (), None, 0.8)
        for x in (0.4, 5.6):
            s.box(brick, x - 0.4, 0, x + 0.4, 17.9, -0.12, 0.02)
        for z in (6.2, 12.4, 17.9):
            s.box(plain, -0.25, z, 6.25, z + 0.25, -0.16, 0.02)
            for k in range(14):
                s.box(brick, 0.1 + 0.42 * k, z - 0.32, 0.32 + 0.42 * k, z, -0.14, 0.0)
        dark, slat = s.paint(0x15130F), s.paint(0x5C5348)
        for x in (1.35, 3.45):                      # the belfry's louvred openings
            o = arch(x, 13.5, 1.2, 3.4)
            s.fan(dark, o, -0.005)
            for k in range(20):
                s.box(slat, x + 0.02, 13.55 + 0.13 * k, x + 1.18, 13.63 + 0.13 * k, -0.05, 0.0, tilt=0.03)
            s.ring(plain, arch(x, 13.5, 1.2, 3.4, 0.14), o, -0.09, 0.02)
        face = [(3.0 + 0.95 * math.cos(math.pi * k / 24), 10.4 + 0.95 * math.sin(math.pi * k / 24)) for k in range(48)]    # clock
        s.fan(s.paint(0xE9E4D4, 0.5), face, -0.10)
        s.ring(s.paint(0x2B2620), [(3.0 + 1.05 * math.cos(math.pi * k / 24), 10.4 + 1.05 * math.sin(math.pi * k / 24)) for k in range(48)], face, -0.14, 0.0)
        for k in range(12):
            a = math.pi * k / 6
            s.beam(s.paint(0x1A1815), 3.0 + 0.72 * math.sin(a), 10.4 + 0.72 * math.cos(a), 3.0 + 0.88 * math.sin(a), 10.4 + 0.88 * math.cos(a), 0.05, -0.12, -0.10)
        s.beam(s.paint(0x1A1815), 3.0, 10.4, 3.0 + 0.45 * math.sin(5.2), 10.4 + 0.45 * math.cos(5.2), 0.09, -0.13, -0.10)
        s.beam(s.paint(0x1A1815), 3.0, 10.4, 3.0 + 0.70 * math.sin(1.05), 10.4 + 0.70 * math.cos(1.05), 0.06, -0.14, -0.10)
        if part == "tower":
            lancet(2.4, 7.2, 1.2, 1.9)
            lancet(2.4, 2.2, 1.2, 3.2)
        else:                                       # the portal
            for k, d in enumerate((0.75, 0.50, 0.25)):
                s.ring(plain if k % 2 else brick, arch(1.9, 0.3, 2.2, 4.4, d), arch(1.9, 0.3, 2.2, 4.4, d - 0.25), -0.22 + 0.06 * k, 0.02)
            s.fan(s.tiled("BOARDS", 0x6B4A32), arch(1.9, 0.3, 2.2, 4.4), -0.01)
            s.box(s.paint(0x2B2620), 2.98, 0.3, 3.02, 4.4, -0.03, 0.0)
            for z in (1.0, 2.6):
                for x in (1.95, 3.35):
                    s.box(s.paint(0x26221E, 0.5, 0.6), x, z, x + 0.7, z + 0.07, -0.04, 0.0)
            lancet(2.4, 6.75, 1.2, 1.9)
    for side, part, flip in (("front", None, False), ("back", "front", False), ("left", "side", False), ("right", "side", True)):
        b.wall(side, part, flip)
    b.roof("TILES", 0.35, 0.30)
    # The tower stands in front of the nave's south gable.
    m, w, h, z = b.m, 3.0, 19.0, 10.0 + 2.6
    corners = [(-1, 1), (1, 1), (1, -1), (-1, -1)]
    for k in range(4):
        (ax, az), (bx, bz) = corners[k], corners[(k + 1) % 4]
        part = "towerf" if k == 0 else "tower"
        q = [(ax * w, 0, z + az * w), (bx * w, 0, z + bz * w), (bx * w, h, z + bz * w), (ax * w, h, z + az * w)]
        m.quad(*q, b.name, [b.uv(part, *p) for p in ((0, 0), (6.0, 0), (6.0, h), (0, h))])
        q = [(ax * (w + 0.05), -FOOTING, z + az * (w + 0.05)), (bx * (w + 0.05), -FOOTING, z + bz * (w + 0.05)),
             (bx * (w + 0.05), 0.15, z + bz * (w + 0.05)), (ax * (w + 0.05), 0.15, z + az * (w + 0.05))]
        m.quad(*q, "FIELDSTONE", [(0, 0.85), (1.9, 0.85), (1.9, 0), (0, 0)])
        # A steep pyramid, broached to an octagon near its foot.
        e = 3.35
        a0, a1 = (ax * e, h - 0.1, z + az * e), (bx * e, h - 0.1, z + bz * e)
        mid = lambda t: tuple(a0[i] + (a1[i] - a0[i]) * t for i in range(3))
        o0, o1 = mid(0.29), mid(0.71)
        up = 2.2
        lift = lambda p, f=0.80: (p[0] * f, h + up, z + (p[2] - z) * f)
        m.quad(a0, a1, lift(o1), lift(o0), "COPPER", [(0, 0.6), (1.7, 0.6), (1.2, 0), (0.5, 0)])
        nx = corners[(k + 2) % 4]
        a2 = (nx[0] * e, h - 0.1, z + nx[1] * e)
        o2 = tuple(a1[i] + (a2[i] - a1[i]) * 0.29 for i in range(3))
        m.add([a1, lift(o2), lift(o1)], [(0.5, 0.6), (0.9, 0), (0.1, 0)], [(0, 1, 2)], "COPPER")
        tip = (0, h + 14.5, z)
        m.add([lift(o0), lift(o1), tip], [(0, 3.0), (0.6, 3.0), (0.3, 0)], [(0, 1, 2)], "COPPER")
        m.add([lift(o1), lift(o2), tip], [(0, 3.0), (0.6, 3.0), (0.3, 0)], [(0, 1, 2)], "COPPER")
        m.add([a1, a0, (0, h - 0.1, z)], [(0, 0), (2, 0), (1, 1)], [(0, 1, 2)], "BOARDS")
    m.tube([(0, h + 14.2, z), (0, h + 16.2, z)], [0.06, 0.05], 5, "BLACK")
    m.box((-0.45, h + 15.3, z - 0.05), (0.45, h + 15.42, z + 0.05), "BLACK", 1.0)
    m.tube([(0, h + 14.3, z), (0, h + 14.55, z), (0, h + 14.8, z)], [0.05, 0.22, 0.05], 6, "BRASS")
    # The apse, round the back.
    r, hh, pts = 3.6, 6.4, []
    for k in range(6):
        a = math.pi * k / 5
        pts.append((r * math.cos(a), -10.0 - r * math.sin(a)))
    for k in range(5):
        (ax, az), (bx, bz) = pts[k], pts[k + 1]
        width = math.dist(pts[k], pts[k + 1])
        q = [(ax, -FOOTING, az), (bx, -FOOTING, bz), (bx, hh, bz), (ax, hh, az)]
        x0 = 1.55 + 0.65 - width / 2
        zz = lambda v: max(v, 0.0)
        m.quad(*[(p[0], zz(p[1]) if i < 2 else p[1], p[2]) for i, p in enumerate(q)], b.name,
               [b.uv("side", *p) for p in ((x0, 0), (x0 + width, 0), (x0 + width, hh + 0.9), (x0, hh + 0.9))])
        m.quad(q[0], q[1], (bx, 0, bz), (ax, 0, az), "FIELDSTONE", [(0, 0.75), (0.7, 0.75), (0.7, 0), (0, 0)])
        f = 1.10
        m.add([(ax * f, hh - 0.1, -10 + (az + 10) * f), (bx * f, hh - 0.1, -10 + (bz + 10) * f), (0, hh + 3.6, -10.0)], [(0, 1.8), (0.9, 1.8), (0.45, 0)], [(0, 1, 2)], "TILES")
    b.finish("the village church")


if __name__ == "__main__":
    names = [a for a in sys.argv[1:] if not a.startswith("-")]
    BAKE = "--models" not in sys.argv
    for n in names or HOUSES:
        fn, args, kwargs = HOUSES[n]
        fn(n, *args, **kwargs) if args else fn(**kwargs)
