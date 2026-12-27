"""Street furniture, boats and other things of the lakeside village.

    python scripts/testdata/blender/lakeside/props.py [NAME ...]

Writes models/<NAME>.obj, made of the stored textures, and the sheet of
painted signs (textures/SIGNS.png). Origin on the ground; boats float with
their waterline at y = 0. Yaw 0 looks south (+z).
"""
import math
import sys

import common as c
import facade
from modelkit import Model

SIGNS_SIZE, SIGNS_RES = (4.0, 4.0), (512, 512)
# name: (x, z, width, height) on the sheet of signs, metres at sign scale.
SIGNS = {
    "place": (0.1, 3.3, 1.8, 0.6),
    "lake": (2.1, 3.3, 1.8, 0.6),
    "speed": (0.1, 2.4, 0.8, 0.8),
    "priority": (1.1, 2.4, 0.8, 0.8),
    "bend": (2.1, 2.4, 0.8, 0.8),
    "stop": (3.1, 2.4, 0.8, 0.8),
    "info": (0.1, 0.9, 1.8, 1.4),
    "menu": (2.1, 1.0, 0.8, 1.2),
    "bus": (3.1, 1.3, 0.6, 0.9),
    "post": (3.1, 0.1, 0.6, 1.0),
    "timber": (0.1, 0.1, 2.8, 0.7),
}


def disc(x, z, r, n=32):
    return [(x + r * math.cos(2 * math.pi * k / n), z + r * math.sin(2 * math.pi * k / n)) for k in range(n)]


def bake_signs():
    """All painted boards on one sheet."""
    s = facade.Sheet(21)
    p = s.paint
    wood = s.tiled("BOARDS", 0x8A6A4A)
    s.rect(p(0x8E8E8A), -0.2, -0.2, 4.2, 4.2, 0.05)
    x, z, w, h = SIGNS["place"]
    s.box(p(0x1F1F1F), x, z, x + w, z + h, -0.02, 0)
    s.box(p(0xF2F1EC), x + 0.03, z + 0.03, x + w - 0.03, z + h - 0.03, -0.03, 0)
    s.text("WIERZBOWO", x + w / 2, z + 0.36, 0.27, 0x151515, -0.03, 0.002)
    s.text("nad jeziorem", x + w / 2, z + 0.13, 0.13, 0x151515, -0.03, 0.002)
    x, z, w, h = SIGNS["lake"]
    s.rect(wood, x, z, x + w, z + h, 0.0)
    s.text("PLAŻA  ·  POMOST", x + w / 2, z + 0.41, 0.17, 0xF2EBD6, -0.0, 0.004)
    s.text("400 m", x + w / 2, z + 0.17, 0.17, 0xF2EBD6, -0.0, 0.004)
    for name, body in (("speed", "40"), ("stop", None), ("priority", None), ("bend", None)):
        x, z, w, h = SIGNS[name]
        cx, cz = x + w / 2, z + h / 2
        if name == "speed":
            s.fan(p(0xB3221C), disc(cx, cz, 0.38), -0.01)
            s.fan(p(0xF4F3EE), disc(cx, cz, 0.30), -0.02)
            s.text(body, cx, cz, 0.36, 0x151515, -0.02, 0.002)
        elif name == "stop":
            s.fan(p(0xF4F3EE), disc(cx, cz, 0.40, 8), -0.01)
            s.fan(p(0xB3221C), disc(cx, cz, 0.37, 8), -0.02)
            s.text("STOP", cx, cz, 0.24, 0xF4F3EE, -0.02, 0.002)
        elif name == "priority":
            for r, col, y in ((0.40, 0x1F1F1F, -0.01), (0.385, 0xF4F3EE, -0.02), (0.28, 0xE2A81E, -0.03)):
                s.fan(p(col), disc(cx, cz, r, 4), y)
        else:
            for r, col, y in ((0.40, 0xB3221C, -0.01), (0.30, 0xE8C53A, -0.02)):
                s.fan(p(col), [(cx + r * math.cos(a), cz - 0.06 + r * math.sin(a)) for a in (math.pi / 2 + 2 * math.pi * k / 3 for k in range(3))], y)
            for a, b in (((0.03, -0.18), (0.03, -0.04)), ((0.03, -0.04), (-0.05, 0.04)), ((-0.05, 0.04), (-0.05, 0.12))):
                s.beam(p(0x151515), cx + a[0], cz + a[1], cx + b[0], cz + b[1], 0.05, -0.04, -0.03)
    x, z, w, h = SIGNS["info"]                      # a map of the lake
    s.rect(wood, x, z, x + w, z + h, 0.0)
    s.box(p(0xE9E2CC), x + 0.08, z + 0.08, x + w - 0.08, z + h - 0.24, -0.01, 0)
    s.text("JEZIORO WIERZBOWSKIE", x + w / 2, z + h - 0.13, 0.12, 0xF2EBD6, 0.0, 0.004)
    lake = [(x + 0.9 + 0.62 * math.cos(a) * (1 + 0.08 * math.sin(3 * a)), z + 0.62 + 0.40 * math.sin(a) * (1 + 0.1 * math.cos(2 * a))) for a in (math.pi * k / 20 for k in range(40))]
    s.fan(p(0x8FB07A), [(x + 0.1, z + 0.1), (x + w - 0.1, z + 0.1), (x + w - 0.1, z + h - 0.26), (x + 0.1, z + h - 0.26)], -0.015)
    s.ring(p(0x5C5A56), [(px + (px - x - 0.9) * 0.16, pz + (pz - z - 0.62) * 0.16) for px, pz in lake],
           [(px + (px - x - 0.9) * 0.10, pz + (pz - z - 0.62) * 0.10) for px, pz in lake], -0.02, 0)
    s.fan(p(0x4F86AE), lake, -0.022)
    s.fan(p(0x8FB07A), disc(x + 0.8, z + 0.62, 0.09), -0.025)
    x, z, w, h = SIGNS["menu"]
    s.box(wood, x, z, x + w, z + h, -0.02, 0)
    s.box(p(0x23292A), x + 0.05, z + 0.05, x + w - 0.05, z + h - 0.05, -0.03, 0)
    for k, (body, size) in enumerate((("DZIŚ", 0.17), ("ryba z jeziora", 0.10), ("pierogi", 0.12), ("żurek", 0.12), ("szarlotka", 0.12))):
        s.text(body, x + w / 2, z + h - 0.20 - 0.21 * k, size, 0xEDEBE2, -0.03, 0.001)
    x, z, w, h = SIGNS["bus"]
    s.box(p(0xE2B72A), x, z, x + w, z + h, -0.02, 0)
    s.fan(p(0x1C4B86), disc(x + w / 2, z + 0.58, 0.24), -0.03)
    s.text("A", x + w / 2, z + 0.58, 0.34, 0xF4F3EE, -0.03, 0.002)
    s.text("WIERZBOWO", x + w / 2, z + 0.20, 0.085, 0x151515, -0.02, 0.002)
    s.text("rynek", x + w / 2, z + 0.09, 0.08, 0x151515, -0.02, 0.002)
    x, z, w, h = SIGNS["post"]
    s.box(p(0xB02A20), x, z, x + w, z + h, -0.02, 0)
    s.box(p(0x7E1C16), x + 0.08, z + 0.72, x + w - 0.08, z + 0.80, -0.03, 0)
    s.box(p(0xEFE9DA), x + 0.15, z + 0.30, x + w - 0.15, z + 0.58, -0.025, 0)
    x, z, w, h = SIGNS["timber"]
    s.box(wood, x, z, x + w, z + h, -0.02, 0)
    s.text("WYPOŻYCZALNIA ŁODZI", x + w / 2, z + 0.35, 0.23, 0xF2EBD6, -0.02, 0.004)
    s.bake("SIGNS", SIGNS_SIZE, SIGNS_RES, samples=64)


