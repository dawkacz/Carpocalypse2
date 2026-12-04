#!/usr/bin/env python3
"""Generate a synthetic, copyright-free DATA/ tree that boots the game.

Usage::

    python3 scripts/testdata/make_boot_data.py <out-dir> [--clean]

writes ``<out-dir>/DATA/...`` (``--clean`` first deletes an existing DATA/). Run the game with ``<out-dir>`` as the working
directory (the SDL3 port resolves DATA relative to the current directory).

Everything here is written from scratch from the file *formats* the
decompiled loaders expect; no byte, string, number table or image comes from
the original game data. Values are placeholders chosen only to be valid
(sane ranges, zero counts wherever a list may be empty). The art is flat
colour blocks, gradients and a hand-drawn 5x7 font. The goal is a data set
that gets the engine to its interactive main menu for smoke testing, not a
playable game. README.md in this directory has the details.

Each ``gen_*`` function documents the loader it satisfies, so when a loader
changes the matching generator is easy to find.
"""

import argparse
import math
import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import brfile  # noqa: E402
import glyphs  # noqa: E402
import menus  # noqa: E402
import palette  # noqa: E402


class DataTree:
    """Writes files below ``<root>/DATA``, creating directories as needed."""

    def __init__(self, root):
        self.root = os.path.join(root, "DATA")

    def path(self, rel):
        return os.path.join(self.root, *rel.split("/"))

    def binary(self, rel, data):
        """Write raw bytes to ``DATA/<rel>``."""
        p = self.path(rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "wb") as f:
            f.write(data)

    def text(self, rel, lines):
        """Write a game text file.

        The game's line reader (``GetALineWithNoPossibleService``) skips lines
        that do not start with a letter, digit or one of a few symbols, so
        ``//`` lines are comments; values are split on tabs, spaces, commas and
        slashes, so a trailing ``// note`` after the values is ignored too.
        Lines are written plainly: only lines starting with ``@`` are
        decrypted. CRLF matches the original tools but either ending works.
        """
        self.binary(rel, ("\r\n".join(lines) + "\r\n").encode("ascii"))

    def mkdir(self, rel):
        os.makedirs(self.path(rel), exist_ok=True)

    def image(self, rel_dir, name, width, height, indices=None, fill="grey", argb4444=False, rgb=None):
        """Write one image in both colour depths the engine may ask for.

        LoadBunchOfPixies (loading3.c) looks for ``<dir>/PIX8/<stem>.PIX`` in
        8-bit modes and ``<dir>/PIX16/<stem>.PIX`` in 16-bit modes (the SDL3
        port runs 16-bit once the screen is up), so both are written: an
        indexed map and its 16-bit conversion through the test palette.
        The 16-bit map is RGB565, or opaque RGBA_4444 with ``argb4444`` for
        images the front end copies byte-for-byte into its RGBA_4444 menu
        textures (MenuSetCarImage, FRONTEND_CreateMenuButton in interface.c).
        ``indices`` is a row-major list of palette indices; by default the
        image is filled with colour ``fill``. Alternatively ``rgb`` is a
        row-major list of (r, g, b) tuples: the 16-bit map then keeps those
        colours (at RGB565 or ARGB4444 precision) and the 8-bit map uses the
        nearest palette entries. The pixelmap identifier is ``name`` (BrMapFind looks maps
        up by identifier).
        """
        if rgb is not None:
            indices = [palette.nearest(*c) for c in rgb]
        elif indices is None:
            indices = [palette.index(fill)] * (width * height)
        stem = name.rsplit(".", 1)[0]
        self.binary("%s/PIX8/%s.PIX" % (rel_dir, stem),
                    brfile.pixelmap_file([(name, width, height, bytes(indices))]))
        if rgb is not None and argb4444:
            deep = ([palette.argb4444(*c) for c in rgb], brfile.BR_PMT_RGBA_4444)
        elif rgb is not None:
            deep = ([palette.rgb565(*c) for c in rgb], brfile.BR_PMT_RGB_565)
        elif argb4444:
            deep = (palette.to_argb4444(indices), brfile.BR_PMT_RGBA_4444)
        else:
            deep = (palette.to_rgb565(indices), brfile.BR_PMT_RGB_565)
        self.binary("%s/PIX16/%s.PIX" % (rel_dir, stem),
                    brfile.pixelmap_file([(name, width, height) + deep]))


def v(value, comment):
    """One value line with a trailing comment for readability."""
    return "%s\t// %s" % (value, comment)


def repeat(value, n):
    return ",".join([str(value)] * n)


# Network game types: every "each network game type" line holds 8 values
# (tSlot_info.initial_network / tFloat_bunch_info.initial_network).
NET_TYPES = 8


def bunch(single3, network, comment):
    """Two lines read by LoadBunchOParameters / LoadBunchOFloatParameters:
    one value per skill level, then one per network game type."""
    return [
        v(",".join(str(x) for x in single3), comment + ", each skill level"),
        v(repeat(network, NET_TYPES), comment + ", each network game type"),
    ]


def empty_smashable_connotations(label):
    """Lines for a smashable 'connotations' block with no effects at all
    (ReadPowerupSmashable in powerups.c): zero sounds, zero shrapnel, no
    explosion, no slick, no cuboid activations, no side effects, no
    extension flags, no room turn-on, no award, no variable changes."""
    return [
        "// " + label,
        v(0, "number of sounds"),
        v(0, "number of shrapnel types"),
        v(0, "number of explosion groups"),
        v("none", "slick material"),
        v(0, "number of non-car cuboids activated"),
        v(0, "number of side effects"),
        v(0, "extension flags"),
        v(0, "room turn-on code"),
        v("none", "award repeatability"),
        v(0, "number of variable changes"),
    ]


