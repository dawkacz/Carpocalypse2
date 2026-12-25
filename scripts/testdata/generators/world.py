"""Peds, depth tables, front-end, credits, and shared race FX assets."""
import math
import struct

import brfile
import glyphs
import menus
import palette
import sounds

from datatree import v
from vehicles.images import placeholder_pixels
from vehicles.specs import GRAF_DIRS

def gen_ffb(t):
    """DATA/FFB.TXT: the force-feedback limits SetupFFBValues reads when a
    race starts (upper, then lower; one value per line)."""
    t.text("FFB.TXT", [v(1.0, "force feedback upper limit"), v(0.0, "force feedback lower limit")])


FLAME_FRAMES = 20  # gFlame_map (spark.c): InitFlame needs exactly this many


def gen_race_effects(t):
    """Shared effect assets LoadInKevStuff (spark.c) loads with every track.

    LoadInShrapnel: MODELS/FRAG4.DAT and FRAG5.DAT through LoadModel (two
    small debris boxes, kept editable because DRScaleModel rescales them). InitFlame: FLAMES.PIX through
    LoadTextureTryAllLocations with the COMMON load directory, i.e. a
    COMMON/FLAMES/ directory holding one image per animation frame; the
    frame count must equal FLAME_FRAMES."""
    t.binary("MODELS/FRAG4.DAT", brfile.box_model("FRAG4", (-0.1, -0.02, -0.1), (0.1, 0.02, 0.1), flags=brfile.BR_MODF_KEEP_ORIGINAL))
    t.binary("MODELS/FRAG5.DAT", brfile.box_model("FRAG5", (-0.06, -0.06, -0.06), (0.06, 0.06, 0.06), flags=brfile.BR_MODF_KEEP_ORIGINAL))
    for i in range(FLAME_FRAMES):
        t.image("COMMON/FLAMES", "FLAME%02d" % i, 16, 16, fill="orange" if i % 2 else "yellow")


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


# The one test pedestrian: a cartoon person built from boxes, about 1.75 m
# (0.25 units) tall. PED_BONES lists (name, parent index or -1, model box
# min, max in the bone's own space with the joint at the origin, joint
# position in the parent's space, mass in kg, material). The pelvis is the
# root; the engine stands its origin on the ground, so the pelvis box and
# the joints hung from it sit PED_HIP above that origin.
PED_NAME, PED_FORM, PED_MOVES = "TESTPED", "TESTFORM", "TESTMOVE"
PED_HIP = 0.13
PED_BONES = [
    ("PELVIS", -1, (-0.022, PED_HIP - 0.012, -0.012), (0.022, PED_HIP + 0.02, 0.012), None, 20, "PEDPANTS"),
    ("TORSO", 0, (-0.025, 0.0, -0.014), (0.025, 0.075, 0.014), (0.0, PED_HIP + 0.02, 0.0), 25, "PEDSHIRT"),
    ("HEAD", 1, (-0.015, 0.0, -0.015), (0.015, 0.032, 0.015), (0.0, 0.077, 0.0), 6, "PEDSKIN"),
    ("LLEG", 0, (-0.008, -PED_HIP, -0.009), (0.008, 0.0, 0.009), (-0.012, PED_HIP, 0.0), 10, "PEDPANTS"),
    ("RLEG", 0, (-0.008, -PED_HIP, -0.009), (0.008, 0.0, 0.009), (0.012, PED_HIP, 0.0), 10, "PEDPANTS"),
    ("LARM", 1, (-0.006, -0.075, -0.006), (0.006, 0.0, 0.006), (-0.032, 0.07, 0.0), 4, "PEDSHIRT"),
    ("RARM", 1, (-0.006, -0.075, -0.006), (0.006, 0.0, 0.006), (0.032, 0.07, 0.0), 4, "PEDSKIN"),
]
PED_COLOURS = {"PEDSHIRT": 0x7E57C2, "PEDPANTS": 0x1565C0, "PEDSKIN": 0xFFD54F}
# Every move id the ped code can end up at: the ids whose gPed_move_fsm
# (pedestrn.c) fallback is -2, "core move missing", which is fatal. Each
# other id falls back to one of these. The ids whose first gPed_move_fsm
# column is 1 are travelling moves (30 is the walk peds start on, 111/112
# run): they step forward; the rest hold a standing pose.
PED_CORE_MOVES = [0, 30, 40, 72, 74, 80, 81, 91, 94, 95, 111, 112]
PED_STEPPING = {30: 0.02, 40: 0.02, 72: 0.02, 74: 0.02, 111: 0.04, 112: 0.04}  # forward travel per frame (units)


def ped_move_file(step, frames=8):
    """Bytes of one PEDS/MOVES animation, as ReadMove (pedestrn.c) reads it
    (little-endian): bone count, frame count, then per bone a 33-byte name
    and an empty S32-counted list, then per frame per bone a 4x3 matrix in
    3D Studio axes (z up; Flip3DStoBRaxes turns it into BRender's y up).
    Only the root's translation and each bone's rotation are used. With
    ``step`` the root moves 3DS -y (BRender +z) by that much per frame while
    the legs and arms swing about x, opposite each other; without it every
    frame is the same standing pose."""
    import struct
    out = struct.pack("<ii", len(PED_BONES), frames)
    for name, *_ in PED_BONES:
        out += name.encode("ascii").ljust(33, b"\0") + struct.pack("<i", 0)
    for f in range(frames):
        swing = math.radians(25) * math.sin(2 * math.pi * f / frames) if step else 0.0
        for name, *_ in PED_BONES:
            a = {"LLEG": swing, "RLEG": -swing, "LARM": -swing, "RARM": swing}.get(name, 0.0)
            c, s = math.cos(a), math.sin(a)
            t = (0.0, -step * f, 0.0) if name == "PELVIS" else (0.0, 0.0, 0.0)
            out += struct.pack("<12f", 1, 0, 0, 0, c, s, 0, -s, c, *t)
    return out


