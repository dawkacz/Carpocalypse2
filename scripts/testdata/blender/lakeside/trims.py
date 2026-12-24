"""Small plain textures for trim: painted metal, copper, rope, cloth, straw.

    python scripts/testdata/blender/lakeside/trims.py

No rendering: a flat colour with wear, 64 pixels to the metre.
"""
import os

import numpy as np

import common as c
import modelkit
from common import fft_noise, mix, smoothstep, srgb

# name: (colour, worn colour, how much is worn, brushed along v)
TRIMS = {
    "ZINC": (0x8F9698, 0x6D7274, 0.35, 0.4),
    "WHITE": (0xE9E5DB, 0xB6AC98, 0.18, 0.3),
    "BLACK": (0x2A2928, 0x55483C, 0.15, 0.2),
    "BRASS": (0xB48D3E, 0x7A5C2A, 0.30, 0.2),
    "COPPER": (0x7FA491, 0x55766A, 0.45, 0.6),
    "REDPNT": (0xA82C22, 0x7A4A3A, 0.12, 0.2),
    "GREENPNT": (0x35573F, 0x5E6A50, 0.15, 0.3),
    "BLUEPNT": (0x3B6B92, 0x8FA0A4, 0.15, 0.3),
    "YELLOW": (0xD9A92E, 0x9A7A30, 0.12, 0.2),
    "ROPE": (0xB49C70, 0x7C6A48, 0.40, 0.0),
    "CLOTH": (0xE8E0CC, 0xC9BDA2, 0.30, 0.0),
    "LAMP": (0xFFF3D0, 0xF2DDA0, 0.30, 0.0),
    "STEEL": (0x777B7E, 0x5B4A3E, 0.25, 0.5),
    "GLASS": (0xB9CDD2, 0xE8F2F4, 0.30, 0.5),
}
WEAR = 0.45         # how far worn spots go towards the worn colour


def bake(name):
    colour, worn, amount, brushed = TRIMS[name]
    shape, seed = (64, 64), 300 + sum(map(ord, name))
    n = fft_noise(shape, seed, 1.2, 2, 30)
    a = np.broadcast_to(srgb(colour), (*shape, 3))
    a = mix(a, np.broadcast_to(srgb(worn), a.shape), WEAR * smoothstep(0.9 - 2 * amount, 2.4 - 2 * amount, n))
    grain = fft_noise((1, 64), seed + 1, 0.4, 4, 30) * brushed + fft_noise(shape, seed + 2, 0.3, 8, 32) * 0.5
    a = a * (1 + 0.06 * grain)[..., None]
    c.save_texture(os.path.join(c.TRACK_ASSETS, "textures", name + ".png"), a)


def bake_straw():
    """Baled straw: the thatch, a year younger."""
    a = modelkit.picture("THATCH")[..., :3]
    light = a.mean(axis=2, keepdims=True)
    a = np.clip(light / light.mean(), 0, 2.2) ** 0.8 * srgb(0xC9A862)
    c.save_texture(os.path.join(c.TRACK_ASSETS, "textures", "STRAW.png"), a)


if __name__ == "__main__":
    for key in TRIMS:
        bake(key)
    bake_straw()
    print("wrote", *TRIMS)