def board(m, name, x, y, z, w, h=None, yaw=0.0, back="STEEL"):
    """A painted board centred on x with its foot at y, both faces."""
    sx, sz, sw, sh = SIGNS[name]
    h = h or w * sh / sw
    ca, sa = math.cos(yaw), math.sin(yaw)
    co = [(x - w / 2 * ca, y, z + w / 2 * sa), (x + w / 2 * ca, y, z - w / 2 * sa)]
    q = [co[0], co[1], (co[1][0], y + h, co[1][2]), (co[0][0], y + h, co[0][2])]
    S = SIGNS_SIZE[0]
    uv = [(sx / S, 1 - sz / S), ((sx + sw) / S, 1 - sz / S), ((sx + sw) / S, 1 - (sz + sh) / S), (sx / S, 1 - (sz + sh) / S)]
    m.quad(*q, "SIGNS", uv)
    d = (-0.02 * sa, -0.02 * ca)
    m.quad(*[(p[0] + d[0], p[1], p[2] + d[1]) for p in (q[1], q[0], q[3], q[2])], back)


PROPS = {}


def prop(name, note):
    def wrap(fn):
        PROPS[name] = (fn, note)
        return fn
    return wrap


def slats(m, x0, x1, z0, z1, y, n, texture="PLANKS", thick=0.04, along="x"):
    """Boards side by side in a level plane."""
    for k in range(n):
        if along == "x":
            a, b = z0 + (z1 - z0) * k / n, z0 + (z1 - z0) * (k + 0.85) / n
            m.box((x0, y, a), (x1, y + thick, b), texture, 3.0)
        else:
            a, b = x0 + (x1 - x0) * k / n, x0 + (x1 - x0) * (k + 0.85) / n
            m.box((a, y, z0), (b, y + thick, z1), texture, 3.0)


@prop("LAMP", "a cast-iron street lamp, 4.3 m")
def lamp(m):
    ys = [0, 0.25, 0.30, 0.9, 1.0, 3.35, 3.45, 3.55]
    m.tube([(0, y, 0) for y in ys], [0.17, 0.15, 0.10, 0.085, 0.06, 0.045, 0.09, 0.05], 8, "BLACK", 2, 1)
    m.tube([(0, 3.55, 0), (0, 4.0, 0)], [0.13, 0.20], 6, "LAMP", 1, 1)
    m.tube([(0, 4.0, 0), (0, 4.04, 0), (0, 4.24, 0), (0, 4.40, 0)], [0.26, 0.25, 0.09, 0.02], 6, "BLACK", 2, 1)
    m.box((-0.42, 3.22, -0.02), (0.42, 3.26, 0.02), "BLACK")


