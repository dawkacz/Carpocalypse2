"""Generators for general settings, fonts, audio, powerups, and opponents' models."""
import os
import shutil
import subprocess
import sys

import brfile
import effects
import glyphs
import hud
import hudfont
import loadscrn
import menus
import palette
import replay_controls
import sounds

from datatree import (
    NET_TYPES,
    bunch,
    crush_settings_block,
    empty_smashable_connotations,
    repeat,
    v,
)
from lakeside.assets import write_texture
from track.constants import COLLECTIBLE_CASH, COLLECTIBLE_REPAIR
from vehicles.specs import GRAF_DIRS, PLAYER_VEHICLE

# Camera hithers (model units) as GENERAL.TXT gives them. GetHithers
# (loading2.c) doubles both, and CollideCamera2 (car.c) keeps the chase
# camera 3 x the doubled hither in front of the nearest track face, so the
# camera rides at least CAMERA_PUSH above the ground under it. At the old
# 0.1 that was 0.6 units (4 m): on the bed of the underwater shortcut that
# lifted the camera out through the water sheet, the "view from the water
# surface". track.river keeps the water deeper than CAMERA_PUSH.
CAMERA_HITHER = 0.06
COCKPIT_HITHER = 0.05
CAMERA_PUSH = 3 * 2 * CAMERA_HITHER


