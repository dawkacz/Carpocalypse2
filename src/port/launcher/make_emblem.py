#!/usr/bin/env python3
"""Writes emblem.h, the skull of the project's logo (packaging/icon_source.png) as the launcher draws it. Needs Pillow.

Run it again after a change of the logo: python3 src/port/launcher/make_emblem.py
"""
import math
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw

HERE = Path(__file__).resolve().parent
LOGO = HERE.parents[2] / "packaging" / "icon_source.png"
# Without the name below the skull: the launcher has the name in chrome.
SKULL = (20, 0, 496, 406)
SIZE = (190, 162)
COLOURS = 15

logo = Image.open(LOGO).convert("RGB").crop(SKULL)
# The logo is on black, and some of it is black too. What the background cannot reach through gaps as wide as a square of the
# flags belongs to it, and an outline.
GAP, OUTLINE = 13, 4


def grow(mask, radius):
    """The mask with a round brush of this radius along it."""
    grown = mask
    for step in range(48):
        for part in (radius, radius / 2):
            angle = math.radians(step * 7.5)
            moved = ImageChops.offset(mask, round(part * math.cos(angle)), round(part * math.sin(angle)))
            grown = ImageChops.lighter(grown, moved)
    return grown


solid = Image.new("L", (logo.width + 80, logo.height + 80))
solid.paste(logo.convert("L").point(lambda light: 255 if light > 40 else 0), (40, 40))
solid = grow(solid, GAP)
ImageDraw.floodfill(solid, (0, 0), 128)
background = grow(solid.point(lambda value: 255 if value == 128 else 0), GAP - OUTLINE)
solid = ImageChops.invert(background).crop((40, 40, 40 + logo.width, 40 + logo.height))

picture = logo.resize(SIZE, Image.Resampling.LANCZOS)
# Black, and the colours that the rest needs: most of the picture is black, which would leave few for the others.
bright = [colour for colour in picture.getdata() if max(colour) > 40]
sample = Image.new("RGB", (len(bright), 1))
sample.putdata(bright)
palette = [0, 0, 0] + sample.quantize(COLOURS - 1, kmeans=4).getpalette()[: (COLOURS - 1) * 3]
colours = Image.new("P", (1, 1))
colours.putpalette(palette)
picture = picture.quantize(palette=colours, dither=Image.Dither.NONE)
solid = solid.resize(SIZE, Image.Resampling.BOX)

lines = [
    "/* The skull of the project's logo, packaging/icon_source.png. Written by make_emblem.py: do not edit. */",
    f"enum {{ EMBLEM_WIDTH = {SIZE[0]}, EMBLEM_HEIGHT = {SIZE[1]} }};",
    "",
    "/* Red, green and blue of 'a', 'b' and so on. */",
    f"static const uint8_t kEmblem_colours[{COLOURS}][3] = {{",
    *(f"    {{ {palette[i]}, {palette[i + 1]}, {palette[i + 2]} }}," for i in range(0, COLOURS * 3, 3)),
    "};",
    "",
    "/* One letter for each pixel, and a space where there is none. */",
    "static const char* const kEmblem[EMBLEM_HEIGHT] = {",
]
for y in range(SIZE[1]):
    row = (chr(ord("a") + picture.getpixel((x, y))) if solid.getpixel((x, y)) > 127 else " " for x in range(SIZE[0]))
    lines.append(f'    "{"".join(row)}",')
(HERE / "emblem.h").write_text("\n".join(lines + ["};", ""]), newline="\n")
