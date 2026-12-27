"""The eight pedestrians: body measures, clothes and faces.

Every design is our own. ``person(name)`` returns the lofts of ``figure.py``; the numbers are metres on a body 1.75 m
tall, before ``Body.tall`` scales it.
"""
import numpy as np

from figure import Loft, c

smoothstep, srgb = c.smoothstep, c.srgb

# Joints of the rest pose on a body 1.75 m tall: (x, y, z); x is the person's left.
JOINTS = {
    "PELVIS": (0.0, 0.0, 0.0), "TORSO": (0.0, 1.02, 0.0), "HEAD": (0.0, 1.50, 0.0),
    "LARM": (0.178, 1.41, 0.0), "LFORE": (0.20, 1.135, 0.0), "LLEG": (0.09, 0.90, 0.0), "LSHIN": (0.095, 0.485, 0.0),
}
PALE, TAN, BROWN, DARK = 0xE8B794, 0xD09A72, 0xA06A45, 0x6E452C


def flat(colour):
    """A paint of one colour, with the faint unevenness of cloth."""
    return lambda p, t: over(srgb(colour), p) * (1 + 0.05 * weave(p))[..., None]


def over(colour, p):
    return np.broadcast_to(np.asarray(colour, float), p.shape[:-1] + (3,)).copy()


def put(base, mask, colour):
    """``base`` with ``colour`` (0xRRGGBB or an image) where ``mask`` is 1."""
    colour = srgb(colour) if isinstance(colour, int) else colour
    return base * (1 - mask[..., None]) + colour * mask[..., None]


def weave(p, scale=60.0):
    """A few crossed waves: enough to keep a plain cloth from looking like plastic."""
    x, y, z = p[..., 0] * scale, p[..., 1] * scale, p[..., 2] * scale
    return (np.sin(x * 1.3 + 2 * np.sin(y * 0.35)) + np.sin(y * 0.9 + 1.7 * np.sin(z * 0.6)) + np.sin(z * 1.1 + x * 0.4)) / 3


def folds(depth=0.004, scale=16.0):
    """Relief of loose cloth."""
    def relief(p, t):
        x, y, z = p[..., 0] * scale, p[..., 1] * scale, p[..., 2] * scale
        return depth * (np.sin(y * 2.1 + 1.4 * np.sin(x * 1.7 + z) + np.sin(t * 2)) * 0.6 + np.sin(y * 4.3 + 2 * np.sin(z * 2.3) + x * 3) * 0.4)
    return relief


def box(p, x0, x1, y0, y1, soft=0.003):
    """1 inside a rectangle of x and y."""
    x, y = p[..., 0], p[..., 1]
    return (smoothstep(x0 - soft, x0 + soft, x) * smoothstep(x1 + soft, x1 - soft, x)
            * smoothstep(y0 - soft, y0 + soft, y) * smoothstep(y1 + soft, y1 - soft, y))


def spot(p, x, y, rx, ry, soft=0.25):
    d = np.hypot((p[..., 0] - x) / rx, (p[..., 1] - y) / ry)
    return smoothstep(1 + soft, 1 - soft, d)


def front(p):
    return smoothstep(-0.005, 0.02, p[..., 2])


class Body:
    """Measures: how tall, how wide the trunk (``wide``), the belly, hips, chest and limbs are."""

    def __init__(self, tall=1.0, wide=1.0, belly=0.0, hips=1.0, bust=0.0, limbs=1.0, skin=PALE):
        self.tall, self.wide, self.belly, self.hips, self.bust, self.limbs, self.skin = tall, wide, belly, hips, bust, limbs, skin