def gen_general(t):
    """DATA/GENERAL.TXT: LoadGeneralParameters (loading2.c) reads everything
    up to the mine mass; the file stays open until FinishLoadGeneralParameters
    (loading.c) reads the wasted-explosion info (ReadExplosionInfo,
    explosions.c) and the two powerup smashables (ReadPowerupSmashables)."""
    lines = [
        "// Synthetic general settings for engine smoke tests.",
        v(1, "disable TIFF conversion: load .PIX files directly"),
        v("0.1,0.05", "camera hither, cockpit hither"),
        v(150, "yon"),
        v(70, "camera angle"),
        v(10, "headup background brightness"),
        v(99, "initial rank"),
        v("100,200,300", "credits per rank, each skill level"),
        "",
        "START OF CRUSH SETTINGS",
        v(4, "crush settings version"),
        v(1.0, "distortion factor"),
        v(1.0, "min crush force"),
        v(10.0, "max crush force"),
        v(0.01, "force to movement factor"),
        v(0.01, "max crush distance squared"),
        v(1.0, "min split force XZ per tonne"),
        v(1.0, "min split force Y per tonne"),
        v(10, "min split damage"),
        v(20, "max split damage"),
        v(0.5, "chance of inverse buckle"),
        v(1.0, "flap inertia fudge"),
        v(-1.0, "flap gravity"),
        v(1.0, "torque to snap per tonne"),
        v(1000, "max detach time ms"),
        v(1.0, "normal force to detach"),
        v(1.0, "min bend force"),
        v(0.5, "chance of bending"),
        v(10.0, "min bend angle"),
        v(5, "min bend damage"),
        v(10, "max bend damage"),
        "END OF CRUSH SETTINGS",
        "",
        v("1,1,1", "time per ped kill"),
        v("1,1,1", "seconds per unit car damage"),
        v("1,1,1", "credits per unit car damage"),
        v("10,10,10", "time for wasting a car"),
        v("100,100,100", "credits for wasting a car"),
        v("5,5,5", "time for rolling a car"),
        v("50,50,50", "credits for rolling a car"),
        v("10,10,10", "credits per checkpoint"),
        v("10,10,10", "jump start fine"),
        v("1,1,1", "credits per second of time bonus"),
        v("10,10,10", "cunning stunt bonus"),
        v("TESTCAR.TXT", "default car"),
        v("TESTCAR.TXT", "basic car"),
        v(10, "min secs before opponent repair"),
        v(20, "max secs before opponent repair"),
        "// default underwater special volume",
        v(1.0, "gravity multiplier"),
        v(1.0, "viscosity multiplier"),
        v(0, "car damage per ms"),
        v(0, "ped damage per ms"),
        v(0, "camera effect index"),
        v(0, "sky colour"),
        v("none", "windscreen material"),
        v(0, "entry noise"),
        v(0, "exit noise"),
        v(0, "engine noise index"),
        v(0, "material index"),
    ]
    for name in ("initial armour", "initial power", "initial offensive",
                 "initial potential armour", "initial potential power", "initial potential offensive",
                 "max armour", "max power", "max offensive",
                 "APO cost", "trade-in APO value", "APO substitution value",
                 "APO potential substitution value"):
        lines += bunch((1, 1, 1), 1, name)
    lines += [
        v(1.0, "armour starting value"),
        v(1.0, "power starting value"),
        v(1.0, "offensive starting value"),
        v(1.1, "armour per-level multiplier"),
        v(1.1, "power per-level multiplier"),
        v(1.1, "offensive per-level multiplier"),
        v(0, "net powerup replacing the time powerup"),
        v("1000,1000,1000", "starting money, each skill level"),
        v(repeat(1000, NET_TYPES), "starting money, each network game type"),
    ]
    for name in ("repair cost", "recovery cost", "car softness", "car-to-car damage multiplier"):
        lines += bunch((1.0, 1.0, 1.0), 1.0, name)
    lines += [
        v(repeat(10, NET_TYPES), "score targets, each network game type"),
        v(10, "pickup respawn min time"),
        v(10, "pickup respawn max extra time"),
        v(0, "demo race rank equivalent"),
        v(0, "number of demo opponents"),
        v(1.0, "default gravity multiplier"),
        v(0, "flic sound delay: pre-smack"),
        v(0, "flic sound delay: post-smack"),
        v(0, "flic sound delay: not in demo"),
        v(0, "flic sound delay: post-demo"),
        v(0, "credit auto-increase time, single player"),
        v(repeat(0, NET_TYPES), "credit auto-increase time, each network game type"),
        v(2, "mutant tail: links including ball"),
        v(1.0, "mutant tail: link mass"),
        v(1.0, "mutant tail: ball mass"),
        v(1.0, "mine mass"),
        "// wasted explosion (ReadExplosionInfo)",
        v(0, "percentage chance of car exploding"),
        v(0, "sound id"),
        v("EXPLODE.PIX", "pixelmap directory (COMMON/EXPLODE)"),
        v(0, "number of explosion groups"),
    ]
    lines += empty_smashable_connotations("powerup pickup smashable")
    lines += empty_smashable_connotations("powerup respawn smashable")
    t.text("GENERAL.TXT", lines)
    t.mkdir("COMMON/EXPLODE")


def gen_prog_act(t):
    """DATA/ACTORS/PROG.ACT: the engine's plain-text switch.

    OldDRfopen (loading1.c) refuses to open most .TXT files unless their first
    character is '@' (an encrypted file). LoadGeneralParameters (loading2.c)
    clears that requirement (gDecode_thing = 0) when the first line of
    PROG.ACT equals gDecode_string. Writing that line lets every generated
    text file stay human-readable instead of encrypting it.
    """
    t.text("ACTORS/PROG.ACT", ["i am fiddling"])


def gen_keymaps(t):
    """DATA/KEYMAP_0.TXT .. KEYMAP_3.TXT: LoadKeyMapping (interface.c) reads
    77 integers with fscanf, one per control slot (gKey_mapping).

    Values are the engine's own key codes (indices into the platform's
    gScan_code table, sdl3_input.c), not SDL scancodes. Each slot gets a
    distinct ordinary key (digits, letters, punctuation, keypad, function
    keys: codes 23..118), so no two controls collide; the assignment is
    arbitrary because boot-to-menu never drives a car.
    """
    codes = [c for c in range(23, 119) if c not in (74, 75, 92, 117)]  # skip unmapped codes and ESC
    mapping = codes[:77]
    for i in range(4):
        t.text("KEYMAP_%d.TXT" % i, [str(c) for c in mapping])


def gen_misc_strings(t):
    """DATA/TEXT.TXT: LoadMiscStrings (loading2.c) reads up to 300 lines into
    gMisc_strings. Placeholders carry their index so a screenshot shows which
    string the engine picked. Index 294 is the thousands delimiter code
    ('C' = comma); 140..168 name the rebindable controls. No format
    specifiers, so every sprintf use stays safe."""
    lines = ["TEXT %d" % i for i in range(300)]
    lines[294] = "C"
    # Lines 140..168 name the 29 controls the Controls menu lists
    # (RefreshScrollSet reads GetMiscString(140 + row)).
    for n in range(menus.CONTROL_NAMES_COUNT):
        lines[menus.CONTROL_NAMES_FIRST + n] = "CONTROL %d" % (n + 1)
    t.text("TEXT.TXT", lines)


# Data directories per graphics mode (gGraf_specs in grafdata.c).
GRAF_DIRS = ("32X20X8", "64X48X8")


def gen_fonts(t):
    """DATA/<mode>/FONTS/{BIGFONT,FONT7,HEADUP}.FNT: BRender bitmap fonts
    loaded by LoadBRFont (font.c) during InitialiseApplication. All three
    use the 5x7 test glyphs (glyphs.py)."""
    font = brfile.font_file(glyphs.GLYPH_W, glyphs.GLYPH_H, glyphs.glyph_table())
    for d in GRAF_DIRS:
        for name in ("BIGFONT.FNT", "FONT7.FNT", "HEADUP.FNT"):
            t.binary("%s/FONTS/%s" % (d, name), font)


