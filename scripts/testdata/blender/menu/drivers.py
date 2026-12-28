"""The drivers' portraits: head and shoulders of people made like the pedestrians (``peds/people.py``), some of them the
same ones. ``DRIVERS`` goes by the abbreviations in ``vehicles/specs.py``, and two more for the player: Frank and Annie.
"""
import numpy as np

import common as c
import figure
import people
from common import mix, smoothstep, srgb
from people import (Body, PALE, TAN, bald, bands, box, button_line, checks, cloth, crop, front, hat, head, neckline, peak, put, spot, trunk)


def sleeves(b, colour, *more):
    """Only the upper arms: the rest is outside the picture."""
    return people.arm(b, cloth(colour, *more), cloth(colour), 0.010)[:1]


def helmet(colour, stripe, visor=0x14202C):
    """A closed racing helmet with a dark visor and a stripe over the top."""
    def paint(p, t):
        x, y, z = p[..., 0], p[..., 1], p[..., 2]
        out = np.broadcast_to(srgb(colour), p.shape).copy()
        out = put(out, smoothstep(0.024, 0.021, np.abs(x)) * (y > 1.56), stripe)
        out = put(out, smoothstep(0.004, 0.002, np.abs(y - 1.545)), stripe)
        rim = box(np.stack([x, y], -1), -0.125, 0.125, 1.592, 1.692, 0.003) * smoothstep(0.030, 0.036, z)
        glass = box(np.stack([x, y], -1), -0.120, 0.120, 1.600, 1.684, 0.003) * smoothstep(0.036, 0.042, z)
        out = put(put(out, rim, 0x0A0A0C), glass, visor)
        vent = front(p) * box(np.stack([np.abs(x), y], -1), 0.012, 0.040, 1.536, 1.546, 0.0015)
        return put(out, vent, 0x0A0A0C)
    rings = [(1.480, 0, 0.004, 0.070, 0.080), (1.482, 0, 0.004, 0.086, 0.100), (1.500, 0, 0.012, 0.100, 0.122), (1.550, 0, 0.014, 0.114, 0.146, 2.2),
             (1.600, 0, 0.004, 0.121, 0.146, 2.2), (1.650, 0, -0.002, 0.124, 0.143, 2.2), (1.710, 0, -0.006, 0.117, 0.134, 2.1), (1.760, 0, -0.008, 0.090, 0.104),
             (1.788, 0, -0.008, 0.050, 0.058), (1.797, 0, -0.008, 0.0, 0.0)]
    return figure.Loft("HEAD", "helmet", rings, paint, sides=12)


def racer(suit, colour, stripe, wide=1.0, bust=0.0, visor=0x14202C):
    """Someone in overalls and a helmet."""
    b = Body(1.0, wide, 0.0, bust=bust)
    zipper = lambda out, p, t: put(out, front(p) * (np.abs(p[..., 0]) < 0.004), 0xC9CCD2)   # noqa: E731
    yoke = lambda out, p, t: put(out, smoothstep(1.345, 1.350, p[..., 1]), stripe)   # noqa: E731
    return [helmet(colour, stripe, visor), trunk(b, cloth(suit, yoke, zipper)), *sleeves(b, suit, bands(stripe, 1.36, half=0.014))]


def glasses(out, p, t):
    s = np.stack([np.abs(p[..., 0]), p[..., 1]], -1)
    f = front(p) * (p[..., 2] > 0.03)
    ring = spot(s, 0.032, 1.642, 0.0215, 0.0175, 0.08) * (1 - spot(s, 0.032, 1.642, 0.0172, 0.0132, 0.08))
    return put(out, np.maximum(f * ring, f * (np.abs(p[..., 0]) < 0.011) * (np.abs(p[..., 1] - 1.646) < 0.002)), 0x2A2018)


def moustache(colour):
    def lay(out, p, t):
        x, y = np.abs(p[..., 0]), p[..., 1]
        return put(out, front(p) * (p[..., 2] > 0.03) * smoothstep(0.007, 0.004, np.abs(y - 1.588 + 0.18 * x)) * smoothstep(0.034, 0.028, x), colour)
    return lay


def rancher():
    b = Body(1.0, 1.05, skin=TAN)
    shirt = cloth(0x3F6B4A, checks(0x16301E, 0xD9D0A8), neckline(1.38, 0.05, 0xE9E6DC), button_line(0xE9E6DC, 1.36, 1.0))
    return [head(b, crop(0.010), 0x5A3A20, beard=0x5A3A20), hat("cap", 0x8A2A22), peak(0x8A2A22), trunk(b, shirt), *sleeves(b, 0x3F6B4A, checks(0x16301E, 0xD9D0A8))]


