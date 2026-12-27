"""Things every vehicle needs: wheels, bumpers, lamps, plates, seats."""
import math

import numpy as np

from kit import VIEWS, Low, Region, arc

WHEEL_AT = (0.0, 3.0, 0.0)          # where the wheel stands to be photographed

# Paints that most vehicles share.
PAINTS = {
    "dark": (0x141414, "matt"), "liner": (0x1C1C1D, "matt"), "rubber": (0x1B1B1C, "rubber"), "trim": (0x26282A, "plastic"),
    "chrome": (0xD6D8DA, "chrome"), "steel": (0x9A9C9E, "steel"), "silver": (0xB9BCBF, "satin"), "tyre": (0x212123, "rubber"),
    "wall": (0x2A2A2C, "rubber", {"grain": 0.05}), "glass": (0x9FB4AE, "glass"), "mirror": (0xC9D3DA, "chrome", {"rough": 0.03}),
    "white": (0xF0EFEA, "plastic"), "ink": (0x101010, "matt"), "clear": (0xE8EDF0, "lens"), "amber": (0xF08A12, "lens"),
    "brakered": (0xC41410, "lens", {"ribs": "Z"}), "backwhite": (0xE4E6E8, "lens"), "tailred": (0x9E0F0C, "lens", {"ribs": "Z"}),
    "reflector": (0xE6E9EC, "chrome", {"rough": 0.18}), "bulb": (0xFFF6DC, "glow", {"emit": 0.5}),
}


def wheel(car, centre, r, width, rim, design, actor, key="", rubber=None):
    """One road wheel. ``design(car, centre, side, r, width, rim, layer)``
    models the rim for the photograph. Low-poly wheels wear that photograph
    (region W) and a strip of tread (region TR)."""
    x, y, z = centre
    s = -1 if x < 0 else 1
    if car.high:
        (rubber or tyre)(car, centre, s, r, width, rim, "wheels")
        design(car, centre, s, r, width, rim, "wheels")
        return
    n = 14 if car.quality == "low" else 8
    low = car.actors.setdefault(actor, Low())
    face, tread, size = car.atlas.regions["W" + key], car.atlas.regions["TR" + key], car.atlas.size
    ring = lambda rad, out: [np.array((x + s * out * width, y + rad * math.cos(2 * math.pi * k / n), z + rad * math.sin(2 * math.pi * k / n)))
                             for k in range(n)]
    # The photographed wheel is ``face.a1`` large: other sizes are scaled.
    k = face.a1 / r

    def uv(p):
        return face.uv((0, WHEEL_AT[1] + (p[1] - y) * k, (p[2] - z) * k), size)

    def band(a, b, ta, tb):
        for j in range(n):
            i = (j + 1) % n
            for tri in ((0, 1, 2), (0, 2, 3)):
                q, t = (a[j], a[i], b[i], b[j]), (ta(a, j), ta(a, i), tb(b, i), tb(b, j))
                q, t = [q[m] for m in tri], [t[m] for m in tri]
                mid = np.mean(q, axis=0) - np.array((x, y, z))
                flip = np.cross(q[1] - q[0], q[2] - q[0]) @ (mid if ta is not flat else np.array((s, 0, 0))) < 0
                low.tri(q[::-1] if flip else q, t[::-1] if flip else t)

    def flat(p, j):
        return uv(p[j])

    def strip(at):
        def f(p, j):
            h = (tread.b0 + 0.02, tread.b1 - 0.02)[j % 2]
            return tread.uv((at * tread.a1 * 0.97, h, 0), size)
        return f
    outer = ring(r, 0.36)
    band(outer, ring(r, -0.36), strip(0.72), strip(-0.72))
    bead = ring(rim, 0.44)
    band(outer, ring(r - 0.22 * (r - rim), 0.5), flat, flat)
    band(ring(r - 0.22 * (r - rim), 0.5), bead, flat, flat)
    dish = ring(rim * 0.90, 0.30)
    band(bead, dish, flat, flat)
    hub = np.array((x + s * width * 0.36, y, z))
    back = [car.atlas.swatch("dark")] * 3
    inner = ring(r, -0.36)
    hole = np.array((x - s * width * 0.40, y, z))
    for j in range(n):
        i = (j + 1) % n
        for q, t in (((hub, dish[j], dish[i]), [uv(hub), uv(dish[j]), uv(dish[i])]), ((hole, inner[j], inner[i]), back)):
            want = s if t is not back else -s
            if np.cross(q[1] - q[0], q[2] - q[0])[0] * want < 0:
                q, t = q[::-1], t[::-1]
            low.tri(q, t)


