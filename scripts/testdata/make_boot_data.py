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
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import brfile  # noqa: E402
import carart  # noqa: E402
import glyphs  # noqa: E402
import hud  # noqa: E402
import menus  # noqa: E402
import palette  # noqa: E402
import sounds  # noqa: E402
import track  # noqa: E402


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
        nearest palette entries. ``rgb`` entries may carry a fourth (alpha)
        component: ARGB4444 keeps it, and fully transparent pixels become 0
        (index 0 in the 8-bit map, black in RGB565), the value masked copies
        skip. The pixelmap identifier is ``name`` (BrMapFind looks maps
        up by identifier).
        """
        if rgb is not None:
            rgb = [(0, 0, 0) + c[3:] if len(c) > 3 and c[3] < 8 else c for c in rgb]
            indices = [0 if len(c) > 3 and c[3] < 8 else palette.nearest(*c[:3]) for c in rgb]
        elif indices is None:
            indices = [palette.index(fill)] * (width * height)
        stem = name.rsplit(".", 1)[0]
        self.binary("%s/PIX8/%s.PIX" % (rel_dir, stem),
                    brfile.pixelmap_file([(name, width, height, bytes(indices))]))
        if rgb is not None and argb4444:
            deep = ([palette.argb4444(*c) for c in rgb], brfile.BR_PMT_RGBA_4444)
        elif rgb is not None:
            deep = ([palette.rgb565(*c[:3]) for c in rgb], brfile.BR_PMT_RGB_565)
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


def empty_smashable_connotations(label, sound_ids=()):
    """Lines for a smashable 'connotations' block with no visual effects at all
    (ReadPowerupSmashable in powerups.c): ``sound_ids`` sounds, zero shrapnel, no
    explosion, no slick, no cuboid activations, no side effects, no
    extension flags, no room turn-on, no award, no variable changes."""
    return [
        "// " + label,
        v(len(sound_ids), "number of sounds"),
    ] + [v(i, "sound id") for i in sound_ids] + [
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


CRUSH_SETTINGS_FILE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "crush_settings.txt")


def crush_settings_block():
    """The lines from START OF CRUSH SETTINGS to END OF CRUSH SETTINGS of
    crush_settings.txt: the car damage tuning (ReadCrushSettings, crush1.c).
    The same file is read by the damage regression tests."""
    with open(CRUSH_SETTINGS_FILE, encoding="ascii") as f:
        lines = [ln.rstrip("\r\n") for ln in f]
    return lines[lines.index("START OF CRUSH SETTINGS"):lines.index("END OF CRUSH SETTINGS") + 1]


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
        # START .. END of crush_settings.txt are spliced in below.
        "@@CRUSH_SETTINGS@@",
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
        v(PLAYER_VEHICLE["name"] + ".TXT", "default car"),
        v(PLAYER_VEHICLE["name"] + ".TXT", "basic car"),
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
        v(sounds.VOLUME_ENTRY, "entry noise"),
        v(sounds.VOLUME_EXIT, "exit noise"),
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
        v(sounds.EXPLOSION, "sound id"),
        v("EXPLODE.PIX", "pixelmap directory (COMMON/EXPLODE)"),
        v(0, "number of explosion groups"),
    ]
    lines += empty_smashable_connotations("powerup pickup smashable", [sounds.POWERUP_PICKUP])
    lines += empty_smashable_connotations("powerup respawn smashable", [sounds.POWERUP_RESPAWN])
    i = lines.index("@@CRUSH_SETTINGS@@")
    lines[i:i + 1] = crush_settings_block()
    t.text("GENERAL.TXT", lines)
    t.mkdir("COMMON/EXPLODE")


def sound_entry(snd):
    """SOUND.TXT lines for one WAV effect (S3SoundBankReadEntry, s3/audio.c).

    One field per line, in this order: sample id; "type,flags" (0 = wav,
    flags 0 = load on first use); file name (the reader prefixes
    DATA/SOUND/); priority; repeat rate (1 = once, 0 = loop until stopped);
    "minvol,maxvol" (0..255; min == max means no randomisation, and -1 would
    select the default 128); "minpitch,maxpitch" and "minspeed,maxspeed"
    ratios (0 = unscaled); special FX index; number of low-memory
    alternatives. The reader skips lines that do not start with a letter,
    digit or '-', so the '//' line is a comment. Trailing text after a value
    is not guaranteed to be skipped, so comments stand on their own line."""
    return [
        "// %s" % snd.role,
        str(snd.sound_id),
        "0,0",
        snd.filename,
        str(snd.priority),
        "0" if snd.loop else "1",
        "%d,%d" % (snd.volume, snd.volume),
        "%g,%g" % snd.pitch,
        "0,0",
        "0",
        "0",
    ]


def cda_entry(sound_id, track):
    """SOUND.TXT lines for a CD-audio (music) id: type 2, whose 'file name' is
    the track number; the SDL3 port plays <cwd>/MUSIC/Track<NN>.ogg
    (PDS3PlayCDAChannel in sdl3_audio.c)."""
    return ["// music: MUSIC/Track%02d.ogg" % track, str(sound_id), "2,0", str(track), "5", "1", "200,200", "0,0", "0,0", "0", "0"]


def have_ogg_encoder():
    """Name of an available Ogg Vorbis encoder command, or None."""
    for exe in ("ffmpeg", "oggenc"):
        if shutil.which(exe):
            return exe
    return None


def gen_sound(t):
    """DATA/SOUND: the soundbank and its synthesised WAVs (sounds.py), plus
    MUSIC/Track*.ogg next to DATA when an Ogg encoder is installed.

    InitSound (sound.c) calls S3Init with DATA/SOUND/SOUND.TXT; without that
    file the whole audio engine stays off and the game is silent. Every id
    the C code hard-codes or the generated data files reference has an
    entry, so no LoadSingleSound lookup or on-demand sample load fails.
    SOUND.TXT is plain text, one S3SoundBankReadEntry record per sound;
    WAVs are mono 16-bit PCM at 22050 Hz. Music uses CDA entries, which
    resolve to MUSIC/Track<NN>.ogg in the working directory (outside DATA/),
    skipped with a note when neither ffmpeg nor oggenc is available."""
    lines = ["// Synthesised test soundbank: see scripts/testdata/sounds.py"]
    t.mkdir("SOUND")
    for snd in sounds.build_catalogue():
        sounds.write_wav(t.path("SOUND/" + snd.filename), snd.render())
        lines += sound_entry(snd)
    for sound_id, track in sorted(sounds.MUSIC_TRACKS.items()):
        lines += cda_entry(sound_id, track)
    t.text("SOUND/SOUND.TXT", lines)
    gen_music(t)


def gen_music(t):
    """Render MUSIC/Track02..Track08.ogg beside DATA/ (outside DATA/ by design
    of the CDA player) with ffmpeg or oggenc; prints a note and skips when
    neither is installed."""
    encoder = have_ogg_encoder()
    music_dir = os.path.join(os.path.dirname(t.root), "MUSIC")
    if encoder is None:
        print("note: no ffmpeg/oggenc found, MUSIC/Track*.ogg not written (CDA music stays silent)", file=sys.stderr)
        return
    os.makedirs(music_dir, exist_ok=True)
    for track in sorted(set(sounds.MUSIC_TRACKS.values())):
        wav = os.path.join(music_dir, "Track%02d.wav" % track)
        ogg = os.path.join(music_dir, "Track%02d.ogg" % track)
        sounds.write_wav(wav, sounds.music_track(track))
        if encoder == "ffmpeg":
            cmd = ["ffmpeg", "-y", "-loglevel", "error", "-i", wav, "-c:a", "libvorbis", "-q:a", "3", ogg]
        else:
            cmd = ["oggenc", "-Q", "-q", "3", "-o", ogg, wav]
        try:
            subprocess.run(cmd, check=True)
        except (subprocess.CalledProcessError, OSError) as e:
            print("note: %s could not encode Ogg Vorbis (%s); CDA music stays silent" % (encoder, e), file=sys.stderr)
            os.remove(wav)
            return
        os.remove(wav)


def gen_prog_act(t):
    """DATA/ACTORS/PROG.ACT: the engine's plain-text switch.

    OldDRfopen (loading1.c) refuses to open most .TXT files unless their first
    character is '@' (an encrypted file). LoadGeneralParameters (loading2.c)
    clears that requirement (gDecode_thing = 0) when the first line of
    PROG.ACT equals gDecode_string. Writing that line lets every generated
    text file stay human-readable instead of encrypting it.
    """
    t.text("ACTORS/PROG.ACT", ["i am fiddling"])


# Control slot -> engine key code for the controls needed to drive: steer
# left / right (47, 48), accelerate (49), brake / reverse (50) on the arrow
# keys, handbrake (54) on space. PDSetKeyArray (sdl3_input.c) reads key code
# k from gScan_code[12 + k], so LEFT/RIGHT/UP/DOWN (gScan_code 82..85) are
# codes 70..73 and SPACE (gScan_code 118) is 106.
DRIVING_KEYS = {47: 70, 48: 71, 49: 72, 50: 73, 54: 106}
# Slots the in-race toggles read (gToggle_array, controls.c, first column),
# on keys chosen to be easy to remember, as engine key codes (gScan_code index
# - 12): letters A..Z are 21..46, digits 0..9 are 11..20, F1..F12 are 91..102.
TOGGLE_KEYS = {
    0x39: 53,   # full-screen map: TAB
    0x23: 33,   # minimap on/off: M
    0x4c: 28,   # HUD detail level: H
    0x48: 23,   # camera / target lock: C
    0x2e: 42,   # cockpit view: V
    0x3c: 64,   # recover the car: INSERT
    0x41: 48,   # smaller view: MINUS
    0x42: 49,   # larger view: EQUALS
    0x25: 39,   # sound on/off: S
    # F4..F8, F10..F12 (F9 has no slot)
    0x12: 94, 0x13: 95, 0x14: 96, 0x15: 97, 0x16: 98, 0x17: 100, 0x18: 101, 0x19: 102,
    # number keys 0..9
    0x0f: 11, 0x26: 12, 0x27: 13, 0x28: 14, 0x29: 15, 0x2a: 16, 0x2b: 17, 0x2c: 18, 0x10: 19, 0x11: 20,
}


def gen_keymaps(t):
    """DATA/KEYMAP_0.TXT .. KEYMAP_3.TXT: LoadKeyMapping (interface.c) reads
    77 integers with fscanf, one per control slot (gKey_mapping).

    Values are the engine's own key codes (gScan_code index - 12, see
    DRIVING_KEYS), not SDL scancodes. Each slot gets a distinct ordinary key
    (codes 11..106, every one with a scan code), so no two controls collide. The driving slots
    PollCarControls (controls.c) reads get the usual keys (DRIVING_KEYS),
    the in-race toggles get memorable ones (TOGGLE_KEYS); the rest are
    arbitrary.
    """
    codes = [c for c in range(11, 107) if c != 63]  # 63 is ESC
    mapping = codes[:77]
    bindings = {**DRIVING_KEYS, **TOGGLE_KEYS}
    assert len(set(bindings.values())) == len(bindings) and 63 not in bindings.values()
    for slot, code in bindings.items():
        # Swap so every code stays assigned to exactly one slot.
        if code in mapping:
            mapping[mapping.index(code)] = mapping[slot]
        mapping[slot] = code
    for i in range(4):
        t.text("KEYMAP_%d.TXT" % i, [str(c) for c in mapping])


# Readable TEXT.TXT lines for the strings a race shows, in our own words,
# by the index the engine asks for (the eMiscString_* names in
# carpocalypse2_types.h, and the opponent status labels DoOpponentStatusHeadup
# reads directly). The rest stay "TEXT <n>". None has a format specifier:
# where the engine passes extra sprintf arguments they are simply unused.
MISC_STRINGS = {
    1: "TIMER FROZEN", 2: "MINI MAP ON", 3: "MINI MAP OFF", 4: "FREE REPAIR",
    5: "REPAIR COST:", 7: "RECOVERY COST:", 10: "ALL OPPONENTS WRECKED",
    12: "CREDITS", 13: "CREDIT", 14: "LOST", 16: "CR", 17: "CR LOST",
    18: "PEDS", 19: "WRECKED", 20: "LAP", 21: "CP",
    22: "FINISH BONUS:", 23: "TIME BONUS:", 37: "NO REPLAY HERE",
    41: "INSTANT REPAIR", 42: "LAST LAP", 43: "WRONG CHECKPOINT", 44: "NAUGHTY",
    45: "FINE", 47: "CR", 48: "FREE RECOVERY", 96: "NOT ENOUGH CREDITS TO RECOVER",
    97: "RECOVERING IN", 98: "SECOND", 99: "SECONDS", 108: "SKY ON", 109: "SKY OFF",
    110: "NO SKY ON THIS TRACK", 111: "FOG ON", 112: "FOG OFF", 113: "NO FOG ON THIS TRACK",
    114: "VIEW DISTANCE UP", 115: "VIEW DISTANCE DOWN", 116: "FEWEST SOUNDS",
    117: "SOME SOUNDS", 118: "ALL SOUNDS", 119: "CAR DETAIL CHANGED",
    120: "ACCESSORIES ON", 121: "ACCESSORIES OFF", 125: "RECOVERY CANCELLED",
    175: "ARMOUR UP", 176: "POWER UP", 177: "OFFENCE UP",
    246: "OPPONENT", 247: "PLAYER", 248: "HEALTH", 249: "STATE", 250: "NO TARGET",
    251: "LOCKED ON", 252: "LOCK OFF", 253: "LOCKED", 254: "CHECKPOINT FINDER OFF",
    255: "CHECKPOINT FINDER ON", 262: "STANDARD CAMERA", 263: "PANNING CAMERA",
    264: "ACTION CAMERA", 265: "MANUAL CAMERA", 266: "RIGID CAMERA", 267: "PED CAMERA",
    268: "DRONE CAMERA", 269: "REVERSE CAMERA", 270: "COCKPIT CAMERA", 271: "CAMERA",
    274: "PEDS CALMED DOWN", 276: "TARGETS", 286: "PRESS RETURN TO GIVE UP",
    287: "HUD OFF", 288: "SMALL HUD", 289: "FULL HUD", 290: "GAME SAVED",
}


def gen_options(t):
    """DATA/OPTIONS.TXT: read by RestoreOptions (loading2.c), which only
    overrides the defaults it finds. Without the file the minimap sits at
    the engine's default (228, 150), in the middle of the view; this puts it
    in the bottom-right corner, clear of the status panel bottom left. The
    map is drawn 8 px right of HeadupMapX, and InitMap caps it at 64x64."""
    t.text("OPTIONS.TXT", ["HeadupMapX 560", "HeadupMapY 400", "HeadupMapW 64", "HeadupMapH 64"])


def gen_misc_strings(t):
    """DATA/TEXT.TXT: LoadMiscStrings (loading2.c) reads up to 300 lines into
    gMisc_strings. Placeholders carry their index so a screenshot shows which
    string the engine picked. Index 294 is the thousands delimiter code
    ('C' = comma); 140..168 name the rebindable controls. No format
    specifiers, so every sprintf use stays safe."""
    lines = ["TEXT %d" % i for i in range(300)]
    for i, text in MISC_STRINGS.items():
        lines[i] = text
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


# DR (2D) font names: gFont_names in font.c.
DR_FONTS = (
    "TYPEABLE", "ORANGHED", "BLUEHEAD", "GREENHED", "MEDIUMHD", "TIMER", "NEWHITE", "NEWRED",
    "NEWBIGGR", "GRNDK", "GRNLIT", "GRYDK", "GRYLIT", "BUTTIN",
    "BUTTOUT", "LITPLAQ", "DRKPLAQ", "RED1", "RED1GLOW", "GRN1", "GRN1GLOW", "RED2", "RED2GLOW", "OPPOSTAT",
)


def gen_dr_fonts(t):
    """<mode>/FONTS/<NAME>.PIX and .TXT, loaded by LoadFont (font.c): glyphs
    ' '..'Z' stacked vertically, each one pixel right of the left edge, in
    RGB565. TXT: height, fixed width, spacing, ASCII offset, glyph count."""
    table = glyphs.glyph_table()
    codes = range(POLY_FONT_FIRST, POLY_FONT_LAST + 1)
    width, height = 8, glyphs.GLYPH_H + 2  # even width: LoadFont pads row_bytes to 4
    pixels = [0] * (width * height * len(codes))
    for n, code in enumerate(codes):
        for y, row in enumerate(table.get(code) or ()):
            for x in range(glyphs.GLYPH_W):
                if row[x] == "#":
                    pixels[(n * height + y) * width + 1 + x] = 0xFFFF
    pm = brfile.pixelmap_file([("FONT", width, height * len(codes), pixels, brfile.BR_PMT_RGB_565)])
    info = [v(height, "height"), v(glyphs.GLYPH_W, "width"), v(1, "spacing"),
            v(POLY_FONT_FIRST, "ASCII offset"), v(len(codes), "number of characters")]
    for d in GRAF_DIRS:
        for name in DR_FONTS:
            t.binary("%s/FONTS/%s.PIX" % (d, name), pm)
            t.text("%s/FONTS/%s.TXT" % (d, name), info)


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
    ("ALTMETER.PIX", 16, 64, "green"),       # InitMap (graphics3.c): altitude meter
    ("CARICONS.PIX", 64, 64, "blue"),        # InitMap: map car icons
    ("REPULSE.PIX", 32, 32, "cyan"),         # InitPowerups (powerups.c): repulse beam texture
    ("OIL.PIX", 32, 32, "dark_grey"),        # InitOilSpills (oil.c)
    ("OILSMEAR.PIX", 16, 16, "black"),       # InitSkids (skidmark.c): tyre smear textures
    ("GIBSMEAR.PIX", 16, 16, "dark_red"),
    ("ROBSMEAR.PIX", 16, 16, "dark_green"),
]


def gen_misc_pixelmaps(t):
    """Images the engine loads by name at start-up: the flat-colour ones in
    MISC_PIXELMAPS, the HUD images InitHeadups (displays.c) loads (hud.py,
    RGBA_4444 like the HUD textures they are copied into), and the map
    markers InitMap (graphics3.c) converts to the back-screen format."""
    for d in GRAF_DIRS:
        pix = d + "/PIXELMAP"
        for name, w, h, colour in MISC_PIXELMAPS:
            t.image(pix, name, w, h, fill=colour)
        for name, (w, h, px) in hud.hud_images().items():
            t.image(pix, name, w, h, rgb=px, argb4444=True)
        for name, (w, h, px) in (("CPNUMB.PIX", hud.checkpoint_digits()), ("SMASHY.PIX", hud.smash_dot())):
            t.image(pix, name, w, h, rgb=px)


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
    auto-goodies. Powerup 0 is inert (no action, no params); the track's
    collectibles are COLLECTIBLE_CASH (GotCredits, action 0: a random amount
    between the two integer params) and COLLECTIBLE_REPAIR (DoInstantRepair,
    action 7), at indices that spin in place. Every index in between is a
    one-line "dummy". Race respawn brings all three back."""
    for d in GRAF_DIRS:
        for name, colour in (("CIRCLES", "yellow"), ("SQUARES", "cyan"), ("DIAMONDS", "magenta")):
            t.image(d + "/POWERUPS", name + ".PIX", 16, 64, fill=colour)
        t.image(d + "/POWERUPS", "TESTICON.PIX", 16, 16, fill="green")
        t.image(d + "/POWERUPS", "CASHICON.PIX", 16, 16, fill="yellow")
        t.image(d + "/POWERUPS", "FIXICON.PIX", 16, 16, fill="red")

    def powerup(name, icon, action, ints):
        return [
            name,
            v(icon, "icon pixelmap"),
            v(0, "fizzle type"),
            v(-1, "time limit: instantaneous"),
            v(0, "initial value: not key operable"),
            v(action, "action index (-1 = none)"),
            v(0, "number of float params"),
            v(len(ints), "number of integer params"),
        ] + [v(i, "integer param") for i in ints] + [
            v(0, "group inclusion"),
            v(-1, "pratcam sequence"),
            v(0, "network flags"),
        ]

    lines = [v(COLLECTIBLE_REPAIR + 1, "number of powerups"), "// powerup 0"]
    lines += powerup("Test powerup", "TESTICON", -1, [])
    lines += ["dummy"] * (COLLECTIBLE_CASH - 1)
    lines += ["// powerup %d" % COLLECTIBLE_CASH] + powerup("Cash", "CASHICON", 0, [500, 1500])
    lines += ["// powerup %d" % COLLECTIBLE_REPAIR] + powerup("Repair", "FIXICON", 7, [])
    lines += [
        v(1, "number of respawn specs"),
        v(3, "respawn spec 0: number of index groups"),
        v(0, "powerup index"),
        v(COLLECTIBLE_CASH, "powerup index"),
        v(COLLECTIBLE_REPAIR, "powerup index"),
        v("30,60", "min,max seconds between network auto-goodies"),
        v(0, "number of network auto-goodies"),
    ]
    t.text("POWERUP.TXT", lines)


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
# Entry 0 is the player's own car: the new-game state owns opponent 0's car
# (cars_available[0] = 0) and ChooseOpponent never races the player's entry.
# The rest are one per other vehicle kind in VEHICLES; RACE_OPPONENTS races
# them all, so every race shows each kind.
OPPONENTS = [
    ("Test Player", "PLAYER", "Test Car", "TESTCAR.TXT"),  # PLAYER_VEHICLE
    ("Test Driver One", "ONE", "Test Pickup", "PICKUP.TXT"),
    ("Test Driver Two", "TWO", "Test Off-roader", "OFFROAD.TXT"),
    ("Test Driver Three", "THREE", "Test Lorry", "LORRY.TXT"),
    # Extra vehicles that use the detailed two-door carart menu pictures.
    ("Test Driver Four", "FOUR", "Test Coupe", "COUPE.TXT"),
    ("Test Driver Five", "FIVE", "Test Hatchback", "HATCHBACK.TXT"),
    ("Test Driver Six", "SIX", "Test Flatbed", "FLATBED.TXT"),
]
# ChooseOpponent loops forever when a race asks for more opponents than
# there are entries besides the player's.
RACE_OPPONENTS = len(OPPONENTS) - 1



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