def gen_general(t):
    """DATA/GENERAL.TXT: LoadGeneralParameters (loading2.c) reads everything
    up to the mine mass; the file stays open until FinishLoadGeneralParameters
    (loading.c) reads the wasted-explosion info (ReadExplosionInfo,
    explosions.c) and the two powerup smashables (ReadPowerupSmashables)."""
    lines = [
        "// Synthetic general settings for engine smoke tests.",
        v(1, "disable TIFF conversion: load .PIX files directly"),
        v("%s,%s" % (CAMERA_HITHER, COCKPIT_HITHER), "camera hither, cockpit hither"),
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
    ]
    lines += effects.explosion_lines("wasted car", effects.CAR_EXPLOSION)
    lines += empty_smashable_connotations("powerup pickup smashable", [sounds.POWERUP_PICKUP])
    lines += empty_smashable_connotations("powerup respawn smashable", [sounds.POWERUP_RESPAWN])
    i = lines.index("@@CRUSH_SETTINGS@@")
    lines[i:i + 1] = crush_settings_block()
    t.text("GENERAL.TXT", lines)
    effects.write_explosion_pictures(t)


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
# carpocalypse2_types.h). Opponent mood lines live in STATUS.TXT
# (gen_status_messages); DoOpponentStatusHeadup also substitutes % / & with
# the pronouns at 256..259. The rest stay "TEXT <n>". None has a format
# specifier: where the engine passes extra sprintf arguments they are unused.
MISC_STRINGS = {
    1: "TIMER FROZEN", 2: "MINI MAP ON", 3: "MINI MAP OFF", 4: "FREE REPAIR",
    5: "REPAIR COST:", 7: "RECOVERY COST:", 10: "ALL OPPONENTS WRECKED",
    12: "CREDITS", 13: "CREDIT", 14: "LOST", 16: "CREDITS", 17: "CR LOST",
    18: "KILLS", 19: "WASTED", 20: "LAP", 21: "CP",
    22: "FINISH BONUS:", 23: "TIME BONUS:", 37: "NO REPLAY HERE",
    41: "INSTANT REPAIR", 42: "FINAL LAP", 43: "WRONG CHECKPOINT", 44: "BAD BOY",
    45: "FINE", 46: "WASTED", 47: "CR", 48: "FREE RECOVERY",
    58: "HAS JOINED", 59: "DRIVEN TO DESTRUCTION", 60: "CAR CRUSHER",
    61: "SMASHY THINGS", 62: "CHECKPOINT STAMPEDE", 63: "SUDDEN DEATH",
    64: "LAP ME", 65: "CURSE OF THE VAMPIRE", 66: "FOX AND HOUNDS",
    68: "STARTING", 69: "READY", 70: "PLAYING", 71: "CLOSED", 72: "OPEN",
    77: "UNKNOWN", 78: "READY", 79: "LOADING", 80: "IN WRECKS GALLERY",
    81: "IN RACE SUMMARY", 82: "NOT RESPONDING", 83: "RACING",
    84: "IN MAIN MENU", 85: "RECOVERING", 86: "IN ACTION REPLAY",
    87: "HOST ABANDONED RACE", 88: "HOST",
    96: "NOT ENOUGH CREDITS TO RECOVER",
    97: "RECOVERING IN", 98: "SECOND", 99: "SECONDS",
    100: "TRACK APPEARS VERY QUICKLY", 101: "TRACK APPEARS QUITE QUICKLY",
    102: "TRACK APPEARS QUITE LATE", 103: "TRACK APPEARS VERY LATE",
    108: "SKY ON", 109: "SKY OFF",
    110: "NO SKY ON THIS TRACK", 111: "FOG ON", 112: "FOG OFF", 113: "NO FOG ON THIS TRACK",
    114: "VIEW DISTANCE UP", 115: "VIEW DISTANCE DOWN", 116: "FEWEST SOUNDS",
    117: "SOME SOUNDS", 118: "ALL SOUNDS", 119: "CAR DETAIL CHANGED",
    120: "ACCESSORIES ON", 121: "ACCESSORIES OFF",
    124: "NET GAMES ALWAYS ACCESSORIZED", 125: "RECOVERY CANCELLED",
    139: "TASK SWITCHED",
    174: "ALREADY AT MAX - NEED MORE SLOTS",
    175: "ARMOUR UPGRADED", 176: "POWER UPGRADED", 177: "OFFENCE UPGRADED",
    179: "CANNOT AFFORD IT",
    246: "OPPONENT", 247: "PLAYER", 248: "HEALTH", 249: "STATE", 250: "NO TARGET",
    251: "LOCKED ON", 252: "LOCK OFF", 253: "LOCKED", 254: "CHECKPOINT FINDER OFF",
    255: "CHECKPOINT FINDER ON",
    # Pronouns for STATUS.TXT mood lines (% -> 256/257, & -> 258/259).
    256: "HE", 257: "SHE", 258: "HIM", 259: "HER",
    262: "STANDARD CAMERA", 263: "PANNING CAMERA",
    264: "ACTION CAMERA", 265: "MANUAL CAMERA", 266: "RIGID CAMERA", 267: "PED CAMERA",
    268: "DRONE CAMERA", 269: "REVERSE CAMERA", 270: "COCKPIT CAMERA", 271: "CAMERA",
    274: "PEDS CALMED DOWN", 276: "TARGETS",
    277: "INITIALISING MOVIE", 279: "RECORDING MOVIE", 280: "PLEASE WAIT",
    282: "POST PROCESSING", 284: "MOVIE ERROR", 285: "ABORTING",
    286: "PRESS RETURN TO GIVE UP",
    287: "HUD OFF", 288: "SMALL HUD", 289: "FULL HUD", 290: "GAME SAVED",
    291: "DREAM ON", 292: "ALREADY HAVE IT",
}

# Opponent status lines for DATA/STATUS.TXT, indexed by tOpponent_Status
# (carpocalypse2_types.h / GetOpponentStatus). Each mood has a few short
# variants; DoOpponentStatusHeadup picks one at random. "%" / "&" expand to
# the HE/SHE and HIM/HER misc strings above. No line may start with "%":
# GetALineAndDontArgue treats a line that does not start with a letter, a
# digit or one of *-+.!&}{~('"@ as a comment and skips it, which throws
# ReadMoodMessages' counts out of step (and it then writes past
# gOppo_status_messages).
MOOD_MESSAGES = {
    0: ("RACING", "HEADING FOR THE LINE", "NOW % IS RACING"),           # Racing
    1: ("HUNTING YOU", "COMING FOR YOU", "WATCH OUT, % IS AFTER YOU"),  # Trying_to_kill_you
    2: ("FLEEING", "RUNNING AWAY", "LOOK, % IS RUNNING"),               # Running_away
    3: ("CLOSING IN", "HEADING YOUR WAY", "NOW % IS APPROACHING"),      # Trying_to_get_to_you
    4: ("FROZEN", "HELD FAST", "LOOKS LIKE % IS FROZEN"),               # Frozen
    5: ("CONFUSED", "LOST", "LOOKS LIKE % IS LOST"),                    # Confused
    6: ("ON THE GRID", "WAITING TO START"),                             # On_grid
    7: ("STUNNED", "DAZED", "LOOKS LIKE % IS STUNNED"),                 # Stunned
    8: ("WASTED", "WRECKED", "LOOKS LIKE % IS WASTED"),                 # Wasted
}