# Poly (textured-quad) fonts created by InitPolyFonts / the interface font
# loader (font.c): directory name -> glyph cell size in pixels. Several
# engine font slots share one directory and differ only in FontCol.TXT tint.
POLY_FONTS = {
    "TINYFONT": 8, "BIGYELLOWTIMER": 32, "MEDIUM_HEADUP": 16, "BIG_ITALIC": 32,
    "NETPOSFONT": 16, "HAND15": 16, "HAND15U": 16, "HAND10": 16, "HAND10U": 16,
    "HAND15lo": 16, "SERP15": 16, "SERP30": 32, "SERP30U": 32, "SERP38": 64,
    "SERP38U": 64,
}
POLY_FONT_FIRST = 32  # ASCII offset: space
POLY_FONT_LAST = 90   # 'Z'; CharacterWidth folds lower case onto upper case
POLY_FONT_SLOTS = 27  # entries in gPoly_font_border_colours
# Glyph scale per poly font directory where it differs from "as large as
# fits the cell": the 15pt and 10pt menu fonts draw their 5x7 glyphs at 2x
# (14 px tall, cell 16) so menu text is readable at 640x480. 10pt labels are
# told apart from items by colour (POLY_FONT_COLOURS) rather than size.
POLY_FONT_SCALES = {"HAND15": 2, "HAND15U": 2, "HAND15lo": 2, "SERP15": 2, "HAND10": 2, "HAND10U": 2}