# Laps in every race: two, so the second pass over the checkpoints (and the
# final-lap message) get exercised.
TRACK_LAPS = 2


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
        v(RACE_OPPONENTS, "opponent count, first race"),
        v(RACE_OPPONENTS, "opponent count, last race"),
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
            v(RACE_OPPONENTS, "number of opponents"),
            v(0, "number of explicit opponents"),
            v(0.5, "opponent nastiness"),
            v(-1, "powerup exclusions (none; list ends with a negative)"),
            v(0, "no time awards"),
            v(boundary, "is boundary (mission) race"),
            v(0, "race type: classic (laps, peds or wasting)"),
            v("120,120,120", "initial timer, each skill level"),
            v(TRACK_LAPS, "number of laps"),
            v("100,100,100", "completion bonus"),
            v("100,100,100", "completion bonus, all peds"),
            v("100,100,100", "completion bonus, all opponents"),
            "A synthetic race for engine tests.",
            v(0, "expansion pack race"),
        ]
    lines.append("END")
    for name in ("RACES.TXT", "NETRACES.TXT", "PEDRACES.TXT"):
        t.text(name, lines)


# The synthetic track: a flat square of grass, TRACK_HALF units from the
# centre each way (1 unit = 6.9 m), crossed by a winding road circuit with
# esses, a hairpin and an infield shortcut, five checkpoint gates, scenery
# and props. The shape and where everything stands is in track.py (LAYOUT);
# this file turns it into files. A perimeter of woods and mountains (see
# "Perimeter blockers" below) closes the square so cars cannot reach its
# edge. A bright cartoon daytime look: flat, saturated colours that contrast
# with each other.
TRACK_NAME = "TESTTRK"
TRACK_HALF = track.TRACK_HALF
# Half-unit tiles, so the curved road and kerbs have fairly crisp edges.
TRACK_TILES = int(2 * TRACK_HALF * 2)
SKY_SIZE = (128, 48)  # sky texture, wrapped twice around the horizon
# Grid start on the left straight, cars facing -z along the road.
TRACK_START = track.TRACK_START
# Scenery: (x, z, wall colour) houses and (x, z) trees.
TRACK_HOUSES = track.LAYOUT.houses
TRACK_TREES = track.LAYOUT.trees
# Ground and scenery colours (material name -> RGB).
TRACK_COLOURS = {
    "GRASS.MAT": 0x5DBB4B, "GRASS2.MAT": 0x6CCB58, "ROAD.MAT": 0x8A8F98,
    "KERBRED.MAT": 0xE53935, "KERBWHT.MAT": 0xFFFFFF, "FINISH.MAT": 0x202020, "ROOF.MAT": 0xC0392B,
    "TRUNK.MAT": 0x8B5A2B, "LEAVES.MAT": 0x2E9E3E,
    "SHOPWALL.MAT": 0xF48FB1, "AWNING.MAT": 0x26A69A, "BARNWALL.MAT": 0xB5651D,
    # Perimeter: forest floor and bare rock under the woods / mountains (unlit
    # ground like the grass, and neither is GRASS2.MAT, so peds never spawn
    # in the thicket or inside the mountains), then the lit mountain parts.
    "FOREST.MAT": 0x2F7A3A, "ROCKGND.MAT": 0x7A6F66,
    "PINE.MAT": 0x1F6B33, "CLIFF.MAT": 0x8C7B6B, "ROCK.MAT": 0x6F6259, "SNOW.MAT": 0xF4F8FF,
}
# Ground materials are unlit flat colour; everything else in TRACK_COLOURS is lit.
# Includes FINISH (the finish-line paint on the road) and the perimeter bands.
UNLIT_GROUND = ("GRASS", "ROAD", "KERB", "FINISH", "FOREST", "ROCKGND")