@prop("BENCH", "a park bench")
def bench(m):
    for x in (-0.75, 0.75):
        m.box((x - 0.03, 0, -0.22), (x + 0.03, 0.42, -0.16), "BLACK", skip=("y-",))
        m.box((x - 0.03, 0, 0.18), (x + 0.03, 0.42, 0.24), "BLACK", skip=("y-",))
        m.box((x - 0.03, 0.38, -0.24), (x + 0.03, 0.43, 0.26), "BLACK")
        m.tube([(x, 0.40, -0.22), (x, 0.88, -0.36)], [0.03, 0.03], 4, "BLACK")
    slats(m, -0.95, 0.95, -0.20, 0.26, 0.43, 4)
    for k in range(3):
        y = 0.54 + 0.12 * k
        z = -0.24 - 0.04 * k
        m.box((-0.95, y, z - 0.02), (0.95, y + 0.09, z + 0.02), "PLANKS", 3.0)


@prop("BIN", "a slatted litter bin")
def litter_bin(m):
    m.tube([(0, 0.05, 0), (0, 0.8, 0)], [0.22, 0.26], 8, "BOARDS", 0.6, 3)
    m.tube([(0, 0.76, 0), (0, 0.84, 0)], [0.28, 0.28], 8, "BLACK", 1, 1, cap=True)
    m.tube([(0, 0, 0), (0, 0.08, 0)], [0.24, 0.24], 8, "BLACK")


@prop("TABLE", "a cafe table under a parasol")
def table(m):
    m.tube([(0, 0, 0), (0, 0.05, 0)], [0.30, 0.26], 8, "BLACK", cap=True)
    m.tube([(0, 0.05, 0), (0, 2.45, 0)], [0.03, 0.025], 5, "BOARDS", 0.1, 3)
    m.tube([(0, 0.70, 0), (0, 0.74, 0)], [0.52, 0.52], 12, "BOARDS", 1, 3, cap=True)
    n, r, y0, y1 = 8, 1.45, 1.98, 2.48
    for k in range(n):
        a, b = 2 * math.pi * k / n, 2 * math.pi * (k + 1) / n
        p, q = (r * math.cos(a), y0, -r * math.sin(a)), (r * math.cos(b), y0, -r * math.sin(b))
        tex = "REDPNT" if k % 2 else "CLOTH"
        for tri, uv in (((p, q, (0, y1, 0)), ((0, 1), (1, 1), (0.5, 0))), ((q, p, (0, y1 - 0.02, 0)), ((0, 1), (1, 1), (0.5, 0)))):
            m.add(tri, uv, [(0, 1, 2)], tex)
        d = [(x, y0 - 0.14, z) for x, _, z in (p, q)]
        m.quad(d[0], d[1], q, p, tex)
        m.quad(d[1], d[0], p, q, tex)


@prop("CHAIR", "a wooden garden chair")
def chair(m):
    for x in (-0.19, 0.19):
        m.box((x - 0.02, 0, 0.15), (x + 0.02, 0.44, 0.19), "BOARDS", 3, skip=("y-",))
        m.box((x - 0.02, 0, -0.21), (x + 0.02, 0.88, -0.17), "BOARDS", 3, skip=("y-",))
    slats(m, -0.22, 0.22, -0.20, 0.21, 0.44, 4, "BOARDS", 0.025)
    for y in (0.58, 0.72):
        m.box((-0.20, y, -0.20), (0.20, y + 0.08, -0.18), "BOARDS", 3)


@prop("FENCE", "a section of white picket fence, 2.4 m")
def fence(m):
    for x in (-1.16, 1.16):
        m.box((x - 0.05, 0, -0.05), (x + 0.05, 1.05, 0.05), "WHITE", skip=("y-",))
    for y in (0.28, 0.74):
        m.box((-1.2, y, -0.03), (1.2, y + 0.07, 0.0), "WHITE")
    for k in range(13):
        x = -1.05 + 0.175 * k
        pts = [(x - 0.045, 0.10), (x + 0.045, 0.10), (x + 0.045, 0.90), (x, 0.97), (x - 0.045, 0.90)]
        uv = [(p[0], p[1]) for p in pts]
        m.add([(px, y, 0.02) for px, y in pts], uv, [(0, 1, 2), (0, 2, 4), (4, 2, 3)], "WHITE")
        m.add([(px, y, 0.0) for px, y in pts], uv, [(1, 0, 4), (1, 4, 2), (2, 4, 3)], "WHITE")


@prop("RAIL", "a section of the iron quay railing, 2.8 m")
def rail(m):
    for x in (-1.36, 1.36):
        m.tube([(x, 0, 0), (x, 0.12, 0), (x, 1.02, 0), (x, 1.10, 0), (x, 1.18, 0)], [0.08, 0.05, 0.045, 0.075, 0.02], 6, "BLACK")
    for y in (0.16, 0.62, 0.96):
        m.box((-1.36, y, -0.02), (1.36, y + 0.045, 0.02), "BLACK")


@prop("BRAIL", "a section of the plank bridge's railing, 3.8 m")
def bridge_rail(m):
    for x in (-1.86, 1.86):
        m.box((x - 0.06, 0, -0.06), (x + 0.06, 1.0, 0.06), "BOARDS", 3, skip=("y-",))
    for y, w in ((0.42, 0.06), (0.92, 0.08)):
        m.box((-1.9, y, -0.03), (1.9, y + w, 0.03), "BOARDS", 3)
    for s in (1, -1):                               # crossed braces
        m.tube([(-1.8, 0.05 if s > 0 else 0.90, 0), (1.8, 0.90 if s > 0 else 0.05, 0)], [0.03, 0.03], 4, "BOARDS", 0.1, 3)


