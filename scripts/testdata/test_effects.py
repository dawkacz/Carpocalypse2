#!/usr/bin/env python3
"""Checks on the pictures and tables of explosions, fire, smoke, splashes, blood and water (effects.py).

Run with ``python3 scripts/testdata/test_effects.py``; ctest runs it as ``testdata_effects_tests``. It needs no game
data, no build and no Blender: assets/effects is read back, and the files that the game would load are caught in memory.
"""
import os
import re
import struct
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import brfile  # noqa: E402
import effects  # noqa: E402
from lakeside import write as lake_write  # noqa: E402
from lakeside.assets import read_png  # noqa: E402
from track import write as track_write  # noqa: E402

REPO_ROOT = effects.REPO_ROOT
EXPLOSIONS = {name: getattr(effects, name) for name in
              ("CAR_EXPLOSION", "BLOOD_SMALL", "BLOOD_MEDIUM", "BLOOD_LARGE", "NAPALMED")}


class Files:
    """Stands in for DataTree: keeps what is written."""

    def __init__(self):
        self.files = {}

    def binary(self, rel, data):
        self.files[rel] = data

    def text(self, rel, lines):
        self.files[rel] = list(lines)


def source(name):
    with open(os.path.join(REPO_ROOT, "src", "original", "game", name), encoding="latin-1") as f:
        return f.read()


def values(lines):
    return [str(ln).split("\t")[0] for ln in lines]