def poly_font_scale(name, size):
    """Integer glyph scale for poly font directory ``name`` with ``size`` px
    cells: POLY_FONT_SCALES, else the largest that leaves a one-pixel margin
    for the drop shadow."""
    return POLY_FONT_SCALES.get(name, max(1, (size - 1) // (glyphs.GLYPH_H + 1)))


def font_tint(rgb):
    """FontCol.TXT value (\"r,g,b\") that makes text show as ``rgb`` on screen.

    The engine applies a slot's colour twice: CreatePolyFont (font.c)
    multiplies the glyph texels by it, and the renderer multiplies by it
    again through the text quads' vertex colours. The screen therefore shows
    tint * tint / 255 per channel, so the stored tint is sqrt(c * 255)."""
    return ",".join(str(min(255, int(round(math.sqrt(c * 255))))) for c in rgb)


# On-screen text colours, as (top, bottom) of each glyph: FontCol's top
# corners tint the top of the cell and its bottom corners the bottom, giving
# letters a slight vertical gradient. Chosen for contrast on the dark
# backdrop: off-white for items, amber for the highlighted item, orange for
# headings and a cool blue-grey for static labels.
_TEXT = ((232, 238, 246), (184, 194, 210))
_HILITE = ((255, 222, 96), (246, 156, 40))
_HEADING = ((255, 168, 88), (232, 104, 56))
_LABEL = ((160, 204, 232), (118, 158, 192))


def _flat(r, g, b):
    return ((r, g, b), (r, g, b))


# Colour per tPolyfont slot (kPolyfont_* in carpocalypse2_types.h). The
# engine's slot names say green/red; the menus only need unlit/lit pairs and
# headings to look distinct, so this data uses its own scheme. In-game slots
# keep the colour their name gives.
POLY_FONT_COLOURS = [
    _TEXT, _HILITE, _HEADING, _HILITE,                  # 0-3 hand 15pt
    _HEADING, _HEADING, _TEXT, _HILITE,                 # 4-7 serp 15/30pt
    _TEXT, _HILITE, _LABEL, _HILITE,                    # 8-11 serp 38pt, hand 10pt
    _flat(255, 224, 64), _flat(96, 160, 255), _flat(255, 80, 80), _flat(96, 224, 96),   # 12-15 tiny
    _flat(255, 224, 64),                                # 16 big timer
    _flat(255, 80, 80), _flat(96, 160, 255), _flat(255, 160, 32), _flat(96, 224, 96),   # 17-20 medium
    _flat(255, 224, 64), _flat(96, 224, 96), _flat(96, 160, 255), _flat(255, 80, 80),   # 21-24 italic
    _flat(255, 255, 255), _flat(255, 255, 255),         # 25 netpos, 26 highlighter
]


# Drop-shadow texel: opaque black. CreatePolyFont's tint multiplies it, so it
# stays black in every font colour.
SHADOW_TEXEL = 0xF000


def poly_glyph_pixels(rows, size, scale):
    """Render 5x7 glyph ``rows`` at integer ``scale`` into a ``size`` x
    ``size`` RGBA_4444 cell: opaque white ink (0xFFFF, tinted at load by the
    slot's FontCol colours), a one-pixel black drop shadow below and to the
    right of the ink (so text stays readable on any backdrop), 0 (fully
    transparent) elsewhere. The glyph sits on the top-left corner, as
    FindCharacterWidth measures width from the left edge; the shadow column
    counts towards the width."""
    px = [0] * (size * size)
    for gy, row in enumerate(rows):
        for gx, cell in enumerate(row):
            if cell != "#":
                continue
            for dy in range(scale):
                for dx in range(scale):
                    x, y = gx * scale + dx, gy * scale + dy
                    if x < size and y < size:
                        px[y * size + x] = 0xFFFF
    for y in range(size - 1, 0, -1):
        for x in range(size - 1, 0, -1):
            if px[y * size + x] == 0 and px[(y - 1) * size + x - 1] == 0xFFFF:
                px[y * size + x] = SHADOW_TEXEL
    return px


def gen_poly_fonts(t):
    """Poly fonts: <mode>/FONTS/<NAME>/ with FONT.TXT (character count,
    inter-character spacing, ASCII offset, height, blank width), BLANK.P16
    (sets the texture-page pixel type) and one <ascii>.P16 per glyph,
    each identified by its ASCII code, as CreatePolyFont (font.c) loads them
    through DRLdImg when no PIXIES.P16 bundle is present.

    DATA/FontCol.TXT gives four corner colours (TL, TR, BL, BR) for each of
    the 27 poly font slots (InitPolyFonts), from POLY_FONT_COLOURS via
    font_tint."""
    table = glyphs.glyph_table()
    count = POLY_FONT_LAST - POLY_FONT_FIRST + 1
    for name, size in POLY_FONTS.items():
        scale = poly_font_scale(name, size)
        info = [
            v(count, "number of characters"),
            v(max(1, scale), "inter-character spacing"),
            v(POLY_FONT_FIRST, "ASCII offset"),
            # The height is also the line step of wrapped and multi-line
            # text (PolyFontHeight), so it includes 2 glyph rows of leading.
            v((glyphs.GLYPH_H + 2) * scale, "character height (line step)"),
            v(glyphs.GLYPH_W * scale, "blank width (space advance)"),
        ]
        blank = brfile.pixelmap_file([("BLANK", size, size, [0] * (size * size), brfile.BR_PMT_RGBA_4444)])
        for d in GRAF_DIRS:
            base = "%s/FONTS/%s" % (d, name)
            t.text(base + "/FONT.TXT", info)
            t.binary(base + "/BLANK.P16", blank)
            for ascii_code in range(POLY_FONT_FIRST, POLY_FONT_LAST + 1):
                rows = table.get(ascii_code)
                # No glyph for space: an empty glyph would measure 1 px wide
                # (FindCharacterWidth), so words would run together. Without
                # one, the text code advances by the blank width instead.
                if rows is None or ascii_code == ord(" "):
                    continue
                t.binary("%s/%d.P16" % (base, ascii_code), brfile.pixelmap_file([
                    (str(ascii_code), size, size, poly_glyph_pixels(rows, size, scale), brfile.BR_PMT_RGBA_4444)]))
    lines = ["// Poly font corner colours: TL, TR, BL, BR per font slot (R,G,B 0..255)"]
    assert len(POLY_FONT_COLOURS) == POLY_FONT_SLOTS
    for i, (top, bottom) in enumerate(POLY_FONT_COLOURS):
        for corner, rgb in (("TL", top), ("TR", top), ("BL", bottom), ("BR", bottom)):
            lines.append(v(font_tint(rgb), "slot %d corner %s" % (i, corner)))
    t.text("FontCol.TXT", lines)


def gen_registry(t):
    """DATA/REG/...: LoadInRegistees -> LoadInRegisteeDir (loading2.c) loads
    every file in REG/PALETTES and REG/SHADETAB into the BRender table
    registry, then InitializePalettes requires the tables named
    DRRENDER.PAL (3D/2D render palette) and DRACEFLC.PAL (FLIC palette).
    Palettes are 1x256 BR_PMT_RGBX_888 pixelmaps; BrTableFind looks them up
    by identifier, not file name."""
    pal = palette.colours()
    for name in ("DRRENDER.PAL", "DRACEFLC.PAL"):
        t.binary("REG/PALETTES/" + name,
                 brfile.pixelmap_file([(name, 1, 256, pal, brfile.BR_PMT_RGBX_888)]))
    # IDENTITY.TAB (looked up by InitOilSpills, oil.c): a one-row shade table
    # that maps every index to itself.
    t.binary("REG/SHADETAB/IDENTITY.TAB",
             brfile.pixelmap_file([("IDENTITY.TAB", 256, 1, bytes(range(256)))]))


def gen_status_messages(t):
    """DATA/STATUS.TXT: ReadMoodMessages (graphics3.c) reads, for each of
    the 9 opponent moods, a message count followed by that many lines."""
    lines = []
    for mood in range(9):
        lines += [v(1, "mood %d: number of messages" % mood), "MOOD %d" % mood]
    t.text("STATUS.TXT", lines)


# Stand-alone images loaded by name through LoadPixelmap (loading3.c), which
# searches DATA/<graphics mode>/PIXELMAP. (name, width, height, colour);
# sizes only need to be plausible for how each image is used.
MISC_PIXELMAPS = [
    ("SMOKE.PIX", 32, 32, "light_grey"),     # InitSmokeStuff (spark.c): smoke billboard texture
    ("CPNUMB.PIX", 8, 80, "yellow"),         # InitMap (graphics3.c): checkpoint digits
    ("SMASHY.PIX", 16, 16, "orange"),        # InitMap: smash blip
    ("ALTMETER.PIX", 16, 64, "green"),       # InitMap: altitude meter
    ("CARICONS.PIX", 64, 64, "blue"),        # InitMap: map car icons
    ("REPULSE.PIX", 32, 32, "cyan"),         # InitPowerups (powerups.c): repulse beam texture
    ("OIL.PIX", 32, 32, "dark_grey"),        # InitOilSpills (oil.c)
    ("OILSMEAR.PIX", 16, 16, "black"),       # InitSkids (skidmark.c): tyre smear textures
    ("GIBSMEAR.PIX", 16, 16, "dark_red"),
    ("ROBSMEAR.PIX", 16, 16, "dark_green"),
    # InitHeadups (displays.c): rev counter frames, bars, timers and icons.
] + [("rev%d.tif" % i, 64, 32, "red") for i in range(1, 14)] + [
    ("powerbar.tif", 64, 8, "green"),
    ("icontest.tif", 16, 16, "white"),
    ("hudcurve1.tif", 32, 32, "dark_blue"),
    ("hudcurve2.tif", 32, 32, "dark_blue"),
    ("hudcurve3.tif", 32, 32, "dark_blue"),
    ("greytop5.tif", 64, 16, "grey"),
    ("timerlhs.tif", 32, 32, "dark_blue"),
    ("timerrhs.tif", 32, 32, "dark_blue"),
    ("iconarmour.tif", 16, 16, "cyan"),
    ("iconpower.tif", 16, 16, "yellow"),
    ("iconoffense.tif", 16, 16, "red"),
    ("greybloc1.tif", 8, 8, "grey"),
    ("litbloc1.tif", 8, 8, "white"),
    ("grnblock1.tif", 8, 8, "green"),
]


def gen_misc_pixelmaps(t):
    """Images the engine loads by name at start-up (see MISC_PIXELMAPS)."""
    for d in GRAF_DIRS:
        for name, w, h, colour in MISC_PIXELMAPS:
            t.image(d + "/PIXELMAP", name, w, h, fill=colour)


def gen_interface_models(t):
    """DATA/INTRFACE/BOTHUP.DAT: the head-up backdrop quad loaded with
    BrModelLoad in Init2DStuff (init.c); the engine rewrites its UVs and
    positions, it only needs four vertices and two faces."""
    t.binary("INTRFACE/BOTHUP.DAT", brfile.quad_model("BOTHUP"))


def gen_scrollers(t):
    """DATA/SCROLLERS.TXT: InitHeadups (displays.c) reads a count of
    head-up scrolling messages, then 'font1 font2 text' per line, with '_'
    standing for a space in the text."""
    t.text("SCROLLERS.TXT", [v(1, "number of head-up scrolling messages"), "0 0 TEST_MESSAGE"])


def gen_powerups(t):
    """Powerup definitions and their images.

    LoadPowerups (powerups.c) first loads every image in
    DATA/<mode>/POWERUPS and looks up the three 'fizzle' animations by name
    (CIRCLES, SQUARES, DIAMONDS; four frames stacked vertically), then
    parses DATA/POWERUP.TXT: a powerup count and one record each, the
    respawn specs (the first is used for races) and the network
    auto-goodies. One inert powerup (no action, no params) is enough."""
    for d in GRAF_DIRS:
        for name, colour in (("CIRCLES", "yellow"), ("SQUARES", "cyan"), ("DIAMONDS", "magenta")):
            t.image(d + "/POWERUPS", name + ".PIX", 16, 64, fill=colour)
        t.image(d + "/POWERUPS", "TESTICON.PIX", 16, 16, fill="green")
    t.text("POWERUP.TXT", [
        v(1, "number of powerups"),
        "// powerup 0",
        "Test powerup",
        v("TESTICON", "icon pixelmap"),
        v(0, "fizzle type"),
        v(-1, "time limit: instantaneous"),
        v(0, "initial value: not key operable"),
        v(-1, "action index: none"),
        v(0, "number of float params"),
        v(0, "number of integer params"),
        v(0, "group inclusion"),
        v(-1, "pratcam sequence"),
        v(0, "network flags"),
        v(1, "number of respawn specs"),
        v(1, "respawn spec 0: number of index groups"),
        v(0, "powerup index"),
        v("30,60", "min,max seconds between network auto-goodies"),
        v(0, "number of network auto-goodies"),
    ])


def gen_powerup_models(t):
    """Models for physical powerups, loaded by InitPowerups (powerups.c).

    DATA/TAIL (mutant tail): everything in the directory is loaded, then the
    models identified TAILLINK (a link, a physics box) and TAILBALL (the end
    ball, a sphere) are required; joint offsets come from their Z bounds.
    DATA/MINE: InitMineShit needs a model identified SHITMINE.ACT (sic: the
    identifier, not the file name), used as a physics sphere. All three are
    small boxes."""
    t.binary("TAIL/TAILLINK.DAT", brfile.box_model("TAILLINK", (-0.05, -0.05, -0.1), (0.05, 0.05, 0.1)))
    t.binary("TAIL/TAILBALL.DAT", brfile.box_model("TAILBALL", (-0.1, -0.1, -0.1), (0.1, 0.1, 0.1)))
    t.binary("MINE/MINE.DAT", brfile.box_model("SHITMINE.ACT", (-0.1, -0.05, -0.1), (0.1, 0.05, 0.1)))


# Synthetic opponents: (display name, abbreviation, car name, car file).
OPPONENTS = [
    ("Test Driver One", "ONE", "Test Box One", "TESTCAR.TXT"),
    ("Test Driver Two", "TWO", "Test Box Two", "TESTCAR.TXT"),
    ("Test Driver Three", "THREE", "Test Box Three", "TESTCAR.TXT"),
]


def gen_opponents(t):
    """DATA/OPPONENT.TXT: LoadOpponents (loading2.c) reads a count, then per
    opponent: name, abbreviation, car name, strength 1-5, price, network
    availability (never/human/stiff/always), car file name and four
    description lines; the list must be closed by END."""
    lines = [v(len(OPPONENTS), "number of opponents")]
    for i, (name, abbrev, car, car_file) in enumerate(OPPONENTS):
        lines += [
            "// opponent %d" % i,
            name,
            abbrev,
            car,
            v(1 + i % 5, "strength rating"),
            v(1000 * (i + 1), "price"),
            v("always", "network availability"),
            v(car_file, "car file"),
            "Top speed: test",
            "Weight: test",
            "Acceleration: test",
            "A synthetic opponent for engine tests.",
        ]
    lines.append("END")
    t.text("OPPONENT.TXT", lines)


# Synthetic races: (name, race file, interface name, is boundary/mission).
# One race group: the front end (MainMenuInfunc) always lists four slots per
# group (race_index = 4 * group), three races then the boundary mission, so a
# shorter list would show LoadRaces' "END" terminator as a race name.
RACES = [
    ("Test Race One", "TESTTRK.TXT", "TESTTRK", 0),
    ("Test Race Two", "TESTTRK.TXT", "TESTTRK", 0),
    ("Test Race Three", "TESTTRK.TXT", "TESTTRK", 0),
    ("Test Mission", "TESTTRK.TXT", "TESTTRK", 1),
]


def gen_races(t):
    """DATA/RACES.TXT, NETRACES.TXT and PEDRACES.TXT: LoadRaces (loading2.c)
    picks one by race type through gRaces_file_names (loading.c): RACES.TXT
    for the career, NETRACES.TXT for most network game types (the network
    menu loads it as soon as it opens) and PEDRACES.TXT for the pedestrian
    one. All three get the same synthetic list. Each file has global opponent-count/nastiness ranges, then race records until
    END. A 'boundary' race closes a race group (the group's mission), so the
    last race is one. More than one race avoids the (count - 1) divisions the
    loader makes when interpolating per-race defaults."""
    lines = [
        v(0, "unused"),
        v(2, "opponent count, first race"),
        v(3, "opponent count, last race"),
        v("1,1", "opponent strength offset range"),
        v("3,3", "opponent strength span range"),
        v(0.5, "nastiness, first race"),
        v(1.0, "nastiness, last race"),
    ]
    for name, race_file, interface, boundary in RACES:
        lines += [
            name,
            v(race_file, "race file"),
            v(interface, "interface name"),
            v(2, "number of opponents"),
            v(0, "number of explicit opponents"),
            v(0.5, "opponent nastiness"),
            v(-1, "powerup exclusions (none; list ends with a negative)"),
            v(0, "no time awards"),
            v(boundary, "is boundary (mission) race"),
            v(0, "race type: classic (laps, peds or wasting)"),
            v("120,120,120", "initial timer, each skill level"),
            v(1, "number of laps"),
            v("100,100,100", "completion bonus"),
            v("100,100,100", "completion bonus, all peds"),
            v("100,100,100", "completion bonus, all opponents"),
            "A synthetic race for engine tests.",
            v(0, "expansion pack race"),
        ]
    lines.append("END")
    for name in ("RACES.TXT", "NETRACES.TXT", "PEDRACES.TXT"):
        t.text(name, lines)


def gen_drones(t):
    """DATA/DRONES/DRONE.TXT: LoadPanGameDroneInfo (loading.c) wants
    'VERSION 1' and then drone directory names until 'END OF DRONES'.
    No drones (ambient traffic) are defined."""
    t.text("DRONES/DRONE.TXT", ["VERSION 1", "END OF DRONES"])


# Depth-effect shade tables (LoadDepthTable, depth.c): file name and the
# colour distance fades toward. 16 levels; the engine derives its shift from
# log2(height).
DEPTH_TABLES = [
    ("DEPTHCUE.TAB", (0, 0, 0)),
    ("FOG.TAB", (192, 192, 192)),
    ("ACIDFOG.TAB", (64, 192, 64)),
    ("BLUEGIT.TAB", (32, 64, 160)),
]


def gen_shade_tables(t):
    """DATA/SHADETAB/*.TAB: 8-bit 256 x 16 pixelmaps loaded with
    DRPixelmapLoad by InitDepthEffects (depth.c)."""
    for name, target in DEPTH_TABLES:
        table = palette.shade_table(target, 16)
        t.binary("SHADETAB/" + name, brfile.pixelmap_file([(name, 256, 16, bytes(table))]))


def gen_materials(t):
    """DATA/MATERIAL/*.MAT loaded by name with LoadMaterial (loading3.c).
    InitSkids (skidmark.c) needs one smear material per tyre-mark kind; each
    uses the same-named texture from MISC_PIXELMAPS."""
    for stem in ("OILSMEAR", "GIBSMEAR", "ROBSMEAR"):
        t.binary("MATERIAL/%s.MAT" % stem, brfile.material_file([
            dict(name=stem + ".MAT", colour_map=stem + ".PIX")]))


def gen_peds(t):
    """DATA/PEDS, read by InitPolyPedSystem and ReadPedGiblets (pedestrn.c).

    SETTINGS.TXT holds general pedestrian tuning, giblet specs, blood-cloud
    and napalm explosions (all with 0 groups), one movement profile, one empty
    ped group and no animals. No giblet sizes are defined, but the spurting
    stump model is mandatory: it is looked up with BrModelFind after
    PEDS/GIBLETS is bulk loaded, and its first face's material is written to,
    so the model must carry a material (GIBLET). GIBSLICK (texture) and
    PEDSMEAR (material) are looked up by identifier too, so they live in the
    same directory, as does the burning-ped texture Ex00006."""
    t.binary("PEDS/GIBLETS/GIBLET.MAT", brfile.material_file([dict(name="GIBLET", colour=0xA02020)]))
    t.binary("PEDS/GIBLETS/PEDSMEAR.MAT", brfile.material_file([dict(name="PEDSMEAR", colour_map="GIBSLICK")]))
    t.binary("PEDS/GIBLETS/GIBLET.DAT",
             brfile.box_model("GIBLET", (-0.02, -0.02, -0.02), (0.02, 0.02, 0.02), material="GIBLET"))
    t.image("PEDS/GIBLETS", "GIBSLICK", 16, 16, fill="dark_red")
    # InitNapalmNolts: every burning-ped billboard uses the map "Ex00006"
    # (gBurning_ped_map_names), found with BrMapFind.
    t.image("PEDS/GIBLETS", "Ex00006", 16, 16, fill="orange")
    t.text("PEDS/SETTINGS.TXT", [
        "// Synthetic pedestrian settings (copyright-free test data)",
        v("50", "max process distance"),
        v("20", "min popup distance"),
        v("45", "max walkable slope (degrees)"),
        v("0.5", "ideal reach to obstacles"),
        v("2", "obstacle avoidance distance"),
        v("1", "buoyancy factor"),
        v("10,20,30", "points per ped per level"),
        v("1,2,3", "time per ped per level"),
        v("50", "HP damage per severing"),
        v("10", "severing chance %"),
        v("1", "max survivable impact force"),
        v("10", "HP damage per unit force"),
        "// giblets",
        v("0", "min index usable for scrapes"),
        v("sphereclumped", "initial position type"),
        v("0.1", "sphere radius"),
        v("impact", "sphere centre"),
        v("0,1", "min,max speed towards car"),
        v("0", "impactee velocity factor"),
        v("1", "random velocity max"),
        v("1", "random up velocity max"),
        v("0", "random normal velocity max"),
        v("1", "random spin rate max"),
        v("0.5,1", "min,max lifetime (s)"),
        v("0", "number of giblet sizes"),
        v("0", "small blood cloud: explosion groups"),
        v("0", "medium blood cloud: explosion groups"),
        v("0", "large blood cloud: explosion groups"),
        v("none", "gib slick"),
        v("1", "spurty lumps at a time"),
        v("100", "spurting period (ms)"),
        v("5", "parts per dismembered member"),
        v("sphereclumped", "spurt initial position type"),
        v("0.1", "sphere radius"),
        v("impact", "sphere centre"),
        v("0,1", "min,max speed towards car"),
        v("0", "impactee velocity factor"),
        v("1", "random velocity max"),
        v("1", "random up velocity max"),
        v("0", "random normal velocity max"),
        v("1", "random spin rate max"),
        v("0.5,1", "min,max lifetime (s)"),
        v("1", "spurt model scale"),
        v("2", "spurt model palette index"),
        v("160,32,32", "spurt model colour"),
        v("GIBLET", "spurt model"),
        v("0", "napalmed ped: explosion groups"),
        "// movement",
        v("1", "number of movements"),
        v("1", "min time between random turns (s)"),
        v("3", "max time between random turns (s)"),
        v("30", "max random turn angle (degrees)"),
        v("1", "min walk speed multiplier"),
        v("1", "max walk speed multiplier"),
        "// groups",
        v("1", "number of ped groups"),
        v("0", "group 0: ped types"),
        v("0", "number of animals"),
    ])


def gen_interface_strings(t):
    """DATA/INTRFACE/interface.txt, read by IString_Load (istring.c) with
    PFfopen (no '@' encryption check). Up to 300 lines, one menu/interface
    string each, addressed by line index. Lines the menus use get a label
    naming what the item does (menus.MENU_STRINGS); every other line names
    its own index, so a screenshot shows which slot a widget reads."""
    t.text("INTRFACE/interface.txt",
           [menus.MENU_STRINGS.get(i, "STR%d" % i) for i in range(300)])


# Backdrop panel models per morph set; index 0 means "no panel", so slot 0
# is never drawn but is still loaded (gFrontend_[ABC]_models).
MENU_MODEL_SETS = (("A", 13), ("B", 11), ("C", 6))
# Model-space x of the panels' left edge. LoadMenuModels (interface.c) puts
# the panel actors (gFrontend_backdrop_actors) at x = 300 + 1.25 * model x
# behind the menu, and FRONTEND_Setup2D gives them a black material that
# relies on blending to be translucent. The
# software renderer draws them opaque, which covers the dark item plates
# and slider tracks, so this data places them past the right edge of the
# 640-px screen (300 + 1.25 * 400 = 800) instead.
MENU_PANEL_X = 400.0


# Backdrop colours: a dark slate gradient (top, bottom), a faint 32-px grid
# and the caption. Dark and low in saturation so every font colour stands
# out against it.
BACKDROP_TOP = (10, 14, 24)
BACKDROP_BOTTOM = (30, 38, 58)
BACKDROP_GRID = (8, 10, 14)   # added to the gradient on grid lines
BACKDROP_CAPTION = (104, 116, 136)
# 4x4 ordered-dither thresholds (0..15): break up RGB565 banding in the
# gradient.
_BAYER4 = (0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5)


def backdrop_pixels(width, height):
    """RGB colours (row-major (r, g, b) tuples) for the menu backdrop: a
    vertical BACKDROP_TOP -> BACKDROP_BOTTOM gradient, ordered-dithered to
    RGB565 steps, with a faint grid every 32 px and "CARPOCALYPSE2 TEST DATA"
    in 5x7 glyphs centred along the bottom edge, below the menus' bottom row
    of buttons (y 424-456)."""
    px = []
    for y in range(height):
        f = y / (height - 1)
        base = [a + (b - a) * f for a, b in zip(BACKDROP_TOP, BACKDROP_BOTTOM)]
        for x in range(width):
            line = x % 32 == 0 or y % 32 == 0
            # Dither by up to one RGB565 step (8 levels in red/blue, 4 in green).
            d = (_BAYER4[(y % 4) * 4 + x % 4] + 0.5) / 16.0
            c = [base[k] + (BACKDROP_GRID[k] if line else 0) for k in range(3)]
            px.append((min(255, int(c[0] + 8 * d)), min(255, int(c[1] + 4 * d)), min(255, int(c[2] + 8 * d))))
    table = glyphs.glyph_table()
    caption = "CARPOCALYPSE2 TEST DATA"
    scale = 1
    x0 = (width - len(caption) * (glyphs.GLYPH_W + 1) * scale) // 2
    y0 = height - 4 - glyphs.GLYPH_H * scale
    for n, ch in enumerate(caption):
        rows = table.get(ord(ch), table[ord(" ")])
        for gy, row in enumerate(rows):
            for gx, cell in enumerate(row):
                if cell == "#":
                    for dy in range(scale):
                        for dx in range(scale):
                            x = x0 + n * (glyphs.GLYPH_W + 1) * scale + gx * scale + dx
                            px[(y0 + gy * scale + dy) * width + x] = BACKDROP_CAPTION
    return px


def gen_frontend(t):
    """Front-end data read by FRONTEND_Setup and FRONTEND_CreateMenu
    (interface.c):

    * PIXELMAP/64by64.tif: placeholder for the car/driver picture slots 1-7
      (placeholder_pixels).
    * INTRFACE/MENUIMAGES.TXT: extra button images (none).
    * INTRFACE/MENUMODELS.TXT + <set><n>.DAT: the backdrop panels the menus
      morph between (Morph_Initialise, vertex by vertex, so all share one
      topology: a quad). They are kept off screen (MENU_PANEL_X).
    * INTRFACE/BACKDROP/TESTBACK/: the full-screen 640x480 backdrop.
    * INTRFACE/<name>.TXT: one layout per menu (menus.py)."""
    for d in GRAF_DIRS:
        t.image("%s/PIXELMAP" % d, "64by64.tif", 64, 64, rgb=placeholder_pixels(), argb4444=True)
    t.text("INTRFACE/MENUIMAGES.TXT", [v(0, "number of images")])
    lines = []
    for set_name, count in MENU_MODEL_SETS:
        lines.append(v(count, "number of %s models" % set_name))
        for n in range(count):
            model = "%s%02d" % (set_name, n)
            # Kept out of view (see MENU_PANEL_X). Real quads, not zero-area
            # ones, so the renderer never sees a degenerate face; heights
            # differ per index only so morphs still have something to move.
            x0, x1, half_h = MENU_PANEL_X, MENU_PANEL_X + 16.0, 120.0 + 8 * n
            verts = [(x0, -half_h, 0.0), (x0, half_h, 0.0), (x1, half_h, 0.0), (x1, -half_h, 0.0)]
            t.binary("INTRFACE/%s.DAT" % model, brfile.model_file([
                dict(name=model, vertices=verts, faces=[(0, 1, 2), (0, 2, 3)])]))
            lines.append(model)
    t.text("INTRFACE/MENUMODELS.TXT", lines)
    stem = menus.BACKDROP.rsplit(".", 1)[0]
    t.image("INTRFACE/BACKDROP/%s" % stem, stem, 640, 480, rgb=backdrop_pixels(640, 480))
    for menu in menus.all_menus():
        t.text("INTRFACE/%s.TXT" % menu["name"], menus.menu_file(menu))


def gen_key_names(t):
    """DATA/KEYNAMES.TXT: LoadKeyNames (options.c) reads 153 lines; the
    Controls menu shows line ``code + 2`` as the name of engine key code
    ``code``. Names follow the platform's gScan_code table (sdl3_input.c);
    codes it leaves unmapped read "NONE"."""
    named = dict(KEY_CODE_NAMES)
    for n in range(10):
        named[23 + n] = str(n)
        named[93 + n] = "KP %d" % n
    for n in range(26):
        named[33 + n] = chr(ord("A") + n)
    for n in range(12):
        named[103 + n] = "F%d" % (n + 1)
    lines = ["NONE"] * 153
    for code, name in named.items():
        lines[code + 2] = name
    t.text("KEYNAMES.TXT", lines)


# Engine key codes (gScan_code indices in sdl3_input.c) that are not digits,
# letters, keypad digits or function keys, with the name the menus show.
# At most 9 characters, so a name fits the Controls menu's key column in the
# 14-px menu font.
KEY_CODE_NAMES = {
    16: "CAPS LOCK", 17: "R SHIFT", 18: "R ALT", 19: "R CTRL",
    20: "L SHIFT", 21: "L ALT", 22: "L CTRL",
    59: "GRAVE", 60: "MINUS", 61: "EQUALS", 62: "BACKSPACE", 63: "RETURN",
    64: "KP ENTER", 65: "TAB", 66: "SLASH", 67: "BACKSLASH", 68: "SEMICOLON",
    69: "QUOTE", 70: "PERIOD", 71: "COMMA", 72: "L BRACKET",
    73: "R BRACKET", 75: "ESCAPE", 76: "INSERT", 77: "DELETE", 78: "HOME",
    79: "END", 80: "PAGE UP", 81: "PAGE DOWN", 82: "LEFT", 83: "RIGHT",
    84: "UP", 85: "DOWN", 86: "NUM LOCK", 87: "KP DIVIDE", 88: "KP TIMES",
    89: "KP MINUS", 90: "KP PLUS", 91: "KP PERIOD", 115: "SYSREQ",
    116: "SCRL LOCK", 118: "SPACE",
}


def gen_credits(t):
    """DATA/INTRFACE/creditslist.txt: CreditsScreenInfunc (interface.c)
    reads a count of text lines, then text lines mixed with FONT <slot>,
    SPACE <multiple of the font height> and THROB ON/OFF directives that
    apply to the following text. It reads one line past the last text
    line, so the file ends with a directive."""
    body = [
        "FONT 5", "THROB ON", "CARPOCALYPSE2", "THROB OFF",
        "FONT 2", "SPACE 2", "SYNTHETIC TEST DATA",
        "FONT 0", "SPACE 1", "GENERATED BY SCRIPTS/TESTDATA",
        "FONT 2", "SPACE 3", "NO ORIGINAL GAME FILES",
        "FONT 0", "SPACE 1", "WERE USED TO MAKE THIS SCREEN",
        "THROB OFF",
    ]
    count = sum(1 for line in body if not line.startswith(("FONT ", "SPACE ", "THROB ")))
    t.text("INTRFACE/creditslist.txt", [str(count)] + body)


class Canvas:
    """A ``width`` x ``height`` RGB image built from simple shapes, for the
    menu pictures. ``px`` is the row-major list of (r, g, b) tuples."""

    def __init__(self, width, height, colour):
        self.width, self.height = width, height
        self.px = [colour] * (width * height)

    def gradient(self, top, bottom):
        """Fill with a vertical gradient from colour ``top`` to ``bottom``."""
        for y in range(self.height):
            f = y / max(1, self.height - 1)
            c = tuple(int(a + (b - a) * f) for a, b in zip(top, bottom))
            self.px[y * self.width:(y + 1) * self.width] = [c] * self.width

    def rect(self, x0, y0, x1, y1, colour):
        """Fill the box x0 <= x < x1, y0 <= y < y1 (clipped)."""
        for y in range(max(0, y0), min(self.height, y1)):
            for x in range(max(0, x0), min(self.width, x1)):
                self.px[y * self.width + x] = colour

    def ellipse(self, cx, cy, rx, ry, colour):
        """Fill the ellipse centred on (cx, cy) with radii rx, ry."""
        for y in range(max(0, int(cy - ry)), min(self.height, int(cy + ry) + 1)):
            for x in range(max(0, int(cx - rx)), min(self.width, int(cx + rx) + 1)):
                if ((x + 0.5 - cx) / rx) ** 2 + ((y + 0.5 - cy) / ry) ** 2 <= 1.0:
                    self.px[y * self.width + x] = colour


def car_picture_pixels(width, height):
    """RGB pixels for the car picture: a side view of a red box car with
    two-pane windows, lights and hubcaps, on a slate card with a floor
    shadow. Drawn for 192 x 128 (the 3x2 grid of 64x64 tiles)."""
    c = Canvas(width, height, (0, 0, 0))
    c.gradient((44, 54, 78), (22, 28, 42))
    c.rect(0, 108, width, height, (16, 20, 30))                    # floor
    c.ellipse(96, 110, 88, 7, (8, 10, 16))                          # shadow
    body, dark, light = (214, 58, 48), (150, 36, 32), (250, 118, 92)
    c.rect(54, 34, 138, 62, body)                                   # cabin
    c.rect(54, 34, 138, 36, light)
    c.rect(62, 40, 94, 60, (150, 204, 238))                         # windows
    c.rect(100, 40, 130, 60, (150, 204, 238))
    c.rect(62, 40, 94, 44, (206, 234, 250))
    c.rect(100, 40, 130, 44, (206, 234, 250))
    c.rect(14, 62, 178, 96, body)                                   # body
    c.rect(14, 62, 178, 65, light)
    c.rect(14, 88, 178, 96, dark)
    c.rect(170, 68, 178, 76, (255, 232, 140))                       # headlight
    c.rect(14, 68, 20, 76, (255, 70, 60))                           # tail light
    for cx in (52, 140):
        c.ellipse(cx, 96, 16, 16, (18, 18, 22))                     # tyre
        c.ellipse(cx, 96, 7, 7, (156, 162, 176))                    # hubcap
    return c.px


def placeholder_pixels():
    """RGB pixels for 64by64.tif, the stand-in for a missing car or driver
    picture: an empty slate card with a lighter one-pixel border."""
    c = Canvas(64, 64, (0, 0, 0))
    c.rect(0, 0, 64, 64, (96, 110, 140))
    c.rect(1, 1, 63, 63, (0, 0, 0))
    inner = Canvas(62, 62, (0, 0, 0))
    inner.gradient((44, 54, 78), (22, 28, 42))
    for y in range(62):
        c.px[(y + 1) * 64 + 1:(y + 1) * 64 + 63] = inner.px[y * 62:(y + 1) * 62]
    return c.px


# Helmet colour per driver portrait (cycled).
PORTRAIT_COLOURS = [(64, 200, 120), (250, 150, 40), (200, 90, 220), (240, 220, 60), (80, 150, 250)]


def portrait_pixels(colour):
    """RGB pixels for a 64 x 64 driver portrait: a helmeted head and
    shoulders in ``colour`` on a slate background."""
    c = Canvas(64, 64, (0, 0, 0))
    c.gradient((44, 54, 78), (22, 28, 42))
    shade = tuple(v * 3 // 4 for v in colour)
    c.ellipse(32, 64, 26, 18, shade)                                # shoulders
    c.rect(26, 40, 38, 50, (196, 150, 116))                         # neck
    c.ellipse(32, 26, 16, 18, colour)                               # helmet
    c.rect(20, 22, 44, 32, (28, 36, 56))                            # visor
    c.rect(20, 22, 44, 24, (120, 150, 190))
    return c.px


def gen_car_images(t):
    """DATA/INTRFACE/CARIMAGE/<car stem>CI/: the pictures MenuSetCarImage and
    MenuSetDriverImage (interface.c) show on the main and change-car menus.
    The car's picture is six 64x64 tiles, <stem>A..F (a 3x2 grid of one
    192x128 image, left to right then top to bottom); each driver has a
    64x64 portrait <abbreviation>64. A missing file falls back to 64by64.tif."""
    pixels = car_picture_pixels(192, 128)
    for n, (_, abbrev, _, car_file) in enumerate(OPPONENTS):
        stem = car_file.rsplit(".", 1)[0]
        pack = "INTRFACE/CARIMAGE/%sCI" % stem
        for tile in range(6):
            tx, ty = 64 * (tile % 3), 64 * (tile // 3)
            tile_px = [pixels[(ty + y) * 192 + tx + x] for y in range(64) for x in range(64)]
            t.image(pack, "%s%c.TIF" % (stem, "ABCDEF"[tile]), 64, 64, rgb=tile_px, argb4444=True)
        t.image(pack, "%s64.TIF" % abbrev, 64, 64, argb4444=True,
                rgb=portrait_pixels(PORTRAIT_COLOURS[n % len(PORTRAIT_COLOURS)]))


GENERATORS = [
    gen_prog_act,
    gen_general,
    gen_keymaps,
    gen_key_names,
    gen_fonts,
    gen_misc_strings,
    gen_registry,
    gen_status_messages,
    gen_misc_pixelmaps,
    gen_interface_models,
    gen_scrollers,
    gen_powerups,
    gen_powerup_models,
    gen_opponents,
    gen_races,
    gen_drones,
    gen_shade_tables,
    gen_materials,
    gen_peds,
    gen_interface_strings,
    gen_poly_fonts,
    gen_frontend,
    gen_credits,
    gen_car_images,
]


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("out_dir", help="directory that will receive DATA/")
    parser.add_argument("--clean", action="store_true", help="delete an existing DATA/ first")
    args = parser.parse_args(argv)
    tree = DataTree(args.out_dir)
    if args.clean and os.path.isdir(tree.root):
        shutil.rmtree(tree.root)
    for gen in GENERATORS:
        gen(tree)
    return 0


if __name__ == "__main__":
    sys.exit(main())