@prop("HAY", "a round bale of hay")
def hay(m):
    n, r, w = 14, 0.72, 0.62
    ring = [(0.0 + r * math.cos(2 * math.pi * k / n), r + r * math.sin(2 * math.pi * k / n) - 0.03) for k in range(n)]
    for k in range(n):
        (z0, y0), (z1, y1) = ring[k], ring[(k + 1) % n]
        u0, u1 = 1.5 * k / n, 1.5 * (k + 1) / n
        m.quad((w, y0, z0), (w, y1, z1), (-w, y1, z1), (-w, y0, z0), "STRAW", [(0, u0), (0, u1), (0.4, u1), (0.4, u0)])
    for s in (1, -1):
        co = [(s * w, r - 0.03, 0)] + [(s * w, y, z) for z, y in ring]
        uv = [(0.2, 0.2)] + [(0.2 + 0.2 * z / r, 0.2 + 0.2 * (y - r) / r) for z, y in ring]
        m.add(co, uv, [(0, 1 + (k + 1) % n, 1 + k) if s > 0 else (0, 1 + k, 1 + (k + 1) % n) for k in range(n)], "STRAW")


@prop("BARREL", "an oak barrel")
def barrel(m):
    m.tube([(0, y, 0) for y in (0, 0.25, 0.5, 0.75, 0.95)], [0.27, 0.32, 0.34, 0.32, 0.27], 10, "BOARDS", 0.7, 3, cap=True)
    for y, r in ((0.10, 0.30), (0.32, 0.335), (0.64, 0.335), (0.85, 0.30)):
        m.tube([(0, y - 0.03, 0), (0, y + 0.03, 0)], [r + 0.008, r + 0.008], 10, "STEEL", 2, 1)


@prop("CRATE", "a fish crate")
def crate(m):
    for y in (0.0, 0.14, 0.28):
        for z in (-0.25, 0.23):
            m.box((-0.38, y, z), (0.38, y + 0.11, z + 0.02), "BOARDS", 3)
        for x in (-0.38, 0.36):
            m.box((x, y, -0.25), (x + 0.02, y + 0.11, 0.25), "BOARDS", 3)
    m.box((-0.36, 0.02, -0.23), (0.36, 0.05, 0.23), "BOARDS", 3)
    m.box((-0.33, 0.05, -0.20), (0.33, 0.27, 0.20), "THATCH", 3, skip=("y-",))


def traffic(name, face, w, y, corners):
    """A road sign: ``face`` cut out along ``corners`` (metres from the middle
    of its picture)."""
    def build(m):
        m.tube([(0, 0, 0), (0, y + w * 0.9, 0)], [0.035, 0.035], 6, "STEEL", 1, 1, cap=True)
        sx, sz, sw, sh = SIGNS[face]
        k, S, n = w / sw, SIGNS_SIZE[0], len(corners)
        uv = [((sx + sw / 2 + px) / S, 1 - (sz + sh / 2 + pz) / S) for px, pz in corners]
        cy = y + sh * k / 2
        fan = [(0, i, i + 1) for i in range(1, n - 1)]
        m.add([(px * k, cy + pz * k, 0.05) for px, pz in corners], uv, fan, "SIGNS")
        m.add([(px * k, cy + pz * k, 0.035) for px, pz in corners], corners, [(a, d, b) for a, b, d in fan], "STEEL")
    PROPS[name] = (build, "a road sign: " + face)


traffic("SGSPEED", "speed", 0.70, 1.9, disc(0, 0, 0.375, 14))
traffic("SGPRIOR", "priority", 0.80, 1.85, disc(0, 0, 0.395, 4))
traffic("SGBEND", "bend", 0.90, 1.8, [(0.39 * math.cos(a), -0.06 + 0.39 * math.sin(a)) for a in (math.pi / 2 + 2 * math.pi * k / 3 for k in range(3))])
traffic("SGBUS", "bus", 0.55, 1.75, [(-0.3, -0.45), (0.3, -0.45), (0.3, 0.45), (-0.3, 0.45)])


@prop("SGPLACE", "the village's name at the roadside")
def place_sign(m):
    for x in (-0.75, 0.75):
        m.tube([(x, 0, 0), (x, 1.75, 0)], [0.035, 0.035], 6, "STEEL", 1, 1, cap=True)
    board(m, "place", 0, 1.1, 0.05, 1.8)


@prop("SGBEACH", "a wooden signpost to the beach")
def beach_sign(m):
    for x in (-0.7, 0.7):
        m.box((x - 0.06, 0, -0.06), (x + 0.06, 1.75, 0.06), "BOARDS", 3, skip=("y-",))
    board(m, "lake", 0, 1.05, 0.07, 1.8, back="BOARDS")