def head(b, hair, hair_colour, eyes=0x3A2A1C, lips=0xB5695A, beard=None, extra=None, sides=12):
    """The head and the neck. ``hair(p, t)`` is how thick the hair stands there, 0 on the face."""
    def relief(p, t):
        x, y, z = p[..., 0], p[..., 1], p[..., 2]
        f = front(p) * (z > 0.03)
        nose = 0.021 * np.exp(-(x / 0.011) ** 2) * smoothstep(1.655, 1.612, y) * smoothstep(1.597, 1.607, y)
        socket = -0.007 * (np.exp(-((x - 0.031) / 0.017) ** 2) + np.exp(-((x + 0.031) / 0.017) ** 2)) * np.exp(-((y - 1.643) / 0.013) ** 2)
        brow = 0.004 * np.exp(-((y - 1.664) / 0.008) ** 2) * (np.abs(x) < 0.055)
        mouth = 0.004 * np.exp(-(x / 0.022) ** 2) * np.exp(-((y - 1.575) / 0.010) ** 2)
        ear = 0.014 * np.exp(-((y - 1.635) / 0.022) ** 2) * np.exp(-((z + 0.003) / 0.012) ** 2) * (np.abs(x) > 0.05)
        chin = 0.006 * np.exp(-(x / 0.025) ** 2) * np.exp(-((y - 1.545) / 0.012) ** 2)
        h = hair(p, t)
        face = f * (nose + socket + brow + mouth + chin) + ear
        shag = 1 + 0.25 * np.sin(t * 23 + 40 * y) * np.sin(y * 90)
        return np.where(h > 0.001, h * shag, face)

    def paint(p, t):
        x, y, z = p[..., 0], p[..., 1], p[..., 2]
        f = front(p) * (z > 0.03)
        out = over(srgb(b.skin), p) * (1 + 0.03 * weave(p, 90))[..., None]
        blush = f * (np.exp(-(((np.abs(x) - 0.042) / 0.016) ** 2 + ((y - 1.605) / 0.016) ** 2)) + 0.8 * np.exp(-((x / 0.012) ** 2 + ((y - 1.606) / 0.01) ** 2)))
        out = out * (1 - 0.22 * blush[..., None] * np.array([0.1, 1, 0.9]))
        if beard is not None:
            hairy = f * smoothstep(1.602, 1.585, y + 0.25 * np.maximum(0, 0.05 - np.abs(x)) - 0.010) * smoothstep(1.50, 1.53, y)
            out = put(out, 0.92 * hairy, beard)
        side = np.abs(x)
        white = f * spot(np.stack([side, y], -1), 0.031, 1.643, 0.0145, 0.0072)
        out = put(out, white, 0xF2EEE6)
        out = put(out, f * spot(np.stack([side, y], -1), 0.031, 1.643, 0.0066, 0.0072), eyes)
        lid = f * spot(np.stack([side, y], -1), 0.031, 1.6512, 0.0165, 0.0028)
        out = put(out, 0.8 * lid, 0x3A241A)
        brow_ = f * spot(np.stack([side, y - -0.10 * (0.03 - side)], -1), 0.032, 1.668, 0.019, 0.0040)
        out = put(out, 0.85 * brow_, hair_colour if hair_colour not in (0xD9D6D0,) else 0x9A958C)
        out = put(out, 0.8 * f * spot(p, 0, 1.575, 0.022, 0.0062), lips)
        out = put(out, 0.7 * f * box(p, -0.021, 0.021, 1.5742, 1.5758, 0.0008), 0x4A1F1A)
        nostril = f * spot(np.stack([side, y], -1), 0.0065, 1.5985, 0.004, 0.0025)
        out = put(out, 0.7 * nostril, 0x5A3022)
        h = hair(p, t)
        strands = 1 + 0.22 * np.sin(t * 41 + 6 * np.sin(y * 60)) * np.sin(y * 35 + t * 3)
        out = np.where((h > 0.001)[..., None], over(srgb(hair_colour), p) * strands[..., None], out)
        return extra(out, p, t) if extra else out

    rings = [(1.452, 0, -0.010, 0.050, 0.052), (1.490, 0, -0.008, 0.050, 0.054), (1.530, 0, 0.008, 0.050, 0.066, 2.2),
             (1.560, 0, 0.008, 0.062, 0.080, 2.2), (1.606, 0, 0.003, 0.070, 0.091, 2.2), (1.645, 0, 0.0, 0.075, 0.094, 2.2),
             (1.685, 0, -0.004, 0.077, 0.095, 2.2), (1.722, 0, -0.007, 0.066, 0.080), (1.745, 0, -0.008, 0.038, 0.046), (1.752, 0, -0.008, 0.0, 0.0)]
    return Loft("HEAD", "head", rings, paint, sides=sides, density=1.9, relief=relief)


def crop(thick=0.012, line=1.690, neck=1.565, sideburn=1.63):
    """Short hair: over the crown, down to the ears and the nape."""
    def hair(p, t):
        x, y, z = p[..., 0], p[..., 1], p[..., 2]
        # The hairline falls from the forehead over the temples to the nape.
        low = np.where(z > 0.035, line - 0.10 * np.maximum(0, np.abs(x) - 0.045), np.where(z > -0.02, sideburn + (line - sideburn) * smoothstep(0.02, 0.045, z), neck))
        return thick * smoothstep(low - 0.002, low + 0.010, y)
    return hair


def bald(p, t):
    return np.zeros(p.shape[:-1])


def trunk(b, paint, relief=None, open_neck=None, sides=10):
    """From the waist to the shoulders."""
    w, belly, bust = b.wide, b.belly, b.bust
    rings = [(0.99, 0, 0.0 + belly * 0.35, 0.140 * w + belly * 0.4, 0.098 + belly * 0.55), (1.07, 0, belly * 0.62, 0.143 * w + belly * 0.6, 0.100 + belly * 0.8, 2.2),
             (1.16, 0, belly * 0.55, 0.153 * w + belly * 0.45, 0.106 + belly * 0.68, 2.2), (1.27, 0, belly * 0.15 + bust * 0.5, 0.168 * w + belly * 0.15, 0.114 + belly * 0.2 + bust, 2.3),
             (1.36, 0, bust * 0.15 - 0.006, 0.174 * w, 0.106 + bust * 0.3, 2.4), (1.422, 0, -0.012, 0.162 * w, 0.080, 2.3), (1.462, 0, -0.014, 0.098, 0.060), (1.49, 0, -0.010, 0.058, 0.056)]
    base = relief or folds(0.0035, 12)
    return Loft("TORSO", "trunk", rings, paint, sides=sides, relief=lambda p, t: base(p, t) * smoothstep(1.48, 1.42, p[..., 1]))


def seat(b, paint, relief=None):
    h, belly = b.hips, b.belly
    rings = [(1.045, 0, belly * 0.35, 0.143 * h + belly * 0.35, 0.100 + belly * 0.5), (0.98, 0, -0.004 + belly * 0.2, 0.156 * h + belly * 0.3, 0.110 + belly * 0.38, 2.2), (0.90, 0, -0.012, 0.166 * h + belly * 0.15, 0.114 + belly * 0.15, 2.3),
             (0.835, 0, -0.010, 0.148 * h, 0.095, 2.2), (0.795, 0, -0.004, 0.07, 0.05), (0.785, 0, 0, 0.0, 0.0)]
    return Loft("PELVIS", "seat", rings, paint, sides=10, relief=relief or folds(0.003, 14))


