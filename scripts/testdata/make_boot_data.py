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
import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import brfile  # noqa: E402
import glyphs  # noqa: E402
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

    def image(self, rel_dir, name, width, height, indices=None, fill="grey"):
        """Write one image in both colour depths the engine may ask for.

        LoadBunchOfPixies (loading3.c) looks for ``<dir>/PIX8/<stem>.PIX`` in
        8-bit modes and ``<dir>/PIX16/<stem>.PIX`` in 16-bit modes (the SDL3
        port runs 16-bit once the screen is up), so both are written: an
        indexed map and its RGB565 conversion through the test palette.
        ``indices`` is a row-major list of palette indices; by default the
        image is filled with colour ``fill``. The pixelmap identifier is
        ``name`` (BrMapFind looks maps up by identifier).
        """
        if indices is None:
            indices = [palette.index(fill)] * (width * height)
        stem = name.rsplit(".", 1)[0]
        self.binary("%s/PIX8/%s.PIX" % (rel_dir, stem),
                    brfile.pixelmap_file([(name, width, height, bytes(indices))]))
        self.binary("%s/PIX16/%s.PIX" % (rel_dir, stem),
                    brfile.pixelmap_file([(name, width, height, palette.to_rgb565(indices), brfile.BR_PMT_RGB_565)]))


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
    ('C' = comma). No format specifiers, so every sprintf use stays safe."""
    lines = ["TEXT %d" % i for i in range(300)]
    lines[294] = "C"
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
_DIM_GREEN, _GREEN = "96,176,96", "176,255,176"
_DIM_RED, _RED = "176,72,72", "255,136,136"
# Tint per tPolyfont slot (kPolyfont_* in carpocalypse2_types.h): menu
# "unlit" slots are dim, "lit" (highlighted) slots bright; in-game slots
# take the colour their name gives.
POLY_FONT_TINTS = [
    _DIM_GREEN, _GREEN, _DIM_RED, _RED,             # 0-3 hand 15pt
    _RED, _RED, _DIM_GREEN, _GREEN,                 # 4-7 serp 15/30pt
    _DIM_GREEN, _GREEN, _DIM_GREEN, _GREEN,         # 8-11 serp 38pt, hand 10pt
    "255,224,64", "96,160,255", "255,80,80", "96,224,96",   # 12-15 tiny
    "255,224,64",                                   # 16 big timer
    "255,80,80", "96,160,255", "255,160,32", "96,224,96",   # 17-20 medium
    "255,224,64", "96,224,96", "96,160,255", "255,80,80",   # 21-24 italic
    "255,255,255", "255,255,255",                   # 25 netpos, 26 highlighter
]


def poly_glyph_pixels(rows, size):
    """Render 5x7 glyph ``rows`` into a ``size`` x ``size`` RGBA_4444 cell:
    opaque white ink (0xFFFF, tinted at load by the slot's FontCol colours),
    0 (fully transparent) elsewhere. The glyph is scaled by an integer factor
    so it fits with a one-cell margin and sits on the top-left corner, as
    FindCharacterWidth measures width from the left edge."""
    scale = max(1, (size - 1) // (glyphs.GLYPH_H + 1))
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
    return px


def gen_poly_fonts(t):
    """Poly fonts: <mode>/FONTS/<NAME>/ with FONT.TXT (character count,
    inter-character spacing, ASCII offset, height, blank width), BLANK.P16
    (sets the texture-page pixel type) and one <ascii>.P16 per glyph,
    each identified by its ASCII code, as CreatePolyFont (font.c) loads them
    through DRLdImg when no PIXIES.P16 bundle is present.

    DATA/FontCol.TXT gives four corner colours (TL, TR, BL, BR) for each of
    the 27 poly font slots (InitPolyFonts)."""
    table = glyphs.glyph_table()
    count = POLY_FONT_LAST - POLY_FONT_FIRST + 1
    for name, size in POLY_FONTS.items():
        scale = max(1, (size - 1) // (glyphs.GLYPH_H + 1))
        info = [
            v(count, "number of characters"),
            v(max(1, scale), "inter-character spacing"),
            v(POLY_FONT_FIRST, "ASCII offset"),
            v(glyphs.GLYPH_H * scale, "character height"),
            v((glyphs.GLYPH_W - 1) * scale, "blank width"),
        ]
        blank = brfile.pixelmap_file([("BLANK", size, size, [0] * (size * size), brfile.BR_PMT_RGBA_4444)])
        for d in GRAF_DIRS:
            base = "%s/FONTS/%s" % (d, name)
            t.text(base + "/FONT.TXT", info)
            t.binary(base + "/BLANK.P16", blank)
            for ascii_code in range(POLY_FONT_FIRST, POLY_FONT_LAST + 1):
                rows = table.get(ascii_code)
                if rows is None:
                    continue
                t.binary("%s/%d.P16" % (base, ascii_code), brfile.pixelmap_file([
                    (str(ascii_code), size, size, poly_glyph_pixels(rows, size), brfile.BR_PMT_RGBA_4444)]))
    lines = ["// Poly font corner colours: TL, TR, BL, BR per font slot (R,G,B 0..255)"]
    for i in range(POLY_FONT_SLOTS):
        lines += [v(POLY_FONT_TINTS[i], "slot %d corner %s" % (i, c)) for c in ("TL", "TR", "BL", "BR")]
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
    """DATA/RACES.TXT: LoadRaces (loading2.c, file gRaces_file_names[0])
    reads global opponent-count/nastiness ranges, then race records until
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
    t.text("RACES.TXT", lines)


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


# interface.txt slots used by gFrontend_MAIN (interface-main.c) items whose
# stringId is below 0x400; their meaning follows from the item actions.
INTERFACE_STRINGS = {
    9: "ONE PLAYER",
    10: "MULTIPLAYER",
    12: "PLAYER NAME",
    14: "START",
    15: "OPTIONS",
    78: "GROUP",        # MainMenuInfunc prints "<78> <n>" as the race group title
    236: "CAR",
    247: "CREDITS",
}


def gen_interface_strings(t):
    """DATA/INTRFACE/interface.txt, read by IString_Load (istring.c) with
    PFfopen (no '@' encryption check). Up to 300 lines, one menu/interface
    string each, addressed by line index; each line here names its own index
    so a screenshot shows which slot a widget reads, except the slots the
    main menu labels with (INTERFACE_STRINGS)."""
    t.text("INTRFACE/interface.txt",
           [INTERFACE_STRINGS.get(i, "STR%d" % i) for i in range(300)])


def menu_file(name, backdrop, items, count_groups=0, scrollers=(), radios=(), levels=()):
    """Text of INTRFACE/<name>.TXT as LoadMenuSettings (interface.c) parses it.

    ``items`` are dicts with text (``XXX`` = empty, ``_`` = space), x, y,
    width, height (640x480 menu space), unlit/lit poly font slots, map_index
    (gFrontend_images slot, 0 = none), greyed, selectable (0 button,
    1 option), group, level_bar, wrap and no_glow. Their number must equal the
    compiled-in count_items of the tFrontend_spec. ``scrollers`` are 11-int
    tuples (id, count, shown at once, top item, first/last scrollable item,
    greyed backdrop, grey area x, y, w, h); ``radios`` 10-int tuples (id,
    count, first/last item, selected, greybox requested, greybox x, y, w, h);
    ``levels`` 4-int tuples."""
    lines = ["VERSION 3", v(name, "menu name"), v(len(items), "item count"),
             v(count_groups, "group count"), v(backdrop, "backdrop image")]
    for i, it in enumerate(items):
        lines += [
            "// item %d" % i,
            v(it.get("text", "XXX").replace(" ", "_"), "text"),
            "%d,%d" % (it["x"], it["y"]),
            "%d,%d" % (it["w"], it["h"]),
            "%d,%d" % (it.get("unlit", 0), it.get("lit", 1)),
            v(it.get("map", 0), "image index"),
            v(it.get("greyed", 0), "greyed backdrop"),
            v(it.get("selectable", 0), "selectable type"),
            v(it.get("group", 0), "group"),
            v(it.get("level_bar", 0), "level bar id"),
            v(it.get("wrap", 0), "wrap text"),
            v(it.get("no_glow", 0), "glow disabled"),
        ]

    def pairs(values):
        return ["%d,%d" % (values[k], values[k + 1]) for k in range(0, len(values) - 1, 2)]

    lines.append(v(len(scrollers), "scrollers"))
    for sc in scrollers:
        lines += pairs(sc[0:6]) + [str(sc[6])] + pairs(sc[7:11])
    lines.append(v(len(radios), "radio groups"))
    for r in radios:
        lines += pairs(r)
    lines.append(v(len(levels), "level bars"))
    for lv in levels:
        lines += pairs(lv)
    return lines


def main_menu_items():
    """The 26 items of gFrontend_MAIN (interface-main.c), in its order:
    mode tabs, race-group title, race scroller (up arrow, 4 races, down arrow),
    options, six car pictures, name/car fields, start, race description,
    credits. Texts set at run time by MainMenuInfunc are left empty."""
    items = [
        dict(x=24, y=16, w=180, h=24),                     # 0 one player (string 9)
        dict(x=216, y=16, w=180, h=24),                    # 1 multiplayer (string 10)
        dict(x=24, y=64, w=280, h=20, unlit=4, lit=4),     # 2 race group title
        dict(text="UP", x=24, y=88, w=280, h=18),          # 3 scroll up
    ]
    for i in range(4):                                     # 4-7 races (scroller 0)
        items.append(dict(x=24, y=110 + 24 * i, w=280, h=20, selectable=1, group=1))
    items += [
        dict(text="DOWN", x=24, y=208, w=280, h=18),       # 8 scroll down
        dict(x=448, y=16, w=168, h=24),                    # 9 options (string 15)
    ]
    for i in range(6):                                     # 10-15 car pictures
        items.append(dict(x=24 + 72 * i, y=248, w=64, h=64, map=1 + i))
    items += [
        dict(x=24, y=336, w=200, h=20, unlit=10, lit=10),  # 16 "player name" (string 12)
        dict(x=24, y=356, w=4, h=4),                       # 17 spacer
        dict(x=24, y=360, w=280, h=20),                    # 18 player name entry
        dict(x=336, y=336, w=200, h=20, unlit=10, lit=10), # 19 "car" (string 236)
        dict(x=336, y=356, w=4, h=4),                      # 20 car name
        dict(x=448, y=424, w=168, h=32, unlit=6, lit=7),   # 21 start (string 14)
        dict(x=336, y=88, w=280, h=112, unlit=10, lit=10, wrap=1),  # 22 race description
        dict(x=336, y=208, w=280, h=20, unlit=10, lit=10), # 23 credits amount
        dict(x=336, y=188, w=200, h=20, unlit=10, lit=10), # 24 "credits" (string 247)
        dict(x=552, y=248, w=64, h=64, map=7),             # 25 driver picture
    ]
    return items


MENU_BACKDROP = "TESTBACK.TIF"
# Backdrop panel models per morph set; index 0 means "no panel", so slot 0
# is never drawn but is still loaded (gFrontend_[ABC]_models).
MENU_MODEL_SETS = (("A", 13), ("B", 11), ("C", 6))


def backdrop_pixels(width, height):
    """Palette indices for the menu backdrop: a dark blue vertical gradient
    with "CARPOCALYPSE2 TEST DATA" in 5x7 glyphs along the bottom edge."""
    ramp = [palette.cube(0, 0, b) for b in (1, 1, 2, 2, 3)]
    px = [ramp[min(len(ramp) - 1, y * len(ramp) // height)] for y in range(height) for _ in range(width)]
    table = glyphs.glyph_table()
    scale, ink = 2, palette.index("grey")
    x0, y0 = 16, height - 16 - glyphs.GLYPH_H * scale
    for n, ch in enumerate("CARPOCALYPSE2 TEST DATA"):
        rows = table.get(ord(ch), table[ord(" ")])
        for gy, row in enumerate(rows):
            for gx, cell in enumerate(row):
                if cell == "#":
                    for dy in range(scale):
                        for dx in range(scale):
                            x = x0 + n * (glyphs.GLYPH_W + 1) * scale + gx * scale + dx
                            px[(y0 + gy * scale + dy) * width + x] = ink
    return px


def gen_frontend(t):
    """Front-end data read by FRONTEND_Setup and FRONTEND_CreateMenu
    (interface.c) on the way to the main menu:

    * PIXELMAP/64by64.tif: placeholder for the car/driver picture slots 1-7.
    * INTRFACE/MENUIMAGES.TXT: extra button images (none).
    * INTRFACE/MENUMODELS.TXT + <set><n>.DAT: translucent backdrop panels.
      Menus morph vertex-by-vertex between panels (Morph_Initialise), so all
      panels share one topology (a quad) and differ only in height.
    * INTRFACE/BACKDROP/TESTBACK/: the full-screen 640x480 backdrop.
    * INTRFACE/Main.TXT: the main menu layout."""
    for d in GRAF_DIRS:
        t.image("%s/PIXELMAP" % d, "64by64.tif", 64, 64, fill="dark_grey")
    t.text("INTRFACE/MENUIMAGES.TXT", [v(0, "number of images")])
    lines = []
    for set_name, count in MENU_MODEL_SETS:
        lines.append(v(count, "number of %s models" % set_name))
        for n in range(count):
            model = "%s%02d" % (set_name, n)
            # A thin vertical divider between the menu's two columns: the
            # panel material asks for blending, which the software renderer
            # ignores, so a large panel would hide the menu behind black.
            half_w, half_h = 2.0, 120.0 + 8 * n
            verts = [(-half_w, -half_h, 0.0), (-half_w, half_h, 0.0), (half_w, half_h, 0.0), (half_w, -half_h, 0.0)]
            t.binary("INTRFACE/%s.DAT" % model, brfile.model_file([
                dict(name=model, vertices=verts, faces=[(0, 1, 2), (0, 2, 3)])]))
            lines.append(model)
    t.text("INTRFACE/MENUMODELS.TXT", lines)
    stem = MENU_BACKDROP.rsplit(".", 1)[0]
    t.image("INTRFACE/BACKDROP/%s" % stem, stem, 640, 480, indices=backdrop_pixels(640, 480))
    t.text("INTRFACE/Main.TXT", menu_file(
        "Main", MENU_BACKDROP, main_menu_items(), count_groups=2,
        scrollers=[(0, 4, 4, 4, 4, 7, 0, 0, 0, 0, 0)]))


GENERATORS = [
    gen_prog_act,
    gen_general,
    gen_keymaps,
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