@prop("INFO", "a map of the lake under a little roof")
def info(m):
    for x in (-1.0, 1.0):
        m.box((x - 0.07, 0, -0.07), (x + 0.07, 2.25, 0.07), "BOARDS", 3, skip=("y-",))
    board(m, "info", 0, 0.75, 0.08, 1.9, back="BOARDS")
    for s in (1, -1):
        q = [(-1.35, 2.18, 0.45 * s), (1.35, 2.18, 0.45 * s), (1.35, 2.55, 0), (-1.35, 2.55, 0)]
        uv = [(0, 0.23), (1.08, 0.23), (1.08, 0), (0, 0)]
        m.quad(*(q if s > 0 else [q[1], q[0], q[3], q[2]]), "SLATE", uv)
        q = [(p[0], p[1] - 0.05, p[2]) for p in q]
        m.quad(*([q[1], q[0], q[3], q[2]] if s > 0 else q), "BOARDS", uv)


@prop("MENU", "the inn's menu board")
def menu(m):
    for s in (1, -1):
        m.box((-0.42, 0.0, 0.28 * s - 0.02), (-0.36, 0.2, 0.28 * s + 0.02), "BOARDS", 3)
        m.box((0.36, 0.0, 0.28 * s - 0.02), (0.42, 0.2, 0.28 * s + 0.02), "BOARDS", 3)
        x, z, w, h = SIGNS["menu"]
        S = SIGNS_SIZE[0]
        uv = [(x / S, 1 - z / S), ((x + w) / S, 1 - z / S), ((x + w) / S, 1 - (z + h) / S), (x / S, 1 - (z + h) / S)]
        q = [(-0.42 * s, 0.12, 0.28 * s), (0.42 * s, 0.12, 0.28 * s), (0.42 * s, 1.25, 0.03 * s), (-0.42 * s, 1.25, 0.03 * s)]
        m.quad(*q, "SIGNS", uv)
        m.quad(*[(p[0], p[1], p[2] - 0.02 * s) for p in (q[1], q[0], q[3], q[2])], "BOARDS")


@prop("POSTBOX", "a red pillar box")
def postbox(m):
    m.box((-0.28, 0.0, -0.20), (0.28, 0.12, 0.20), "BLACK", skip=("y-",))
    m.box((-0.30, 0.12, -0.22), (0.30, 1.15, 0.22), "REDPNT", skip=("z+", "y-"))
    board(m, "post", 0, 0.12, 0.22, 0.60, 1.03, back="REDPNT")
    m.box((-0.34, 1.15, -0.26), (0.34, 1.22, 0.26), "REDPNT")


def hull(m, length, beam, sheer, texture, inside, keel=-0.15, transom=0.7, deck=None):
    """A boat's hull lofted from cross sections, bow at -z."""
    rows = []
    for k in range(9):
        t = k / 8
        z = -length / 2 + length * t
        w = beam / 2 * (math.sin(math.pi / 2 * min(1.0, t * 1.9)) ** 0.8) * (1 - (1 - transom) * max(0, t - 0.55) / 0.45) if t else 0.02
        y = sheer * (1 + 0.55 * (1 - t) ** 2.5 + 0.08 * t)
        rise = keel + 0.9 * (y - keel) * (max(0, 0.25 - t) / 0.25) ** 1.5
        rows.append([(-w, y, z), (-w * 0.86, (y + rise) * 0.45 + rise * 0.1, z), (-w * 0.45, rise + 0.05, z), (0, rise, z),
                     (w * 0.45, rise + 0.05, z), (w * 0.86, (y + rise) * 0.45 + rise * 0.1, z), (w, y, z)])
    for a, b in zip(rows, rows[1:]):
        for j in range(6):
            uv = [(j / 6, a[0][2] / 3), ((j + 1) / 6, a[0][2] / 3), ((j + 1) / 6, b[0][2] / 3), (j / 6, b[0][2] / 3)]
            tex = texture
            m.quad(a[j], a[j + 1], b[j + 1], b[j], tex, uv)
            if deck is None:
                s = 0.94
                i = [(p[0] * s, p[1] + (0.03 if 0 < n % 7 < 6 else 0), p[2]) for n, p in ((j, a[j]), (j + 1, a[j + 1]), (j + 1, b[j + 1]), (j, b[j]))]
                m.quad(i[1], i[0], i[3], i[2], inside, [uv[1], uv[0], uv[3], uv[2]])
        if deck is not None:
            m.quad(a[0], b[0], b[6], a[6], deck, [(0, a[0][2]), (0, b[0][2]), (b[6][0], b[0][2]), (a[6][0], a[0][2])])
        else:                                       # gunwales
            for j, s in ((0, -1), (6, 1)):
                p, q = a[j], b[j]
                pi, qi = (p[0] * 0.90, p[1] + 0.02, p[2]), (q[0] * 0.90, q[1] + 0.02, q[2])
                po, qo = (p[0] * 1.04 + 0.0 * s, p[1] + 0.02, p[2]), (q[0] * 1.04, q[1] + 0.02, q[2])
                m.quad(*((po, qo, qi, pi) if s < 0 else (pi, qi, qo, po)), "BOARDS", [(0, 0), (0, 0.2), (0.04, 0.2), (0.04, 0)])
    last = rows[-1]
    m.add(last, [(p[0] / 3, p[1] / 3) for p in last], [(0, k, k + 1) for k in range(1, 6)], texture)
    if deck is None:
        z = last[0][2] - 0.02
        back = [(p[0] * 0.94, p[1], z) for p in last]
        m.add(back, [(p[0] / 3, p[1] / 3) for p in last], [(0, k + 1, k) for k in range(1, 6)], inside)
    return rows


