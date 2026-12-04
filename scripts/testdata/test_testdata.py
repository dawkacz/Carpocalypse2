#!/usr/bin/env python3
"""Checks for the synthetic test car art and crush tuning.

    python3 scripts/testdata/test_testdata.py

No game, SDL or Pillow needed. The C side of the damage tuning is checked by
the damage suite (c2_damage_tests, ``test_data_*`` tests), which reads the
same crush_settings.txt.
"""

import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import carart  # noqa: E402
import make_boot_data  # noqa: E402


def mean_colour(px):
    n = len(px)
    return tuple(sum(c[i] for c in px) / n for i in range(3))


class CarArtTests(unittest.TestCase):
    def test_size_and_determinism(self):
        """Same inputs give the same pixels (no randomness, no time)."""
        a = carart.car_picture_pixels(192, 128, "red")
        b = carart.car_picture_pixels(192, 128, "red")
        self.assertEqual(len(a), 192 * 128)
        self.assertEqual(a, b)

    def test_liveries_differ(self):
        """Each opponent's car must look different in the menus: the body
        area of the three liveries is dominated by red, blue and yellow."""
        body = {}
        for name in carart.PAINTS:
            px = carart.car_picture_pixels(192, 128, name)
            # A strip through the middle of the flank, clear of windows and wheels.
            strip = [px[y * 192 + x] for y in range(70, 90) for x in range(66, 134)]
            body[name] = mean_colour(strip)
        r, g, b = body["red"]
        self.assertTrue(r > g * 2 and r > b * 2, body["red"])
        r, g, b = body["blue"]
        self.assertTrue(b > r * 1.5 and b > g, body["blue"])
        r, g, b = body["yellow"]
        self.assertTrue(r > b * 2 and g > b * 2, body["yellow"])

    def test_detail_present(self):
        """The picture has real detail: many distinct colours (shading, grain,
        glass reflections), unlike the flat-block picture it replaced."""
        px = carart.car_picture_pixels(192, 128, "red")
        self.assertGreater(len(set(px)), 400)

    def test_opponents_have_distinct_car_files_and_paints(self):
        stems = [car_file for _, _, _, car_file in make_boot_data.OPPONENTS]
        self.assertEqual(len(set(stems)), len(stems))
        for paint in make_boot_data.OPPONENT_PAINTS:
            self.assertIn(paint, carart.PAINTS)
        self.assertGreaterEqual(len(make_boot_data.OPPONENT_PAINTS), len(make_boot_data.OPPONENTS))


class CrushSettingsTests(unittest.TestCase):
    def values(self):
        block = make_boot_data.crush_settings_block()
        self.assertEqual(block[0], "START OF CRUSH SETTINGS")
        self.assertEqual(block[-1], "END OF CRUSH SETTINGS")
        return [float(line.split("//")[0].split()[0]) for line in block[1:-1]]

    def test_field_count_and_version(self):
        """ReadCrushSettings reads a version and 20 values, in this order."""
        vals = self.values()
        self.assertEqual(len(vals), 21)
        self.assertEqual(vals[0], 4)

    def test_percentages_are_whole(self):
        """Index 10 (inverse buckle) and 17 (bending) are percentages passed
        to PercentageChance((int)x): a fraction would truncate to 0."""
        vals = self.values()
        for idx in (10, 17):
            self.assertEqual(vals[idx], int(vals[idx]))
            self.assertTrue(1 <= vals[idx] <= 99)

    def test_general_txt_contains_block(self):
        with tempfile.TemporaryDirectory() as tmp:
            make_boot_data.main([tmp])
            with open(os.path.join(tmp, "DATA", "GENERAL.TXT"), encoding="ascii") as f:
                text = f.read()
        for line in make_boot_data.crush_settings_block():
            self.assertIn(line, text)


if __name__ == "__main__":
    unittest.main()