def arm(b, upper, fore, loose=0.0, hand=None, gloves=None):
    """Upper arm, forearm and hand, of which ``upper`` and ``fore`` are the paints."""
    k, q = b.limbs, loose
    shoulder = [(1.452, 0.160, -0.004, 0.0, 0.0), (1.444, 0.162, -0.004, 0.030 * k + q, 0.040 * k + q), (1.400, 0.180, -0.002, 0.048 * k + q, 0.054 * k + q), (1.33, 0.191, 0, 0.048 * k + q, 0.052 * k + q),
                (1.22, 0.198, 0, 0.041 * k + q, 0.044 * k + q), (1.12, 0.200, 0, 0.038 * k + q, 0.040 * k + q), (1.095, 0.200, 0, 0.0, 0.0)]
    skin = srgb(b.skin) if gloves is None else srgb(gloves)

    def lower(p, t):
        y = p[..., 1]
        hand_ = smoothstep(0.893, 0.887, y)
        out = put(fore(p, t), hand_, skin)
        gap = np.zeros(y.shape)
        for z in (-0.016, 0.002, 0.020):              # the gaps between the fingers
            gap = np.maximum(gap, np.exp(-((p[..., 2] - z) / 0.0022) ** 2))
        return out * (1 - 0.45 * gap * smoothstep(0.800, 0.785, y))[..., None]
    fore_ = [(1.170, 0.200, 0, 0.0, 0.0), (1.150, 0.200, 0, 0.035 * k + q, 0.037 * k + q), (1.07, 0.201, 0.003, 0.037 * k + q, 0.039 * k + q), (0.95, 0.202, 0.008, 0.028 * k + q, 0.031 * k + q),
             (0.892, 0.202, 0.010, 0.023 * k + q, 0.027 * k + q), (0.880, 0.202, 0.012, 0.018, 0.029), (0.835, 0.200, 0.016, 0.017, 0.043), (0.77, 0.194, 0.018, 0.015, 0.037), (0.722, 0.187, 0.018, 0.010, 0.029), (0.705, 0.185, 0.018, 0.0, 0.0)]
    return [Loft("LARM", "arm", shoulder, upper, sides=7, seam=270, relief=folds(0.003, 20), twin=True),
            Loft("LFORE", "forearm", fore_, lower, sides=6, seam=270, density=1.15, relief=lambda p, t: folds(0.002, 20)(p, t) * smoothstep(0.90, 0.94, p[..., 1]), twin=True)]


def leg(b, thigh, shin, loose=0.0, cuff=0.0):
    """Thigh and lower leg. ``loose`` widens both, ``cuff`` only the hem over the shoe."""
    k, q = b.limbs, loose
    top = [(0.955, 0.080, -0.004, 0.0, 0.0), (0.93, 0.082, -0.006, 0.060 * k + q, 0.066 * k + q), (0.86, 0.088, -0.008, 0.078 * k + q, 0.086 * k + q), (0.74, 0.092, -0.004, 0.071 * k + q, 0.078 * k + q),
           (0.60, 0.094, 0.0, 0.056 * k + q, 0.062 * k + q), (0.485, 0.095, 0.002, 0.049 * k + q, 0.054 * k + q), (0.445, 0.095, 0.002, 0.030, 0.034), (0.440, 0.095, 0.0, 0.0, 0.0)]
    low = [(0.540, 0.095, 0.0, 0.0, 0.0), (0.525, 0.095, 0.002, 0.036 * k + q, 0.040 * k + q), (0.47, 0.095, 0.0, 0.048 * k + q, 0.051 * k + q), (0.36, 0.097, -0.012, 0.050 * k + q, 0.056 * k + q),
           (0.20, 0.098, -0.010, 0.038 * k + q + cuff * 0.5, 0.043 * k + q + cuff * 0.5), (0.085, 0.099, -0.008, 0.034 * k + q + cuff, 0.040 * k + q + cuff), (0.050, 0.099, -0.006, 0.034 * k + q * 0.8 + cuff, 0.042 * k + q * 0.8 + cuff), (0.045, 0.099, 0, 0, 0)]
    return [Loft("LLEG", "thigh", top, thigh, sides=8, seam=270, relief=folds(0.003, 15), twin=True),
            Loft("LSHIN", "shin", low, shin, sides=7, seam=270, relief=folds(0.003, 16), twin=True)]


def shoe(colour, sole=0x2A2624, high=0.0, trim=None):
    def paint(p, t):
        y, z = p[..., 1], p[..., 2]
        out = over(srgb(colour), p)
        if trim is not None:
            laces = (np.abs(np.sin(z * 190)) > 0.55) * smoothstep(0.045, 0.055, y) * (np.abs(p[..., 0] - 0.10) < 0.017) * (z > 0.03) * (z < 0.12)
            out = put(out, laces.astype(float), trim)
            out = put(out, (np.abs(y - 0.045 - 0.15 * (z - 0.02)) < 0.006) * (np.abs(p[..., 0] - 0.10) > 0.025) * (z < 0.09) * (z > -0.03) * 1.0, trim)
        return put(out, smoothstep(0.020, 0.016, y), sole)
    rings = [(-0.075, 0.100, 0.035, 0.0, 0.0), (-0.068, 0.100, 0.045 + high / 2, 0.026, 0.042 + high / 2, 3), (-0.02, 0.100, 0.050 + high / 2, 0.036, 0.050 + high / 2, 3.2), (0.045, 0.101, 0.041, 0.040, 0.041, 3),
             (0.115, 0.104, 0.030, 0.046, 0.030, 3), (0.168, 0.103, 0.024, 0.038, 0.024, 2.8), (0.186, 0.102, 0.018, 0.024, 0.016, 2.6), (0.190, 0.102, 0.018, 0.0, 0.0)]
    return Loft("LSHIN", "shoe", rings, paint, sides=7, axis="z", seam=0, twin=True)