def rowing_boat(outside):
    def build(m):
        rows = hull(m, 4.3, 1.5, 0.42, outside, "BOARDS")
        for z in (-0.7, 0.55, 1.75):
            w = min(rows, key=lambda r: abs(r[0][2] - z))[6][0] * 0.90
            m.box((-w, 0.24, z - 0.13), (w, 0.28, z + 0.13), "PLANKS", 3)
        for s in (1, -1):                           # oars laid in the boat
            m.tube([(0.25 * s, 0.33, -1.2), (0.42 * s, 0.42, 1.3)], [0.025, 0.025], 4, "BOARDS", 0.1, 3)
            m.box((0.42 * s - 0.07, 0.40, 1.3), (0.42 * s + 0.07, 0.43, 1.85), "BOARDS", 3)
    return build


PROPS["BOATBLUE"] = (rowing_boat("BLUEPNT"), "a rowing boat, blue")
PROPS["BOATGRN"] = (rowing_boat("GREENPNT"), "a rowing boat, green")
PROPS["BOATRED"] = (rowing_boat("REDPNT"), "a rowing boat, red")


@prop("YACHT", "a moored sailing boat with its sails down")
def yacht(m):
    hull(m, 7.2, 2.4, 0.75, "WHITE", None, -0.25, 0.75, deck="PLANKS")
    m.box((-0.72, 0.75, -1.5), (0.72, 1.22, 0.75), "WHITE", skip=("y-",))
    for s in (1, -1):
        x = 0.722 * s
        for z in (-1.2, -0.5, 0.2):
            q = [(x, 0.90, z), (x, 0.90, z + 0.45), (x, 1.12, z + 0.45), (x, 1.12, z)]
            m.quad(*(q[::-1] if s > 0 else q), "BLACK")
    m.box((-0.75, 1.22, -1.55), (0.75, 1.27, 0.80), "BOARDS", 3)
    m.box((-0.60, 0.72, 1.0), (0.60, 0.80, 2.9), "BOARDS", 3)
    m.tube([(0, 0.8, -1.0), (0, 8.6, -0.9)], [0.06, 0.04], 6, "STEEL", cap=True)
    m.tube([(0, 1.75, -1.0), (0, 1.70, 2.6)], [0.05, 0.04], 5, "STEEL", cap=True)
    m.tube([(0, 1.92, -0.9), (0, 1.98, 0.2), (0, 1.92, 1.4), (0, 1.84, 2.5)], [0.12, 0.17, 0.15, 0.06], 6, "CLOTH", 1, 1)
    for end in ((0, 1.10, -3.55), (0, 0.85, 3.5), (1.1, 0.82, -0.3), (-1.1, 0.82, -0.3)):
        m.tube([end, (0, 8.5, -0.9)], [0.012, 0.012], 3, "STEEL")
    m.tube([(0, 1.0, -3.4), (0, 7.4, -1.15)], [0.05, 0.05], 5, "CLOTH", 1, 1)         # rolled jib
    m.box((-0.04, 0.45, 3.55), (0.04, 0.95, 3.75), "BOARDS", 3)


@prop("JETTY", "a wooden jetty, 16 m out from z = 0 (towards +z)")
def jetty(m):
    m.box((-1.1, 0.42, 0), (1.1, 0.50, 16.0), "PLANKS", 3, skip=("y+", "z-"))
    m.quad((-1.1, 0.50, 16.0), (1.1, 0.50, 16.0), (1.1, 0.50, 0), (-1.1, 0.50, 0), "PLANKS", [(0, 5.33), (0.73, 5.33), (0.73, 0), (0, 0)])
    m.box((-1.6, 0.42, 13.0), (-1.1, 0.50, 16.0), "PLANKS", 3)
    m.box((1.1, 0.42, 13.0), (1.6, 0.50, 16.0), "PLANKS", 3)
    for k in range(6):
        z = 0.6 + 2.9 * k
        for x in (-1.12, 1.12):
            top = 1.05 if k % 2 else 0.48
            m.tube([(x, -1.4, z), (x, top, z)], [0.11, 0.10], 6, "BARK", 0.7, 2, cap=True)


@prop("GAZEBO", "a summer house for the island")
def gazebo(m):
    n, r, h = 8, 2.5, 2.5
    pts = [(r * math.cos(math.pi * (2 * k + 1) / n), r * math.sin(math.pi * (2 * k + 1) / n)) for k in range(n)]
    m.add([(0, 0.25, 0)] + [(x * 1.08, 0.25, z * 1.08) for x, z in pts], [(0.5, 0.5)] + [(x / 3, z / 3) for x, z in pts],
          [(0, 1 + (k + 1) % n, 1 + k) for k in range(n)], "PLANKS")
    for k in range(n):
        (x0, z0), (x1, z1) = pts[k], pts[(k + 1) % n]
        a, b = (x1 * 1.08, -0.8, z1 * 1.08), (x0 * 1.08, -0.8, z0 * 1.08)
        m.quad(a, b, (b[0], 0.25, b[2]), (a[0], 0.25, a[2]), "BOARDS", [(0, 0.35), (0.7, 0.35), (0.7, 0), (0, 0)])
        m.box((x0 - 0.08, 0.25, z0 - 0.08), (x0 + 0.08, h + 0.1, z0 + 0.08), "WHITE", skip=("y-", "y+"))
        e = 1.28
        p, q, top = (x1 * e, h, z1 * e), (x0 * e, h, z0 * e), (0, h + 1.9, 0)
        m.add([p, q, top], [(0, 1.3), (1.0, 1.3), (0.5, 0)], [(0, 1, 2)], "SLATE")
        m.add([q, p, (0, h, 0)], [(0, 0), (0.8, 0), (0.4, 0.8)], [(0, 1, 2)], "BOARDS")
        if k in (1, 5):
            continue                                # the ways in
        for y in (0.55, 1.05):
            m.tube([(x0, y, z0), (x1, y, z1)], [0.04, 0.04], 4, "WHITE")
        for j in range(1, 6):
            x, z = x0 + (x1 - x0) * j / 6, z0 + (z1 - z0) * j / 6
            m.tube([(x, 0.55, z), (x, 1.05, z)], [0.022, 0.022], 3, "WHITE")
    m.tube([(0, h + 1.8, 0), (0, h + 2.3, 0)], [0.07, 0.01], 5, "COPPER")