def gen_options(t):
    """DATA/OPTIONS.TXT: read by RestoreOptions (loading2.c), which only
    overrides the defaults it finds. Without the file the minimap sits at
    the engine's default (228, 150), in the middle of the view; this puts it
    in the bottom-right corner, next to the opponent's plate (``hud.MAP_PLACE``). The
    map is drawn 8 px right of HeadupMapX, and InitMap caps it at 64x64."""
    x, y, w, h = hud.MAP_PLACE
    t.text("OPTIONS.TXT", ["HeadupMapX %d" % (x - 8), "HeadupMapY %d" % y, "HeadupMapW %d" % w, "HeadupMapH %d" % h])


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
    for n, text in enumerate(menus.CONTROL_NAMES):
        lines[menus.CONTROL_NAMES_FIRST + n] = text
    t.text("TEXT.TXT", lines)


# Data directories per graphics mode (gGraf_specs in grafdata.c).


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


# On-screen text colours, as (top, bottom) of each glyph: FontCol's top
# corners tint the top of the cell and its bottom corners the bottom, giving
# letters a slight vertical gradient. Chosen for contrast on the dark
# backdrop: off-white for items, amber for the highlighted item, orange for
# headings and a cool blue-grey for static labels.
_TEXT = ((243, 246, 250), (217, 222, 231))
_HILITE = ((255, 238, 156), (250, 199, 101))
_HEADING = ((255, 207, 150), (243, 163, 119))
_LABEL = ((202, 228, 243), (173, 201, 221))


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
    _flat(255, 224, 64), _flat(160, 204, 255), _flat(255, 112, 96), _flat(128, 240, 128),   # 12-15 tiny
    ((255, 238, 128), (255, 187, 34)),                  # 16 big timer
    _flat(255, 96, 80), _flat(136, 187, 255), _flat(255, 176, 48), _flat(96, 232, 104),   # 17-20 medium
    ((255, 240, 136), (255, 176, 24)), ((176, 255, 160), (48, 208, 80)),                # 21-22 italic yellow, green
    ((184, 216, 255), (72, 136, 255)), ((255, 160, 112), (240, 40, 32)),                # 23-24 italic blue, red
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
    """<mode>/FONTS/<NAME>.TXT, loaded by LoadFont (font.c): height, fixed
    width, spacing, ASCII offset and count of the characters ' '..'Z'. The
    game only takes sizes and the range of letters from these fonts. It draws
    with the polygon fonts, so there is no picture of these letters."""
    count = POLY_FONT_LAST + 1 - POLY_FONT_FIRST
    info = [v(glyphs.GLYPH_H + 2, "height"), v(glyphs.GLYPH_W, "width"), v(1, "spacing"),
            v(POLY_FONT_FIRST, "ASCII offset"), v(count, "number of characters")]
    for d in GRAF_DIRS:
        for name in DR_FONTS:
            t.text("%s/FONTS/%s.TXT" % (d, name), info)