def skin(b):
    return lambda p, t: over(srgb(b.skin), p) * (1 + 0.03 * weave(p, 70))[..., None]


def cloth(colour, *more):
    """A cloth colour with ``more``: functions (rgb, p, t) -> rgb laid over it."""
    base = flat(colour)

    def paint(p, t):
        out = base(p, t)
        for m in more:
            out = m(out, p, t)
        return out
    return paint


def skirt(paint, top, hem, r_top, r_hem, depth=0.8, wave=0.010, sides=12, z=-0.004):
    """A skirt or the lower part of a coat, open below."""
    n = 5
    rings = []
    for i in range(n):
        f = i / (n - 1)
        r = r_top + (r_hem - r_top) * f ** 0.8
        rings.append((top + (hem - top) * f, 0, z, r, r * depth, 2.1))
    rings.append((hem + 0.012, 0, z, r_hem - 0.03, (r_hem - 0.03) * depth, 2.1))
    return Loft("PELVIS", "skirt", rings, paint, sides=sides,
                relief=lambda p, t: wave * np.sin(9 * t + 1.5 * np.sin(2 * t)) * smoothstep(top, hem, p[..., 1]))


def hat(kind, colour, band=None, sides=12):
    """Hard hat, straw hat, cap."""
    def paint(p, t):
        out = over(srgb(colour), p)
        if kind == "straw":
            out *= (1 + 0.16 * np.sin(np.hypot(p[..., 0], p[..., 2]) * 700) * np.sin(t * 60))[..., None]
        if kind == "hard":
            out = put(out, 1.0 * (np.abs(np.abs(p[..., 0]) - 0.022) < 0.004) * (p[..., 1] > 1.73), srgb(colour) * 0.72)
        if band is not None:
            out = put(out, smoothstep(1.700, 1.704, p[..., 1]) * smoothstep(1.727, 1.723, p[..., 1]) * (np.hypot(p[..., 0], p[..., 2]) < 0.112), band)
        return out
    if kind == "straw":
        rings = [(1.660, 0, -0.004, 0.080, 0.095), (1.672, 0, -0.004, 0.205, 0.215), (1.682, 0, -0.004, 0.200, 0.21), (1.698, 0, -0.004, 0.098, 0.112), (1.735, 0, -0.006, 0.092, 0.106), (1.785, 0, -0.006, 0.080, 0.092), (1.798, 0, -0.006, 0.0, 0.0)]
    elif kind == "hard":
        rings = [(1.690, 0, 0.0, 0.085, 0.105), (1.688, 0, 0.012, 0.112, 0.142), (1.696, 0, 0.010, 0.110, 0.138), (1.702, 0, -0.004, 0.100, 0.118), (1.745, 0, -0.004, 0.094, 0.110), (1.785, 0, -0.004, 0.066, 0.078), (1.803, 0, -0.004, 0.0, 0.0)]
    else:
        rings = [(1.692, 0, 0.0, 0.082, 0.098), (1.690, 0, 0.0, 0.089, 0.105), (1.730, 0, -0.004, 0.084, 0.100), (1.763, 0, -0.006, 0.056, 0.066), (1.775, 0, -0.006, 0.0, 0.0)]
    return Loft("HEAD", "hat", rings, paint, sides=sides, density=1.2)


def peak(colour, back=False):
    """The peak of a cap."""
    s = -1 if back else 1
    rings = [(s * 0.06, 0, 1.697, 0.075, 0.007, 3), (s * 0.12, 0, 1.690, 0.072, 0.006, 3), (s * 0.155, 0, 1.681, 0.050, 0.005, 3), (s * 0.168, 0, 1.677, 0.0, 0.0)]
    return Loft("HEAD", "peak", rings, flat(colour), sides=6, axis="z")


def bag(colour, bone, x, y, z, w, h, d, twin=False, metal=None):
    """A box with rounded edges: a briefcase, a handbag, a camera."""
    def paint(p, t):
        out = flat(colour)(p, t)
        if metal is not None:
            out = put(out, spot(np.stack([p[..., 0] - x, p[..., 1] - y], -1), 0, h * 0.25, w * 0.35, w * 0.3) if w > d else
                      spot(np.stack([p[..., 2] - z, p[..., 1] - y], -1), 0, h * 0.3, d * 0.16, h * 0.10), metal)
        return out
    rings = [(y + h / 2, x, z, 0.0, 0.0), (y + h / 2 - 0.002, x, z, w * 0.44, d * 0.44, 5), (y + h / 2 - 0.012, x, z, w / 2, d / 2, 6), (y - h / 2 + 0.012, x, z, w / 2, d / 2, 6), (y - h / 2 + 0.002, x, z, w * 0.46, d * 0.46, 5), (y - h / 2, x, z, 0.0, 0.0)]
    return Loft(bone, "bag", rings, paint, sides=8, seam=45, twin=twin)