def tyre(car, centre, s, r, width, rim, layer, tread=True):
    """The rubber: rounded shoulders, a rim protector and tread grooves."""
    w, h = width, r - rim
    p = [(rim - 0.01, 0.40), (rim + 0.10 * h, 0.455), (rim + 0.32 * h, 0.495), (rim + 0.36 * h, 0.502), (rim + 0.40 * h, 0.497),
         (rim + 0.72 * h, 0.480), (r - 0.085 * h - 0.006, 0.445), (r - 0.006, 0.405), (r, 0.37)]
    if tread:
        for a in (0.27, 0.09, -0.09, -0.27):
            p += [(r, a + 0.022), (r - 0.009, a + 0.018), (r - 0.009, a - 0.018), (r, a - 0.022)]
    p += [(q[0], -q[1]) for q in p[8::-1]]
    car.lathe([(q[0], s * q[1] * w) for q in p], "tyre", centre, layer=layer)
    if tread:
        n = max(40, int(2 * math.pi * r / 0.030))
        v, q = [], []
        for k in range(n):                        # cross grooves, as dark slots on the tread
            t = 2 * math.pi * k / n
            for a, b in ((-0.42, -0.29), (0.29, 0.42), (-0.075, 0.075)):
                m = len(v)
                for x, d in ((a, -1), (b, -1), (b, 1), (a, 1)):
                    e = t + d * 0.0022 / r
                    v.append((centre[0] + x * w, centre[1] + (r + 0.0008) * math.cos(e), centre[2] + (r + 0.0008) * math.sin(e)))
                q.append((m, m + 1, m + 2, m + 3))
        car.faces(None, v, q, "dark", layer=layer, detail=True)


def photo_wheel(car, r, width, rim, design, key="", rubber=None):
    """The wheel in front of the camera, facing left. ``key`` tells the
    sizes of a vehicle with two apart."""
    if car.high:
        (rubber or tyre)(car, WHEEL_AT, -1, r, width, rim, "wheel" + key)
        design(car, WHEEL_AT, -1, r, width, rim, "wheel" + key)


def wheel_regions(r, width, scale=1.0, key=""):
    y = WHEEL_AT[1]
    return {"W" + key: Region("L", -r, r, y - r, y + r, ("wheel" + key,), scale, gain=1.35),
            "TR" + key: Region("F", -width / 2, width / 2, y - r * 0.30, y + r * 0.30, ("wheel" + key,), scale * 0.9, gain=1.25)}