def gen_ped_character(t):
    """The test pedestrian's files under DATA/PEDS, for ReadPersonality,
    SetUpCharacterForm, ReadMove and CBLoadForm/CBLoadPersonality
    (pedestrn.c):

    - FORMS/TESTFORM.TXT: render/physics pool sizes, no axis remap, the
      bones (mass, box collision, ball-and-socket joint with no limits to
      the parent), the core moves (id, frame rate, looping flags,
      direction, animation file, flags), then the humanoid line, head bone
      and lying-down axes.
    - MOVES/*.MOV: one animation per move (ped_move_file).
    - MOVES/TESTMOVE.TXT: per-move scale and grounding.
    - PEEPS/TESTPED/: the bone models and materials, bulk loaded, and
      TESTPED.TXT, the personality: form, moves file, bone models and joint
      points, bounding box, centre of mass, sound file, jump height.
    - SOUND/TESTPED.TXT: two voice/splat sounds (sounds.py) for each of the 11 sound slots."""
    form = [
        v(4, "max simple physicing at once"),
        v(2, "max boned physicing at once"),
        v(16, "max rendering at once"),
        v(4, "max stored dismembered characters"),
        "NONE",
        "START OF BONES",
    ]
    for i, (name, parent, _, _, _, mass, _) in enumerate(PED_BONES):
        if i:
            form.append("NEXT BONE")
        form += [name, v(mass, "mass (kg)"), "BOX"]
        form += ["NONE"] if parent < 0 else ["BALLNSOCKET", v(parent, "parent bone"), v(0, "number of limits")]
    form += ["END OF BONES", "START OF MOVES"]
    for move in PED_CORE_MOVES:
        form += [v(move, "move id"), v(10, "frame rate"), v("NONE", "looping reset flags"),
                 v("0,0,0", "direction of movement"), "M%03d.MOV" % move, v(0, "flags")]
        anim = ped_move_file(PED_STEPPING.get(move, 0.0))
        # header + 37 bytes per bone name entry + 48 bytes per bone per frame
        assert len(anim) == 8 + 37 * len(PED_BONES) + 8 * 48 * len(PED_BONES), len(anim)
        t.binary("PEDS/MOVES/M%03d.MOV" % move, anim)
    form += ["END OF MOVES", v("HUMANOID", "not NONHUMANOID"), v(2, "head bone"),
             v(1, "axis when lying down A"), v(2, "axis when lying down B")]
    t.text("PEDS/FORMS/%s.TXT" % PED_FORM, form)

    moves = ["START OF MOVES"]
    for move in PED_CORE_MOVES:
        moves += [v(move, "move id"), v(1.0, "scale"), "GROUND", v(0.0, "grounding offset")]
    t.text("PEDS/MOVES/%s.TXT" % PED_MOVES, moves + ["END OF MOVES"])

    d = "PEDS/PEEPS/" + PED_NAME
    meshes = {}
    for name, _, mn, mx, _, _, mat in PED_BONES:
        mesh = brfile.Mesh()
        mesh.box(mn, mx, mat + ".MAT")
        meshes["P" + name] = mesh
    t.binary(d + "/%s.DAT" % PED_NAME, brfile.file_info(brfile.FILE_TYPE_MODEL)
             + b"".join(m.chunks(k) for k, m in meshes.items()))
    t.binary(d + "/%s.MAT" % PED_NAME, brfile.material_file(
        [dict(name=k + ".MAT", colour=c, flags=brfile.BR_MATF_LIGHT, ka=0.7, kd=0.5) for k, c in PED_COLOURS.items()]))
    # BuildPedestrian needs a texture "<ped>B"; it is only put on a material
    # "<ped>1.MAT", which this ped doesn't have, so it is never seen.
    t.image(d, PED_NAME + "B", 16, 16, fill="white")
    peep = [PED_FORM, PED_MOVES, "START OF BONES"]
    for name, parent, _, _, joint, _, _ in PED_BONES:
        peep += [name, "P" + name]
        if parent >= 0:
            peep += [v("0,0,0", "joint in this bone"), v("%s,%s,%s" % joint, "joint in parent")]
    peep += [
        "END OF BONES", "START OF MOVES", "END OF MOVES",
        v("-0.03,0,-0.02", "bounding box min"),
        v("0.03,0.26,0.02", "bounding box max"),
        v("0,0.15,0", "centre of mass"),
        v(PED_NAME + ".TXT", "sound file"),
        "JUMPHEIGHT", v(0.05, "jump height"),
    ]
    t.text(d + "/%s.TXT" % PED_NAME, peep)
    ped_sounds = []
    for i in range(sounds.PED_SLOT_COUNT):
        ped_sounds += [v(2, "sounds in slot %d" % i)]
        ped_sounds += [v(sounds.PED_SLOT_FIRST + 2 * i + k, "sound id") for k in range(2)]
    t.text("PEDS/SOUND/%s.TXT" % PED_NAME, ped_sounds)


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
        v("1", "group 0: ped types"),
        PED_NAME,
        v("0", "number of animals"),
    ])
    gen_ped_character(t)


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
