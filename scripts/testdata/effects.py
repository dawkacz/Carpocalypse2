"""Explosions, flames, smoke, dust, splashes and blood of the synthetic DATA.

The pictures are in ``assets/effects/``, made by ``scripts/testdata/blender/effects/build.py``; here they become the
game's image files, and the lines that say how the game plays them. Needs only the standard library.

A sprite of an explosion is a square that faces the camera: a picture ``w`` pixels wide at ``scaling`` 1 is ``w`` / 128
metres (Explode and MungeExplosions, explosions.c). ``group_lines`` takes metres and works out the scaling. One sprite
plays at most ten pictures (``tExplosion.frames``), and the game has fifty sprites for all explosions together.
"""
import functools
import os

from datatree import v
from lakeside.assets import read_png, write_texture

REPO_ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
ASSETS = os.path.join(REPO_ROOT, "assets", "effects")

MAX_FRAMES = 10
MAX_SPRITES = 50

# The size of every picture of the burning car, bottom to top the flame of one frame. FlameAnimate draws them with its
# own table of sizes (gFlame_frame_size, spark.c) but the Action Replay with the pictures' own, so both have to agree.
FLAME_SIZES = ((20, 25), (24, 32), (24, 34), (28, 44), (28, 49), (32, 53), (28, 61), (28, 69), (24, 61), (28, 64),
               (24, 70), (20, 65), (20, 64), (20, 74), (28, 55), (24, 62), (28, 47), (20, 51), (20, 45), (20, 45))
# InitSplash (spark.c) has room for 20 pictures of all kinds; each of its 32 sprites picks one.
SPLASHES = 8
SPLASH_DIR = "SPLASH"

# Pictures of each explosion sequence and the name the game finds them by.
SEQUENCES = {"boom": ("BOOM", 10), "blast": ("BLAST", 10), "cloud": ("CLOUD", 10), "spark": ("SPARK", 8), "blood": ("BLOOD", 6)}

# Dust colours of the "smoke shade tables" and the smoke type of a material that raises each: types 2 and up are dust
# (GenerateContinuousSmoke, car.c), 1 is tyre smoke. There is room for eight. The game draws dust thin, so
# the colours are those of dry dust in the sun, much lighter than the ground: darker ones cannot be seen in front of it.
DUST = (
    ("grass", (214, 204, 160)),
    ("earth", (196, 170, 134)),
    ("gravel", (226, 216, 196)),
    ("sand", (240, 220, 176)),
    ("mud", (150, 128, 100)),
)
TYRE_SMOKE = 1


def smoke_type(ground):
    """The number for a material modifier's "smoke type": ``ground`` is a name in ``DUST``, or None for tyre smoke."""
    return TYRE_SMOKE if ground is None else 2 + [name for name, _ in DUST].index(ground)


def shade_table_lines():
    """The track file's smoke shade tables (GetSmokeShadeTables, spark.c)."""
    lines = [v(len(DUST), "number of smoke shade tables")]
    for name, rgb in DUST:
        # The three strengths are read and not used.
        lines += [v("%d,%d,%d" % rgb, "dust of %s" % name), v("0.25,0.5,0.75", "quarter, half, three quarters")]
    return lines


def splash_lines():
    """The track file's splashes (InitSplash, spark.c): folders below COMMON."""
    return [v(1, "number of splash types"), v(SPLASH_DIR + ".PIX", "pictures (COMMON/%s)" % SPLASH_DIR)]


def picture_path(name):
    return os.path.join(ASSETS, name + ".png")


@functools.lru_cache(maxsize=None)
def picture_width(name):
    return read_png(picture_path(name))[0]


def frames(sequence):
    """(file, identifier) of the pictures of a sequence, in order."""
    stem, count = SEQUENCES[sequence]
    return [("%s%02d" % (sequence, i), "%s%02d" % (stem, i)) for i in range(count)]


