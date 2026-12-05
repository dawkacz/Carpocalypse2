"""The 256-colour palette used by all synthetic 8-bit art.

Layout (chosen for the test data, not taken from the game):

* 0        black (the engine forces entry 0 to black anyway, InitializePalettes)
* 1..15    a few named primaries for UI art
* 16..231  a 6x6x6 RGB cube, ``16 + 36*r + 6*g + b`` with r, g, b in 0..5
* 232..255 a 24-step grey ramp

Map arrows index this palette by number (``gCar_map_colours`` and
``OppositeColour`` in displays.c / graphics.c), not by the names below:
index 4 is the player's car, 0x34 an alive opponent, 0x84 a cop, 0 a dead
car and 0xff the border chosen for a dark index. Those slots are painted
in ``colours`` so the player is red, a live opponent is yellow and a dead
car is black with a white edge. The RGB values are this palette's own.

Entries are 0x00RRGGBB integers, the order BR_PMT_RGBX_888 palettes use.
"""

NAMED = {
    "black": 0,
    "white": 1,
    "red": 2,
    "green": 3,
    # Cop-arrow index. Slot 4 is the player map arrow (red), not UI blue.
    "blue": 0x84,
    "yellow": 5,
    "cyan": 6,
    "magenta": 7,
    "orange": 8,
    "dark_grey": 9,
    "grey": 10,
    "light_grey": 11,
    "dark_blue": 12,
    "dark_red": 13,
    "dark_green": 14,
    "brown": 15,
}

_NAMED_RGB = [
    0x000000, 0xFFFFFF, 0xE03030, 0x30C040, 0xE03030, 0xF0E040, 0x40E0E0, 0xD040D0,
    0xF08020, 0x404040, 0x808080, 0xC0C0C0, 0x182050, 0x601010, 0x105020, 0x705030,
]

_CUBE_LEVELS = (0x00, 0x33, 0x66, 0x99, 0xCC, 0xFF)


def colours():
    """Return the 256 palette entries as 0x00RRGGBB integers."""
    pal = list(_NAMED_RGB)
    for r in _CUBE_LEVELS:
        for g in _CUBE_LEVELS:
            for b in _CUBE_LEVELS:
                pal.append((r << 16) | (g << 8) | b)
    for i in range(24):
        level = 8 + i * 10
        pal.append((level << 16) | (level << 8) | level)
    assert len(pal) == 256
    # Map arrows. See the module docstring. Blue at 0x84 matches NAMED["blue"].
    pal[4] = 0xE03030
    pal[0x34] = 0xF0E040
    pal[0x84] = 0x3050E0
    pal[0xFF] = 0xFFFFFF
    return pal


def cube(r, g, b):
    """Palette index of cube colour (r, g, b), each component 0..5."""
    return 16 + 36 * r + 6 * g + b


def index(name):
    """Palette index of a named colour."""
    return NAMED[name]


def rgb565(r, g, b):
    """Pack an (r, g, b) colour (0..255 each) into a 16-bit RGB565 value."""
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)


def to_rgb565(indices):
    """Convert palette indices to 16-bit RGB565 pixel values."""
    pal = colours()
    out = []
    for i in indices:
        c = pal[i]
        r, g, b = (c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF
        out.append(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3))
    return out


def argb4444(r, g, b, a=255):
    """Pack an (r, g, b[, a]) colour (0..255 each) into a 16-bit ARGB4444
    value (alpha in the top nibble; opaque by default). Fully transparent
    pixels become exactly 0, the value masked copies skip."""
    if a < 8:
        return 0
    return ((a >> 4) << 12) | ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4)


def to_argb4444(indices):
    """Convert palette indices to opaque 16-bit ARGB4444 pixel values (alpha
    in the top nibble), the layout of BR_PMT_RGBA_4444 menu textures."""
    pal = colours()
    out = []
    for i in indices:
        r, g, b = _rgb(pal[i])
        out.append(0xF000 | ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4))
    return out


def _rgb(c):
    return (c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF


def nearest(r, g, b, _cache={}):
    """Index of the palette entry closest (squared RGB distance) to (r, g, b).
    Entry 0 is skipped so a shade never maps to the engine's reserved
    transparent black unless the request is black itself."""
    key = (r, g, b)
    if key not in _cache:
        pal = colours()
        best, best_d = 0, None
        for i in range(1, 256):
            pr, pg, pb = _rgb(pal[i])
            d = (pr - r) ** 2 + (pg - g) ** 2 + (pb - b) ** 2
            if best_d is None or d < best_d:
                best, best_d = i, d
        _cache[key] = best
    return _cache[key]


def shade_table(target_rgb, levels):
    """A 256 x ``levels`` shade table: row ``j`` maps each palette index to
    the nearest colour after blending it ``j / (levels - 1)`` of the way
    toward ``target_rgb``. Row-major list of indices, row 0 first."""
    pal = colours()
    tr, tg, tb = target_rgb
    out = []
    for j in range(levels):
        f = j / (levels - 1)
        for i in range(256):
            r, g, b = _rgb(pal[i])
            out.append(nearest(round(r + (tr - r) * f), round(g + (tg - g) * f), round(b + (tb - b) * f)))
        out[j * 256] = 0  # index 0 stays index 0 (transparent/black) at every level
    return out