def gen_poly_fonts(t):
    """Poly fonts: <mode>/FONTS/<NAME>/ with FONT.TXT (character count,
    inter-character spacing, ASCII offset, height, blank width), BLANK.P16
    (sets the texture-page pixel type) and one <ascii>.P16 per glyph,
    each identified by its ASCII code, as CreatePolyFont (font.c) loads them
    through DRLdImg when no PIXIES.P16 bundle is present. The race screen's
    fonts (``hud.FACES``) are drawn from strokes, the menus' from the 5x7 glyphs.

    DATA/FontCol.TXT gives four corner colours (TL, TR, BL, BR) for each of
    the 27 poly font slots (InitPolyFonts), from POLY_FONT_COLOURS. They
    become the colours of the corners of each letter's quad, as they are."""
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
        cells = {code: poly_glyph_pixels(rows, size, scale) for code, rows in table.items()}
        if name in hud.FACES:
            info = [
                v(count, "number of characters"),
                v(0, "inter-character spacing (the outlines keep the letters apart)"),
                v(POLY_FONT_FIRST, "ASCII offset"),
                v(hud.FACES[name].height + 4, "character height (line step)"),
                v(hud.SPACE_WIDTH[name], "blank width (space advance)"),
            ]
            cells = {ord(ch): hud.font_cell(name, ch, size) for ch in hudfont.CHARACTERS}
        blank = brfile.pixelmap_file([("BLANK", size, size, [0] * (size * size), brfile.BR_PMT_RGBA_4444)])
        for d in GRAF_DIRS:
            base = "%s/FONTS/%s" % (d, name)
            t.text(base + "/FONT.TXT", info)
            t.binary(base + "/BLANK.P16", blank)
            for ascii_code in range(POLY_FONT_FIRST, POLY_FONT_LAST + 1):
                cell = cells.get(ascii_code)
                # No glyph for space: an empty glyph would measure 1 px wide
                # (FindCharacterWidth), so words would run together. Without
                # one, the text code advances by the blank width instead.
                if cell is None or ascii_code == ord(" "):
                    continue
                t.binary("%s/%d.P16" % (base, ascii_code), brfile.pixelmap_file([
                    (str(ascii_code), size, size, cell, brfile.BR_PMT_RGBA_4444)]))
    lines = ["// Poly font corner colours: TL, TR, BL, BR per font slot (R,G,B 0..255)"]
    assert len(POLY_FONT_COLOURS) == POLY_FONT_SLOTS
    for i, (top, bottom) in enumerate(POLY_FONT_COLOURS):
        for corner, rgb in (("TL", top), ("TR", top), ("BL", bottom), ("BR", bottom)):
            lines.append(v("%d,%d,%d" % rgb, "slot %d corner %s" % (i, corner)))
    t.text("FontCol.TXT", lines)


def gen_registry(t):
    """DATA/REG/...: LoadInRegistees -> LoadInRegisteeDir (loading2.c) loads
    every file in REG/PALETTES and REG/SHADETAB into the BRender table
    registry, and those in REG/MATERIAL into the material registry, then InitializePalettes requires the tables named
    DRRENDER.PAL (3D/2D render palette) and DRACEFLC.PAL (FLIC palette).
    Palettes are 1x256 BR_PMT_RGBX_888 pixelmaps; BrTableFind looks them up
    by identifier, not file name."""
    pal = palette.colours()
    for name in ("DRRENDER.PAL", "DRACEFLC.PAL"):
        t.binary("REG/PALETTES/" + name,
                 brfile.pixelmap_file([(name, 1, 256, pal, brfile.BR_PMT_RGBX_888)]))
    # IDENTITY.TAB (looked up by InitOilSpills, oil.c): a one-row shade table
    # that maps every index to itself.
    # The sun: DRLoadLights (loading3.c) makes one directional light for every
    # file in REG/LIGHTS and never opens the file. Without one there is only
    # ambient light, and no sun shadows.
    t.text("REG/LIGHTS/SUN.TXT", ["// One directional light. The game counts this file; it does not read it."])
    t.binary("REG/SHADETAB/IDENTITY.TAB",
             brfile.pixelmap_file([("IDENTITY.TAB", 256, 1, bytes(range(256)))]))
    # The sky: InitDepthEffects (depth.c) looks this material up and gives it the
    # picture of each track. It is not lit, as the picture is bright enough.
    t.binary("REG/MATERIAL/HORIZON.MAT", brfile.material_file([dict(name="HORIZON.MAT", flags=0)]))


def gen_status_messages(t):
    """DATA/STATUS.TXT: ReadMoodMessages (graphics3.c) reads, for each of
    the 9 opponent moods (tOpponent_Status 0..8), a message count followed
    by that many lines. Labels match GetOpponentStatus so the oppobar HUD
    reads clearly without retail copy."""
    lines = []
    assert len(MOOD_MESSAGES) == 9
    for mood in range(9):
        msgs = MOOD_MESSAGES[mood]
        assert 1 <= len(msgs) <= 10
        lines.append(v(len(msgs), "mood %d: number of messages" % mood))
        lines.extend(msgs)
    t.text("STATUS.TXT", lines)