def steel_wheel(cap="chrome", paint="silver", slots=10):
    """A pressed steel wheel with oval slots, a trim ring and a hub cap."""
    def design(car, at, s, r, w, rim, layer):
        o = lambda q: s * q * w
        car.lathe([(rim + 0.004, o(0.44)), (rim + 0.006, o(0.47)), (rim - 0.006, o(0.475)), (rim - 0.014, o(0.44)), (rim * 0.93, o(0.30)),
                   (rim * 0.88, o(0.22)), (rim * 0.80, o(0.26)), (rim * 0.62, o(0.345)), (rim * 0.46, o(0.35)), (rim * 0.40, o(0.31)), (0.0, o(0.31))],
                  paint, at, layer=layer)
        for k in range(slots):
            t = 2 * math.pi * (k + 0.5) / slots
            q = rim * 0.735
            car.lathe([(0.0, 0.0), (rim * 0.075, 0.0), (rim * 0.09, o(-0.03))], "dark",
                      (at[0] + o(0.302), at[1] + q * math.cos(t), at[2] + q * math.sin(t)), n=20, layer=layer)
        car.lathe([(rim * 0.44, o(0.32)), (rim * 0.43, o(0.40)), (rim * 0.36, o(0.47)), (rim * 0.20, o(0.505)), (rim * 0.17, o(0.50)), (0.0, o(0.52))],
                  cap, at, layer=layer)
    return design


def alloy_wheel(paint="silver", spokes=8):
    """A cast wheel with broad spokes."""
    def design(car, at, s, r, w, rim, layer):
        o = lambda q: s * q * w
        car.lathe([(rim + 0.004, o(0.44)), (rim + 0.006, o(0.475)), (rim - 0.012, o(0.475)), (rim * 0.92, o(0.40)), (rim * 0.88, o(0.10)),
                   (0.0, o(0.10))], "steel", at, layer=layer)
        car.lathe([(rim * 0.86, o(0.12)), (0.0, o(0.12))], "dark", at, layer=layer)
        for k in range(spokes):
            t = 360 * k / spokes
            q = rim * 0.60
            a = math.radians(t)
            m = (at[0] + o(0.30), at[1] + q * math.cos(a), at[2] + q * math.sin(a))
            car.box(None, (m[0] - 0.02, m[1] - rim * 0.34, m[2] - rim * 0.105), (m[0] + 0.02, m[1] + rim * 0.34, m[2] + rim * 0.105), paint, 0.012,
                    layer, tilt=t)
        car.lathe([(rim * 0.98, o(0.44)), (rim * 0.90, o(0.42)), (rim * 0.88, o(0.36))], paint, at, layer=layer)
        car.lathe([(rim * 0.36, o(0.34)), (rim * 0.34, o(0.42)), (rim * 0.20, o(0.44)), (0.0, o(0.45))], paint, at, layer=layer)
        for k in range(4):
            t = math.pi / 4 + math.pi * k / 2
            car.lathe([(0.011, o(0.40)), (0.010, o(0.47)), (0.0, o(0.475))], "steel",
                      (at[0], at[1] + rim * 0.27 * math.cos(t), at[2] + rim * 0.27 * math.sin(t)), n=6, layer=layer, smooth=False)
        car.lathe([(rim * 0.13, o(0.44)), (rim * 0.12, o(0.48)), (0.0, o(0.485))], "trim", at, layer=layer)
    return design


def truck_wheel(paint="silver", nuts=8):
    """A pressed lorry wheel: a deep dish, hand holes, a ring of nuts."""
    def design(car, at, s, r, w, rim, layer):
        o = lambda q: s * q * w
        car.lathe([(rim + 0.006, o(0.42)), (rim + 0.008, o(0.47)), (rim - 0.012, o(0.48)), (rim - 0.024, o(0.42)), (rim * 0.88, o(0.05)), (rim * 0.80, o(-0.02)),
                   (rim * 0.66, o(0.10)), (rim * 0.56, o(0.20)), (rim * 0.40, o(0.22)), (0.0, o(0.22))], paint, at, layer=layer)
        p = lambda q, x, t: (at[0] + o(x), at[1] + q * math.cos(t), at[2] + q * math.sin(t))
        for k in range(8):
            car.lathe([(0.0, 0.0), (rim * 0.085, 0.0), (rim * 0.10, o(-0.03))], "dark", p(rim * 0.72, 0.085, 2 * math.pi * k / 8), n=20, layer=layer)
        for k in range(nuts):
            car.lathe([(rim * 0.052, o(0.0)), (rim * 0.050, o(0.10)), (0.0, o(0.12))], "steel", p(rim * 0.48, 0.22, 2 * math.pi * (k + 0.5) / nuts), n=6, layer=layer, smooth=False)
        car.lathe([(rim * 0.30, o(0.22)), (rim * 0.29, o(0.40)), (rim * 0.22, o(0.46)), (0.0, o(0.47))], paint, at, layer=layer)
        car.lathe([(rim * 0.12, o(0.46)), (rim * 0.10, o(0.50)), (0.0, o(0.51))], "chrome", at, layer=layer)
    return design