@prop("WELL", "the old well in the square")
def well(m):
    n = 12
    m.tube([(0, -0.5, 0), (0, 0.85, 0)], [1.0, 1.0], n, "FIELDSTONE", 2, 1.6)
    m.tube([(0, 0.85, 0), (0, 0.5, 0)], [0.72, 0.72], n, "FIELDSTONE", 1.5, 1.6)
    ring = lambda r, y: [(r * math.cos(2 * math.pi * k / n), y, -r * math.sin(2 * math.pi * k / n)) for k in range(n)]
    a, b = ring(1.08, 0.92), ring(0.68, 0.92)
    for k in range(n):
        j = (k + 1) % n
        m.quad(a[k], a[j], b[j], b[k], "SLABS", [(p[0] / 3, p[2] / 3) for p in (a[k], a[j], b[j], b[k])])
    m.tube([(0, 0.82, 0), (0, 0.92, 0)], [1.08, 1.08], n, "SLABS", 2, 3)
    m.add([(0, 0.55, 0)] + ring(0.72, 0.55), [(0.5, 0.5)] + [(0.5, 0.5)] * n, [(0, 1 + k, 1 + (k + 1) % n) for k in range(n)], "BLACK")
    for x in (-0.9, 0.9):
        m.box((x - 0.08, 0.9, -0.08), (x + 0.08, 2.5, 0.08), "BOARDS", 3, skip=("y-", "y+"))
    m.tube([(-1.1, 1.9, 0), (1.1, 1.9, 0)], [0.10, 0.10], 6, "BARK", 0.6, 2, cap=True)
    m.tube([(0, 1.85, 0), (0, 1.25, 0)], [0.02, 0.02], 3, "ROPE")
    m.tube([(0, 0.98, 0), (0, 1.25, 0)], [0.11, 0.14], 7, "STEEL", cap=True)
    for s in (1, -1):
        q = [(-1.4, 2.3, 0.95 * s), (1.4, 2.3, 0.95 * s), (1.4, 3.05, 0), (-1.4, 3.05, 0)]
        uv = [(0, 0.48), (1.1, 0.48), (1.1, 0), (0, 0)]
        m.quad(*(q if s > 0 else [q[1], q[0], q[3], q[2]]), "SLATE", uv)
        q = [(p[0], p[1] - 0.07, p[2]) for p in q]
        m.quad(*([q[1], q[0], q[3], q[2]] if s > 0 else q), "BOARDS", uv)


@prop("SHELTER", "a bus shelter (its panes are separate)")
def shelter(m):
    for x in (-1.8, 1.8):
        for z in (-0.7, 0.55):
            m.box((x - 0.05, 0, z - 0.05), (x + 0.05, 2.3, z + 0.05), "GREENPNT", skip=("y-", "y+"))
    m.box((-1.85, 0, -0.75), (1.85, 0.45, -0.68), "BRICK", 2.6, skip=("y-",))
    m.box((-2.05, 2.3, -0.95), (2.05, 2.40, 0.95), "BOARDS", 3)
    m.box((-2.07, 2.40, -0.97), (2.07, 2.45, 0.97), "ZINC")
    m.box((-1.5, 0.40, -0.55), (1.5, 0.46, -0.20), "PLANKS", 3)
    for x in (-1.3, 1.3):
        m.box((x - 0.04, 0, -0.5), (x + 0.04, 0.4, -0.25), "BLACK", skip=("y-",))
    board(m, "bus", 1.85, 1.35, 0.72, 0.5)


@prop("PANE", "a pane of the bus shelter, 3.5 x 1.8 m")
def shelter_pane(m):
    q = [(-1.75, 0.0, 0.0), (1.75, 0.0, 0.0), (1.75, 1.80, 0.0), (-1.75, 1.80, 0.0)]
    m.quad(*q, "GLASS")


