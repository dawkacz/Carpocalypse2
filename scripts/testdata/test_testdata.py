#!/usr/bin/env python3
"""Checks for the synthetic test car art and crush tuning.

    python3 scripts/testdata/test_testdata.py

No game, SDL or Pillow needed. The C side of the damage tuning is checked by
the damage suite (c2_damage_tests, ``test_data_*`` tests), which reads the
same crush_settings.txt.
"""

import os
import re
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import carart  # noqa: E402
import make_boot_data  # noqa: E402
import palette  # noqa: E402

# The vehicles whose menu picture is drawn by carart and whose flaps are boxes.
# The realistic ones bring both from Blender (test_skinned.py).
CLASSIC = [spec for spec in make_boot_data.VEHICLES if "skin" not in spec]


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
        """Each opponent's car must look different in the menus: the bonnet
        (body paint, clear of the side glass) of the three liveries is
        dominated by red, blue and yellow."""
        bonnet = carart.side_landmarks(
            next(v for v in make_boot_data.VEHICLES if v["menu_style"] == "coupe"))["bonnet"]
        x0, y0, x1, y1 = bonnet
        body = {}
        for name in carart.PAINTS:
            px = carart.car_picture_pixels(192, 128, name)
            strip = [px[y * 192 + x] for y in range(y0 + 1, y1 - 1) for x in range(x0 + 4, x1 - 4)]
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
        """One door per side. Its side glass sits on that door, not in a
        second door behind it. A pickup cab and a lorry cab are a short
        fraction of a long vehicle, so the door is not a fixed 50px span."""
        for name, st in carart.STYLES.items():
            self.assertEqual(st["doors"], 1, name)
            dx0, _dy0, dx1, _dy1 = carart._bbox(st["door"])
            self.assertGreaterEqual(dx1 - dx0, 30, name)
            self.assertEqual(st["quarter"], [], name)
            wx0, _wy0, wx1, _wy1 = carart._bbox(st["window"])
            self.assertGreaterEqual(wx0, dx0 - 2, name)
            self.assertLessEqual(wx1, dx1 + 2, name)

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
        """Every classic stem, including TESTCAR, uses a carart style whose outline is
        that stem's race mesh. Style+paint+livery triples are unique.
        TESTCAR and COUPE share the deck-lid mesh and the red paint; COUPE's
        shoulder band is inside the outline. PICKUP and FLATBED share the
        pickup mesh and differ by paint. COUPE / HATCHBACK / FLATBED stay
        separate models."""
        from vehicles.images import car_picture_pixels as flat_box_pixels

        vehicles = CLASSIC
        self.assertTrue(all(v.get("menu_style") for v in vehicles))
        triples = [(v["menu_style"], v["menu_paint"], v.get("menu_livery", 0)) for v in vehicles]
        self.assertEqual(len(set(triples)), len(triples))
        for v in vehicles:
            self.assertIn(v["menu_style"], carart.STYLES)
            self.assertIn(v["menu_paint"], carart.PAINTS)
        stems = {v["name"] for v in vehicles}
        for name in ("TESTCAR", "PICKUP", "OFFROAD", "LORRY", "COUPE", "HATCHBACK", "FLATBED"):
            self.assertIn(name, stems)
        opponent_stems = {car_file for _, _, _, car_file in make_boot_data.OPPONENTS}
        for v in vehicles:
            self.assertIn(v["name"] + ".TXT", opponent_stems)

        def menu(spec):
            return carart.car_picture(
                192, 128, spec["menu_paint"], spec["menu_style"],
                livery=spec.get("menu_livery", 0), spec=spec)

        pictures = {v["name"]: menu(v) for v in vehicles}
        names = sorted(pictures)
        for i, a in enumerate(names):
            for b in names[i + 1:]:
                differing = sum(1 for p, q in zip(pictures[a].px, pictures[b].px) if p != q)
                self.assertGreater(differing, 200, (a, b))
        # Same mesh => same silhouette. The livery does not move the outline.
        self.assertEqual(pictures["TESTCAR"].mask, pictures["COUPE"].mask)
        self.assertEqual(pictures["PICKUP"].mask, pictures["FLATBED"].mask)
        flat = flat_box_pixels(192, 128, next(v["colour"] for v in vehicles if v["name"] == "TESTCAR"))
        self.assertGreater(sum(1 for p, q in zip(pictures["TESTCAR"].px, flat) if p != q), 1000)

    def test_older_vehicles_match_style_quality(self):
        """PICKUP / OFFROAD / LORRY menu art is asymmetric and detailed like
        the newer coupe / hatchback / flatbed styles (not flat placeholders)."""
        for name in ("pickup", "offroad", "lorry"):
            st = carart.STYLES[name]
            art = carart.car_picture(192, 128, st["paint"], name)
            self.assertGreater(carart.silhouette_asymmetry(art), 4.0, name)
            self.assertGreater(len(set(art.px)), 400, name)

    def test_side_view_follows_flap_parts(self):
        """The intact menu silhouette is the race mesh seen from the right.

        The highest pixel in the peak column is the mesh roof (roof bars
        count). The bonnet, deck lid, upright hatch or tailgate sets the
        outline height on its own column, so a deck lid stays lower than the
        roof and an upright rear panel stays tall. Wheel centres sit on the
        tyres and the tyre does not extend below the ground line.
        """
        def top_at(art, x):
            x = int(x)
            for y in range(art.height):
                if art.mask[y * art.width + x]:
                    return y
            return None

        for spec in CLASSIC:
            art = carart.car_picture(
                192, 128, spec["menu_paint"], spec["menu_style"],
                livery=spec.get("menu_livery", 0), spec=spec)
            mark = carart.side_landmarks(spec)
            self.assertEqual(top_at(art, mark["peak_x"]), mark["roof_y"], spec["name"])
            self.assertFalse(any(art.mask[(mark["roof_y"] - 1) * 192 + x] for x in range(192)), spec["name"])
            for part in ("bonnet", "rear", "cargo"):
                rect = mark[part]
                if rect is None:
                    continue
                x = (rect[0] + rect[2]) // 2
                y = (rect[1] + rect[3]) // 2
                self.assertEqual(top_at(art, x), rect[1], (spec["name"], part))
                self.assertTrue(art.mask[y * 192 + x], (spec["name"], part))
            dx0, dy0, dx1, dy1 = mark["door"]
            self.assertTrue(art.mask[((dy0 + dy1) // 2) * 192 + (dx0 + dx1) // 2], spec["name"])
            for cx, cy, radius in mark["wheels"]:
                self.assertTrue(art.mask[int(cy) * 192 + int(cx)], spec["name"])
                below = int(round(cy + radius)) + 2
                self.assertLess(below, 128, spec["name"])
                self.assertFalse(art.mask[below * 192 + int(cx)], spec["name"])
            if spec["kind"] == "loader":
                # No bonnet or freight; the bucket reaches past the front
                # wheel, and the cab door (platform under the glass) is lower
                # than the roof.
                self.assertIsNone(mark["bonnet"], spec["name"])
                self.assertIsNone(mark["cargo"], spec["name"])
                self.assertGreater(mark["nose_x"], max(cx + radius for cx, _cy, radius in mark["wheels"]) + 5,
                                   spec["name"])
                self.assertGreater(mark["door"][1], mark["roof_y"] + 2, spec["name"])
            elif spec["kind"] != "lorry":
                self.assertIsNotNone(mark["bonnet"], spec["name"])
                self.assertIsNotNone(mark["rear"], spec["name"])
                # The nose panel is lower than the cabin roof.
                self.assertGreater(mark["bonnet"][1], mark["roof_y"] + 2, spec["name"])
            else:
                self.assertIsNone(mark["bonnet"], spec["name"])
                self.assertIsNotNone(mark["cargo"], spec["name"])
                # The cargo box is the tallest part; the cab door is lower.
                self.assertEqual(mark["cargo"][1], mark["roof_y"], spec["name"])
                self.assertGreater(mark["door"][1], mark["roof_y"] + 2, spec["name"])


class LoadScrnTests(unittest.TestCase):
    """StartLoadingScreen needs LOADSCRN.PIX under each graf PIXELMAP tree."""

    def test_pixels_size_and_determinism(self):
        import loadscrn

        a = loadscrn.loadscrn_pixels()
        b = loadscrn.loadscrn_pixels()
        self.assertEqual(len(a), loadscrn.LOADSCRN_W * loadscrn.LOADSCRN_H)
        self.assertEqual(a, b)
        # Splash is not a flat fill: title, cars and map wash add colour variety.
        self.assertGreater(len(set(a)), 500)

    def test_misc_pixelmaps_writes_loadscrn(self):
        """gen_misc_pixelmaps emits PIX8 + PIX16 LOADSCRN for every GRAF_DIRS mode
        so prepare-android-assets / make_boot_data ship the splash."""
        from datatree import DataTree
        from generators.core import gen_misc_pixelmaps
        from vehicles.specs import GRAF_DIRS

        with tempfile.TemporaryDirectory() as tmp:
            t = DataTree(tmp)
            gen_misc_pixelmaps(t)
            for d in GRAF_DIRS:
                for depth in ("PIX8", "PIX16"):
                    path = os.path.join(tmp, "DATA", d, "PIXELMAP", depth, "LOADSCRN.PIX")
                    self.assertTrue(os.path.isfile(path), path)
                    self.assertGreater(os.path.getsize(path), 1000)

    def test_misc_pixelmaps_writes_per_frame_headup_images(self):
        """Images a race headup loads lazily every frame until found (litopstat:
        DoOpponentStatusHeadup) exist under their exact lower-case stem, so the
        race never retries failed opens per frame (Android opens exact names)."""
        from datatree import DataTree
        from generators.core import gen_misc_pixelmaps
        from vehicles.specs import GRAF_DIRS

        with tempfile.TemporaryDirectory() as tmp:
            t = DataTree(tmp)
            gen_misc_pixelmaps(t)
            for d in GRAF_DIRS:
                for depth in ("PIX8", "PIX16"):
                    path = os.path.join(tmp, "DATA", d, "PIXELMAP", depth, "litopstat.PIX")
                    self.assertTrue(os.path.isfile(path), path)


class HudArtTests(unittest.TestCase):
    """Synthesised in-race HUD images (hud.py) stay sized for the hardware quads."""

    def test_hud_image_sizes_and_transparency(self):
        import hud

        imgs = hud.hud_images()
        self.assertEqual(imgs["rev1.tif"][:2], (hud.REV_SIZE, hud.REV_SIZE))
        self.assertEqual(imgs["rev13.tif"][:2], (hud.REV_SIZE, hud.REV_SIZE))
        self.assertEqual(imgs["greytop5.tif"][:2], (hud.DAMAGE_W, hud.DAMAGE_H))
        self.assertEqual(imgs["powerbar.tif"][:2], (128, 16))
        self.assertEqual(imgs["timerlhs.tif"][:2], (64, 64))
        self.assertEqual(imgs["iconarmour.tif"][:2], (16, 16))
        # Corners of the dial stay fully transparent (masked copy key = 0).
        self.assertEqual(imgs["rev1.tif"][2][0], hud.TRANSPARENT)
        self.assertEqual(hud.speedo_image()[:2], (hud.DIGIT_W, hud.DIGIT_H * 10))
        self.assertEqual(hud.gears_image()[:2], (hud.DIGIT_W, hud.DIGIT_H * 8))

    def test_rev_frames_brighten_and_are_deterministic(self):
        import hud

        a = hud.hud_images()
        b = hud.hud_images()
        self.assertEqual(a["rev7.tif"][2], b["rev7.tif"][2])

        def mean_sat(px):
            lit = [p for p in px if p[3]]
            return sum(max(p[0], p[1], p[2]) for p in lit) / len(lit)

        self.assertGreater(mean_sat(a["rev13.tif"][2]), mean_sat(a["rev1.tif"][2]))

    def test_damage_lights_sit_on_diagram(self):
        import hud

        for x, y in hud.DAMAGE_UNIT_POS.values():
            self.assertGreaterEqual(x, 0)
            self.assertGreaterEqual(y, 0)
            self.assertLessEqual(x, hud.DAMAGE_W - hud.DAMAGE_CELL)
            self.assertLessEqual(y, hud.DAMAGE_H - hud.DAMAGE_CELL)

    def test_contact_sheet_is_a_png(self):
        import hud

        png = hud.contact_sheet(scale=1)
        self.assertEqual(png[:8], b"\x89PNG\r\n\x1a\n")


class MoodAndHudStringTests(unittest.TestCase):
    """STATUS.TXT moods and race headup TEXT.TXT labels stay clear and safe."""

    def test_mood_messages_cover_all_statuses(self):
        from generators.core import MOOD_MESSAGES

        self.assertEqual(sorted(MOOD_MESSAGES.keys()), list(range(9)))
        for mood, msgs in MOOD_MESSAGES.items():
            self.assertTrue(1 <= len(msgs) <= 10, mood)
            for msg in msgs:
                self.assertTrue(msg, mood)
                # STATUS lines use %/& for pronouns, never sprintf formats.
                self.assertNotRegex(msg, r"%[0-9sd]")
                self.assertEqual(msg, msg.upper())

    def test_gen_status_messages_writes_clear_labels(self):
        from datatree import DataTree
        from generators.core import MOOD_MESSAGES, gen_status_messages

        with tempfile.TemporaryDirectory() as tmp:
            t = DataTree(tmp)
            gen_status_messages(t)
            path = os.path.join(tmp, "DATA", "STATUS.TXT")
            with open(path, encoding="ascii") as f:
                text = f.read()
        self.assertNotIn("MOOD 0", text)
        self.assertIn("HUNTING YOU", text)
        self.assertIn("FROZEN", text)
        self.assertIn("WASTED", text)
        for msgs in MOOD_MESSAGES.values():
            for msg in msgs:
                self.assertIn(msg, text)

    def test_status_txt_reads_back_like_read_mood_messages(self):
        """ReadMoodMessages reads STATUS.TXT with GetAnInt / GetALineAndDontArgue,
        which skip any line whose first non-blank character is not a letter, a
        digit or one of ``*-+.!&}{~('"@``. A mood line starting with the "%"
        pronoun was skipped, the counts fell out of step, GetAnInt parsed a
        message into an uninitialised count and the loop wrote past
        gOppo_status_messages over BRender's allocator. Invariant: read the way
        the game reads it, the file gives back MOOD_MESSAGES exactly."""
        from datatree import DataTree
        from generators.core import MOOD_MESSAGES, gen_status_messages

        with tempfile.TemporaryDirectory() as tmp:
            gen_status_messages(DataTree(tmp))
            with open(os.path.join(tmp, "DATA", "STATUS.TXT"), encoding="ascii") as f:
                raw = [ln.rstrip("\r\n") for ln in f]
        lines = iter(raw)

        def get_a_line():
            # GetALineWithNoPossibleService's comment/blank skipping.
            for ln in lines:
                ln = ln.lstrip(" \t")
                if ln and (ln[0].isalnum() or ln[0] in "*-+.!&}{~('\"@"):
                    return ln
            self.fail("STATUS.TXT ran out of lines")

        for mood in range(9):
            count_line = get_a_line()
            self.assertRegex(count_line, r"^\d+[\t ,/]", "mood %d count" % mood)
            count = int(count_line.split()[0])
            self.assertEqual([get_a_line() for _ in range(count)], list(MOOD_MESSAGES[mood]),
                             "mood %d" % mood)

    def test_misc_strings_have_pronouns_and_no_formats(self):
        from generators.core import MISC_STRINGS, gen_misc_strings

        for i in (256, 257, 258, 259):
            self.assertIn(i, MISC_STRINGS)
        self.assertEqual(MISC_STRINGS[256], "HE")
        self.assertEqual(MISC_STRINGS[18], "KILLS")
        self.assertEqual(MISC_STRINGS[42], "FINAL LAP")
        for text in MISC_STRINGS.values():
            self.assertNotRegex(text, r"%[0-9sd]")

        with tempfile.TemporaryDirectory() as tmp:
            from datatree import DataTree

            tree = DataTree(tmp)
            gen_misc_strings(tree)
            with open(os.path.join(tmp, "DATA", "TEXT.TXT"), encoding="ascii") as f:
                lines = [ln.rstrip("\n") for ln in f]
        self.assertEqual(len(lines), 300)
        self.assertEqual(lines[21], "CP")
        self.assertEqual(lines[256], "HE")
        self.assertEqual(lines[175], "ARMOUR UPGRADED")

    def test_key_names_belong_to_their_keys(self):
        """The Controls menu shows line key + 2 of KEYNAMES.TXT for a key. Which key is where on the keyboard and on
        a gamepad, the game's own source says."""
        from datatree import DataTree
        from generators.world import PAD_BUTTON_NAMES, gen_key_names

        src = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "src", "port", "sdl3")
        with open(os.path.join(src, "sdl3_input.c"), encoding="ascii") as f:
            scan_codes = dict(re.findall(r"gScan_code\[(\d+)\] = SDL_SCANCODE_(\w+);", f.read()))
        with open(os.path.join(src, "joysticks.h"), encoding="ascii") as f:
            pad_buttons = int(re.search(r"kJoystick_button_count = (\d+)", f.read()).group(1))
        with tempfile.TemporaryDirectory() as tmp:
            gen_key_names(DataTree(tmp))
            with open(os.path.join(tmp, "DATA", "KEYNAMES.TXT"), encoding="ascii") as f:
                lines = [ln.rstrip("\r\n") for ln in f]

        self.assertEqual(len(lines), 153)
        # 0 to 3 are Shift, Alt and Ctrl on either side: PDSetKeyArray puts them together from the others.
        keys = {0, 1, 2, 3} | {int(place) - 12 for place in scan_codes} | {107 + n for n in range(pad_buttons)}
        self.assertEqual({n - 2 for n, name in enumerate(lines) if name != "NONE"}, keys)
        same = {"CAPSLOCK": "CAPS LOCK", "RSHIFT": "R SHIFT", "RALT": "R ALT", "RCTRL": "R CTRL", "LSHIFT": "L SHIFT",
                "LALT": "L ALT", "LCTRL": "L CTRL", "APOSTROPHE": "QUOTE", "LEFTBRACKET": "L BRACKET",
                "RIGHTBRACKET": "R BRACKET", "PAGEUP": "PAGE UP", "PAGEDOWN": "PAGE DOWN",
                "NUMLOCKCLEAR": "NUM LOCK", "KP_MULTIPLY": "KP TIMES", "KP_DECIMAL": "KP PERIOD",
                "SCROLLLOCK": "SCRL LOCK"}
        for place, name in scan_codes.items():
            self.assertEqual(lines[int(place) - 12 + 2], same.get(name, name.replace("_", " ")))
        self.assertEqual(len(PAD_BUTTON_NAMES), pad_buttons)
        self.assertEqual(lines[107 + 2], "PAD A")
        self.assertEqual(lines[107 + 2 + pad_buttons], "NONE")
        for name in lines:
            self.assertLessEqual(len(name), 9)

    def test_controls_have_names(self):
        """One name for each action of the Controls menu, short enough for its column."""
        import menus

        src = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "src", "original", "game")
        with open(os.path.join(src, "interface.c"), encoding="latin-1") as f:
            count = int(re.search(r"gControls_frontend_to_key_mapping_lut\[(\d+)\] = \{", f.read()).group(1))
        self.assertEqual(len(menus.CONTROL_NAMES), count)
        self.assertEqual(len(set(menus.CONTROL_NAMES)), count)
        for name in menus.CONTROL_NAMES:
            self.assertLessEqual(len(name), 14)


class RegistryTests(unittest.TestCase):
    """DATA/REG: tables and lights loaded at boot."""

    def test_there_is_one_sun(self):
        """DRLoadLights (loading3.c) makes a directional light per file in
        REG/LIGHTS: none leaves every track without sun and shadows."""
        from datatree import DataTree
        from generators.core import gen_registry

        with tempfile.TemporaryDirectory() as tmp:
            gen_registry(DataTree(tmp))
            self.assertEqual(len(os.listdir(os.path.join(tmp, "DATA", "REG", "LIGHTS"))), 1)

    def test_the_sky_has_a_material(self):
        """InitDepthEffects (depth.c) takes the material of the sky from
        REG/MATERIAL and ends the game when it is missing."""
        from datatree import DataTree
        from generators.core import gen_registry

        with tempfile.TemporaryDirectory() as tmp:
            gen_registry(DataTree(tmp))
            with open(os.path.join(tmp, "DATA", "REG", "MATERIAL", "HORIZON.MAT"), "rb") as f:
                self.assertIn(b"HORIZON.MAT", f.read())


class PowerupsLayoutTests(unittest.TestCase):
    """LoadPowerups + disable-TIFF needs POWERUPS root .PIX for directory enum."""

    def test_gen_powerups_writes_root_and_pix16(self):
        """GENERAL.TXT sets disable TIFF conversion; LoadAllImagesInDirectory then
        scans POWERUPS/ only. Root CIRCLES/SQUARES/DIAMONDS.PIX must exist so
        stems are discovered; PIX16 twins remain for LoadBunchOfPixies."""
        from datatree import DataTree
        from generators.core import gen_powerups
        from vehicles.specs import GRAF_DIRS

        names = ("CIRCLES", "SQUARES", "DIAMONDS", "TESTICON", "CASHICON", "FIXICON")
        with tempfile.TemporaryDirectory() as tmp:
            t = DataTree(tmp)
            gen_powerups(t)
            for d in GRAF_DIRS:
                for name in names:
                    root = os.path.join(tmp, "DATA", d, "POWERUPS", name + ".PIX")
                    pix16 = os.path.join(tmp, "DATA", d, "POWERUPS", "PIX16", name + ".PIX")
                    self.assertTrue(os.path.isfile(root), root)
                    self.assertTrue(os.path.isfile(pix16), pix16)
                    self.assertGreater(os.path.getsize(root), 100)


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

    def test_wall_hit_opens_flaps_before_detach_and_split(self):
        """One direct hit adds about the crush force (nearest-vertex weight is
        at most 1) to the detach accumulator, and a flap starts swinging on
        any hit past min crush. Ease scales the normal detach force: easy 0.5
        (bumpers and glass), normal 1 (every flap), difficult 2 (lorry box).
        A wall hit is 0.16..0.26. The lightest car splits at mass * split-XZ
        (softness and snappability are both 1)."""
        vals = self.values()
        min_crush, split_xz, normal = vals[2], vals[6], vals[15]
        wall_lo, wall_hi = 0.16, 0.26
        easy, difficult = 0.5 * normal, 2.0 * normal
        lightest = min(v["mass"] for v in make_boot_data.VEHICLES)
        split_impulse = lightest * split_xz
        for suffix, ease, _kind in make_boot_data.VEHICLE_PARTS:
            self.assertEqual(ease, "easy", suffix)
            self.assertNotIn(" ", ease)
        self.assertLess(min_crush, easy)
        self.assertLess(easy, wall_lo)
        self.assertLess(wall_hi, normal)
        self.assertLess(normal, difficult)
        self.assertLess(difficult, split_impulse)
        self.assertLess(wall_hi, split_impulse)

    def test_general_txt_contains_block(self):
        with tempfile.TemporaryDirectory() as tmp:
            make_boot_data.main([tmp])
            with open(os.path.join(tmp, "DATA", "GENERAL.TXT"), encoding="ascii") as f:
                text = f.read()
        for line in make_boot_data.crush_settings_block():
            self.assertIn(line, text)


class FlapPartTests(unittest.TestCase):
    """Bonnet, trunk/tailgate and side doors on car, pickup and off-road stems.

    The lorry's freight is lorry_cargo (cargo box and barn doors), not these
    flap panels.
    Hinge indices are into the part mesh, and the body has a vertex next to
    each hinge so the loader can pin the flap.
    """

    def _bare(self, spec):
        from vehicles.crush import crush_text
        return [line.split("//")[0].strip() for line in crush_text(spec) if line.split("//")[0].strip()]

    def test_flap_actors_and_wam_match(self):
        from vehicles.mesh import flap_mesh_and_hinges, flap_panels
        from vehicles.parts import vehicle_parts
        from vehicles.specs import VEHICLE_PARTS

        for spec in CLASSIC:
            panels = flap_panels(spec)
            parts = vehicle_parts(spec)
            bare = self._bare(spec)
            suffixes = [p["suffix"] for p in panels]
            self.assertLessEqual(len(spec["name"].lower()), 15)
            for key in parts:
                # actor_name[16] includes the NUL; GetAString strcpy's into it.
                self.assertLessEqual(len(key), 15, key)
            if spec["kind"] == "loader":
                # No flaps: the bucket is the one extra detach record.
                n = spec["name"].lower()
                self.assertEqual(panels, [])
                self.assertIn(n + "bckt", parts)
                self.assertEqual(bare.count("flap"), 0)
                self.assertEqual(bare.count("detach"), len(VEHICLE_PARTS) + 1)
                self.assertEqual(bare[bare.index(n + "bckt") + 1], "hard")
                continue
            if spec["kind"] == "lorry":
                n = spec["name"].lower()
                self.assertEqual(panels, [])
                self.assertIn(n + "cargo", parts)
                self.assertNotIn(n + "bonnet", parts)
                self.assertNotIn(n + "doorl", parts)
                self.assertNotIn(n + "doorr", parts)
                continue
            self.assertEqual(suffixes, ["bonnet", "doorl", "doorr", suffixes[-1]])
            self.assertIn(suffixes[-1], ("trunk", "tailgate"))
            self.assertEqual(bare.count("flap"), 4)
            self.assertEqual(bare.count("detach"), len(VEHICLE_PARTS))
            body = spec["name"].lower()
            self.assertEqual(int(bare[bare.index(body) - 1]), 1 + len(VEHICLE_PARTS) + 4)
            for panel in panels:
                actor = body + panel["suffix"]
                self.assertIn(actor, parts)
                self.assertGreaterEqual(len(actor), 4)
                mesh, hinges = flap_mesh_and_hinges(panel)
                self.assertEqual(len(mesh.vertices), len(parts[actor].vertices))
                for index in hinges:
                    self.assertGreaterEqual(index, 0)
                    self.assertLess(index, 8)
                    self.assertEqual(mesh.vertices[index], parts[actor].vertices[index])
                self.assertEqual(len(set(hinges)), 3)
                # The three following lines after "flap" for this actor are the indices.
                at = bare.index(actor)
                self.assertEqual(bare[at + 1], "soft")
                self.assertEqual(bare[at + 2], "flap")
                self.assertEqual([int(bare[at + 3]), int(bare[at + 4]), int(bare[at + 5])], list(hinges))
                self.assertEqual(bare[at + 6], "0")
                self.assertEqual(bare[at + 7], panel["ease"])
                self.assertEqual(panel["ease"], "normal")
                self.assertNotIn(" ", panel["ease"])
                self.assertEqual(bare[at + 8], "box")
            # Side doors are the ones the loader treats as doors; lids are not.
            self.assertIn("door", body + "doorl")
            self.assertNotIn("door", body + "bonnet")
            self.assertNotIn("dor", body + suffixes[-1])

    def test_hinge_axes_and_body_pins(self):
        """Doors hinge vertically, lids along X, and each hinge vertex has its own nearby body vertex."""
        from vehicles.mesh import flap_mesh_and_hinges, flap_panels, vehicle_mesh

        for spec in CLASSIC:
            panels = flap_panels(spec)
            if not panels:
                continue
            body = vehicle_mesh(spec)
            for panel in panels:
                mesh, hinges = flap_mesh_and_hinges(panel)
                a = mesh.vertices[hinges[0]]
                b = mesh.vertices[hinges[1]]
                axis = [b[k] - a[k] for k in range(3)]
                if panel["suffix"] in ("doorl", "doorr"):
                    self.assertGreater(abs(axis[1]), abs(axis[0]) + abs(axis[2]))
                else:
                    self.assertGreater(abs(axis[0]), abs(axis[1]) + abs(axis[2]))
                nearest = []
                for index in (hinges[0], hinges[2]):
                    point = mesh.vertices[index]
                    best_i, best_d = None, 1e9
                    for i, vert in enumerate(body.vertices):
                        d = sum((point[k] - vert[k]) ** 2 for k in range(3)) ** 0.5
                        if d < best_d:
                            best_i, best_d = i, d
                    self.assertLess(best_d, 0.012, "%s %s hinge %d is %.4f from the body" % (
                        spec["name"], panel["suffix"], index, best_d))
                    nearest.append(best_i)
                self.assertNotEqual(nearest[0], nearest[1], "%s %s shares one body pin" % (spec["name"], panel["suffix"]))

    def test_cabin_is_inside_the_body_and_parts_stay_in_the_box(self):
        from vehicles.mesh import vehicle_cabin, vehicle_mesh
        from vehicles.parts import vehicle_parts
        from vehicles.specs import VEHICLE_PARTS, vehicle_colours

        for spec in CLASSIC:
            colours = set(vehicle_colours(spec))
            meshes = {spec["name"]: vehicle_mesh(spec)}
            meshes.update(vehicle_parts(spec))
            for name, mesh in meshes.items():
                for mat in mesh.materials:
                    self.assertIn(mat, colours, name)
                for p in mesh.vertices:
                    self.assertGreaterEqual(p[1], -1e-6, (spec["name"], name, p))
                    for k in range(3):
                        self.assertGreaterEqual(p[k], spec["min"][k] - 0.01, (spec["name"], name, p))
                        self.assertLessEqual(p[k], spec["max"][k] + 0.01, (spec["name"], name, p))
            if spec["kind"] in ("lorry", "loader"):
                # Closed glass cab instead of an open cabin with seats.
                self.assertIn(spec["name"] + "GLASS.MAT", meshes[spec["name"]].materials)
                continue
            (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
            inside = [p for p in meshes[spec["name"]].vertices
                      if cx0 + 0.02 < p[0] < cx1 - 0.02 and cy0 + 0.005 < p[1] < cy1 - 0.01
                      and cz0 + 0.02 < p[2] < cz1 - 0.02]
            self.assertGreater(len(inside), 0, spec["name"])
            for suffix, _, _ in VEHICLE_PARTS:
                self.assertIn(spec["name"].lower() + suffix, meshes)

    def test_rear_hinge_matches_body_style(self):
        from vehicles.mesh import flap_panels
        from vehicles.specs import VEHICLES

        by_name = {spec["name"]: spec for spec in VEHICLES}
        self.assertEqual(_rear(by_name["TESTCAR"])["hinge_edge"], "x-z")
        self.assertEqual(_rear(by_name["COUPE"])["hinge_edge"], "x-z")
        self.assertEqual(_rear(by_name["HATCHBACK"])["hinge_edge"], "x+y")
        self.assertEqual(_rear(by_name["HATCHBACK"])["suffix"], "trunk")
        self.assertEqual(_rear(by_name["PICKUP"])["suffix"], "tailgate")
        self.assertEqual(_rear(by_name["PICKUP"])["hinge_edge"], "x-y")
        self.assertEqual(_rear(by_name["FLATBED"])["hinge_edge"], "x-y")
        off = _rear(by_name["OFFROAD"])
        self.assertEqual(off["hinge_edge"], "x+y")
        self.assertGreater(len(off["extras"]), 0)


def _rear(spec):
    from vehicles.mesh import flap_panels
    return flap_panels(spec)[-1]


def _rgb(index):
    colour = palette.colours()[index]
    return (colour >> 16) & 255, (colour >> 8) & 255, colour & 255


class MapPaletteTests(unittest.TestCase):
    """Map arrows index the render palette (gCar_map_colours, OppositeColour).

    Slot 4 is the player, 0x34 an alive opponent, 0 a dead car and 0xff the
    white border OppositeColour picks for that dark index.
    """

    def test_player_red_opponents_yellow_dead_black_white_border(self):
        red, green, blue = _rgb(4)
        self.assertGreater(red, 180)
        self.assertLess(green, 80)
        self.assertLess(blue, 80)
        red, green, blue = _rgb(0x34)
        self.assertGreater(red, 180)
        self.assertGreater(green, 180)
        self.assertLess(blue, 80)
        self.assertEqual(_rgb(0), (0, 0, 0))
        self.assertEqual(_rgb(0xFF), (255, 255, 255))
        self.assertNotEqual(palette.index("blue"), 4)
        red, green, blue = _rgb(palette.index("blue"))
        self.assertGreater(blue, red)
        self.assertGreater(blue, green)


class FullscreenMapKeymapTests(unittest.TestCase):
    """Tab must bind KEYMAP slot 0x39 (gToggle_array ToggleMap) to engine key 53.

    Engine key 53 is gScan_code[65] = TAB on both SDL3 and Win32. Without this
    binding, Tab never calls ToggleMap even when TESTMAP exists (issue #92).
    """

    def test_tab_binds_fullscreen_map_slot(self):
        from datatree import DataTree
        from generators.core import TOGGLE_KEYS, gen_keymaps

        self.assertEqual(TOGGLE_KEYS[0x39], 53)
        with tempfile.TemporaryDirectory() as tmp:
            t = DataTree(tmp)
            gen_keymaps(t)
            for i in range(4):
                path = os.path.join(tmp, "DATA", "KEYMAP_%d.TXT" % i)
                with open(path) as f:
                    mapping = [int(line.strip()) for line in f if line.strip()]
                self.assertEqual(len(mapping), 77)
                self.assertEqual(mapping[0x39], 53)
                self.assertEqual(mapping[0x23], TOGGLE_KEYS[0x23])  # minimap: M


# gDamage_names in loading.c: the only system names GetDamageProgram accepts.
DAMAGE_NAMES = ("engine", "transmission", "driver", "steering",
                "lf_brake", "rf_brake", "lr_brake", "rr_brake",
                "lf_wheel", "rf_wheel", "lr_wheel", "rr_wheel")


def read_damage_programs(lines):
    """Reads the six damage programs back the way GetDamageProgram does:
    returns {side: [(conditions, effects)]}, conditions as (axis, op, share)."""
    it = iter(lines)
    programs = {}
    for side in ("top", "bottom", "left", "right", "front", "rear"):
        count = int(next(it).split("\t")[0])
        clauses = []
        for _ in range(count):
            conditions = []
            line = next(it)
            tokens = line.replace("&", " ").replace(",", " ").replace("/", " ").split()
            for i, token in enumerate(tokens):
                if token[0] not in "xyz" or len(conditions) == 2:
                    break
                if token[1] not in "<>":
                    raise ValueError("bad condition " + token)  # FatalError in the game
                conditions.append((token[0], token[1], float(token[2:])))
                if i + 1 == len(tokens) and len(conditions) < 2:
                    # The game asks strtok for another word, gets NULL and
                    # dereferences it.
                    raise ValueError("condition line ends after one test: " + line)
            effects = []
            for _ in range(int(next(it).split("\t")[0])):
                name, weakness = next(it).split(",")
                effects.append((name, float(weakness)))
            clauses.append((conditions, effects))
        programs[side] = clauses
    return programs


class CarFileDamageAndCameraTests(unittest.TestCase):
    def test_damage_programs_parse_and_cover_every_system(self):
        """Every car file's damage programs read back through
        GetDamageProgram's rules: at most two conditions and four effects per
        clause, known system names, positive weaknesses, shares inside 0..1
        on the axes ApplyDamage normalises for that side. Together they can
        damage all twelve systems, and a front hit always reaches the engine."""
        from vehicles.carfile import car_text, damage_text
        from vehicles.specs import VEHICLES
        lines = damage_text()
        for spec in VEHICLES:
            text = car_text(spec)
            start = text.index(lines[0])
            self.assertEqual(text[start:start + len(lines)], lines, spec["name"])
        programs = read_damage_programs(lines)
        axes = {"top": "", "bottom": "xz", "left": "z", "right": "z", "front": "x", "rear": "x"}
        hit = set()
        for side, clauses in programs.items():
            self.assertTrue(clauses, side)
            for conditions, effects in clauses:
                self.assertLessEqual(len(conditions), 2)
                self.assertTrue(1 <= len(effects) <= 4, side)
                for axis, _op, share in conditions:
                    self.assertIn(axis, axes[side], side)
                    self.assertTrue(0.0 < share < 1.0, side)
                for name, weakness in effects:
                    self.assertIn(name, DAMAGE_NAMES, side)
                    self.assertGreater(weakness, 0.0, side)
                    hit.add(name)
        self.assertEqual(hit, set(DAMAGE_NAMES))
        always_front = [e for c, e in programs["front"] if not c]
        self.assertIn("engine", [name for effects in always_front for name, _ in effects])

    def test_car_file_ends_with_camera_positions(self):
        """Every car file ends in a CAMERA_POSITIONS block (else the
        car-mounted camera sits at the origin, on the ground): both cameras
        lie inside the game-unit collision box, above its ride-height bottom
        and on the centre line, the cockpit one inside the scaled glass
        cabin and the bumper one ahead of it."""
        from vehicles.carfile import car_text
        from vehicles.mesh import vehicle_cabin
        from vehicles.specs import VEHICLE_SCALE, VEHICLES, game_spec
        for spec in VEHICLES:
            lines = car_text(spec)
            self.assertEqual(lines[-4], "CAMERA_POSITIONS", spec["name"])
            self.assertEqual(lines[-1], "END", spec["name"])
            bumper, cockpit = ([float(c) for c in l.split("\t")[0].split(",")] for l in lines[-3:-1])
            game = game_spec(spec)
            for cam in (bumper, cockpit):
                self.assertEqual(cam[0], 0.0, spec["name"])
                self.assertTrue(game["radius"] < cam[1] < game["max"][1], spec["name"])
                self.assertTrue(game["min"][2] < cam[2] < game["max"][2], spec["name"])
            (_, cy0, cz0), (_, cy1, cz1) = vehicle_cabin(spec)
            self.assertTrue(cy0 * VEHICLE_SCALE < cockpit[1] < cy1 * VEHICLE_SCALE, spec["name"])
            self.assertTrue(cz0 * VEHICLE_SCALE < cockpit[2] < cz1 * VEHICLE_SCALE, spec["name"])
            self.assertLess(bumper[2], cockpit[2], spec["name"])

    def test_damage_corner_matches_the_hit_side(self):
        """A clause naming one corner's wheel tests the matching half: x below
        0.5 is the left (-x) side, z below 0.5 the front (-z)."""
        from vehicles.carfile import damage_text
        for side, clauses in read_damage_programs(damage_text()).items():
            for conditions, effects in clauses:
                corners = {name[:2] for name, _ in effects if name.endswith(("_wheel", "_brake"))}
                if corners:
                    self.assertTrue(conditions, side)  # a corner needs a position test
                for corner in corners:
                    for axis, op, share in conditions:
                        if op == "<" and share <= 0.5:
                            low = True
                        elif op == ">" and share >= 0.5:
                            low = False
                        else:
                            continue  # a middle band says nothing about the half
                        letter = corner[0] if axis == "x" else corner[1]
                        self.assertEqual(low, letter == ("l" if axis == "x" else "f"), (side, corner))


if __name__ == "__main__":
    unittest.main()