def wire_wheel(paint="chrome", spokes=48):
    """A wire wheel with crossed spokes and a knock-off hub nut."""
    def design(car, at, s, r, w, rim, layer):
        o = lambda q: s * q * w
        car.lathe([(rim + 0.004, o(0.44)), (rim + 0.006, o(0.48)), (rim - 0.010, o(0.48)), (rim * 0.93, o(0.40)), (rim * 0.90, o(0.0)), (rim * 0.92, o(-0.4))],
                  paint, at, layer=layer)
        car.lathe([(rim * 0.88, o(-0.30)), (0.0, o(-0.30))], "dark", at, layer=layer)
        car.lathe([(rim * 0.24, o(-0.25)), (rim * 0.22, o(0.20)), (rim * 0.20, o(0.44)), (rim * 0.12, o(0.46))], paint, at, layer=layer)
        p = lambda q, x, t: (at[0] + o(x), at[1] + q * math.cos(t), at[2] + q * math.sin(t))
        for k in range(spokes):
            t = 2 * math.pi * k / spokes
            lean = (0.42, -0.42)[k % 2]
            row = k // 2 % 2                          # an outer and an inner row
            car.tube([p(rim * (0.21, 0.23)[row], (0.40, 0.02)[row], t + lean), p(rim * 0.92, (0.12, 0.30)[row], t)], 0.0024, paint, layer)
        car.lathe([(rim * 0.15, o(0.44)), (rim * 0.14, o(0.56)), (0.0, o(0.58))], paint, at, layer=layer)
        for k in range(2):                            # the ears of the nut
            t = math.radians(35 + 180 * k)
            car.tube([p(0.0, 0.54, t), p(rim * 0.36, 0.60, t)], 0.0085, paint, layer)
    return design


def arches(car, actor, lift, zc, yc, r, deep=0.30, t0=-10, y0=None, paint="liner"):
    """The inside of a wheel arch: a half pipe behind the wing's cut-out."""
    y0 = yc - r * 0.2 if y0 is None else y0
    a0 = math.asin(max(-1, (y0 - yc) / r))
    n = {"high": 40, "low": 8, "lod": 3}[car.quality]
    pts = [(zc + r * math.cos(a0 + (math.pi - 2 * a0) * k / n), yc + r * math.sin(a0 + (math.pi - 2 * a0) * k / n)) for k in range(n + 1)]
    for s in (-1, 1):
        v = []
        for z, y in pts:
            x = float(lift(np.array([z]), np.array([y]))[0])
            v += [(s * (x - 0.004 * car.high), y, z), (s * (x - deep), y, z)]
        m = len(v)
        v.append((s * min(abs(p[0]) for p in v[1::2]), yc, zc))
        q = [(2 * k, 2 * k + 1, 2 * k + 3, 2 * k + 2) for k in range(n)] + [(2 * k + 1, m, 2 * k + 3) for k in range(n)]
        # They face the wheel, whichever side they are on.
        wheel = np.array((s * 10.0, yc, zc))
        for k, f in enumerate(q):
            a, b, d = (np.array(v[i]) for i in f[:3])
            to = wheel - a if k >= n else np.array((0.0, yc, zc)) - a * (0, 1, 1)
            if np.cross(b - a, d - a) @ to < 0:
                q[k] = f[::-1]
        car.faces(actor, v, q, paint)