# Perimeter blockers. Distances are "ring" distances (max(|x|, |z|)) from the
# track centre, so every band is a square ring that follows the ground's
# edge. From the inside out:
#   woods   WOODS_INNER..WALL_INNER: two staggered rows of pines (forest floor
#           tiles) that slow a car down and look like the edge of the map;
#   cliff   WALL_INNER..WALL_OUTER: a solid rock wall WALL_HEIGHT high, which
#           is what actually stops a car; WALL_OUTER is past the ground's
#           edge (TRACK_HALF), so nothing the car can drive on lies behind it;
#   peaks   snow-capped mountains standing on the cliff, so the wall reads as
#           a mountain range and a car launched off a ramp or a crash cannot
#           clear it.
# Everything stays inside the minimap image (see MAP_SCALE).
WOODS_INNER = 27.0
WALL_INNER = 28.0
WALL_OUTER = 32.0
WALL_HEIGHT = 1.5      # 10 m: well above anything a car's jump reaches
WALL_SEGMENT = 3.0     # wall pieces are this long: the renderer drops huge polygons
PEAK_STEP = 4.5        # distance between mountain peaks along a side
PEAK_WIDTH, PEAK_DEPTH = 6.0, 4.0
PEAK_HEIGHTS = (2.4, 3.3, 2.8, 3.9, 3.0)  # repeating, so the skyline varies
PINE_SPACING = 0.9     # along a row; the rows are offset by half of it, so no straight gap is left
PINE_ROWS = (26.9, 27.55)
# Houses are 1.5 units wide at most, so pines keep this far from a house's
# centre (a pine is 0.6 wide at the foot).
PINE_HOUSE_CLEARANCE = 1.3
PINE_TREE_CLEARANCE = 0.5
# Shops (beyond the right-hand straight, open towards it: -x) and barns
# (beyond the top straight, open towards it: +z), 8 m square and 5 m high:
# (x, z) of the centre. The open side is closed by a breakable shop window or
# plank wall, so a car can smash its way in. The roof is above the chase
# camera (about 3.5 m up), which otherwise ends up above it, looking through.
SHED_HALF = track.SHED_HALF
SHED_HEIGHT = 0.72
TRACK_SHOPS = track.TRACK_SHOPS
TRACK_BARNS = track.TRACK_BARNS

# Props: models in PROPS.DAT, each with its origin on the ground. Colours of
# every prop material (also written to GROUND.MAT, the track's material file).
PROP_COLOURS = {
    "LAMPPOST.MAT": 0x455A64, "LAMPHEAD.MAT": 0xFFF59D,
    "SIGNPOST.MAT": 0x9E9E9E, "SIGNFACE.MAT": 0x1E63D6, "SIGNMARK.MAT": 0xFFFFFF,
    "POLERED.MAT": 0xE53935, "POLEWHT.MAT": 0xFFFFFF,
    "BIN.MAT": 0x2E7D32, "BINLID.MAT": 0x263238,
    "SHOPGLAS.MAT": 0x9BD7F5, "PLANKS.MAT": 0xC68642, "FENCE.MAT": 0xFFFFFF,
    "COIN.MAT": 0xFFC107, "TOOLBOX.MAT": 0xE53935, "HANDLE.MAT": 0x263238,
    # Shard materials: what the smashed glass, planks and fence fly apart into.
    "GLASSHRD.MAT": 0xCFEFFF, "WOODSHRD.MAT": 0x8D5A2B, "FENCESHR.MAT": 0xF0F0F0,
}


def prop_mesh(kind):
    """The model of one prop kind as a brfile.Mesh, origin on the ground at
    its foot. Hittable non-cars: LAMP (5 m street lamp), SIGN (road sign),
    POLE (striped 2.5 m pole), BIN (1 m trash bin). Breakables: SHOPGLAS (a
    shop window, in the x = 0 plane), PLANKS (a barn's plank wall, in the
    z = 0 plane), FENCE (a 1-unit picket fence section along x).
    Collectibles: COIN and TOOLBOX, floating above their origin."""
    m = brfile.Mesh()
    if kind == "LAMP":
        m.box((-0.015, 0, -0.015), (0.015, 0.7, 0.015), "LAMPPOST.MAT")
        m.box((-0.035, 0.7, -0.035), (0.035, 0.76, 0.035), "LAMPHEAD.MAT")
    elif kind == "SIGN":
        m.box((-0.008, 0, -0.008), (0.008, 0.3, 0.008), "SIGNPOST.MAT")
        m.box((-0.07, 0.3, -0.012), (0.07, 0.44, -0.008), "SIGNFACE.MAT")
        m.box((-0.025, 0.345, -0.014), (0.025, 0.395, -0.012), "SIGNMARK.MAT")
        m.box((-0.07, 0.3, 0.008), (0.07, 0.44, 0.012), "SIGNFACE.MAT")
        m.box((-0.025, 0.345, 0.012), (0.025, 0.395, 0.014), "SIGNMARK.MAT")
    elif kind == "POLE":
        for i in range(4):
            m.box((-0.02, 0.09 * i, -0.02), (0.02, 0.09 * (i + 1), 0.02), ("POLERED.MAT", "POLEWHT.MAT")[i % 2])
    elif kind == "BIN":
        m.box((-0.045, 0, -0.045), (0.045, 0.13, 0.045), "BIN.MAT")
        m.box((-0.05, 0.13, -0.05), (0.05, 0.145, 0.05), "BINLID.MAT")
    elif kind == "SHOPGLAS":
        m.box((-0.01, 0, -SHED_HALF), (0.01, SHED_HEIGHT, SHED_HALF), "SHOPGLAS.MAT")
    elif kind == "PLANKS":
        m.box((-SHED_HALF, 0, -0.015), (SHED_HALF, SHED_HEIGHT, 0.015), "PLANKS.MAT")
    elif kind == "FENCE":
        for x in (-0.45, -0.15, 0.15, 0.45):
            m.box((x - 0.012, 0, -0.008), (x + 0.012, 0.16, 0.008), "FENCE.MAT")
        for y in (0.05, 0.12):
            m.box((-0.5, y, -0.006), (0.5, y + 0.02, 0.006), "FENCE.MAT")
    elif kind == "COIN":
        m.cylinder_x((0, 0.1, 0), 0.05, 0.008, "COIN.MAT", sides=12)
    elif kind == "TOOLBOX":
        m.box((-0.05, 0.06, -0.03), (0.05, 0.11, 0.03), "TOOLBOX.MAT")
        m.box((-0.02, 0.11, -0.005), (0.02, 0.13, 0.005), "HANDLE.MAT")
    else:
        raise ValueError(kind)
    return m


def mesh_bounds(mesh):
    """(min, max) corners of a mesh's vertices."""
    return (tuple(min(p[k] for p in mesh.vertices) for k in range(3)),
            tuple(max(p[k] for p in mesh.vertices) for k in range(3)))


