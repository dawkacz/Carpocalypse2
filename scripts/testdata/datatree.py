"""DATA/ tree writer and shared text-line helpers."""
import os

import brfile
import palette

# LoadAllImagesInDirectory (world3.c) copies the names of a folder's images, without extension, into
# tName_list.items[1000][16] and does not look at their length: a longer name runs into the next one.
IMAGE_STEM_MAX = 15


class DataTree:
    """Writes files below ``<root>/DATA``, creating directories as needed."""

    def __init__(self, root):
        self.root = os.path.join(root, "DATA")

    def path(self, rel):
        return os.path.join(self.root, *rel.split("/"))

    def binary(self, rel, data):
        """Write raw bytes to ``DATA/<rel>``. ValueError for an image name the game has no room for."""
        stem, ext = os.path.splitext(rel.rsplit("/", 1)[-1])
        if ext.upper() in (".PIX", ".P16", ".P08", ".TIF") and len(stem) > IMAGE_STEM_MAX:
            raise ValueError("%s: the game has room for %d letters in an image's name" % (rel, IMAGE_STEM_MAX))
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
        stem = image_stem(name)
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


def image_stem(name):
    """The file stem of image ``name``; ``ValueError`` if the engine cannot list it."""
    stem = name.rsplit(".", 1)[0]
    if len(stem) > IMAGE_STEM_MAX:
        raise ValueError("image stem %r is over %d characters" % (stem, IMAGE_STEM_MAX))
    return stem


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