def arch_cut(zc, yc, r, y0):
    """Outline item for the wheel cut-out in a panel that runs along its
    bottom edge towards the front (z falling)."""
    a = math.degrees(math.asin((y0 - yc) / r))
    return arc(zc, yc, r, a, 180 - a)


def bumper(car, actor, plan, profile, paint, end="F"):
    """A bar swept round a corner of the vehicle.

    ``plan`` is the right half of its centre line, (x, z) from the middle to
    the tip; ``profile`` its section, (out, y) from the bottom edge round
    the outside to the top edge.
    """
    half = [np.array(p, float) for p in plan]
    if car.high:
        dense = []
        for a, b in zip(half, half[1:]):
            m = max(1, int(np.linalg.norm(b - a) / 0.02))
            dense += [a + (b - a) * j / m for j in range(m)]
        half = dense + [half[-1]]
    path = [np.array((-p[0], p[1])) for p in half[:0:-1]] + half
    v, q = [], []
    n = len(profile)
    sign = -1 if end == "F" else 1
    for k, p in enumerate(path):
        d = path[min(k + 1, len(path) - 1)] - path[max(k - 1, 0)]
        d = d / np.linalg.norm(d)
        out = np.array((d[1], -d[0])) if sign < 0 else np.array((-d[1], d[0]))
        for o, y in profile:
            v.append((p[0] + out[0] * o, y, p[1] + out[1] * o))
    for k in range(len(path) - 1):
        for j in range(n - 1):
            f = (k * n + j, k * n + j + 1, (k + 1) * n + j + 1, (k + 1) * n + j)
            q.append(f if sign < 0 else f[::-1])
    m = (len(path) - 1) * n
    q += [tuple(range(n))[::-1], tuple(m + j for j in range(n))] if sign < 0 else [tuple(range(n)), tuple(m + j for j in range(n))[::-1]]
    car.faces(actor, v, q, paint, uv="photo", smooth=True)


def round_lamp(car, x, y, z, r, tilt=0.0, ring="chrome", layer="body", facing=-1):
    """A round headlamp: chrome ring, mirror bowl, bulb and ribbed glass."""
    f = facing
    at = (x, y, z)
    car.lathe([(r * 1.16, -f * 0.03), (r * 1.16, f * 0.012), (r * 1.10, f * 0.022), (r * 1.0, f * 0.016), (r * 0.98, 0.0)], ring, at, "z", layer=layer)
    car.lathe([(r, 0.0), (r * 0.85, -f * 0.03), (r * 0.5, -f * 0.055), (0.0, -f * 0.065)], "reflector", at, "z", layer=layer)
    car.lathe([(r * 0.16, -f * 0.06), (r * 0.16, -f * 0.02), (0.0, -f * 0.012)], "bulb", at, "z", 24, layer=layer)
    car.lathe([(r, 0.0), (r * 0.8, f * 0.010), (r * 0.4, f * 0.017), (0.0, f * 0.019)], "lampglass", at, "z", layer=layer)


def headlamp(car, actor, x, y, rx, z, ry=None, n=8):
    """The glass of a headlamp as polygons of its own in the game's mesh: an
    polygon of ``n`` corners at ``z``, just in front of the modelled lamp, wearing the front
    photograph. Its material has "lit" in its name, which is how the lights
    mod (src/mods/lights) finds where a car's headlights are."""
    if car.quality != "low":
        return
    ry = rx if ry is None else ry
    pts = [(x + rx * math.cos(math.pi * (2 * k + 1) / n), y + ry * math.sin(math.pi * (2 * k + 1) / n)) for k in range(n)]
    car.panel(actor, "F", pts, lambda a, b: np.full_like(np.asarray(a, float), z), "clear", material="LIT", gap=0)