def tent(cloth, name):
    def build(m):
        w, l, h = 1.15, 1.6, 1.35
        for s in (1, -1):
            q = [(w * s, 0, l), (w * s, 0, -l), (0, h, -l * 0.86), (0, h, l * 0.86)]
            m.quad(*(q if s > 0 else [q[1], q[0], q[3], q[2]]), cloth, [(0, 1.8), (3, 1.8), (3, 0), (0, 0)])
            z = l * s
            tri = [(-w * s, 0, z), (0, 0, z * 1.03), (w * s, 0, z), (0, h, z * 0.86)]
            m.add(tri, [(0, 1), (0.5, 1), (1, 1), (0.5, 0)], [(0, 1, 3), (1, 2, 3)], "CLOTH" if s > 0 else cloth)
            m.tube([(0, h, z * 0.86), (0, 0, z * 1.6)], [0.01, 0.01], 3, "ROPE")
        m.quad((-0.03, 0, l * 1.035), (0.03, 0, l * 1.035), (0.02, h * 0.95, l * 0.89), (-0.02, h * 0.95, l * 0.89), "BLACK")
    PROPS[name] = (build, "a ridge tent")


tent("BLUEPNT", "TENTBLUE")
tent("YELLOW", "TENTYELL")
tent("GREENPNT", "TENTGRN")


@prop("SWAN", "a swan, waterline at y = 0")
def swan(m):
    m.tube([(0, 0.10, 0.62), (0, 0.16, 0.45), (0, 0.17, 0.1), (0, 0.13, -0.25), (0, 0.12, -0.42)], [0.02, 0.15, 0.24, 0.20, 0.07], 8, "WHITE", 1, 1)
    m.tube([(0, 0.16, -0.36), (0, 0.34, -0.50), (0, 0.58, -0.46), (0, 0.74, -0.44), (0, 0.80, -0.52), (0, 0.78, -0.60)],
           [0.075, 0.055, 0.045, 0.045, 0.055, 0.035], 6, "WHITE", 1, 1)
    m.tube([(0, 0.78, -0.60), (0, 0.75, -0.72)], [0.032, 0.008], 5, "YELLOW")
    for s in (1, -1):
        m.tube([(0.10 * s, 0.20, -0.22), (0.20 * s, 0.28, 0.15), (0.10 * s, 0.30, 0.60)], [0.05, 0.13, 0.015], 6, "CLOTH", 1, 1)


@prop("WOODPILE", "split firewood in a stack, 2.6 m")
def woodpile(m):
    r = c.rng(31)
    m.box((-1.2, 0.05, -0.33), (1.2, 1.0, 0.33), "BARK", 2, skip=("y-", "y+"))        # what shows between the logs
    for row in range(5):
        for k in range(10):
            x = -1.24 + 0.27 * k + (0.13 if row % 2 else 0)
            if abs(x) > 1.3:
                continue
            rad, y, d = 0.135 + 0.012 * r.random(), 0.13 + 0.235 * row, 0.02 * r.normal()
            if row == 4 or abs(x) > 1.05:           # the others hide behind their neighbours
                m.tube([(x, y, -0.40 + d), (x, y, 0.40 + d)], [rad, rad], 6, "BIRCHBARK" if r.random() < 0.6 else "BARK", 0.8, 1.6)
            for s in (1, -1):
                ring = [(x + rad * math.cos(math.pi * j / 3), y + rad * math.sin(math.pi * j / 3), s * 0.40 + d) for j in range(6)]
                u = 0.1 + 0.8 * r.random()
                m.add(ring, [(u + 0.03 * math.cos(math.pi * j / 3), 0.5 + 0.03 * math.sin(math.pi * j / 3)) for j in range(6)],
                      [(0, j, j + 1) if s > 0 else (0, j + 1, j) for j in range(1, 5)], "ROPE")
    for x in (-1.42, 1.42):
        m.box((x - 0.05, 0, -0.35), (x + 0.05, 1.35, -0.25), "BOARDS", 3, skip=("y-",))
        m.box((x - 0.05, 0, 0.25), (x + 0.05, 1.35, 0.35), "BOARDS", 3, skip=("y-",))


@prop("TOOLBOX", "a tool box: repairs (collectible)")
def toolbox(m):
    m.box((-0.30, 0.45, -0.15), (0.30, 0.75, 0.15), "REDPNT")
    m.box((-0.31, 0.68, -0.16), (0.31, 0.71, 0.16), "STEEL")
    m.tube([(-0.16, 0.75, 0), (-0.16, 0.86, 0), (0.16, 0.86, 0), (0.16, 0.75, 0)], [0.02] * 4, 4, "STEEL")


@prop("COIN", "a gold coin: credits (collectible)")
def coin(m):
    # Both faces stand out over the edge by 4 mm. In a coin of one piece the game shuts every edge, and cars go through
    # it (Mesh.open_edges in brfile.py).
    n, r = 16, 0.30
    m.tube([(-0.03, 0.62, 0), (0.03, 0.62, 0)], [r - 0.004] * 2, n, "BRASS", 3, 1)
    for side in (-1, 1):
        ring = [(side * 0.03, 0.62 + r * math.sin(2 * math.pi * k / n), r * math.cos(2 * math.pi * k / n)) for k in range(n)]
        m.add([(side * 0.03, 0.62, 0)] + ring, [(0.5, 0.5)] + [(p[2] + 0.5, p[1]) for p in ring],
              [(0, 1 + k, 1 + (k + 1) % n)[::-side] for k in range(n)], "BRASS")


if __name__ == "__main__":
    names = [a for a in sys.argv[1:] if not a.startswith("-")]
    if "SIGNS" in names or not names:
        bake_signs()
    for n in names or PROPS:
        if n in PROPS:
            model = Model()
            PROPS[n][0](model)
            model.save(n, PROPS[n][1])