def ranger():
    b = Body(1.0, 1.0, skin=TAN)
    shades = people.PEOPLE["TOURIST"]()[1][0]
    khaki = cloth(0xA8925E, neckline(1.36, 0.055, srgb(TAN)), button_line(0x5A4A2A, 1.34, 1.0))
    return [shades, hat("straw", 0xA8894E, 0x3A2A1A), trunk(b, khaki), *sleeves(b, 0xA8925E)]


def trucker():
    b = Body(1.0, 1.16, 0.055, limbs=1.15, skin=PALE)
    vest = cloth(0x2E4A78, neckline(1.30, 0.075, 0xF2F0EA), bands(0xE0A62A, 1.24, half=0.012))
    return [head(b, crop(0.010), 0x3A2A20, extra=moustache(0x3A2A20)), hat("cap", 0xE0A62A), peak(0x23262E), trunk(b, vest), *sleeves(b, 0xF2F0EA)]


def digger():
    b = Body(1.0, 1.1, 0.02, limbs=1.1, skin=people.BROWN)
    grey, vest = 0x4A4F58, 0xE4E02A
    straps = lambda out, p, t: put(out, smoothstep(0.024, 0.020, np.abs(np.abs(p[..., 0]) - 0.095)), 0xE9EDC8)   # noqa: E731
    return [head(b, crop(0.008), 0x17110D, beard=0x17110D), hat("hard", 0xE8641C), trunk(b, cloth(vest, straps, neckline(1.34, 0.055, grey))), *sleeves(b, grey)]


def teacher():
    b = Body(1.0, 0.98, skin=PALE)
    tweed = cloth(0x5E4A34, checks(0x3E3022, 0x8A7050, size=0.03), neckline(1.24, 0.065, 0xE8E2D0),
                  lambda out, p, t: put(out, front(p) * box(p, -0.016, 0.016, 1.20, 1.447, 0.003), 0x2F5A46))
    return [head(b, crop(0.013, 1.700), 0x7A5638, extra=glasses), trunk(b, tweed), *sleeves(b, 0x5E4A34, checks(0x3E3022, 0x8A7050, size=0.03))]


def pensioner():
    b = Body(0.96, 1.0, 0.03, skin=PALE)
    cardigan = cloth(0x7A8A5A, neckline(1.26, 0.06, 0xEDE6D2), button_line(0x4A3A24, 1.24, 1.0, 0.07))
    return [head(b, crop(0.012), 0xD9D6D0, eyes=0x4A6E8A, extra=lambda out, p, t: moustache(0xD9D6D0)(glasses(out, p, t), p, t)),
            hat("cap", 0x6A6458), peak(0x5C574C), trunk(b, cardigan), *sleeves(b, 0x7A8A5A)]


def kayaker():
    b = Body(1.0, 1.02, skin=0xD88E68)
    jacket = cloth(0xF2C81E, neckline(1.36, 0.06, 0x1E5C8A), bands(0x1C1E22, 1.18, 1.28, half=0.010),
                   lambda out, p, t: put(out, front(p) * (np.abs(p[..., 0]) < 0.005), 0x1C1E22))
    return [head(b, crop(0.016, 1.696), 0xB98A4A, beard=0xA87A42), trunk(b, jacket), *sleeves(b, 0x1E5C8A)]


def painter():
    b = Body(0.97, 0.88, bust=0.022, limbs=0.86, skin=PALE)
    summer = people.PEOPLE["SUMMER"]()[1]
    beret = figure.Loft("HEAD", "beret", [(1.708, 0, -0.006, 0.084, 0.098), (1.716, 0.012, -0.010, 0.118, 0.128), (1.742, 0.018, -0.014, 0.122, 0.130),
                                          (1.768, 0.016, -0.014, 0.090, 0.096), (1.778, 0.014, -0.014, 0.0, 0.0)], cloth(0x9A1E2C), sides=12)
    smock = cloth(0xE6E2D6, bands(0x26406A, 1.10, 1.16, 1.22, 1.28, 1.34, half=0.011), neckline(1.39, 0.09, srgb(PALE)))
    return [summer[0], summer[1], beret, trunk(b, smock), *sleeves(b, 0xE6E2D6, bands(0x26406A, 1.22, 1.28, 1.34, half=0.011))]