def neckline(low, wide, inner, top=1.452):
    """What shows in the V of a collar."""
    def lay(out, p, t):
        v = front(p) * smoothstep(0, 0.006, (p[..., 1] - low) / (top - low) * wide - np.abs(p[..., 0]))
        return put(out, v, inner)
    return lay


def button_line(colour, top, low, step=0.075, x=0.0, r=0.006):
    def lay(out, p, t):
        for y in np.arange(top, low, -step):
            out = put(out, front(p) * spot(p, x, y, r, r), colour)
        return out
    return lay


def belt(colour, buckle, y=1.035):
    def lay(out, p, t):
        out = put(out, box(p, -1, 1, y - 0.018, y + 0.012, 0.002), colour)
        return put(out, front(p) * box(p, -0.018, 0.018, y - 0.020, y + 0.014, 0.002), buckle)
    return lay


def bands(colour, *ys, half=0.02):
    """Stripes round the body or a limb at the heights ``ys``."""
    def lay(out, p, t):
        for y in ys:
            out = put(out, smoothstep(half + 0.002, half - 0.002, np.abs(p[..., 1] - y)), colour)
        return out
    return lay


def checks(*colours, size=0.045):
    """Tartan and plaid."""
    def lay(out, p, t):
        for i, colour in enumerate(colours):
            way = np.hypot(p[..., 0], 0) * np.sign(p[..., 0]) + p[..., 2] * 0.6
            a = (np.abs(((way / size + 0.31 * i) % 1) - 0.5) < 0.12) * 0.5
            b_ = (np.abs(((p[..., 1] / size + 0.31 * i) % 1) - 0.5) < 0.12) * 0.5
            out = put(out, a + b_, colour)
        return out
    return lay


def blots(colour, size=0.05, seed=3, share=0.35):
    """Round dots, or the flowers of a holiday shirt."""
    def lay(out, p, t):
        q = np.stack([t / size * 0.13, p[..., 1] / size], -1)
        cell = np.floor(q)
        rnd = np.sin(cell[..., 0] * 12.9898 + cell[..., 1] * 78.233 + seed) * 43758.5453
        dx, dy = (rnd % 1) * 0.4 + 0.3, ((rnd * 7.13) % 1) * 0.4 + 0.3
        d = np.hypot(q[..., 0] % 1 - dx, q[..., 1] % 1 - dy)
        return put(out, smoothstep(share, share - 0.08, d), colour)
    return lay


# --- the people -------------------------------------------------------------

def clerk():
    """A man on his way to the office: grey suit, red tie, briefcase."""
    b = Body(1.03, 1.02, 0.005, skin=PALE)
    suit, shirt = 0x3D4553, 0xEDEFF2

    def tie(out, p, t):
        y, x = p[..., 1], p[..., 0]
        w = 0.014 + 0.016 * smoothstep(1.43, 1.24, y)
        on = front(p) * smoothstep(0.002, -0.002, np.abs(x) - w) * (y > 1.235) * (y < 1.447)
        stripe = (np.sin((y + x) * 260) > 0.3) * 0.5
        return put(put(out, on, 0xA8202A), on * stripe, 0x6E1018)

    def lapels(out, p, t):
        y, x = p[..., 1], np.abs(p[..., 0])
        edge = (y - 1.22) / 0.232 * 0.062
        fold = front(p) * (y > 1.22) * (y < 1.455) * smoothstep(0.040, 0.036, x - edge) * smoothstep(-0.001, 0.001, x - edge)
        out = put(out, 0.55 * fold, 0x596274)
        out = put(out, 0.8 * front(p) * (np.abs(x - edge - 0.038) < 0.0016) * (y > 1.22) * (y < 1.44), 0x1F242E)
        out = put(out, front(p) * box(p, 0.085, 0.125, 1.322, 1.332, 0.0015), 0xEDEFF2)
        return put(out, 0.8 * front(p) * (np.abs(p[..., 0] - 0.004) < 0.0016) * (y < 1.22), 0x1F242E)
    jacket = cloth(suit, neckline(1.22, 0.062, shirt), tie, lapels, button_line(0x15181E, 1.20, 1.10, 0.09, 0.012))
    legs = cloth(suit)
    return b, [head(b, crop(0.010), 0x4A3322), trunk(b, jacket), skirt(cloth(suit, button_line(0x15181E, 1.0, 0.95)), 1.05, 0.845, 0.160, 0.186, 0.80, 0.002, sides=10),
               seat(b, legs), *arm(b, cloth(suit), cloth(suit, bands(shirt, 0.900, half=0.010)), 0.010), *leg(b, legs, legs, 0.012, 0.010), shoe(0x241C18, 0x120E0C),
               bag(0x5A3420, "LFORE", 0.205, 0.60, 0.015, 0.075, 0.24, 0.36, metal=0xC9A24A)]