# Stand-alone images loaded by name through LoadPixelmap (loading3.c), which
# searches DATA/<graphics mode>/PIXELMAP. (name, width, height, colour);
# sizes only need to be plausible for how each image is used.
MISC_PIXELMAPS = [
    ("ALTMETER.PIX", 16, 64, "green"),       # InitMap (graphics3.c): altitude meter
    ("REPULSE.PIX", 32, 32, "cyan"),         # InitPowerups (powerups.c): repulse beam texture
    ("OIL.PIX", 32, 32, "dark_grey"),        # InitOilSpills (oil.c)
    ("OILSMEAR.PIX", 16, 16, "black"),       # InitSkids (skidmark.c): tyre smear textures
    ("GIBSMEAR.PIX", 16, 16, "dark_red"),
    ("ROBSMEAR.PIX", 16, 16, "dark_green"),
    # DoOpponentStatusHeadup (displays.c): lit opponent-damage bar. Loaded
    # lazily and only cached once found, so without it the race retried four
    # failed opens (plus case-insensitive directory walks) on every frame.
    # Lower-case stem: Android opens the exact name the game asks for.
    ("litopstat.tif", 100, 7, "green"),
]


def gen_misc_pixelmaps(t):
    """Images the engine loads by name at start-up: the flat-colour ones in
    MISC_PIXELMAPS, the HUD images InitHeadups (displays.c) loads (hud.py,
    RGBA_4444 like the HUD textures they are copied into), the map markers
    InitMap (graphics3.c) converts to the back-screen format, the Action
    Replay's control panel (replay_controls.py), and LOADSCRN.PIX for
    StartLoadingScreen (cutscene.c) → SplashScreenWith (graphics2.c). Android
    APK synthesised DATA picks this up via prepare-android-assets.sh →
    make_boot_data.py."""
    splash = loadscrn.loadscrn_pixels()
    for d in GRAF_DIRS:
        pix = d + "/PIXELMAP"
        for name, w, h, colour in MISC_PIXELMAPS:
            t.image(pix, name, w, h, fill=colour)
        # InitSmokeStuff (spark.c): one puff, for the smoke of tyres, dust and engines and the glow of a fire.
        write_texture(t, pix, "SMOKE.PIX", effects.picture_path("smoke"))
        for name, (w, h, px) in hud.hud_images().items():
            t.image(pix, name, w, h, rgb=px, argb4444=True)
        for name, (w, h, px) in (("CPNUMB.PIX", hud.checkpoint_digits()), ("SMASHY.PIX", hud.smash_dot())):
            t.image(pix, name, w, h, rgb=px)
        for name, (w, h, px) in replay_controls.replay_images().items():
            t.image(pix, name, w, h, rgb=px)
        # Full-screen race-load splash (hi-res back buffer). Both PIX8 and
        # PIX16 so LoadPixelmap finds it in either depth; SDL3 uses PIX16.
        t.image(pix, "LOADSCRN.PIX", loadscrn.LOADSCRN_W, loadscrn.LOADSCRN_H, rgb=splash)


def gen_interface_models(t):
    """DATA/INTRFACE/BOTHUP.DAT: the plate behind the opponent's status at the
    bottom of the race screen (``hud.oppo_plate``), in pixels. Init2DStuff (init.c)
    loads it, places it and colours it like the strips at the top; of the
    shape, it only rewrites the UVs of the first four vertices."""
    vertices, faces = hud.oppo_plate_mesh()
    t.binary("INTRFACE/BOTHUP.DAT", brfile.model_file([dict(
        name="BOTHUP", vertices=vertices, faces=faces, uvs=[(0.0, 0.0)] * len(vertices))]))