# Hittable non-cars, read by ReadNonCarMechanicsData (loading.c) from
# DATA/NONCARS/<name>.TXT. "index" is the non-car number: a track actor named
# "&<index, 2 digits>x<4 digits>" uses it. Masses in tonnes; snap: how far
# (degrees) it bends on its base before breaking off, 0 = standing loose;
# torque (kN m) needed to move it.
# shortcut: everything stands loose (snap 0). With a joint (snap > 0) the
# port treats the object as an immovable wall at any torque, so give lamps,
# signs and poles their snap back once that engine path is fixed.
NON_CARS = [
    dict(index=1, model="LAMP", mass=0.3, snap=0.0, torque=8.0),
    dict(index=2, model="SIGN", mass=0.08, snap=0.0, torque=3.0),
    dict(index=3, model="POLE", mass=0.1, snap=0.0, torque=4.0),
    dict(index=4, model="BIN", mass=0.04, snap=0.0, torque=0.5),
]
# Placements (model, x, z), all chosen in track.py: lamps along the outside of
# the main loop, signs before each bend and on the shortcut, poles at each
# bend's apex and either side of each checkpoint gate, and bins on the verges.
TRACK_NON_CARS = (
    [("LAMP", x, z) for x, z in track.LAYOUT.lamps]
    + [("SIGN", x, z) for x, z in track.LAYOUT.signs]
    + [("POLE", x, z) for x, z in track.LAYOUT.poles + track.LAYOUT.gate_poles]
    + [("BIN", x, z) for x, z in track.LAYOUT.bins]
)

# Breakables, one smashable spec each (ReadSmashableEnvironment, world.c),
# triggered by model: the spec names a model identifier ending ".DAT", and
# every track actor using that model is smashed on its own. Removed on a hit
# at least "threshold" hard, flying apart into shards of "shard".
SMASHABLES = [
    dict(model="SHOPGLAS", shard="GLASSHRD.MAT", threshold=0.01),
    dict(model="PLANKS", shard="WOODSHRD.MAT", threshold=0.02),
    dict(model="FENCE", shard="FENCESHR.MAT", threshold=0.005),
]
# (model, x, z): a window on every shop's open side, a plank wall on every
# barn's, and picket fences along the outer verge of the bottom straight
# (with a gap to drive through).
TRACK_SMASHABLES = (
    [("SHOPGLAS", x - SHED_HALF, z) for x, z in TRACK_SHOPS]
    + [("PLANKS", x, z + SHED_HALF) for x, z in TRACK_BARNS]
    + [("FENCE", x + 0.5, track.FENCE_Z) for x in track.FENCE_XS]
)

# Collectibles: powerups in POWERUP.TXT (indices 66..85 spin in place,
# SetSpinningPowerup), placed as track actors named "&<pound><index>...".
COLLECTIBLE_CASH, COLLECTIBLE_REPAIR = 66, 67
TRACK_COLLECTIBLES = (
    [("COIN", COLLECTIBLE_CASH, x, z) for x, z in track.LAYOUT.coins]
    + [("TOOLBOX", COLLECTIBLE_REPAIR, x, z) for x, z in TRACK_SHOPS + track.LAYOUT.toolboxes]
    + [("COIN", COLLECTIBLE_CASH, x, z) for x, z in TRACK_BARNS]
)


def track_ground_material(x, z, i, j):
    """Ground material for the tile centred at (x, z), tile indices (i, j).

    Rock under the cliff and mountains, forest floor under the woods; inside
    that ring the v2 track layout in ``track.ground_material`` (road,
    kerbs, finish line, grass checkerboard) wins."""
    ring = max(abs(x), abs(z))
    if ring >= WALL_INNER:
        return "ROCKGND.MAT"
    if ring >= WOODS_INNER:
        return "FOREST.MAT"
    return track.ground_material(x, z, i, j)


def ring_points(distance, step, offset=0.0):
    """Points spaced ``step`` apart around the square ring ``distance`` from
    the centre, as (x, z). Each side runs from one corner (exclusive) to the
    next, so no point is listed twice; ``offset`` shifts the pattern along
    the ring's sides."""
    count = int(round(2 * distance / step))
    pts = []
    for k in range(count):
        a = -distance + (k * 2 * distance / count + offset) % (2 * distance)
        pts += [(a, -distance), (distance, a), (-a, distance), (-distance, -a)]
    return pts


def perimeter_pines():
    """(x, z) of every pine in the woods: PINE_ROWS rings of PINE_SPACING,
    each ring shifted half a step from the one before, minus the spots that
    a house, tree, shop or barn already occupies."""
    pines = []
    # Shops / barns sit near the edge of the v2 track (ring ~26.8); their
    # footprints reach into the woods band, so leave the same gap as for houses.
    sheds = list(TRACK_SHOPS) + list(TRACK_BARNS)
    for row, distance in enumerate(PINE_ROWS):
        for x, z in ring_points(distance, PINE_SPACING, row * PINE_SPACING / 2):
            near_house = any(abs(x - hx) < PINE_HOUSE_CLEARANCE and abs(z - hz) < PINE_HOUSE_CLEARANCE
                             for hx, hz, _ in TRACK_HOUSES)
            near_tree = any(abs(x - tx) < PINE_TREE_CLEARANCE and abs(z - tz) < PINE_TREE_CLEARANCE
                            for tx, tz in TRACK_TREES)
            near_shed = any(abs(x - sx) < PINE_HOUSE_CLEARANCE and abs(z - sz) < PINE_HOUSE_CLEARANCE
                            for sx, sz in sheds)
            if not (near_house or near_tree or near_shed):
                pines.append((x, z))
    return pines