def group_lines(sequence, count, metres, fps, delay=(0, 0), offset=(0, 0, 0), spread=((0, 0), (0, 0), (0, 0)), turn=False):
    """One group of an explosion (ReadExplosion, animation.c).

    ``count`` sprites, ``metres`` wide, play ``sequence`` at ``fps``, after ``delay`` seconds; each is a (min, max)
    pair. ``offset`` is in units, and ``spread`` a (min, max) share of the thing's half size along x, y and z.
    """
    pictures = frames(sequence)
    unit = 128.0 / picture_width(pictures[0][0])
    lines = [
        v("%d,%d" % count, "%s: min,max sprites" % sequence),
        v("%s,%s" % delay, "min,max start delay (s)"),
        v("%s,%s,%s" % offset, "offset"),
    ]
    lines += [v("%s,%s" % s, "min,max %s factor" % axis) for axis, s in zip("xyz", spread)]
    lines += [
        v("%s,%s" % fps, "min,max frame rate"),
        v("%.2f,%.2f" % (metres[0] * unit, metres[1] * unit), "min,max scaling: %s to %s m" % metres),
        v("randomrotate" if turn else "norotate", "rotation"),
        v(len(pictures), "number of frames"),
    ]
    for _, name in pictures:
        lines += [v(100, "opacity"), name]
    return lines


def explosion_lines(label, groups):
    """A whole explosion: ``groups`` are the arguments of ``group_lines``."""
    lines = [v(len(groups), "%s: number of explosion groups" % label)]
    for group in groups:
        lines += group_lines(**group)
    return lines


# A car that blows up: one big fireball over it, smaller ones that burst out of its corners a moment later, glowing
# scraps, and the smoke that is left. Smoke and fire keep upright, because the light on them comes from above.
CAR_EXPLOSION = (
    dict(sequence="boom", count=(1, 1), metres=(8.5, 9.5), fps=(12, 12), offset=(0, 0.34, 0)),
    dict(sequence="blast", count=(4, 5), metres=(3.6, 5.6), fps=(11, 16), delay=(0.0, 0.32), offset=(0, 0.16, 0),
         spread=((0.3, 0.9), (0.1, 0.6), (0.3, 0.9))),
    dict(sequence="spark", count=(2, 2), metres=(9.0, 13.0), fps=(12, 17), offset=(0, 0.25, 0), turn=True),
    dict(sequence="cloud", count=(3, 4), metres=(6.0, 9.0), fps=(3.5, 5), delay=(0.45, 0.95), offset=(0, 0.55, 0),
         spread=((0.0, 0.6), (0.0, 0.3), (0.0, 0.6))),
)
# A pedestrian hit softly, harder and hard (ReadSettingsFile, pedestrn.c), and one hit by a fire bolt.
BLOOD_SMALL = (dict(sequence="blood", count=(1, 1), metres=(0.7, 1.0), fps=(16, 20)),)
BLOOD_MEDIUM = (dict(sequence="blood", count=(2, 2), metres=(1.0, 1.6), fps=(14, 20), delay=(0, 0.05), spread=((0, 0.5), (0, 0.2), (0, 0.5))),)
BLOOD_LARGE = (dict(sequence="blood", count=(3, 4), metres=(1.4, 2.4), fps=(12, 18), delay=(0, 0.08), spread=((0, 0.8), (0, 0.4), (0, 0.8))),)
NAPALMED = (
    dict(sequence="blast", count=(1, 1), metres=(2.2, 2.8), fps=(14, 16)),
    dict(sequence="cloud", count=(1, 1), metres=(1.8, 2.4), fps=(8, 10), delay=(0.3, 0.4), offset=(0, 0.12, 0)),
)


def write_sequence(t, rel_dir, sequence):
    for name, ident in frames(sequence):
        write_texture(t, rel_dir, ident, picture_path(name))


def write_explosion_pictures(t):
    """COMMON/EXPLODE, the pictures of CAR_EXPLOSION. GENERAL.TXT names them, and what is read after it may as well."""
    for sequence in ("boom", "blast", "spark", "cloud"):
        write_sequence(t, "COMMON/EXPLODE", sequence)


def write_flames(t):
    """COMMON/FLAMES: InitFlame (spark.c) wants exactly one picture per entry of its table of sizes."""
    for i in range(len(FLAME_SIZES)):
        write_texture(t, "COMMON/FLAMES", "FLAME%02d" % i, picture_path("flame%02d" % i))


def write_splashes(t):
    for i in range(SPLASHES):
        write_texture(t, "COMMON/" + SPLASH_DIR, "SPLASH%02d" % i, picture_path("splash%d" % i))


def write_blood(t, rel_dir):
    """The pictures that the pedestrians' settings need, in the folder that is loaded before them."""
    write_sequence(t, rel_dir, "blood")
    # The pool on the road, also what a body leaves when a car drags it.
    write_texture(t, rel_dir, "GIBSLICK", picture_path("slick"))
    # InitNapalmNolts: every sprite of a burning pedestrian uses this one (gBurning_ped_map_names).
    write_texture(t, rel_dir, "Ex00006", picture_path("burning"))