def plate(car, view, x, y, lift, body, w=0.52, h=0.112, off=0.012, size=0.092, layer="body"):
    """A number plate of no particular country."""
    o = [(x - w / 2, y - h / 2, 0.012), (x + w / 2, y - h / 2, 0.012), (x + w / 2, y + h / 2, 0.012), (x - w / 2, y + h / 2, 0.012)]
    flat = float(np.mean(lift(np.array([x]), np.array([y]))))
    f = lambda a, b: np.full(len(np.atleast_1d(a)), flat)
    car.panel(None, view, o, f, "ink", gap=0, off=off, depth=0.02, layer=layer, detail=True)
    car.panel(None, view, [(a + (0.006 if a < x else -0.006), b + (0.006 if b < y else -0.006), 0.009) for a, b, _ in o], f, "white", gap=0,
              off=off + 0.0015, depth=0.002, layer=layer, detail=True)
    s = -1 if view == "F" else 1
    car.text(body, view, x, y, size, lambda a, b: np.full(len(a), flat + s * (off + 0.001)), "ink", 0.001, layer)


def seat(car, actor, x, z, y0, w=0.50, paint="seat", back=0.62, rake=12, head=True, depth=0.50):
    """A front seat: cushion, back rest and head rest."""
    regions = {"T": "I", "F": "S", "B": "S"}
    how = dict(layer="interior", uv="photo", regions=regions, skip="U")
    car.box(actor, (x - w / 2, y0, z - depth / 2), (x + w / 2, y0 + 0.15, z + depth / 2), paint, 0.05, **how)
    zb = z + depth / 2 - 0.02 + math.sin(math.radians(rake)) * back / 2
    car.box(actor, (x - w / 2, y0 + 0.06, zb - 0.06), (x + w / 2, y0 + 0.06 + back, zb + 0.06), paint, 0.05, tilt=rake, **how)
    if head:
        zh = zb + math.sin(math.radians(rake)) * (back / 2 + 0.08)
        car.box(actor, (x - 0.13, y0 + back + 0.07, zh - 0.045), (x + 0.13, y0 + back + 0.25, zh + 0.045), paint, 0.04, tilt=rake, **how)


def steering_wheel(car, actor, x, y, z, r=0.19, tilt=28, paint="trim"):
    n = 24 if car.high else 9
    t = math.radians(tilt)
    pts = [(x + r * math.cos(2 * math.pi * k / n), y + r * math.sin(2 * math.pi * k / n) * math.cos(t), z - r * math.sin(2 * math.pi * k / n) * math.sin(t))
           for k in range(n)]
    car.tube(pts + ([] if car.high else [pts[0]]), 0.013, paint, "extras", closed=True, actor=actor, sides=3)
    for a in (math.pi * 0.05, math.pi * 0.95, math.pi * 1.5):
        end = (x + r * math.cos(a), y + r * math.sin(a) * math.cos(t), z - r * math.sin(a) * math.sin(t))
        car.tube([(x, y, z + 0.02), end], 0.012, paint, "extras", actor=actor, sides=3)


def floor(car, actor, y, x, zs):
    """The underside, seen when a car lies on its roof."""
    v = [(s * x, y, z) for z in zs for s in (-1, 1)]
    car.faces(actor, v, [(2 * k, 2 * k + 1, 2 * k + 3, 2 * k + 2) for k in range(len(zs) - 1)], "dark")


def headliner(car, actor, roof, rail, z0, z1, drop=0.02, n=3):
    """The ceiling. Without it one would see the sky through the windows:
    faces are only drawn from the front."""
    if car.quality != "low":
        return
    v = []
    for z in np.linspace(z0 + 0.03, z1 - 0.03, n):
        x, y = float(rail(np.array([z]))[0]) - 0.02, float(roof(np.array([z]))[0]) - drop
        v += [(-x, y, z), (x, y, z)]
    car.faces(actor, v, [(2 * k, 2 * k + 1, 2 * k + 3, 2 * k + 2) for k in range(n - 1)], "seat")