def summer():
    """A woman in a red dress with white dots, long dark hair."""
    b = Body(0.97, 0.88, 0.0, 1.0, bust=0.024, limbs=0.86, skin=TAN)
    dress = cloth(0xC22B2F, blots(0xF6F1EA, 0.055, share=0.26))
    top = cloth(0xC22B2F, blots(0xF6F1EA, 0.055, share=0.26), neckline(1.325, 0.105, srgb(b.skin)), belt(0xF6F1EA, 0xD6B04C, 1.055),
                lambda out, p, t: put(out, smoothstep(1.428, 1.432, p[..., 1]), srgb(b.skin)))

    def hair(p, t):
        x, y, z = p[..., 0], p[..., 1], p[..., 2]
        low = np.where(z > 0.03, 1.692 - 0.55 * np.maximum(0, np.abs(x) - 0.030), 1.47)
        return 0.018 * smoothstep(low - 0.002, low + 0.012, y)
    locks = Loft("HEAD", "locks", [(1.70, 0, -0.045, 0.050, 0.045), (1.64, 0, -0.050, 0.088, 0.062), (1.54, 0, -0.052, 0.092, 0.058), (1.44, 0, -0.066, 0.092, 0.040), (1.36, 0, -0.078, 0.066, 0.026), (1.33, 0, -0.080, 0, 0)],
                 cloth(0x3B2416, lambda out, p, t: out * (1 + 0.35 * np.sin(t * 37 + 3 * np.sin(p[..., 1] * 30)))[..., None]), sides=9, relief=lambda p, t: 0.004 * np.sin(t * 14 + p[..., 1] * 25))
    return b, [head(b, hair, 0x3B2416, eyes=0x2C4A2C, lips=0xC03038), locks, trunk(b, top), seat(b, dress), skirt(dress, 1.05, 0.56, 0.136, 0.255, 0.9, 0.014),
               *arm(b, skin(b), skin(b)), *leg(b, skin(b), skin(b)), shoe(0xE9E2D6, 0x8A6A4A)]


def builder():
    """A man from a building site: hard hat, orange vest with bright bands, jeans, boots."""
    b = Body(1.04, 1.08, 0.022, limbs=1.1, skin=TAN)
    grey, vest, bright = 0x5B6670, 0xF26A1B, 0xE9EDC8

    def front_gap(out, p, t):
        y = p[..., 1]
        out = put(out, 0.9 * front(p) * (np.abs(p[..., 0]) < 0.003) * (y < 1.40), 0x8A3A0C)
        for s in (-1, 1):
            out = put(out, smoothstep(0.024, 0.020, np.abs(p[..., 0] - s * 0.095)) * (y > 1.20), bright)
        return out
    jeans = cloth(0x3C5A86, lambda out, p, t: put(out, 0.35 * smoothstep(0.02, 0.07, p[..., 2]), 0x7E9BC4))
    return b, [head(b, crop(0.008), 0x2E2119, beard=0x3E2C20), hat("hard", 0xF4C41D), trunk(b, cloth(vest, bands(bright, 1.10, 1.21, half=0.022), front_gap, neckline(1.36, 0.05, grey))),
               seat(b, cloth(0x3C5A86, belt(0x4A3220, 0xB8B8B0, 1.02), lambda out, p, t: put(out, smoothstep(1.028, 1.034, p[..., 1]), vest))),
               *arm(b, cloth(grey), cloth(grey), 0.007, gloves=0xC9A86A), *leg(b, jeans, jeans, 0.012, 0.006), shoe(0x9A6A3A, 0x2A2019, 0.02)]


def jogger():
    """A girl out running: turquoise top, black leggings with a stripe, pony tail, headband."""
    b = Body(0.98, 0.90, 0.0, 0.96, bust=0.018, limbs=0.90, skin=BROWN)
    top = cloth(0x19A6A0, lambda out, p, t: put(out, smoothstep(0.012, 0.009, np.abs(p[..., 1] - 1.24 - 0.5 * np.abs(p[..., 0]))), 0xF4F7F5), neckline(1.385, 0.05, srgb(b.skin)),
                lambda out, p, t: put(out, smoothstep(1.438, 1.442, p[..., 1]), srgb(b.skin)))
    side = lambda out, p, t: put(out, smoothstep(0.011, 0.008, np.abs(p[..., 2])) * (p[..., 0] > 0.096), 0xF25C8A)   # noqa: E731
    tights = cloth(0x23262E, side)
    band = lambda out, p, t: put(out, smoothstep(1.694, 1.697, p[..., 1]) * smoothstep(1.718, 1.715, p[..., 1]), 0xF25C8A)   # noqa: E731
    tail = Loft("HEAD", "tail", [(1.715, 0, -0.075, 0, 0), (1.712, 0, -0.095, 0.024, 0.024), (1.68, 0, -0.130, 0.032, 0.026), (1.60, 0, -0.145, 0.034, 0.026), (1.52, 0, -0.140, 0.022, 0.018), (1.48, 0, -0.132, 0, 0)],
                cloth(0x1E1510, lambda out, p, t: out * (1 + 0.4 * np.sin(t * 17))[..., None]), sides=6)
    return b, [head(b, crop(0.008, 1.698, 1.56, 1.65), 0x1E1510, lips=0x9A4A48, extra=band), tail, trunk(b, top), seat(b, tights),
               *arm(b, cloth(0x19A6A0, lambda out, p, t: put(out, smoothstep(1.302, 1.298, p[..., 1]), srgb(b.skin))), cloth(0xF4F7F5, lambda out, p, t: put(out, smoothstep(0.930, 0.934, p[..., 1]), srgb(b.skin)))),
               *leg(b, tights, cloth(0x23262E, side, lambda out, p, t: put(out, smoothstep(0.124, 0.120, p[..., 1]), 0xF4F7F5)), 0.002), shoe(0xF25C8A, 0xF4F7F5, trim=0xFFFFFF)]