def add_pyramid(mesh, centre, half_x, half_z, y0, y1, material):
    """A four-sided pyramid with a rectangular base at height ``y0`` and its
    apex at height ``y1`` over ``centre`` (x, z)."""
    cx, cz = centre
    base = [(cx + sx * half_x, y0, cz + sz * half_z) for sx, sz in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    mesh.convex(base + [(cx, y1, cz)], [(0, 1, 2, 3)] + [(k, (k + 1) % 4, 4) for k in range(4)], material)


def add_perimeter(mesh):
    """Close the ground square with the perimeter blockers (see WOODS_INNER):
    the rock wall as boxes of at most WALL_SEGMENT, mountain peaks with snow
    caps on it, and the pines in front. The east / west walls stop at the
    ends of the north / south ones, so the ring has no overlaps and no gap."""
    n = int(math.ceil(2 * WALL_OUTER / WALL_SEGMENT))
    for k in range(n):
        a0 = -WALL_OUTER + 2 * WALL_OUTER * k / n
        a1 = -WALL_OUTER + 2 * WALL_OUTER * (k + 1) / n
        for sign in (-1, 1):
            lo, hi = sorted((sign * WALL_INNER, sign * WALL_OUTER))
            mesh.box((a0, 0, lo), (a1, WALL_HEIGHT, hi), "CLIFF.MAT")
    n = int(math.ceil(2 * WALL_INNER / WALL_SEGMENT))
    for k in range(n):
        a0 = -WALL_INNER + 2 * WALL_INNER * k / n
        a1 = -WALL_INNER + 2 * WALL_INNER * (k + 1) / n
        for sign in (-1, 1):
            lo, hi = sorted((sign * WALL_INNER, sign * WALL_OUTER))
            mesh.box((lo, 0, a0), (hi, WALL_HEIGHT, a1), "CLIFF.MAT")
    mid = (WALL_INNER + WALL_OUTER) / 2
    peaks = []  # (centre x, centre z, half x, half z)
    steps = int(WALL_INNER // PEAK_STEP)
    for k in range(-steps, steps + 1):
        a = k * PEAK_STEP
        peaks += [(a, -mid, PEAK_WIDTH / 2, PEAK_DEPTH / 2), (a, mid, PEAK_WIDTH / 2, PEAK_DEPTH / 2),
                  (-mid, a, PEAK_DEPTH / 2, PEAK_WIDTH / 2), (mid, a, PEAK_DEPTH / 2, PEAK_WIDTH / 2)]
    peaks += [(sx * mid, sz * mid, PEAK_DEPTH / 2, PEAK_DEPTH / 2) for sx in (-1, 1) for sz in (-1, 1)]
    for i, (px, pz, hx, hz) in enumerate(peaks):
        top = PEAK_HEIGHTS[i % len(PEAK_HEIGHTS)]
        add_pyramid(mesh, (px, pz), hx, hz, WALL_HEIGHT, top, "ROCK.MAT")
        # The snow cap is the top third of the same pyramid, grown a little
        # so its faces do not fight the rock's for the same pixels.
        f = 2.0 / 3.0
        add_pyramid(mesh, (px, pz), hx * (1 - f) * 1.04, hz * (1 - f) * 1.04,
                    WALL_HEIGHT + f * (top - WALL_HEIGHT) - 0.02, top + 0.01, "SNOW.MAT")
    for x, z in perimeter_pines():
        add_pyramid(mesh, (x, z), 0.3, 0.3, 0.0, 0.55, "PINE.MAT")
        add_pyramid(mesh, (x, z), 0.2, 0.2, 0.4, 0.85, "PINE.MAT")


def track_mesh():
    """The whole track as one brfile.Mesh: the tiled ground, then houses
    (wall box plus gable roof), trees (trunk plus diamond crown), shops and
    barns, and the perimeter woods and mountains. Scenery is part of the
    track model so cars collide with it."""
    h, n = TRACK_HALF, TRACK_TILES
    step = 2 * h / n
    mesh = brfile.Mesh()
    # A grid of small squares rather than one big quad: the renderer drops
    # polygons far larger than the view.
    mesh.vertices = [(-h + step * i, 0.0, -h + step * j) for j in range(n + 1) for i in range(n + 1)]
    mesh.materials = list(TRACK_COLOURS)
    for j in range(n):
        for i in range(n):
            a, b = j * (n + 1) + i, j * (n + 1) + i + 1
            c, e = a + n + 1, b + n + 1
            # Wound so the normals point up (+y), as the engine's floor test expects.
            mesh.faces += [(a, c, b), (b, c, e)]
            mat = track_ground_material(-h + step * (i + 0.5), -h + step * (j + 0.5), i, j)
            mesh.face_materials += [mesh.materials.index(mat) + 1] * 2
    for x, z, colour in TRACK_HOUSES:
        wall = "WALL%06X.MAT" % colour
        # A 10 m square house: 3.8 m walls, ridge at 6.5 m.
        mesh.box((x - 0.75, 0, z - 0.75), (x + 0.75, 0.55, z + 0.75), wall)
        mesh.roof_x((x - 0.85, 0.55, z - 0.85), (x + 0.85, 0.55, z + 0.85), 0.95, "ROOF.MAT")
    for x, z in TRACK_TREES:
        # An 8 m tree: 3 m trunk under a crown 5 m across.
        mesh.box((x - 0.06, 0, z - 0.06), (x + 0.06, 0.45, z + 0.06), "TRUNK.MAT")
        mesh.diamond((x, 0.8, z), 0.35, 0.4, "LEAVES.MAT")
    add_perimeter(mesh)
    # Shops and barns: three walls and a roof, open on the side facing the
    # road, where a separate breakable actor (shop window, plank wall) closes it.
    s = SHED_HALF
    for x, z in TRACK_SHOPS:  # open towards -x
        mesh.box((x + s - 0.04, 0, z - s), (x + s, SHED_HEIGHT, z + s), "SHOPWALL.MAT")
        for side in (-1, 1):
            mesh.box((x - s, 0, z + side * s - (0.04 if side > 0 else 0)),
                     (x + s, SHED_HEIGHT, z + side * s + (0.04 if side < 0 else 0)), "SHOPWALL.MAT")
        mesh.box((x - s - 0.05, SHED_HEIGHT, z - s - 0.05), (x + s + 0.05, SHED_HEIGHT + 0.05, z + s + 0.05), "AWNING.MAT")
    for x, z in TRACK_BARNS:  # open towards +z
        mesh.box((x - s, 0, z - s), (x + s, SHED_HEIGHT, z - s + 0.04), "BARNWALL.MAT")
        for side in (-1, 1):
            mesh.box((x + side * s - (0.04 if side > 0 else 0), 0, z - s),
                     (x + side * s + (0.04 if side < 0 else 0), SHED_HEIGHT, z + s), "BARNWALL.MAT")
        mesh.roof_x((x - s - 0.05, SHED_HEIGHT, z - s - 0.05), (x + s + 0.05, SHED_HEIGHT, z + s + 0.05),
                    SHED_HEIGHT + 0.3, "ROOF.MAT")
    return mesh


def track_materials():
    """Material dicts for every name track_mesh uses. Ground is unlit (flat
    colour, as bright as the colour itself); scenery is lit but flat-shaded
    so each face of a box reads as its own shade."""
    mats = [dict(name=k, colour=c, flags=0) for k, c in TRACK_COLOURS.items()
            if k.startswith(UNLIT_GROUND)]
    lit = dict(TRACK_COLOURS, **{"WALL%06X.MAT" % c: c for _, _, c in TRACK_HOUSES}, **PROP_COLOURS)
    mats += [dict(name=k, colour=c, flags=brfile.BR_MATF_LIGHT, ka=0.7, kd=0.5)
             for k, c in lit.items() if not k.startswith(UNLIT_GROUND)]
    return mats


def non_car_text(spec):
    """Lines of NONCARS/<model>.TXT for one NON_CARS entry, in
    ReadNonCarMechanicsData's version-100 order: the collision box comes from
    the prop's model, the centre of mass sits half way up it and the joint it
    snaps off (when snap is non-zero) is at its foot."""
    (x0, y0, z0), (x1, y1, z1) = mesh_bounds(prop_mesh(spec["model"]))
    return [
        v(100, "version"),
        v(spec["index"], "non-car number"),
        v("0,%.4f,0" % ((y0 + y1) / 2), "centre of mass"),
        v("0,0,0", "centre of mass when attached (the joint)"),
        v(1, "number of bounding shapes"),
        "polyhedron",
        v(8, "number of points"),
    ] + [v("%.4f,%.4f,%.4f" % (x, y, z), "corner") for x in (x0, x1) for y in (y0, y1) for z in (z0, z1)] + [
        v("%s,%s" % (spec["mass"], spec["mass"]), "mass unattached, attached (tonnes)"),
        v("%.4f,%.4f,%.4f" % (z1 - z0, x1 - x0, y1 - y0), "angular momentum length, width, height"),
        v(spec["snap"], "bend angle before snapping (degrees, 0 = loose)"),
        v(spec["torque"], "torque needed to move it (kN m)"),
        v(1, "number of shrapnel materials"),
        "%d,%d,%d" % rgb_tuple(PROP_COLOURS[prop_mesh(spec["model"]).materials[0]]),
    ]


def smash_spec_lines(spec):
    """Lines of one smashable spec in the track file (ReadSmashableEnvironment,
    world.c): model trigger, "remove" mode, one shower of shards cut from the
    smashed model's own faces (ReadShrapnelSpec), and no sounds, explosion,
    slick, side effects, award or race variables."""
    return [
        v(0, "flags"),
        v(spec["model"] + ".DAT", "trigger: model"),
        v("remove", "mode"),
        v(spec["threshold"], "removal threshold"),
        v(0, "number of sounds"),
        v(1, "number of shrapnel showers"),
        v("shards", "shrapnel type"),
        v("0.5,2", "min,max speed"),
        v(0.6, "impactee velocity factor"),
        v(1.0, "random velocity max"),
        v(1.0, "random up velocity max"),
        v(0.5, "random normal velocity max"),
        v(10, "random spin rate max"),
        v("2,4", "min,max lifetime (seconds)"),
        v(0.004, "longest shard edge, squared"),
        v(0, "shard flags"),
        v(spec["shard"], "shard material"),
        v(0, "number of explosion groups"),
        v("none", "slick"),
        v(0, "number of non-car cuboid activations"),
        v(0, "number of side effects"),
        v(0, "extension flags"),
        v(0, "room turn-on code"),
        v("none", "award"),
        v(0, "number of race variable changes"),
        v(0, "reserved"),
        v(0, "reserved"),
        v(0, "reserved"),
        v(0, "reserved"),
    ]


def track_prop_actors():
    """Children of the track column for every placed prop, as actor_chunks
    dicts. Names carry the engine's meaning: "&NNx####" a non-car of number
    NN (FindNonCarsCB, brucetrk.c; #### is renumbered at load), "&<pound>NN"
    the collectible powerup NN, and anything else is looked up only by its
    model (smashables)."""
    index = {s["model"]: s["index"] for s in NON_CARS}
    actors = [dict(name="&%02dx%04d.ACT" % (index[m], i), model=m, translation=(x, 0.0, z))
              for i, (m, x, z) in enumerate(TRACK_NON_CARS)]
    actors += [dict(name="%s%03d.ACT" % (m[:5], i), model=m + ".DAT", translation=(x, 0.0, z))
               for i, (m, x, z) in enumerate(TRACK_SMASHABLES)]
    actors += [dict(name="&\xa3%02d%04d.ACT" % (p, i), model=m, translation=(x, 0.0, z))
               for i, (m, p, x, z) in enumerate(TRACK_COLLECTIBLES)]
    return actors


def sky_pixels(width, height):
    """RGB rows of the sky texture: a blue gradient, lighter towards the
    horizon (the bottom row), with a few puffy white clouds made of
    overlapping circles."""
    top, bottom = (0x3D, 0x8E, 0xE0), (0xA8, 0xDA, 0xF8)
    clouds = [(cx + dx, cy + dy, r) for cx, cy in ((20, 18), (70, 12), (108, 24))
              for dx, dy, r in ((0, 0, 7), (-7, 3, 5), (7, 3, 5), (3, -4, 5))]
    rows = []
    for y in range(height):
        f = y / (height - 1)
        sky = tuple(int(top[k] + (bottom[k] - top[k]) * f) for k in range(3))
        for x in range(width):
            cloud = any((x - cx) ** 2 + (y - cy) ** 2 <= r * r for cx, cy, r in clouds)
            rows.append((0xFF, 0xFF, 0xFF) if cloud else sky)
    return rows


# Track map image (map_pixels) and the world -> map transform in TESTTRK.TXT:
# map pixel = (MAP_SCALE * x + MAP_W / 2, MAP_SCALE * z + MAP_H / 2). The
# minimap copies a window around the player's map position out of this image
# (MapOverlay, displays.c) and blanks it when that position is off the image,
# so the image must cover the whole track at this scale.
MAP_W, MAP_H = 640, 480
MAP_SCALE = 7  # pixels per world unit (6.9 m)
MAP_OUTSIDE = (24, 48, 30)  # beyond the track's edge


def map_pixels():
    """RGB rows of the top-down map: the ground colours over the track (the
    road loop and kerbs; one colour for both grass shades, the woods and the
    rock ring around them), dark beyond the mountains."""
    h = TRACK_HALF
    rows = []
    for py in range(MAP_H):
        z = (py + 0.5 - MAP_H / 2) / MAP_SCALE
        for px in range(MAP_W):
            x = (px + 0.5 - MAP_W / 2) / MAP_SCALE
            if abs(x) > WALL_OUTER or abs(z) > WALL_OUTER:
                rows.append(MAP_OUTSIDE)
                continue
            if abs(x) > h or abs(z) > h:
                # Rock band past the ground mesh, under the cliff / mountains.
                rows.append(rgb_tuple(TRACK_COLOURS["ROCKGND.MAT"]))
                continue
            m = track_ground_material(x, z, int((x + h) * 2), int((z + h) * 2))
            rows.append(rgb_tuple(TRACK_COLOURS["GRASS.MAT" if m == "GRASS2.MAT" else m]))
    return rows


def rgb_tuple(colour):
    """0xRRGGBB -> (r, g, b)."""
    return (colour >> 16) & 0xFF, (colour >> 8) & 0xFF, colour & 0xFF


# Seconds added to the race timer at each checkpoint, per skill level.
CHECKPOINT_TIMER = 20
# How far (units) from a path section's centre line an opponent may be and
# still count as on it: the road plus its kerbs.
PATH_WIDTH = track.REACH


def gen_track(t):
    """DATA/RACES/TESTTRK/: everything LoadTrack (world3.c) reads for the
    track every race in RACES uses.

    The directory holds TESTTRK.TXT (the race description), the ground model
    and its material (loaded from every .DAT / .MAT in the directory by
    LoadTrackModels / LoadTrackMaterials), a PIX16 map image found by
    identifier, and TESTTRK.ACT, the track actor: one track column (see
    below). The ground model keeps its faces (KEEP_ORIGINAL) because
    ExtractColumns scans them before LoadTrack prepares the track models.
    TESTTRK.TXT follows LoadTrack's read order. It lists the smashable specs
    (SMASHABLES) and the non-car files (NON_CARS, written to DATA/NONCARS);
    the other optional lists (peds, funk, groove, special volumes, sounds,
    material modifiers, splashes) are empty. PROPS.DAT holds the models of
    every placed prop: hittable non-cars, breakables and collectibles."""
    d = "RACES/" + TRACK_NAME
    t.binary(d + "/GROUND.DAT", brfile.file_info(brfile.FILE_TYPE_MODEL)
             + track_mesh().chunks("GROUND", flags=brfile.BR_MODF_KEEP_ORIGINAL))
    t.binary(d + "/GROUND.MAT", brfile.material_file(track_materials()))
    # Every .DAT in the track directory is loaded, so the prop models sit
    # beside the ground. Smashables are found by a model identifier ending
    # ".DAT" (a model trigger in ReadSmashableEnvironment).
    smash_models = {s["model"] for s in SMASHABLES}
    props = brfile.file_info(brfile.FILE_TYPE_MODEL)
    for kind in [s["model"] for s in NON_CARS] + sorted(smash_models) + ["COIN", "TOOLBOX"]:
        props += prop_mesh(kind).chunks(kind + ".DAT" if kind in smash_models else kind)
    t.binary(d + "/PROPS.DAT", props)
    for spec in NON_CARS:
        t.text("NONCARS/%s.TXT" % spec["model"], non_car_text(spec))
    # Root identifier "<columns x> <columns z> <extra room> <non-car count>"
    # makes ExtractColumns split the track into columns; each child named
    # "<x> <z>" is one column, which the race renderer (actor_0x4) draws.
    # The props are children of the column, where ProcessModelsCB finds them.
    t.binary(d + "/%s.ACT" % TRACK_NAME, brfile.actor_file(dict(
        name="1 1 0.000 %d" % len(TRACK_NON_CARS),
        children=[dict(name="0 0", model="GROUND", children=track_prop_actors())])))
    t.image(d, "TESTMAP", MAP_W, MAP_H, rgb=map_pixels())
    t.image(d, "TESTSKY", SKY_SIZE[0], SKY_SIZE[1], rgb=sky_pixels(*SKY_SIZE))

    quads = track.checkpoint_quads()
    assert len(quads) <= track.MAX_CHECKPOINTS
    path_nodes, path_sections = track.path_graph()
    lines = [
        # Version 1 adds the global lighting block (ReadGlobalLightingInfo).
        # Without it the lighting stays zero: in 16-bit modes
        # SmoothificateWorldMaterial gives every track material ka/kd from
        # here, so the whole world renders nearly black.
        "VERSION 1",
        v("255,250,235", "directional light colour (warm white sun)"),
        v("0.65,0.45", "ambient, diffuse when plaything ambient is 0"),
        v("0.65,0.45", "ambient, diffuse when plaything ambient is 1"),
        v("0.65,0.45", "ambient, diffuse otherwise (all track materials)"),
        v("%s,%s,%s" % TRACK_START, "grid start"),
        v(0, "grid direction (yaw, degrees)"),
        v(len(quads), "number of checkpoints"),
    ]
    for k, quad in enumerate(quads):
        lines += [v("%d,%d,%d" % ((CHECKPOINT_TIMER,) * 3), "checkpoint %d: timer increment, each skill level" % (k + 1)),
                  v(1, "checkpoint %d: number of quads" % (k + 1))]
        lines += [v("%.3f,%.3f,%.3f" % p, "quad point %d" % i) for i, p in enumerate(quad)]
    lines += [
        v(len(SMASHABLES), "number of smashable specs"),
    ]
    for spec in SMASHABLES:
        lines += smash_spec_lines(spec)
    lines += [
        # Peds spawn on the light grass squares (ReadPedSpecs): movement
        # profile 0, ped group 0, density per 100 square metres, no
        # exclusion or exception materials, so they wander onto the road.
        v(1, "number of ped spawn specs"),
        "GRASS2.MAT", v(0, "movement index"), v(0, "group index"), v(1.0, "peds per 100 square metres"),
        v(0, "exclusion materials"), v(0, "exception materials"),
        v("TESTADD.DAT", "additional models and actors (none exist)"),
        v("TESTSKY", "sky texture"),
        v(2, "sky horizontal repetitions"),
        v(30, "sky vertical size (degrees)"),
        v(SKY_SIZE[1], "horizon position (pixels below top): the bottom row"),
        v("none", "depth cue mode"),
        v("7,0", "degree of depth cue"),
        v("0,0,0", "depth cue colour"),
        v(0, "default engine noise"),
        v(0, "number of special volumes"),
        v(2, "number of sound generators (ReadSoundGenerators, sound.c)"),
        "POINT", v("%.1f,1.0,%.1f" % (TRACK_START[0] + 2.0, TRACK_START[2] - 4.0), "generator 0: position"),
        "RANDOM", v("3.0,8.0", "random gap between sounds (seconds)"),
        v(20, "max deviation percent"),
        v(2, "number of sound alternatives"),
        v(sounds.AMBIENT_DRIP, "sound id"), v(sounds.AMBIENT_BIRDS, "sound id"),
        "POINT", v("0.0,1.0,0.0", "generator 1: position (track centre)"),
        "CONTINUOUS", v(0, "max deviation percent"),
        v(1, "number of sound alternatives"),
        v(sounds.AMBIENT_WIND, "sound id"),
        v("none", "default windscreen"),
        v("none", "windscreen in darkness"),
        v("none", "windscreen in fog"),
        v(0, "number of special screen areas"),
        v("TESTMAP", "map pixelmap"),
        # World -> map: x and z onto the map image, centred (see MAP_SCALE).
        v("%d,0,0" % MAP_SCALE, "map matrix row 0"),
        v("0,0,0", "map matrix row 1"),
        v("0,%d,0" % MAP_SCALE, "map matrix row 2"),
        v("%d,%d,0" % (MAP_W // 2, MAP_H // 2), "map matrix row 3"),
        "START OF FUNK",
        "END OF FUNK",
        "START OF GROOVE",
        "END OF GROOVE",
        "START OF OPPONENT PATHS",
        v(len(path_nodes), "number of path nodes"),
    ]
    lines += [v("%.3f,%.3f,%.3f" % p, "node %d" % i) for i, p in enumerate(path_nodes)]
    lines.append(v(len(path_sections), "number of path sections"))
    for i, (a, b, speed, _) in enumerate(path_sections):
        lines.append(v("%d,%d,0,%d,0,%d,%s,0" % (a, b, speed, speed, PATH_WIDTH),
                       "section %d: nodes, min/max speed each way, width, type" % i))
    lines += [
        v(0, "number of cop start points"),
        "END OF OPPONENT PATHS",
        "START OF DRONE PATHS",
        v(0, "drone path version (0 = none)"),
        "END OF DRONE PATHS",
        v(0, "number of material modifiers"),
        v(len(NON_CARS), "number of non-car objects"),
    ]
    lines += ["%s.TXT" % s["model"] for s in NON_CARS]
    lines += [
        v(0, "number of smoke shade tables"),
        v(0, "number of network start points"),
        v(0, "number of splash types"),
        v(1.0, "yon multiplier"),
        TRACK_NAME + ".TXT",
    ]
    t.text("%s/%s.TXT" % (d, TRACK_NAME), lines)


# The synthetic vehicles, real-size in model units (WORLD_SCALE: 1 unit = 6.9 m),
# so physics and the chase camera behave as with ordinary cars. Each faces -z.
# Its collision box starts at y = 0: SetInitialPosition puts the actor origin
# on the ground, so anything below it starts inside the ground and the car sticks.
#   name      vehicle directory, model, actor and body material (<name>.MAT)
#   colour    body colour; extra: other named colours the parts use
#   min, max  collision box (a polyhedron in the car file)
#   body_x    half width of the body; tyres stick out beyond it
#   radius    wheel radius; axles: z of each visible axle
#   wheels    the four physics wheels (x, z, steerable); front wheels are at -z
#   mass (tonnes), speed (red line in top gear), accel (in top gear), turn (min turning circle)
# SmoothificateCarMaterial lights cars at ka 0.6 + kd 0.2, so colours are picked extra bright.
# Optional menu_style / menu_paint: when set, gen_car_images draws the menu picture with
# carart.py instead of the flat box side view.
VEHICLES = [
    # Player default: still the flat box menu drawing (no menu_style).
    dict(name="TESTCAR", kind="car", colour=0xFF4030, extra={},
         min=(-0.16, 0.0, -0.3), max=(0.16, 0.16, 0.3), body_x=0.12, radius=0.045,
         axles=(-0.22, 0.22), wheels=[(-0.13, -0.22, 1), (0.13, -0.22, 1), (-0.13, 0.22, 0), (0.13, 0.22, 0)],
         mass=1.2, speed=150, accel=8.0, turn=6.0),
    # Older race opponents: same box meshes as before, now with carart menu pictures.
    # PICKUP shares the pickup style with FLATBED but uses blue paint so the menus differ.
    dict(name="PICKUP", kind="pickup", colour=0x2F80ED, extra={},
         menu_style="pickup", menu_paint="blue",
         min=(-0.17, 0.0, -0.38), max=(0.17, 0.235, 0.38), body_x=0.125, radius=0.05,
         axles=(-0.25, 0.25), wheels=[(-0.13, -0.25, 1), (0.13, -0.25, 1), (-0.13, 0.25, 0), (0.13, 0.25, 0)],
         mass=1.8, speed=140, accel=7.0, turn=7.0),
    dict(name="OFFROAD", kind="offroad", colour=0xFF8A1E, extra={},
         menu_style="offroad", menu_paint="orange",
         min=(-0.19, 0.0, -0.33), max=(0.19, 0.29, 0.33), body_x=0.13, radius=0.068,
         axles=(-0.21, 0.21), wheels=[(-0.14, -0.21, 1), (0.14, -0.21, 1), (-0.14, 0.21, 0), (0.14, 0.21, 0)],
         mass=2.0, speed=130, accel=7.0, turn=7.0),
    dict(name="LORRY", kind="lorry", colour=0x8E5CD9, extra={"CARGO": 0xF4F4F4},
         menu_style="lorry", menu_paint="purple",
         min=(-0.225, 0.0, -0.58), max=(0.225, 0.5, 0.58), body_x=0.16, radius=0.07,
         axles=(-0.45, 0.3, 0.45), wheels=[(-0.16, -0.45, 1), (0.16, -0.45, 1), (-0.16, 0.38, 0), (0.16, 0.38, 0)],
         mass=5.0, speed=110, accel=5.0, turn=10.0),
    # Extra stems: detailed two-door menu art. In-race meshes stay box geometry
    # for now; only the menu picture uses menu_style / menu_paint. Kept as
    # separate models from PICKUP / OFFROAD / LORRY above.
    dict(name="COUPE", kind="car", colour=0xFF4030, extra={},
         menu_style="coupe", menu_paint="red",
         min=(-0.16, 0.0, -0.3), max=(0.16, 0.16, 0.3), body_x=0.12, radius=0.045,
         axles=(-0.22, 0.22), wheels=[(-0.13, -0.22, 1), (0.13, -0.22, 1), (-0.13, 0.22, 0), (0.13, 0.22, 0)],
         mass=1.2, speed=155, accel=8.5, turn=6.0),
    dict(name="HATCHBACK", kind="car", colour=0x2F80ED, extra={},
         menu_style="hatchback", menu_paint="blue",
         min=(-0.16, 0.0, -0.3), max=(0.16, 0.18, 0.3), body_x=0.12, radius=0.045,
         axles=(-0.22, 0.22), wheels=[(-0.13, -0.22, 1), (0.13, -0.22, 1), (-0.13, 0.22, 0), (0.13, 0.22, 0)],
         mass=1.3, speed=145, accel=7.5, turn=6.5),
    dict(name="FLATBED", kind="pickup", colour=0xF0C020, extra={},
         menu_style="pickup", menu_paint="yellow",
         min=(-0.17, 0.0, -0.38), max=(0.17, 0.235, 0.38), body_x=0.125, radius=0.05,
         axles=(-0.25, 0.25), wheels=[(-0.13, -0.25, 1), (0.13, -0.25, 1), (-0.13, 0.25, 0), (0.13, 0.25, 0)],
         mass=1.8, speed=140, accel=7.0, turn=7.0),
]
PLAYER_VEHICLE = VEHICLES[0]
assert OPPONENTS[0][3] == PLAYER_VEHICLE["name"] + ".TXT", "opponent 0 must drive the player's car"
# Colours every vehicle shares; each gets its own copy (<name><part>.MAT) so
# per-car material changes (damage, wasting) stay on that car.
VEHICLE_PART_COLOURS = {"GLASS": 0x9BD7F5, "WINDOW": 0xDDF4FF, "TYRE": 0x202020, "HUB": 0xD0D0D0, "LIGHTS": 0xFFE14D}


def vehicle_colours(spec):
    """Material name -> RGB for one vehicle: its body, the shared parts and
    its extra colours, all named after the vehicle."""
    colours = {spec["name"] + ".MAT": spec["colour"]}
    for part, colour in list(VEHICLE_PART_COLOURS.items()) + list(spec["extra"].items()):
        colours["%s%s.MAT" % (spec["name"], part)] = colour
    return colours


def vehicle_cabin(spec):
    """(min, max) corners of the vehicle's glass cabin box, by kind."""
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    bx = spec["body_x"]
    return {
        "car": ((-0.1, 0.09, -0.08), (0.1, y1 - 0.015, 0.17)),
        "pickup": ((-0.11, 0.11, -0.17), (0.11, 0.21, 0.02)),
        "offroad": ((-0.12, 0.16, -0.1), (0.12, 0.255, z1 - 0.02)),
        "lorry": ((-bx + 0.01, 0.24, z0 + 0.01), (bx - 0.01, 0.34, z0 + 0.24)),
    }[spec["kind"]]


# Height of the headlights' bottom edge, by kind; the bumpers sit below it.
LIGHT_Y = {"car": 0.05, "pickup": 0.075, "offroad": 0.1, "lorry": 0.11}
# Detachable sub-parts of every vehicle: (identifier suffix, ease of
# detachment, detach type). Each becomes its own model and model
# actor (child of the car actor) and one "detach" entry in the .WAM file.
VEHICLE_PARTS = [
    ("fbmp", "easy", "fully_detach"),  # bumpers drop off
    ("rbmp", "easy", "fully_detach"),
    ("winf", "very easy", "fully_detach"),  # windows pop straight out
    ("winb", "very easy", "fully_detach"),
    ("winl", "very easy", "fully_detach"),
    ("winr", "very easy", "fully_detach"),
]


def vehicle_parts(spec):
    """{identifier: brfile.Mesh} of the detachable parts in VEHICLE_PARTS:
    chrome bumpers across the front (-z) and rear ends below the lights, and a
    pale window pane on each face of the cabin (windscreen at -z, back
    window, both sides), standing 5 mm proud of it. Identifiers are the
    lower-case car name plus the suffix, so cars sharing the opponents'
    model storage never clash, and LoadCarCrushDataEntry's 4-character
    minimum is always met."""
    n = spec["name"]
    (_, _, z0), (_, _, z1) = spec["min"], spec["max"]
    bx, ly = spec["body_x"], LIGHT_Y[spec["kind"]]
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    bump, pane, t, m = n + "HUB.MAT", n + "WINDOW.MAT", 0.005, 0.012
    boxes = {
        "fbmp": ((-bx - 0.01, ly - 0.04, z0), (bx + 0.01, ly - 0.005, z0 + 0.02), bump),
        "rbmp": ((-bx - 0.01, ly - 0.04, z1 - 0.02), (bx + 0.01, ly - 0.005, z1), bump),
        "winf": ((cx0 + m, cy0 + m, cz0 - t), (cx1 - m, cy1 - m, cz0), pane),
        "winb": ((cx0 + m, cy0 + m, cz1), (cx1 - m, cy1 - m, cz1 + t), pane),
        "winl": ((cx0 - t, cy0 + m, cz0 + m), (cx0, cy1 - m, cz1 - m), pane),
        "winr": ((cx1, cy0 + m, cz0 + m), (cx1 + t, cy1 - m, cz1 - m), pane),
    }
    meshes = {}
    for suffix, *_ in VEHICLE_PARTS:
        mesh = brfile.Mesh()
        mesh.box(*boxes[suffix])
        meshes[n.lower() + suffix] = mesh
    return meshes


def crush_text(spec):
    """Lines of CARS/<car>/<car>.WAM, the crush data LoadCarCrush (crush.c)
    reads for a VERSION 1 car: no crush limits, no bending, the split height
    and driver position, then one entry per actor. The body is "boring"
    (dents only); each VEHICLE_PARTS entry is a box-shaped "detach" part with
    no smashable materials."""
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    lines = ["VERSION 4"]
    for axis in "XYZ":
        lines += [v(0, "number of %s mins" % axis), v(0, "number of %s maxs" % axis)]
    lines += [
        v(1.5, "bendability factor"),
        v(z0, "bend point z min"),
        v(z1, "bend point z max"),
        v(1.0, "snappability factor"),
        v(y1 * 0.5, "y split position"),
        v("0,%.3f,0" % (y1 * 0.6), "driver position"),
        v(1 + len(VEHICLE_PARTS), "number of crush data entries"),
        spec["name"].lower(), "normal", "boring", v(0, "smashable materials"),
    ]
    for suffix, ease, kind in VEHICLE_PARTS:
        lines += [spec["name"].lower() + suffix, "soft", "detach", ease, kind, "box", v(0, "smashable materials")]
    return lines


def vehicle_mesh(spec):
    """The visible vehicle as one brfile.Mesh, roughly inside its collision
    box: a body shaped by its kind, two headlights at the front (-z) and an
    octagonal tyre with a hub at both ends of each axle, touching the ground
    (y = 0) and sticking out of the body sides. Lengths in model units."""
    n = spec["name"]
    body, glass, dark = n + ".MAT", n + "GLASS.MAT", n + "TYRE.MAT"
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    bx, r = spec["body_x"], spec["radius"]
    mesh = brfile.Mesh()
    kind = spec["kind"]
    if kind == "car":
        # Low slab with a glass cabin and a body-coloured roof.
        mesh.box((-bx, r * 0.6, z0), (bx, 0.09, z1), body)
        mesh.box(*vehicle_cabin(spec), glass)
        mesh.box((-0.105, y1 - 0.015, -0.085), (0.105, y1, 0.175), body)
    elif kind == "pickup":
        # Cab at the front, an open bed with low walls behind it.
        mesh.box((-bx, 0.035, z0), (bx, 0.11, z1), body)
        mesh.box(*vehicle_cabin(spec), glass)
        mesh.box((-0.115, 0.21, -0.175), (0.115, y1, 0.025), body)
        for side in (-1, 1):
            mesh.box((side * bx - (0.015 if side > 0 else 0), 0.11, 0.03),
                     (side * bx + (0.015 if side < 0 else 0), 0.16, z1), body)
        mesh.box((-bx, 0.11, z1 - 0.015), (bx, 0.16, z1), body)
        mesh.box((-bx, 0.11, 0.03), (bx, 0.16, 0.045), body)
    elif kind == "offroad":
        # High ground clearance, a long boxy cabin, roof bars, a bull bar
        # and a spare wheel on the tailgate.
        mesh.box((-bx, 0.05, z0 + 0.01), (bx, 0.16, z1 - 0.01), body)
        mesh.box(*vehicle_cabin(spec), glass)
        mesh.box((-0.125, 0.255, -0.105), (0.125, 0.275, z1 - 0.015), body)
        for z in (-0.05, 0.2):
            mesh.box((-0.11, 0.275, z - 0.01), (0.11, y1, z + 0.01), dark)
        mesh.box((-0.12, 0.03, z0), (0.12, 0.08, z0 + 0.01), dark)
        mesh.box((-0.055, 0.08, z1 - 0.01), (0.055, 0.19, z1), dark)
    else:  # lorry
        # Dark chassis, a cab with a windscreen band, a tall white cargo box.
        cab_back = z0 + 0.25
        mesh.box((-0.15, 0.05, z0), (0.15, 0.1, z1), dark)
        mesh.box((-bx, 0.06, z0), (bx, 0.24, cab_back), body)
        mesh.box(*vehicle_cabin(spec), glass)
        mesh.box((-bx, 0.34, z0), (bx, 0.38, cab_back), body)
        mesh.box((-0.17, 0.1, cab_back + 0.03), (0.17, y1, z1), n + "CARGO.MAT")
    for side in (-1, 1):
        mesh.box((side * 0.09 - 0.02, LIGHT_Y[kind], z0 - 0.005), (side * 0.09 + 0.02, LIGHT_Y[kind] + 0.02, z0), n + "LIGHTS.MAT")
    half_w = r * 0.45  # tyre half width grows with the wheel
    for z in spec["axles"]:
        for side in (-1, 1):
            mesh.cylinder_x((side * (bx + half_w), r, z), r, half_w, dark)
            mesh.cylinder_x((side * (bx + 2 * half_w), r, z), r * 0.45, 0.006, n + "HUB.MAT")
    return mesh


DAMAGE_UNITS = 12  # tCar_spec.damage_units; unit 2 (driver) has no image line


def car_text(spec):
    """Lines of CARS/<car>/<car>.TXT, the resolution-independent car file, in
    LoadCar's (loading.c) read order. VERSION 1 adds the crush (.WAM) file
    line after the levels of detail (crush_text). Optional lists
    (damage clauses, steerable-wheel and suspension groove refs, funk,
    groove, bounding sub-parts) are empty or -1 (no ref). Sizes, wheels and
    handling come from the VEHICLES entry ``spec``."""
    name = spec["name"] + ".TXT"
    (x0, y0, z0), (x1, y1, z1) = spec["min"], spec["max"]
    lines = [
        "VERSION 1",
        name,
        v(1.0, "softness factor"),
        "START OF DRIVABLE STUFF",
        v("0,%.3f,%.3f" % (y1 * 0.6, z0 * 0.2), "driver's head offset"),
        v("60,60", "head turn angles left, right"),
        v("0,%.3f,0,40" % (y1 * 0.65), "mirror camera offset, viewing angle"),
        v("none,none,none,none", "pratcam border images"),
        "END OF DRIVABLE STUFF",
        v("%d,%d,%d" % (sounds.ENGINE_NORMAL, sounds.ENGINE_ENCLOSED, sounds.ENGINE_UNDERWATER),
          "engine noise: normal, enclosed, underwater"),
        v("stealworthy", "can be stolen"),
    ]
    for side in ("top", "bottom", "left", "right", "front", "rear"):
        lines.append(v(0, "damage clauses for %s impacts" % side))
    lines += [
        v("none,none,none", "grid images: opponent, frank, annie"),
        v(0, "extra levels of detail"),
        v(spec["name"] + ".WAM", "crush data file"),
        v("none", "reflective screen material"),
        v(0, "number of steerable wheels"),
        v("-1,-1,-1,-1", "left-front suspension refs"),
        v("-1,-1,-1,-1", "right-front suspension refs"),
        v("-1,-1", "left-rear suspension refs"),
        v("-1,-1", "right-rear suspension refs"),
        v("-1,-1,-1,-1", "driven wheel spin refs"),
        v("-1,-1,-1,-1", "non-driven wheel spin refs"),
        v(2 * spec["radius"], "driven wheel diameter"),
        v(2 * spec["radius"], "non-driven wheel diameter"),
        "START OF FUNK",
        "END OF FUNK",
        "START OF GROOVE",
        "END OF GROOVE",
        "START OF MECHANICS STUFF",
        v(spec["turn"], "minimum turning circle"),
        v(1.0, "brake multiplier"),
        v(1.0, "braking strength multiplier"),
        v(4, "number of gears"),
        v(spec["speed"], "speed at red line in top gear"),
        v(spec["accel"], "acceleration in top gear"),
        v("part", "root part: type"),
        v("root", "root part: identifier"),
        v(spec["name"] + ".ACT", "root part: actor"),
        v("none", "joint type"),
        v("0,0,0", "centre of mass"),
        v(spec["mass"], "mass"),
        v("%s,%s,%s" % (x1 - x0, y1 - y0, z1 - z0), "angular momentum proportions"),
        v(100, "downforce-to-weight balance speed"),
        v(4, "number of wheels"),
    ]
    for i, (x, z, steer) in enumerate(spec["wheels"]):
        lines += [
            v(0, "wheel %d: type" % i),
            v("wheel%d" % i, "identifier"),
            v("none", "actor"),
            v("%s,0,%s" % (x, z), "position"),
            v(steer, "steerable"),
            v(1 - steer, "driven"),
            v(0.05, "suspension give"),
            v(0.05, "damping"),
            v(0.75, "friction reduction when slipping"),
            v("80,80", "friction angles"),
            v(1.0, "traction multiplier"),
            v(0.05, "rolling resistance"),
        ]
    lines += [
        v(1, "number of bounding shapes"),
        # A polyhedron, not a "box": InitPhysModCrushData only accepts wheels
        # that lie inside a polyhedron shape.
        "polyhedron",
        v(8, "number of points"),
    ]
    lines += [v("%s,%s,%s" % (x, y, z), "corner") for x in (x0, x1) for y in (y0, y1) for z in (z0, z1)]
    lines += [
        v(0, "number of sub-parts"),
        "END OF MECHANICS STUFF",
        v(1, "number of shrapnel materials"),
        "160,160,160",
    ]
    lines += [v(0, "fire vertex %d" % i) for i in range(12)]
    lines.append("END")
    return lines


def car_screen_text():
    """Lines of CARS/<car>/<mode>/<car>.TXT, the resolution-dependent cockpit
    file LoadCar reads for the player's car: three cockpit views (image,
    render rectangle), digital speedo, analogue tacho, gear display (each with an
    ignored internal-view line), no hands frames, mirror and pratcam
    rectangles, the damage diagram (one line per damage unit except the
    driver, flash periods in Hz and an image), its offsets and no dimmed
    areas. Images are loaded by name from <mode>/PIXELMAP."""
    lines = []
    for view in ("forward", "left", "right"):
        lines += [v("none", "cockpit %s image" % view), v("0,0,640,480", "render rectangle")]
    # The hardware HUD paints the speedo digits and the gear into the rev
    # dial texture (DoInstruments), so these positions are rev-dial pixels.
    speedo = "d,%d,%d,SPEEDO.PIX,%d" % (hud.SPEEDO_X, hud.SPEEDO_Y, hud.SPEEDO_PITCH)
    gears = "%d,%d,GEARS.PIX" % (hud.GEAR_X, hud.GEAR_Y)
    lines += [
        v(speedo, "speedo: digital, x, y, image, x-pitch"),
        v(speedo, "speedo (internal, ignored)"),
        # The tacho must be analogue: the digital branch of DoInstruments
        # indexes gRevs with revs / 11 unclamped and runs off the array. The
        # analogue branch just picks one of the rev dial frames.
        v("a,560,400,TACHO.PIX,20,20,4,18,225,-45,1", "tacho: analogue, x, y, image, centre, radii, angles, needle colour"),
        v("a,560,400,TACHO.PIX,20,20,4,18,225,-45,1", "tacho (internal, ignored)"),
        v(gears, "gear display x, y, image"),
        v(gears, "gear display (internal, ignored)"),
        v(0, "number of hands frames"),
        v("480,8,632,64", "mirror rectangle"),
        v("8,380,104,472", "pratcam rectangle"),
    ]
    # Damage lights sit on the car outline in greytop5.tif (DoDamageScreen
    # paints them into the damage texture).
    for i in range(DAMAGE_UNITS):
        if i == 2:
            continue
        lines.append(v("%d,%d,2,3,4,6,8,DAMAGE.PIX" % hud.DAMAGE_UNIT_POS[i],
                       "damage unit %d: x, y, flash rates, image" % i))
    lines += [
        v("0,0,0,0,none", "damage diagram offset, background offset, background"),
        v(0, "number of dimmed areas"),
    ]
    return lines


# HUD message slots (LoadHeadups, loading.c), external then internal view:
# 15 slots each, stacked down the left side below the rev dial (hud.py,
# 128 px tall at the top left), left-justified, no dimmed box.
HEADUP_SLOTS = 15
HEADUP_TOP = 136


def gen_car(t):
    """DATA/CARS/<name>/ for every vehicle in VEHICLES (the player's car and
    the cars the opponents in OPPONENTS drive), plus the cockpit images and
    HEADUP.TXT that LoadCar (loading.c) reads for the player's car.

    Each model <name> (vehicle_mesh) has its materials in <name>.MAT. Its
    actor <name>.ACT is a model actor with the same identifier, which is how
    LinkCrushModel attaches the model as detail level 0 ("main car model").
    The model keeps its vertices (KEEP_ORIGINAL) because crush damage
    deforms them at run time."""
    for spec in VEHICLES:
        n = spec["name"]
        d = "CARS/" + n
        meshes = {n: vehicle_mesh(spec), **vehicle_parts(spec)}
        # The visible model must stay inside the collision box (1 cm slack for the
        # headlight faces) and never below y = 0, where the car would spawn stuck.
        for mesh in meshes.values():
            for p in mesh.vertices:
                assert all(spec["min"][k] - 0.01 <= p[k] <= spec["max"][k] + 0.01 for k in range(3)) and p[1] >= 0, (n, p)
        t.binary("%s/%s.DAT" % (d, n), brfile.file_info(brfile.FILE_TYPE_MODEL)
                 + b"".join(m.chunks(k, flags=brfile.BR_MODF_KEEP_ORIGINAL) for k, m in meshes.items()))
        t.binary("%s/%s.MAT" % (d, n), brfile.material_file(
            [dict(name=k, colour=c, flags=brfile.BR_MATF_LIGHT, ka=0.7, kd=0.5) for k, c in vehicle_colours(spec).items()]))
        # Each part is a model actor named like its model: LinkCrushModel
        # pairs them by identifier, LinkCarCrushData pairs them with the
        # .WAM entry of the same name.
        t.binary("%s/%s.ACT" % (d, n), brfile.actor_file(dict(
            name=n, model=n, children=[dict(name=k, model=k) for k in meshes if k != n])))
        t.text("%s/%s.WAM" % (d, n), crush_text(spec))
        t.text("%s/%s.TXT" % (d, n), car_text(spec))
        for g in GRAF_DIRS:
            t.text("%s/%s/%s.TXT" % (d, g, n), car_screen_text())
    for g in GRAF_DIRS:
        headups = [v(HEADUP_SLOTS, "number of headups (external)")]
        headups += [v("1,8,%d,1,l,-1" % (HEADUP_TOP + 14 * i), "slot %d" % i) for i in range(HEADUP_SLOTS)]
        headups.append(v(HEADUP_SLOTS, "number of headups (internal)"))
        headups += [v("1,8,%d,1,l,-1" % (HEADUP_TOP + 14 * i), "slot %d" % i) for i in range(HEADUP_SLOTS)]
        t.text("%s/HEADUP.TXT" % g, headups)
        pix = "%s/PIXELMAP" % g
        # Painted into the RGBA_4444 rev dial and damage textures byte for
        # byte, so they are RGBA_4444 too. TACHO is loaded but not drawn by
        # the hardware HUD's analogue tacho.
        for name, (w, h, px) in (("SPEEDO", hud.speedo_image()), ("GEARS", hud.gears_image()),
                                 ("DAMAGE", hud.damage_lights())):
            t.image(pix, name, w, h, rgb=px, argb4444=True)
        t.image(pix, "TACHO", 40, 40, fill="dark_grey")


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


def car_picture_pixels(width, height, colour):
    """RGB pixels for a car picture: a side view of a box car in body colour
    ``colour`` (0xRRGGBB) with two-pane windows, lights and hubcaps, on a
    slate card with a floor shadow. Drawn for 192 x 128 (the 3x2 grid of
    64x64 tiles). Older vehicles without a menu_style still use this."""
    c = Canvas(width, height, (0, 0, 0))
    c.gradient((44, 54, 78), (22, 28, 42))
    c.rect(0, 108, width, height, (16, 20, 30))                    # floor
    c.ellipse(96, 110, 88, 7, (8, 10, 16))                          # shadow
    body = rgb_tuple(colour)
    dark = tuple(c * 7 // 10 for c in body)
    light = tuple(min(255, c + 60) for c in body)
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
    192x128 image, left to right then top to bottom). Vehicles with a
    ``menu_style`` (a carart.STYLES key) use carart.py in that style and
    paint; only TESTCAR (no menu_style) keeps the flat box drawing. Each
    driver has a 64x64 portrait <abbreviation>64. A missing file falls back
    to 64by64.tif."""
    for spec in VEHICLES:
        stem = spec["name"]
        style = spec.get("menu_style")
        if style:
            pixels = carart.car_picture_pixels(192, 128, spec.get("menu_paint", "red"), style)
        else:
            pixels = car_picture_pixels(192, 128, spec["colour"])
        for tile in range(6):
            tx, ty = 64 * (tile % 3), 64 * (tile // 3)
            tile_px = [pixels[(ty + y) * 192 + tx + x] for y in range(64) for x in range(64)]
            t.image("INTRFACE/CARIMAGE/%sCI" % stem, "%s%c.TIF" % (stem, "ABCDEF"[tile]), 64, 64, rgb=tile_px, argb4444=True)
    for n, (_, abbrev, _, car_file) in enumerate(OPPONENTS):
        pack = "INTRFACE/CARIMAGE/%sCI" % car_file.rsplit(".", 1)[0]
        t.image(pack, "%s64.TIF" % abbrev, 64, 64, argb4444=True,
                rgb=portrait_pixels(PORTRAIT_COLOURS[n % len(PORTRAIT_COLOURS)]))


GENERATORS = [
    gen_prog_act,
    gen_general,
    gen_keymaps,
    gen_key_names,
    gen_fonts,
    gen_misc_strings,
    gen_options,
    gen_registry,
    gen_status_messages,
    gen_misc_pixelmaps,
    gen_interface_models,
    gen_scrollers,
    gen_powerups,
    gen_powerup_models,
    gen_opponents,
    gen_races,
    gen_track,
    gen_race_effects,
    gen_car,
    gen_ffb,
    gen_drones,
    gen_shade_tables,
    gen_materials,
    gen_peds,
    gen_interface_strings,
    gen_poly_fonts,
    gen_dr_fonts,
    gen_frontend,
    gen_credits,
    gen_car_images,
    gen_sound,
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