class PictureTests(unittest.TestCase):
    def test_every_picture_is_there_and_nothing_else(self):
        """What effects.py names is what the scripts made."""
        want = {name for s in effects.SEQUENCES for name, _ in effects.frames(s)}
        want |= {"flame%02d" % i for i in range(len(effects.FLAME_SIZES))} | {"splash%d" % i for i in range(effects.SPLASHES)}
        want |= {"slick", "burning", "smoke", "water"}
        have = {f[:-4] for f in os.listdir(effects.ASSETS) if f.endswith(".png")}
        self.assertEqual(have, want)

    def test_sizes_that_cards_can_take(self):
        """Powers of two, but for the flames, whose sizes the game fixes; the pictures of a sequence are of one size."""
        for f in os.listdir(effects.ASSETS):
            if f.endswith(".png") and not f.startswith("flame"):
                w, h = read_png(os.path.join(effects.ASSETS, f))[:2]
                self.assertTrue(w & (w - 1) == 0 and h & (h - 1) == 0 and max(w, h) <= 256, f)
        for sequence in effects.SEQUENCES:
            self.assertEqual(len({read_png(effects.picture_path(n))[:2] for n, _ in effects.frames(sequence)}), 1, sequence)

    def test_nothing_that_is_seen_is_black(self):
        """The renderers leave out a texel whose colour is pure black, so smoke needs a trace of colour in the game's four
        bits a channel."""
        for f in sorted(os.listdir(effects.ASSETS)):
            if not f.endswith(".png"):
                continue
            _, _, pal, indices = read_png(os.path.join(effects.ASSETS, f))
            for i in set(indices):
                r, g, b, a = pal[i]
                self.assertFalse(a >= 32 and r < 16 and g < 16 and b < 16, (f, pal[i]))

    def test_sprites_do_not_end_at_the_edge(self):
        """A sprite that is cut off shows its square. The fireballs stand on their lower edge, the splashes too."""
        names = [n for s in effects.SEQUENCES for n, _ in effects.frames(s)] + ["smoke", "burning"]
        for name in names:
            w, h, pal, px = read_png(effects.picture_path(name))
            sides = [px[y * w] for y in range(h)] + [px[y * w + w - 1] for y in range(h)] + list(px[:w])
            self.assertLess(max(pal[i][3] for i in sides), 100, name)

    def test_the_river_is_opaque_blue_and_repeats(self):
        """The sheet's opacity is the material's; opposite edges fit like any two rows next to each other."""
        n, m, pal, px = read_png(effects.picture_path("water"))
        self.assertEqual(n, m)
        self.assertEqual(min(pal[i][3] for i in set(px)), 255)

        def step(pairs):
            return sum(abs(pal[px[a]][k] - pal[px[b]][k]) for a, b in pairs for k in range(3)) / (3 * n)
        columns = [step([(y * n + x, y * n + (x + 1) % n) for y in range(n)]) for x in range(n)]
        rows = [step([(y * n + x, (y + 1) % n * n + x) for x in range(n)]) for y in range(n)]
        self.assertLessEqual(columns[-1], max(columns[:-1]) * 1.1)
        self.assertLessEqual(rows[-1], max(rows[:-1]) * 1.1)
        colours = [pal[i] for i in px]
        self.assertGreater(sum(c[2] > c[0] + 40 for c in colours), n * n // 2)
        self.assertGreater(sum(c[0] > 120 for c in colours), n * n // 200)


class ExplosionTests(unittest.TestCase):
    def test_limits_of_the_engine(self):
        """tExplosion holds ten frames and the game has fifty sprites; more than one car can blow up at once."""
        self.assertIn("gExplosions[%d]" % effects.MAX_SPRITES, re.sub(r"\s", "", source("explosions.c")))
        for name, groups in EXPLOSIONS.items():
            for g in groups:
                self.assertLessEqual(len(effects.frames(g["sequence"])), effects.MAX_FRAMES)
                self.assertLessEqual(g["count"][0], g["count"][1])
            self.assertLessEqual(sum(g["count"][1] for g in groups), effects.MAX_SPRITES // 4, name)

    def test_width_in_metres(self):
        """A picture of 128 pixels at scaling 1 is a metre wide."""
        w = effects.picture_width("boom00")
        scaling = [ln for ln in effects.group_lines("boom", (1, 1), (4.0, 8.0), (10, 10)) if "scaling" in ln][0]
        low, high = map(float, scaling.split("\t")[0].split(","))
        self.assertAlmostEqual(low * w / 128, 4.0, places=2)
        self.assertAlmostEqual(high * w / 128, 8.0, places=2)

    def test_every_named_picture_is_written(self):
        """A frame whose picture is not found ends the game."""
        for groups, write in ((("CAR_EXPLOSION", "NAPALMED"), effects.write_explosion_pictures),
                              (("BLOOD_SMALL", "BLOOD_MEDIUM", "BLOOD_LARGE"), lambda t: effects.write_blood(t, "PEDS/GIBLETS"))):
            t = Files()
            write(t)
            written = {os.path.basename(p)[:-4] for p in t.files}
            for name in groups:
                for g in EXPLOSIONS[name]:
                    self.assertLessEqual({ident for _, ident in effects.frames(g["sequence"])}, written)


class FlameTests(unittest.TestCase):
    def test_sizes_are_the_games(self):
        """FlameAnimate has a table of its own; the Action Replay uses the pictures' sizes."""
        table = re.search(r"gFlame_frame_size\[20\]\[2\] = \{(.*?)\};", source("spark.c"), re.S).group(1)
        pairs = tuple(tuple(map(int, p)) for p in re.findall(r"\{\s*(\d+),\s*(\d+)\s*\}", table))
        self.assertEqual(pairs, effects.FLAME_SIZES)
        for i, size in enumerate(effects.FLAME_SIZES):
            self.assertEqual(read_png(effects.picture_path("flame%02d" % i))[:2], size, i)


class TrackTests(unittest.TestCase):
    def test_splashes_fit(self):
        self.assertLessEqual(effects.SPLASHES, 20)
        t = Files()
        effects.write_splashes(t)
        self.assertEqual(len(t.files), 2 * effects.SPLASHES)

    def test_dust_names_a_shade_table(self):
        """Smoke types from 2 up are numbers of shade tables, of which the game holds eight."""
        self.assertLessEqual(len(effects.DUST), 8)
        for name, rgb in effects.DUST:  # it is drawn thin: a dark one does not show in front of the ground
            self.assertGreater(sum(rgb) / 3, 120, name)
        self.assertEqual(effects.smoke_type(None), 1)
        self.assertEqual([effects.smoke_type(name) - 2 for name, _ in effects.DUST], list(range(len(effects.DUST))))
        self.assertEqual(int(values(effects.shade_table_lines())[0]), len(effects.DUST))
        for row in lake_write.MODIFIERS:
            effects.smoke_type(row[-2])     # raises if there is no such dust

    def test_grass_has_a_name_that_raises_dust(self):
        """The first character of a material's name, counted from '/', picks its modifier (car.c)."""
        for name in track_write.DUSTY:
            k = ord(track_write.ground_name(name)[0]) - ord("/")
            self.assertEqual(track_write.MODIFIERS[k][0], "grass")
        self.assertEqual(track_write.ground_name("ROAD.MAT"), "ROAD.MAT")


class PixTests(unittest.TestCase):
    def test_soft_edges_reach_the_game(self):
        """Pictures with clear texels are written with an opacity per texel."""
        t = Files()
        effects.write_flames(t)
        deep = [d for p, d in t.files.items() if "/PIX16/" in p]
        self.assertEqual(len(deep), len(effects.FLAME_SIZES))
        for data in deep:
            # file info (16 bytes), chunk head (8), then the type of the pixelmap
            self.assertEqual(struct.unpack_from(">B", data, 24)[0], brfile.BR_PMT_RGBA_4444)


if __name__ == "__main__":
    unittest.main()