def granny():
    """An old lady: violet coat, white bun, glasses, handbag."""
    b = Body(0.92, 1.0, 0.022, 1.04, bust=0.018, limbs=0.95, skin=PALE)
    coat = 0x6C4A86

    def specs(out, p, t):
        s = np.stack([np.abs(p[..., 0]), p[..., 1]], -1)
        f = front(p) * (p[..., 2] > 0.03)
        ring = spot(s, 0.032, 1.642, 0.0215, 0.0175, 0.08) * (1 - spot(s, 0.032, 1.642, 0.0180, 0.0140, 0.08))
        out = put(out, 0.18 * f * spot(s, 0.032, 1.642, 0.0180, 0.0140), 0xE4F2FF)
        return put(out, np.maximum(f * ring, f * (np.abs(p[..., 0]) < 0.011) * (np.abs(p[..., 1] - 1.646) < 0.0018)), 0x8A6A2A)

    def scarf(out, p, t):
        y = p[..., 1]
        on = smoothstep(1.418, 1.424, y + 0.35 * np.maximum(0, 0.05 - np.abs(p[..., 0])) * front(p) - 0.012)
        return put(put(out, on, 0xE8C7D2), on * (np.sin(t * 24 + y * 160) > 0.55) * 0.7, 0xB04A6E)
    bun = Loft("HEAD", "bun", [(1.785, 0, -0.050, 0, 0), (1.778, 0, -0.050, 0.030, 0.030), (1.755, 0, -0.052, 0.044, 0.044), (1.725, 0, -0.052, 0.036, 0.036), (1.71, 0, -0.05, 0, 0)],
               cloth(0xD9D6D0, lambda out, p, t: out * (1 + 0.15 * np.sin(t * 9 + p[..., 1] * 260))[..., None]), sides=7)
    front_line = lambda out, p, t: put(out, 0.8 * front(p) * (np.abs(p[..., 0] - 0.012) < 0.002), 0x3E2850)  # noqa: E731
    lower = cloth(coat, front_line, button_line(0xE2D8C2, 0.98, 0.62, 0.095, r=0.008))
    stocking = cloth(0xB8937A)
    return b, [head(b, crop(0.016, 1.694, 1.555, 1.60), 0xD9D6D0, eyes=0x4A6E8A, extra=specs), bun, trunk(b, cloth(coat, front_line, button_line(0xE2D8C2, 1.36, 1.05, 0.095, r=0.008), scarf)),
               seat(b, cloth(coat)), skirt(lower, 1.06, 0.40, 0.165, 0.225, 0.86, 0.005), *arm(b, cloth(coat), cloth(coat, bands(0x4E3364, 0.905, half=0.014)), 0.010), *leg(b, stocking, stocking), shoe(0x4A2E26, 0x20140F),
               bag(0x7A2E2A, "LFORE", 0.205, 0.625, 0.015, 0.085, 0.17, 0.24, metal=0xD6B04C)]


def farmer():
    """A stout farmer: straw hat, plaid shirt, blue dungarees, grey beard."""
    b = Body(1.0, 1.12, 0.055, 1.08, limbs=1.12, skin=PALE)
    plaid = checks(0x7A1E1E, 0xE8D6B0)
    denim = 0x35527E

    def bib(out, p, t):
        x, y = p[..., 0], p[..., 1]
        body = smoothstep(1.13, 1.12, y)
        panel = front(p) * box(p, -0.088, 0.088, 1.0, 1.325)
        out = put(out, np.maximum(body, panel), srgb(denim) * 1.0)
        out = put(out, 0.6 * front(p) * (box(p, -0.050, 0.050, 1.205, 1.285) - box(p, -0.046, 0.046, 1.209, 1.281)), 0xC98A3A)
        straps = smoothstep(0.019, 0.016, np.abs(np.abs(x) - 0.076)) * (y > 1.30) * (p[..., 2] > 0) + smoothstep(0.019, 0.016, np.abs(np.abs(x) - 0.076 * (y - 1.10) / 0.33)) * (y > 1.12) * (p[..., 2] <= 0)
        out = put(out, np.clip(straps, 0, 1), srgb(denim) * 0.85)
        for s in (-1, 1):
            out = put(out, front(p) * spot(p, s * 0.076, 1.308, 0.010, 0.010), 0xD8B45A)
        return out
    trousers = cloth(denim, lambda out, p, t: put(out, 0.35 * np.exp(-((p[..., 1] - 0.50) / 0.05) ** 2) * front(p), 0x8A9CB4))
    shirt = cloth(0xB23A34, plaid)
    return b, [head(b, crop(0.010), 0x8E8A84, beard=0x9E9A92), hat("straw", 0xD8B466, 0x7A3420), trunk(b, cloth(0xB23A34, plaid, bib, neckline(1.40, 0.04, srgb(b.skin)))), seat(b, trousers),
               *arm(b, shirt, cloth(0xB23A34, plaid, lambda out, p, t: put(out, smoothstep(1.052, 1.048, p[..., 1]), srgb(b.skin))), 0.008), *leg(b, trousers, trousers, 0.016, 0.004), shoe(0x4E6A3A, 0x2A2A20, 0.02)]


