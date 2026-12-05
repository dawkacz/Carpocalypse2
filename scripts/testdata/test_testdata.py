#!/usr/bin/env python3
"""Checks for the synthetic test car art and crush tuning.

    python3 scripts/testdata/test_testdata.py

No game, SDL or Pillow needed. The C side of the damage tuning is checked by
the damage suite (c2_damage_tests, ``test_data_*`` tests), which reads the
same crush_settings.txt.
"""

import os
import struct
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

    def test_opponents_have_distinct_car_files(self):
        stems = [car_file for _, _, _, car_file in make_boot_data.OPPONENTS]
        self.assertEqual(len(set(stems)), len(stems))


def luma(p):
    return 0.3 * p[0] + 0.59 * p[1] + 0.11 * p[2]


class VehicleStyleTests(unittest.TestCase):
    """The test cars are two-door, front and rear differ, and a crash can open
    or remove the door and show the interior (see carart.py)."""

    def door_mean_luma(self, name, damage):
        st = carart.STYLES[name]
        px = carart.car_picture_pixels(192, 128, st["paint"], name, damage)
        x0, y0, x1, y1 = carart._bbox(st["door"])
        region = [px[y * 192 + x] for y in range(y0 + 6, y1 - 4) for x in range(x0 + 3, x1 - 3)]
        return sum(luma(p) for p in region) / len(region)

    def test_two_doors_one_per_side(self):
        """One long door per side and no glass behind it that a second door
        could belong to: the quarter glass base ends where the door begins."""
        for name, st in carart.STYLES.items():
            self.assertEqual(st["doors"], 1, name)
            dx0, dy0, dx1, _ = carart._bbox(st["door"])
            self.assertGreaterEqual(dx1 - dx0, 50, name)       # a 2-door's door is long
            for quarter in st["quarter"]:
                for x, y in quarter:
                    if y >= dy0 - 3:      # the glass's base; its top follows the roof over the door
                        self.assertLessEqual(x, dx0 + 2, name)

    def test_nose_differs_from_tail(self):
        """Mirrored about the car's centre, the outline must not match: the
        old symmetric saloon scored about 2 px."""
        for name, st in carart.STYLES.items():
            art = carart.car_picture(192, 128, st["paint"], name)
            self.assertGreater(carart.silhouette_asymmetry(art), 4.0, name)

    def test_vehicles_differ_from_each_other(self):
        pics = {n: carart.car_picture_pixels(192, 128, "red", n) for n in carart.STYLES}
        names = sorted(pics)
        for i, a in enumerate(names):
            for b in names[i + 1:]:
                differing = sum(1 for p, q in zip(pics[a], pics[b]) if p != q)
                self.assertGreater(differing, 192 * 128 * 0.10, (a, b))

    def test_door_states_expose_the_interior(self):
        """Intact: bright paint in the door area. Ajar: part of it is dark
        interior. Detached: the whole doorway is dark interior, and the door
        lies on the ground at the tail (bright pixels on the floor strip)."""
        for name, st in carart.STYLES.items():
            intact = self.door_mean_luma(name, "intact")
            ajar = self.door_mean_luma(name, "ajar")
            detached = self.door_mean_luma(name, "detached")
            self.assertLess(detached, intact * 0.65, name)
            self.assertLess(detached, ajar, name)
            self.assertLess(ajar, intact, name)

            def floor_door(damage):
                px = carart.car_picture_pixels(192, 128, st["paint"], name, damage)
                return sum(1 for y in range(114, 128) for x in range(3, 66) if luma(px[y * 192 + x]) > 100)

            self.assertEqual(floor_door("intact"), 0, name)
            self.assertGreater(floor_door("detached"), 100, name)

    def test_unknown_damage_state_is_rejected(self):
        with self.assertRaises(ValueError):
            carart.car_picture_pixels(192, 128, "red", "coupe", "exploded")

    def test_contact_sheet_is_a_png(self):
        png = carart.contact_sheet(scale=1)
        self.assertEqual(png[:8], b"\x89PNG\r\n\x1a\n")
        w, h = struct.unpack(">II", png[16:24])
        self.assertEqual((w, h), (192 * len(carart.DOOR_DAMAGE_STATES), 128 * len(carart.STYLES)))

    def test_menu_art_vehicles_use_carart_styles(self):
        """PICKUP / OFFROAD / LORRY and the extra COUPE / HATCHBACK / FLATBED
        stems use carart menu pictures; only TESTCAR keeps the flat drawing.
        Style+paint pairs must be unique so every menu car looks different.
        COUPE / HATCHBACK / FLATBED stay as separate models (not replacements)."""
        styled = [v for v in make_boot_data.VEHICLES if v.get("menu_style")]
        plain = [v for v in make_boot_data.VEHICLES if not v.get("menu_style")]
        self.assertEqual({v["name"] for v in plain}, {"TESTCAR"})
        self.assertEqual(
            {v["name"] for v in styled},
            {"PICKUP", "OFFROAD", "LORRY", "COUPE", "HATCHBACK", "FLATBED"},
        )
        pairs = [(v["menu_style"], v["menu_paint"]) for v in styled]
        self.assertEqual(len(set(pairs)), len(pairs))
        for v in styled:
            self.assertIn(v["menu_style"], carart.STYLES)
            self.assertIn(v["menu_paint"], carart.PAINTS)
        # Older three keep their own stems; extras are additional, not renames.
        stems = {v["name"] for v in make_boot_data.VEHICLES}
        for name in ("PICKUP", "OFFROAD", "LORRY", "COUPE", "HATCHBACK", "FLATBED"):
            self.assertIn(name, stems)
        opponent_stems = {car_file for _, _, _, car_file in make_boot_data.OPPONENTS}
        for v in styled:
            self.assertIn(v["name"] + ".TXT", opponent_stems)

    def test_older_vehicles_match_style_quality(self):
        """PICKUP / OFFROAD / LORRY menu art is asymmetric and detailed like
        the newer coupe / hatchback / flatbed styles (not flat placeholders)."""
        for name in ("pickup", "offroad", "lorry"):
            st = carart.STYLES[name]
            art = carart.car_picture(192, 128, st["paint"], name)
            self.assertGreater(carart.silhouette_asymmetry(art), 4.0, name)
            self.assertGreater(len(set(art.px)), 400, name)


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