def chief():
    b = Body(1.0, 1.08, 0.02, skin=PALE)
    coat = cloth(0x22242C, bands(0xE8D23A, 1.20, half=0.020), neckline(1.38, 0.04, 0x8A1C18), lambda out, p, t: put(out, front(p) * (np.abs(p[..., 0]) < 0.004), 0xC9CCD2))
    badge = hat("hard", 0xC22018)
    plain = badge.paint
    badge.paint = lambda p, t: put(plain(p, t), (p[..., 2] > 0.02) * spot(p, 0, 1.738, 0.024, 0.024), 0xE8C24A)
    return [head(b, crop(0.010), 0x8E8A84, extra=moustache(0x8E8A84)), badge, trunk(b, coat), *sleeves(b, 0x22242C, bands(0xE8D23A, 1.30, half=0.016))]


def walker(name):
    """One of the pedestrians, without what hangs below the shoulders."""
    return lambda: [k for k in people.PEOPLE[name]()[1] if k.bone in ("HEAD", "TORSO") or k.name == "arm"]


DRIVERS = {
    "PLAYER": lambda: racer(0xB01C18, 0xC8201A, 0xF4F1E8), "ONE": rancher, "TWO": ranger, "THREE": trucker,
    "FOUR": lambda: racer(0x1E3C8A, 0x2448A8, 0xF2C81E), "FIVE": walker("SUMMER"), "SIX": walker("PUNK"), "SEVEN": digger,
    "TEACHER": teacher, "GRANDPA": pensioner, "KAYAKER": kayaker, "PAINTER": painter, "CHIEF": chief, "FARMER": walker("FARMER"),
    "FRANK": lambda: racer(0x23262E, 0xE0861A, 0x17181C, 1.06), "ANNIE": lambda: racer(0x5A2A6E, 0xD83A8A, 0xF4F1E8, 0.9, 0.02),
}


def portrait(name, samples):
    """64 x 64 pixels, linear: the driver from the front left, warm light on one side, the evening sky on the other."""
    c.reset(samples=samples, sky=0.30, sun=0)
    from build import camera, light
    fine = 256
    for k, loft in enumerate(DRIVERS[name]()):
        vs = np.linspace(0, 1, figure.FINE_ALONG)
        for mirror in (False, True) if loft.twin else (False,):
            p, _ = loft.grid(figure.FINE_ROUND, vs)
            if mirror:
                p = p * (-1, 1, 1)
            gu, gv = np.meshgrid((np.arange(fine) + 0.5) / fine, (np.arange(fine) + 0.5) / fine)
            colours = np.clip(loft.paint(loft.points(gu, gv, dent=False), (2 * np.pi * gu + np.radians(loft.seam)) % (2 * np.pi)), 0.002, 0.93)
            shiny = loft.name == "helmet"
            m = c.material("m%d%d" % (k, mirror), image=colours, rough=0.16 if shiny else 0.7, spec=0.6 if shiny else 0.25)
            u, v = np.meshgrid(np.linspace(0, 1, figure.FINE_ROUND + 1), vs)
            tex = next(n for n in m.node_tree.nodes if n.type == "TEX_IMAGE")
            tex.extension = "EXTEND"
            faces = loft.faces(figure.FINE_ROUND, len(vs))
            c.mesh_object(loft.name, figure.to_blender(p).reshape(-1, 3), faces[:, ::-1] if mirror else faces, uvs=np.stack([u, 1 - v], -1).reshape(-1, 2),
                          materials=[m], smooth=True)
    light("AREA", (-1.3, -1.6, 2.3), 46, (1.0, 0.86, 0.70), 0.8, (0, 0, 1.58))
    light("AREA", (1.5, 0.5, 2.0), 60, (0.62, 0.74, 1.0), 0.6, (0, 0, 1.6))
    camera((-0.62, -1.75, 1.67), (0.0, 0.0, 1.625), 128)
    img = c.render(256, 256)
    y, x = np.mgrid[0:256, 0:256] / 255.0
    back = mix(np.broadcast_to(srgb(0x242A40), (256, 256, 3)), np.broadcast_to(srgb(0xB8542E), (256, 256, 3)), np.exp(-((y - 0.72) / 0.36) ** 2) * (0.35 + 0.5 * x))
    out = img[..., :3] + back * (1 - img[..., 3:4])
    return out.reshape(64, 4, 64, 4, 3).mean(axis=(1, 3))
