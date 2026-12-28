"""Peds, depth tables, front-end, credits, and shared race FX assets."""
import math
import struct

import brfile
import effects
import glyphs
import menus
import palette
import peds
import sounds

from datatree import v
from vehicles.images import placeholder_pixels
from vehicles.specs import GRAF_DIRS

def gen_ffb(t):
    """DATA/FFB.TXT: the force-feedback limits SetupFFBValues reads when a
    race starts (upper, then lower; one value per line)."""
    t.text("FFB.TXT", [v(1.0, "force feedback upper limit"), v(0.0, "force feedback lower limit")])


def gen_race_effects(t):
    """Shared effect assets LoadInKevStuff (spark.c) loads with every track.

    LoadInShrapnel: MODELS/FRAG4.DAT and FRAG5.DAT through LoadModel (two
    small debris boxes, kept editable because DRScaleModel rescales them). InitFlame: FLAMES.PIX through
    LoadTextureTryAllLocations with the COMMON load directory, i.e. a
    COMMON/FLAMES/ directory holding one image per animation frame. InitSplash:
    the directory that the track files name (effects.splash_lines)."""
    t.binary("MODELS/FRAG4.DAT", brfile.box_model("FRAG4", (-0.1, -0.02, -0.1), (0.1, 0.02, 0.1), flags=brfile.BR_MODF_KEEP_ORIGINAL))
    t.binary("MODELS/FRAG5.DAT", brfile.box_model("FRAG5", (-0.06, -0.06, -0.06), (0.06, 0.06, 0.06), flags=brfile.BR_MODF_KEEP_ORIGINAL))
    effects.write_flames(t)
    effects.write_splashes(t)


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
    and napalm explosions (effects.py), one movement profile, one group with
    everybody in it and no animals. Each lump, and the spurting stump, is
    looked up with BrModelFind after PEDS/GIBLETS is bulk loaded, and its
    first face's material is written to, so every model has a material of its
    own. The pictures of the blood clouds, GIBSLICK and the burning-ped
    texture Ex00006, and the material PEDSMEAR, are looked up by identifier
    too, so they live in the same directory."""
    for name, size, long, colour in peds.LUMPS:
        t.binary("PEDS/GIBLETS/%s.MAT" % name, brfile.material_file([dict(name=name, colour=colour)]))
        t.binary("PEDS/GIBLETS/%s.DAT" % name, brfile.file_info(brfile.FILE_TYPE_MODEL) + peds.lump_mesh(name, size, long).chunks(name))
    t.binary("PEDS/GIBLETS/PEDSMEAR.MAT", brfile.material_file([dict(name="PEDSMEAR", colour_map="GIBSLICK")]))
    effects.write_blood(t, "PEDS/GIBLETS")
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
    ] + peds.lump_size_lines() + effects.explosion_lines("small blood cloud", effects.BLOOD_SMALL)
           + effects.explosion_lines("medium blood cloud", effects.BLOOD_MEDIUM)
           + effects.explosion_lines("large blood cloud", effects.BLOOD_LARGE) + [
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
    ] + effects.explosion_lines("napalmed ped", effects.NAPALMED) + [
        "// movement",
        v("1", "number of movements"),
        v("1", "min time between random turns (s)"),
        v("3", "max time between random turns (s)"),
        v("30", "max random turn angle (degrees)"),
        v("1", "min walk speed multiplier"),
        v("1", "max walk speed multiplier"),
        "// groups",
        v("1", "number of ped groups"),
        v(len(peds.PEOPLE), "group 0: ped types"),
        *peds.PEOPLE,
        v("0", "number of animals"),
    ])
    peds.write_form(t)
    for name in peds.PEOPLE:
        peds.write_person(t, name)
    # Two sounds for each of the 11 slots of voices and splats, the same for everybody.
    voices = []
    for i in range(sounds.PED_SLOT_COUNT):
        voices += [v(2, "sounds in slot %d" % i)]
        voices += [v(sounds.PED_SLOT_FIRST + 2 * i + k, "sound id") for k in range(2)]
    t.text("PEDS/SOUND/%s.TXT" % peds.VOICES, voices)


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
    """DATA/KEYNAMES.TXT: LoadKeyNames (options.c) reads 153 lines. The
    Controls menu shows line ``key + 2`` as the name of a key of the KEYMAP
    files, which starts at -2 for an action without one. A key is a place in
    the game's gKey_array: gScan_code[key + 12] on the keyboard
    (sdl3_input.c), and 107 and up on a gamepad (joysticks.c). Keys that
    neither has read "NONE"."""
    lines = ["NONE"] * 153
    for key, name in key_names().items():
        lines[key + 2] = name
    t.text("KEYNAMES.TXT", lines)


def key_names():
    """The name of every key that the game reads, by its number."""
    named = dict(KEY_NAMES)
    for n in range(10):
        named[11 + n] = str(n)
        named[81 + n] = "KP %d" % n
    for n in range(26):
        named[21 + n] = chr(ord("A") + n)
    for n in range(12):
        named[91 + n] = "F%d" % (n + 1)
    for n, name in enumerate(PAD_BUTTON_NAMES):
        named[107 + n] = "PAD " + name
    return named


# Keys that are not digits, letters, keypad digits or function keys, with the
# name the menus show. The game takes 0 to 3 for either of the two Shift, Alt
# and Ctrl keys. At most 9 characters, so a name fits the Controls menu's key
# column in the 14-px menu font.
KEY_NAMES = {
    0: "SHIFT", 1: "ALT", 2: "CTRL", 3: "CTRL",
    4: "CAPS LOCK", 5: "R SHIFT", 6: "R ALT", 7: "R CTRL", 8: "L SHIFT",
    9: "L ALT", 10: "L CTRL", 47: "GRAVE", 48: "MINUS", 49: "EQUALS",
    50: "BACKSPACE", 51: "RETURN", 52: "KP ENTER", 53: "TAB", 54: "SLASH",
    55: "BACKSLASH", 56: "SEMICOLON", 57: "QUOTE", 58: "PERIOD", 59: "COMMA",
    60: "L BRACKET", 61: "R BRACKET", 63: "ESCAPE", 64: "INSERT", 65: "DELETE",
    66: "HOME", 67: "END", 68: "PAGE UP", 69: "PAGE DOWN", 70: "LEFT",
    71: "RIGHT", 72: "UP", 73: "DOWN", 74: "NUM LOCK", 75: "KP DIVIDE",
    76: "KP TIMES", 77: "KP MINUS", 78: "KP PLUS", 79: "KP PERIOD",
    103: "SYSREQ", 104: "SCRL LOCK", 106: "SPACE",
}

# The buttons of a gamepad, in the order of kButtons in
# src/port/sdl3/joysticks.c. The letters are those of an Xbox gamepad. At most
# 5 characters after "PAD ".
PAD_BUTTON_NAMES = [
    "A", "B", "X", "Y", "LB", "RB", "LT", "RT", "BACK", "START", "LS", "RS",
    "UP", "DOWN", "LEFT", "RIGHT", "GUIDE", "MISC", "P1", "P2", "P3", "P4",
    "TOUCH",
]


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