# The messages that slide across the race screen, by DoFancyHeadup's number (displays.c), with their colour. Each says
# what the code that shows it has just found out (pedestrn.c, crush.c, car.c, structur.c, network.c).
SLIDING_MESSAGES = {
    0: ("yellow", "MOVING TARGET BONUS"), 1: ("yellow", "WALL SPLAT BONUS"), 2: ("yellow", "DOUBLE BONUS"),
    3: ("yellow", "SUPER BONUS"), 4: ("yellow", "BITS AND PIECES"), 5: ("yellow", "FLYING SCRAP BONUS"),
    6: ("yellow", "HIGH HIT BONUS"),
    8: ("yellow", "2 IN A ROW"), 9: ("yellow", "3 IN A ROW"), 10: ("yellow", "4 IN A ROW"),
    11: ("yellow", "5 IN A ROW"), 12: ("yellow", "6 IN A ROW"), 13: ("yellow", "7 IN A ROW"),
    14: ("yellow", "8 IN A ROW"), 15: ("yellow", "9 IN A ROW"), 16: ("yellow", "10 IN A ROW"),
    17: ("yellow", "QUADRUPLE BONUS"), 18: ("green", "STUNT BONUS"), 19: ("yellow", "HEAD ON BONUS"),
    20: ("green", "OPPONENT WASTED"), 21: ("green", "CHECKPOINT"), 22: ("red", "OUT OF TIME"),
    23: ("green", "RACE COMPLETED"), 24: ("red", "YOUR CAR IS WASTED"), 25: ("red", "BOTH WASTED"),
    26: ("red", "RACE OVER"), 27: ("red", "NOT ENOUGH CREDITS"), 28: ("red", "KNOCKED OUT"),
    29: ("green", "YOU WIN"), 30: ("yellow", "DOUBLE BONUS"), 31: ("yellow", "FIVE TIMES BONUS"),
    32: ("yellow", "TWENTY TIMES BONUS"), 33: ("red", "MISSION FAILED"), 34: ("green", "MISSION COMPLETED"),
    35: ("red", "GAME OVER"),
}
SLIDING_MESSAGES_FIRST = 10  # DoFancyHeadup adds this to its number
SLIDING_MESSAGES_COUNT = 46  # entries in gHud_messages
# The big italic font of each colour: the DR font that the game measures with (gDRFont_to_polyfont_mapping, font.c), and
# the polygon font that it draws with (tPolyfont).
SLIDING_FONTS = {"yellow": (4, 21), "green": (19, 22), "red": (17, 24)}


def gen_scrollers(t):
    """DATA/SCROLLERS.TXT: InitHeadups (displays.c) reads a count of
    head-up scrolling messages, then 'font1 font2 text' per line, with '_'
    standing for a space in the text. Nothing shows the ones without a meaning."""
    lines = [v(SLIDING_MESSAGES_COUNT, "number of head-up scrolling messages")]
    for i in range(SLIDING_MESSAGES_COUNT):
        colour, text = SLIDING_MESSAGES.get(i - SLIDING_MESSAGES_FIRST, ("yellow", "BONUS"))
        lines.append("%d %d %s" % (SLIDING_FONTS[colour] + (text.replace(" ", "_"),)))
    t.text("SCROLLERS.TXT", lines)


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
        # GENERAL.TXT disables TIFF conversion, so LoadAllImagesInDirectory
        # (world3.c) enumerates POWERUPS/ only — not POWERUPS/PIX16/. Mirror
        # each .PIX at the directory root so stems are discovered; AddPixelmaps
        # → LoadBunchOfPixies then loads PIX16/<stem>.PIX (or the root .P16).
        powerup_pix = (
            ("CIRCLES", "yellow", 16, 64),
            ("SQUARES", "cyan", 16, 64),
            ("DIAMONDS", "magenta", 16, 64),
            ("TESTICON", "green", 16, 16),
            ("CASHICON", "yellow", 16, 16),
            ("FIXICON", "red", 16, 16),
        )
        for name, colour, w, h in powerup_pix:
            rel = d + "/POWERUPS"
            t.image(rel, name + ".PIX", w, h, fill=colour)
            pix16 = t.path("%s/PIX16/%s.PIX" % (rel, name))
            with open(pix16, "rb") as fh:
                t.binary("%s/%s.PIX" % (rel, name), fh.read())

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