def tourist():
    """A man on holiday: flowered shirt, shorts, socks in sandals, camera, bald and sunburnt."""
    b = Body(0.99, 1.06, 0.060, 1.02, limbs=1.0, skin=0xE79A7C)
    flowers = (blots(0xF7E04A, 0.072, 1, 0.30), blots(0xF4F1E8, 0.060, 7, 0.24), blots(0xE8485A, 0.066, 13, 0.24))
    shirt = cloth(0x1F7FB8, *flowers, neckline(1.33, 0.050, srgb(b.skin)), button_line(0xF4F1E8, 1.31, 1.0, 0.08))
    khaki, sock = 0xB9A273, 0xF1F0EC

    def shades(out, p, t):
        s = np.stack([np.abs(p[..., 0]), p[..., 1]], -1)
        f = front(p) * (p[..., 2] > 0.03)
        out = put(out, f * spot(s, 0.032, 1.642, 0.022, 0.0165, 0.1), 0x15171A)
        return put(out, np.maximum(f * (np.abs(p[..., 0]) < 0.014), (np.abs(p[..., 2]) < 0.075) * (np.abs(p[..., 0]) > 0.055)) * (np.abs(p[..., 1] - 1.648) < 0.0026), 0x15171A)
    rim = lambda p, t: 0.006 * smoothstep(1.575, 1.585, p[..., 1]) * smoothstep(1.672, 1.664, p[..., 1]) * (p[..., 2] < 0.012)   # noqa: E731
    leg_skin = lambda out, p, t: put(out, smoothstep(0.602, 0.598, p[..., 1]), srgb(b.skin))   # noqa: E731
    return b, [head(b, rim, 0x8A7A6A, extra=shades, lips=0xC06A5A), trunk(b, shirt), skirt(cloth(0x1F7FB8, *flowers), 1.05, 0.895, 0.180, 0.196, 0.86, 0.004, sides=10, z=0.022), seat(b, cloth(khaki)),
               *arm(b, cloth(0x1F7FB8, *flowers, lambda out, p, t: put(out, smoothstep(1.262, 1.258, p[..., 1]), srgb(b.skin))), skin(b), 0.008),
               *leg(b, cloth(khaki, leg_skin), cloth(b.skin, lambda out, p, t: put(out, smoothstep(0.262, 0.258, p[..., 1]), sock)), 0.004), shoe(0x6A4528, 0x2A1E16),
               bag(0x24262A, "TORSO", 0.0, 1.17, 0.178, 0.125, 0.080, 0.055, metal=0x9FB6C8)]


def punk():
    """A punk: green mohawk, studded leather jacket, tartan trousers, big boots."""
    b = Body(1.02, 0.94, 0.0, 0.94, limbs=0.92, skin=PALE)
    leather = 0x26262B

    def zip_(out, p, t):
        y = p[..., 1]
        way = p[..., 0] - 0.10 * (y - 1.05)
        out = put(out, front(p) * (np.abs(way) < 0.004) * (y < 1.42), 0xC9CCD2)
        studs = (np.sin(y * 210) > 0.6) * (np.sin(p[..., 0] * 210) > 0.55) * smoothstep(1.385, 1.395, y) * smoothstep(1.445, 1.435, y)
        out = put(out, studs * 1.0, 0xDDE0E6)
        # A white hand-painted A in a circle on the back.
        back = 1 - front(p)
        d = np.hypot(p[..., 0], y - 1.25)
        ring = (np.abs(d - 0.070) < 0.006) * 1.0
        x = np.abs(p[..., 0])
        letter = ((np.abs(x - (1.315 - y) * 0.40) < 0.0065) * (y > 1.17) * (y < 1.32) + (np.abs(y - 1.225) < 0.006) * (x < 0.045)) > 0
        return put(out, back * np.maximum(ring, letter * 1.0), 0xE8E6DE)
    crest = Loft("HEAD", "crest", [(-0.105, 0, 1.63, 0.0, 0.0), (-0.098, 0, 1.655, 0.011, 0.050, 3), (-0.06, 0, 1.735, 0.013, 0.075, 3), (0.0, 0, 1.770, 0.014, 0.085, 3), (0.055, 0, 1.755, 0.012, 0.070, 3), (0.082, 0, 1.715, 0.009, 0.035, 3), (0.090, 0, 1.70, 0, 0)],
                 cloth(0x35C24A, lambda out, p, t: put(out * (1 + 0.35 * np.sin(p[..., 2] * 260))[..., None], smoothstep(1.76, 1.84, p[..., 1]), 0xD6F03C)), sides=6, axis="z",
                 relief=lambda p, t: 0.006 * np.sin(p[..., 2] * 210) * smoothstep(1.76, 1.80, p[..., 1]))
    stubble = lambda out, p, t: put(out, 0.35 * smoothstep(1.66, 1.70, p[..., 1] - 0.4 * np.maximum(0, p[..., 2] - 0.03)), 0x4A4038)   # noqa: E731
    tartan = cloth(0xA3242A, checks(0x1C2A44, 0xE3C64A, 0x1D4A2C, size=0.06))
    return b, [head(b, bald, 0x3A2E26, extra=stubble), crest, trunk(b, cloth(leather, neckline(1.36, 0.045, 0xE6E3DA), zip_)), seat(b, cloth(0xA3242A, checks(0x1C2A44, 0xE3C64A, 0x1D4A2C, size=0.06), belt(0x17171A, 0xDDE0E6, 1.015), lambda out, p, t: put(out, smoothstep(1.026, 1.030, p[..., 1]), leather))),
               *arm(b, cloth(leather), cloth(leather, bands(0xC9CCD2, 0.915, half=0.004)), 0.008), *leg(b, tartan, tartan, 0.004), shoe(0x1C1A1C, 0x0C0C0C, 0.085, trim=0xD6C23C)]


PEOPLE = {"CLERK": clerk, "SUMMER": summer, "BUILDER": builder, "JOGGER": jogger, "GRANNY": granny, "FARMER": farmer,
          "TOURIST": tourist, "PUNK": punk}


def person(name):
    """(Body, lofts) of one of ``PEOPLE``."""
    return PEOPLE[name]()
