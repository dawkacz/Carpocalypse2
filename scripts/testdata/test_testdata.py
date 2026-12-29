#!/usr/bin/env python3
"""Checks for the synthetic test art and crush tuning.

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

import make_boot_data  # noqa: E402
import palette  # noqa: E402

class LoadScrnTests(unittest.TestCase):
    """StartLoadingScreen needs LOADSCRN.PIX under each graf PIXELMAP tree."""

    def test_pixels_size_and_determinism(self):
        import loadscrn

        a = loadscrn.loadscrn_pixels()
        b = loadscrn.loadscrn_pixels()
        self.assertEqual(len(a), loadscrn.LOADSCRN_W * loadscrn.LOADSCRN_H)
        self.assertEqual(a, b)
        # A photograph with a title, not a flat fill.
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
    """The race screen's images (hud.py) and where its texts go: sized for the engine's quads, and laid out as one panel."""

    def test_hud_image_sizes_and_transparency(self):
        import hud

        imgs = hud.hud_images()
        sizes = {"rev1.tif": "rev", "rev13.tif": "rev", "greytop5.tif": "damage", "powerbar.tif": "power",
                 "timerlhs.tif": "timer_left", "timerrhs.tif": "timer_right"}
        for name, place in sizes.items():
            self.assertEqual(imgs[name][:2], hud.PLACES[place][2:], name)
        self.assertEqual(imgs["iconarmour.tif"][:2], (16, 16))
        for name, (w, h, px) in imgs.items():
            self.assertEqual(len(px), w * h, name)
        # The masked copy skips pixels that are 0: what is see-through has to be exactly that.
        for name in ("rev1.tif", "greytop5.tif", "timerlhs.tif", "iconarmour.tif"):
            self.assertEqual(imgs[name][2][0], hud.TRANSPARENT, name)
        self.assertEqual(hud.speedo_image()[:2], (hud.DIGIT_W, hud.DIGIT_H * 10))
        self.assertEqual(hud.gears_image()[:2], (hud.GEAR_W, hud.GEAR_H * 8))

    def test_rev_frames_light_one_segment_each(self):
        """The dial gets brighter with every frame up to the twelfth, the last that DoInstruments asks for."""
        import hud

        light = [sum(max(p[:3]) for p in hud.hud_images()["rev%d.tif" % n][2]) for n in range(1, 13)]
        self.assertEqual(light, sorted(set(light)))

    def test_digits_cover_what_they_replace(self):
        """The dial's texture is painted again every frame without being cleared, so a digit's cell has no holes, and
        the cells lie inside the dial without touching each other."""
        import hud

        for image in (hud.speedo_image(), hud.gears_image()):
            self.assertNotIn(hud.TRANSPARENT, image[2])
        boxes = [(hud.SPEEDO_X + i * hud.SPEEDO_PITCH, hud.SPEEDO_Y, hud.DIGIT_W, hud.DIGIT_H) for i in range(3)]
        boxes.append((hud.GEAR_X, hud.GEAR_Y, hud.GEAR_W, hud.GEAR_H))
        self.check_apart(boxes)
        for x, y, w, h in boxes:
            for cx, cy in ((x, y), (x + w, y), (x, y + h), (x + w, y + h)):
                self.assertLess(((cx - 64) ** 2 + (cy - 64) ** 2) ** 0.5, hud.REV_RADIUS)

    def check_apart(self, boxes):
        """Fails when two of the (x, y, width, height) boxes overlap."""
        for i, (x, y, w, h) in enumerate(boxes):
            for x2, y2, w2, h2 in boxes[:i]:
                self.assertTrue(x + w <= x2 or x2 + w2 <= x or y + h <= y2 or y2 + h2 <= y, (x, y, x2, y2))

    def test_damage_parts_sit_on_diagram(self):
        """Every damage unit but the driver has a part in the car's picture, where it hides no other."""
        import hud
        from vehicles.specs import DAMAGE_UNITS

        self.assertEqual(sorted(hud.DAMAGE_DIAGRAM), [i for i in range(DAMAGE_UNITS) if i != 2])
        images = hud.cockpit_images()
        boxes = []
        for x, y, name in hud.DAMAGE_DIAGRAM.values():
            w, h = hud.DAMAGE_PARTS[name]
            self.assertEqual(images[name][:2], (w, 10 * h))
            self.assertTrue(4 <= x and x + w <= hud.DAMAGE_W - 4 and 4 <= y and y + h <= hud.DAMAGE_H - 4, name)
            boxes.append((x, y, w, h))
        self.check_apart(boxes)

    def test_instruments_continue_the_strips(self):
        """The dial, the timer and the diagram carry the glass on where a strip meets them, over the strip's whole
        height, so the top of the screen is one panel without gaps."""
        import hud

        imgs = hud.hud_images()
        for name, column in (("rev1.tif", -1), ("timerlhs.tif", 0), ("timerrhs.tif", -1), ("greytop5.tif", 0)):
            w, h, px = imgs[name]
            edge = [px[y * w + column % w] for y in range(h)]
            self.assertEqual({edge[y] for y in range(hud.STRIP_TOP, hud.STRIP_BOTTOM)} - {hud.GLASS}, set(), name)
            self.assertEqual(set(edge[hud.STRIP_BOTTOM:]), {hud.TRANSPARENT}, name)
        x = 0
        for name in ("rev", "strip_left", "timer_left", "timer_right", "strip_right", "damage"):
            self.assertEqual(hud.PLACES[name][0], x)
            x += hud.PLACES[name][2]
        self.assertEqual(x, 640)

    def test_counters_fit_the_strips(self):
        """The longest counters stay on their strip, and the timer in its window."""
        import hud
        from vehicles.specs import OPPONENTS

        def span(slot, text, font="MEDIUM_HEADUP"):
            x, _, just = hud.HEADUP_SLOTS[slot]
            width = hud.text_width(font, text)
            x -= {"l": 0, "c": width // 2, "r": width}[just]
            return x, x + width

        def inside(place, start, end):
            x, _, w, _ = hud.PLACES[place]
            self.assertTrue(x <= start and end <= x + w, (place, start, end))

        self.assertEqual(len(hud.HEADUP_SLOTS), 15)
        inside("strip_left", *span(8, "CP 12/12 LAP 10/10"))
        for text in ["WASTED 30/30"] + ["%s WASTED" % abbreviation for _, abbreviation, *_ in OPPONENTS]:
            inside("strip_left", *span(12, text))
        inside("strip_right", *span(1, "9999999 CREDITS"))
        inside("strip_right", *span(2, "999/999 KILLS"))
        # DoHeadups moves the timer, but takes its justification from the file.
        self.assertEqual(hud.HEADUP_SLOTS[7][2], "r")
        # A digit stands in the middle of its advance; the timer's window reaches from 272 to 396.
        start, end = span(7, "59:59", "BIGYELLOWTIMER")
        side = (hud.TIMER_ADVANCE - hud.FACES["BIGYELLOWTIMER"].width) // 2
        self.assertTrue(272 < start + side and end - side < 396, (start, end))
        for slot in (1, 2, 8, 12):
            y = hud.HEADUP_SLOTS[slot][1]
            self.assertTrue(hud.STRIP_TOP <= y and y + hud.FACES["MEDIUM_HEADUP"].height + 2 <= hud.STRIP_BOTTOM)

    def test_opponent_status_fits_its_plate(self):
        """DoOpponentStatusHeadup writes at fixed places (gGraf_data): a name ends before the car's picture, and a mood
        before the plate, which ends before the minimap."""
        import hud
        from generators.core import MOOD_MESSAGES
        from vehicles.specs import OPPONENTS

        x, y, w, h = hud.OPPO_PLATE
        for name, *_ in OPPONENTS:
            self.assertLessEqual(108 + hud.text_width("MEDIUM_HEADUP", name.upper()), hud.OPPO_ICON[0], name)
        for messages in MOOD_MESSAGES.values():
            for message in messages:
                text = message.replace("%", "SHE").replace("&", "HER")
                self.assertLessEqual(352 + hud.text_width("MEDIUM_HEADUP", text), x + w, text)
        self.assertLess(x + w, hud.MAP_PLACE[0])
        self.assertEqual(y + h, hud.MAP_PLACE[1] + hud.MAP_PLACE[3])

    def test_opponent_plate_leaves_the_bar_and_the_picture_free(self):
        """The game draws the plate over them. Its pieces also do not overlap (it is translucent), and face the
        camera, or the game would not draw them."""
        import hud

        def on_plate(x, y):
            inside = 0
            for piece in hud.oppo_plate():
                inside += all((x1 - x0) * (y - y0) - (y1 - y0) * (x - x0) > 0
                              for (x0, y0), (x1, y1) in zip(piece, piece[1:] + piece[:1]))
            return inside

        for bx, by, bw, bh in (hud.OPPO_BAR, hud.OPPO_ICON):
            for x in range(bx, bx + bw):
                for y in range(by, by + bh):
                    self.assertEqual(on_plate(x + 0.4, y + 0.3), 0)
        x, y, w, h = hud.OPPO_PLATE
        counts = {on_plate(i + 0.4, j + 0.3) for i in range(x, x + w) for j in range(y, y + h)}
        self.assertEqual(counts, {0, 1})
        self.assertEqual(on_plate(40.4, 445.3), 1)
        vertices, faces = hud.oppo_plate_mesh()
        for a, b, c in faces:
            (ax, ay, _), (bx, by, _), (cx, cy, _) = vertices[a], vertices[b], vertices[c]
            self.assertGreater((bx - ax) * (cy - ay) - (by - ay) * (cx - ax), 0)

    def test_every_letter_fits_its_cell(self):
        """All race fonts have every character of the menus' fonts. (hudfont.cell refuses ink outside the cell.)"""
        import glyphs
        import hud
        import hudfont
        from generators.core import POLY_FONTS

        self.assertEqual({ord(ch) for ch in hudfont.CHARACTERS} | {ord(" ")}, set(glyphs.glyph_table()) | {ord(" ")})
        self.assertEqual(hudfont.STROKES["a"], hudfont.STROKES["A"])
        for name in hud.FACES:
            for ch in hudfont.CHARACTERS:
                cell = hud.font_cell(name, ch, POLY_FONTS[name])
                self.assertEqual(len(cell), POLY_FONTS[name] ** 2)
                self.assertGreaterEqual(max(p & 15 for p in cell if p >> 12 == 15), 12, (name, ch))

    def test_font_colours_are_written_as_they_are(self):
        """The engine puts them on the corners of a letter's quad once."""
        from datatree import DataTree
        from generators.core import POLY_FONT_COLOURS, gen_poly_fonts

        with tempfile.TemporaryDirectory() as tmp:
            gen_poly_fonts(DataTree(tmp))
            with open(os.path.join(tmp, "DATA", "FontCol.TXT"), encoding="ascii") as f:
                rows = [tuple(int(n) for n in line.split()[0].split(",")) for line in f if line[0].isdigit()]
        self.assertEqual(rows, [c for top, bottom in POLY_FONT_COLOURS for c in (top, top, bottom, bottom)])

    def test_sliding_messages_read_back(self):
        """InitHeadups splits a line of SCROLLERS.TXT at blanks, commas and slashes, and DoFancyHeadup shows entry
        number + 10: all of its messages are there, in a font that has their letters."""
        import hudfont
        from datatree import DataTree
        from generators.core import SLIDING_MESSAGES, gen_scrollers

        with tempfile.TemporaryDirectory() as tmp:
            gen_scrollers(DataTree(tmp))
            with open(os.path.join(tmp, "DATA", "SCROLLERS.TXT"), encoding="ascii") as f:
                lines = [line.strip() for line in f if line[0].isdigit()]
        self.assertEqual(int(lines[0].split()[0]), len(lines) - 1)
        for number, (_, text) in SLIDING_MESSAGES.items():
            fields = re.split(r"[\t ,/]+", lines[1 + 10 + number])
            self.assertEqual(len(fields), 3, text)
            self.assertEqual(fields[2].replace("_", " "), text)
            self.assertLessEqual(set(text) - {" "}, set(hudfont.CHARACTERS))

    def test_every_opponent_has_a_car_icon(self):
        """ConvertCarIcons cuts CARICONS.PIX into pictures of 12 rows, one per opponent."""
        from vehicles.images import ICON_H, ICON_W, car_icon_pixels, gen_car_icons
        from vehicles.specs import OPPONENTS, VEHICLES

        written = {}

        class Tree:
            def image(self, folder, name, w, h, rgb=None):
                written[name] = (w, h, rgb)

        gen_car_icons(Tree())
        w, h, pixels = written["CARICONS.PIX"]
        self.assertEqual((w, h, len(pixels)), (16, 12 * len(OPPONENTS), 16 * 12 * len(OPPONENTS)))
        for spec in VEHICLES:
            icon = car_icon_pixels(spec)
            self.assertEqual(len(icon), ICON_W * ICON_H)
            self.assertGreater(sum(p[3] > 0 for p in icon), 25, spec["name"])
            self.assertEqual(icon[0][3], 0, spec["name"])

    def test_screen_picture_is_a_png(self):
        import hud

        png = hud.screen_png()
        self.assertEqual(png[:8], b"\x89PNG\r\n\x1a\n")
        self.assertEqual(png[16:24], bytes((0, 0, 2, 128, 0, 0, 1, 224)))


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


def wrapped_lines(font, text, width):
    """How many lines TransparentPolyFontTextInABox (font.c) makes of ``text`` in a box ``width`` pixels wide."""
    import menus

    lines, line = 1, ""
    for word in text.split(" "):
        longer = (line + " " + word).strip()
        if line and menus.text_width(font, longer) > width:
            lines, longer = lines + 1, word
        line = longer
    return lines


def overlap(a, b):
    """Whether two boxes (x, y, width, height) have a pixel in common."""
    return a[0] < b[0] + b[2] and b[0] < a[0] + a[2] and a[1] < b[1] + b[3] and b[1] < a[1] + a[3]


class MenuTests(unittest.TestCase):
    """The menus: what they say fits where it stands, and the panels, pictures and backdrops belong together."""

    # The strings an item shows are compiled into the game: item -> interface.txt line, for the menus with buttons.
    BUTTONS = {"Main": {21: 14}, "Options": {16: 7, 17: 0x1c}, "Graphics": {1: 7}, "Controls": {67: 7}, "ChangeCar": {13: 7, 14: 8},
               "newgame": {5: 7}, "LoadGame": {16: 8}, "Network": {16: 8}, "NetSync": {26: 14}, "NetworkOptions": {31: 7, 32: 8},
               "Wrecks": {9: 0xdd, 10: 7}}

    def setUp(self):
        import menus

        self.menus = {m["name"]: m for m in menus.all_menus()}

    def test_strings_stay_on_the_screen(self):
        """Every string of interface.txt that a menu's specification names ends before the edge of the screen and, in the
        same row, before the next item."""
        import menus

        src = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "src", "original", "game")
        seen = 0
        for name in os.listdir(src):
            if not name.startswith("interface"):
                continue
            with open(os.path.join(src, name), encoding="latin-1") as f:
                specs = re.findall(r'\ntFrontend_spec \w+ = \{\s*"(\w+)",(.*?)\n\};', f.read(), re.S)
            for title, body in specs:
                # The second list in braces holds the items, each of which starts with its string's number.
                numbers = [int(n, 0) for n in re.findall(r"\{ *(0x[0-9a-fA-F]+|\d+) *, *[A-Za-z_]\w* *,", body)]
                items = self.menus[title]["items"]
                self.assertEqual(len(numbers), len(items), title)
                for i, (number, it) in enumerate(zip(numbers, items)):
                    text = menus.interface_string(number) if number < 0x400 else None
                    if text is None:
                        continue
                    seen += 1
                    if (title, i) == ("NetworkSummary", 61):    # off the screen on purpose
                        continue
                    right = it["x"] + menus.text_width(it["unlit"], text)
                    self.assertLessEqual(right, 640, (title, i, text))
                    for j, other in enumerate(items):
                        if other["y"] == it["y"] and other["x"] > it["x"]:
                            self.assertLessEqual(right, other["x"], (title, i, j, text))
        self.assertGreater(seen, 100)

    def test_buttons_have_their_text_in_the_middle(self):
        """The game starts a button's text at its left edge: what stands in front of it has the width of a space, and no
        picture."""
        import hudfont
        import menus

        self.assertNotIn(menus.PAD, hudfont.CHARACTERS)
        for name, buttons in self.BUTTONS.items():
            with_plate = {i for i, it in enumerate(self.menus[name]["items"]) if it["map"] == menus.IMAGE_SLOTS["MBUTTON"]}
            self.assertEqual(with_plate, set(buttons), name)
            for i, number in buttons.items():
                self.assertIn(number, menus.BUTTON_STRINGS)
                text = menus.interface_string(number)
                left = menus.text_width(menus.FONT_BIG[0], menus.PAD * text.count(menus.PAD)) - menus.BUTTON_EDGE
                right = menus.BUTTON_W - menus.text_width(menus.FONT_BIG[0], text)
                self.assertGreaterEqual(min(left, right), 6, text)
                self.assertLessEqual(abs(left - right), menus.SPACE_WIDTH["SERP30"], text)

    def test_panels_leave_the_pictures_free(self):
        """The game draws the panels over the items' pictures, which would be too dark to see."""
        for name, menu in self.menus.items():
            panels = [p for some in menu.get("panels", {}).values() for p in some]
            for a, b in ((a, b) for n, a in enumerate(panels) for b in panels[:n]):
                self.assertFalse(overlap(a, b), (name, a, b))
            for i, it in enumerate(menu["items"]):
                if it["map"]:
                    box = (it["x"], it["y"], it["w"], it["h"])
                    self.assertFalse(any(overlap(box, p) for p in panels), (name, i))

    def test_panel_models_morph(self):
        """All models have the same faces, no two corners in one place (BRender would make them one vertex, and the
        panels of the first model would stay together for good), and land on the screen where the layout says."""
        import menuart

        shapes = []
        for menu in self.menus.values():
            for rects in menu.get("panels", {}).values():
                verts, faces = menuart.panel_model(rects)
                shapes.append(faces)
                self.assertEqual(len(set(verts)), len(verts), menu["name"])
                corners = [(300 + 1.25 * x, 250 - 1.25 * y) for x, y, _ in verts]
                for n, (x, y, w, h) in enumerate(rects):
                    xs, ys = zip(*corners[6 * n:6 * n + 6])
                    for got, want in zip((min(xs), min(ys), max(xs), max(ys)), (x, y, x + w, y + h)):
                        self.assertAlmostEqual(got, want)
        verts, faces = menuart.panel_model(())
        self.assertEqual(len(set(verts)), len(verts))
        self.assertTrue(all(300 + 1.25 * x >= 640 for x, _, _ in verts))
        self.assertTrue(all(f == faces for f in shapes))

    def test_panel_models_are_those_the_menus_show(self):
        """PANEL_MODELS has the three numbers that each specification ends its head with."""
        import menus

        src = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "src", "original", "game")
        found = {"A": {}, "B": {}, "C": {}}
        for name in os.listdir(src):
            if name.startswith("interface"):
                with open(os.path.join(src, name), encoding="latin-1") as f:
                    for title, a, b, c in re.findall(r'\ntFrontend_spec \w+ = \{\s*"(\w+)",[^{]*?(\d+),\s*(\d+),\s*(\d+),\s*\{', f.read()):
                        for which, n in zip("ABC", (a, b, c)):
                            if int(n):
                                found[which][int(n)] = title
        for which, models in menus.PANEL_MODELS.items():
            for n, title in models.items():
                self.assertEqual(found[which].get(n), title, (which, n))
        for name, menu in self.menus.items():
            for which in menu.get("panels", {}):
                self.assertIn(name, menus.PANEL_MODELS[which].values())

    def test_backdrops(self):
        """Each menu's backdrop is one of the five, a full screen in colours that RGB565 has. Frames are round the
        pictures of the menu that has them."""
        import menuart
        import menus

        used = {m.get("backdrop", menus.STREET) for m in self.menus.values()}
        self.assertEqual(used, {menus.STREET, menus.DUSK, menus.GARAGE, menus.SHOWROOM, menus.GALLERY})
        for name in used:
            px = menuart.backdrop(name[:-4], menus.FRAMES.get(name, ()))
            self.assertEqual(len(px), 640 * 480)
            self.assertGreater(len(set(px)), 1000)
            self.assertTrue(all(r == (r * 31 // 255 + (r * 31 % 255 > 0)) * 255 // 31 for r, _, _ in px[::997]))
        for name, backdrop in (("Main", menus.STREET), ("ChangeCar", menus.SHOWROOM), ("Wrecks", menus.GALLERY)):
            self.assertEqual(self.menus[name].get("backdrop"), backdrop)
            for it in self.menus[name]["items"]:
                if 1 <= it["map"] <= 7:
                    self.assertTrue(any(x < it["x"] and y < it["y"] and it["x"] + 64 < x + w and it["y"] + 64 < y + h
                                        for x, y, w, h in menus.FRAMES[backdrop]), name)

    def test_images_have_their_size(self):
        """The game repeats a picture that is smaller than its item, so arrows and buttons are as large as theirs."""
        import menuart
        import menus

        for name, size in menus.IMAGES.items():
            px = menuart.image_pixels(name, size)
            self.assertEqual(len(px), size[0] * size[1])
            self.assertTrue(any(p[3] > 200 for p in px), name)
            self.assertTrue(all(n & (n - 1) == 0 for n in size), name)
        for menu in self.menus.values():
            for it in menu["items"]:
                name = next((n for n, slot in menus.IMAGE_SLOTS.items() if slot == it["map"]), None)
                if name and name[1:] in ("BUTTON", "PREV", "NEXT", "UP", "DOWN"):
                    self.assertEqual((it["w"], it["h"]), menus.IMAGES[name])

    def test_drivers_have_a_face_and_a_story(self):
        """A portrait for each opponent and for both of the player's, and a description that fits its box."""
        import menuart
        from generators.races import DESCRIPTIONS, RACES
        from vehicles.specs import OPPONENTS

        names = [abbrev for _, abbrev, _, _ in OPPONENTS]
        faces = [tuple(menuart.portrait(name)) for name in names + ["FRANK", "ANNIE"]]
        self.assertEqual({len(f) for f in faces}, {64 * 64})
        self.assertEqual(len(set(faces)), len(faces))
        self.assertEqual(set(DESCRIPTIONS), set(names))
        for texts, menu, item in ((DESCRIPTIONS.values(), "ChangeCar", 5), ([r[4] for r in RACES], "Main", 22)):
            box = self.menus[menu]["items"][item]
            for text in texts:
                self.assertLessEqual(wrapped_lines(box["unlit"], text, box["w"]) * 17, box["h"], text)

    def test_wreck_gallery_texts_fit(self):
        """The gallery shows a car's name and, from the next line on, its description in one box, and a price with a
        remark."""
        import menus
        from generators.core import MISC_STRINGS
        from generators.races import DESCRIPTIONS
        from vehicles.specs import OPPONENTS

        items = self.menus["Wrecks"]["items"]
        text, price = items[2], items[8]
        for n, (_, abbrev, car, _) in enumerate(OPPONENTS):
            self.assertLessEqual(menus.text_width(text["unlit"], car), text["w"])
            lines = 1 + wrapped_lines(text["unlit"], DESCRIPTIONS[abbrev], text["w"])
            self.assertLessEqual(lines * 17, text["h"], abbrev)
            for shown in ("%d.000 - %s" % (n + 1, MISC_STRINGS[291]), MISC_STRINGS[292]):
                self.assertLessEqual(menus.text_width(price["unlit"], shown), price["w"], shown)

    def test_network_texts_fit(self):
        """The descriptions of the network games fit their box, and the line about the game fits both menus that have it."""
        import menus
        from generators.core import MISC_STRINGS

        box = self.menus["Network"]["items"][30]
        for n in range(8):
            text = MISC_STRINGS[194 + n]
            self.assertLessEqual(wrapped_lines(box["unlit"], text, box["w"]) * 17, box["h"], text)
        for name in (MISC_STRINGS[59 + n] for n in range(8)):
            line = "%s: %s (%s)" % (MISC_STRINGS[207], name, MISC_STRINGS[71])
            for it in (self.menus["NetSync"]["items"][1], self.menus["NetworkSummary"]["items"][78]):
                self.assertLessEqual(menus.text_width(it["unlit"], line), it["w"], line)

    def test_names_fit_the_main_menu(self):
        """Races, cars and drivers end before what stands to their right."""
        import menus
        from generators.races import RACES
        from vehicles.specs import OPPONENTS

        main, car = self.menus["Main"]["items"], self.menus["ChangeCar"]["items"]
        for text, it in [(r[0], main[4]) for r in RACES] + [(o[2], main[20]) for o in OPPONENTS] + [(o[2], car[2]) for o in OPPONENTS] \
                + [(o[0], car[3]) for o in OPPONENTS]:
            self.assertLessEqual(menus.text_width(it["unlit"], text), it["w"], text)

    def test_control_names_fit_their_columns(self):
        """An action's name ends before its key's, and that before the edge of the panel."""
        import menus
        from generators.world import key_names

        items, (x, _, w, _) = self.menus["Controls"]["items"], self.menus["Controls"]["panels"]["A"][0]
        for name in menus.CONTROL_NAMES:
            self.assertLessEqual(items[43]["x"] + menus.text_width(0, name), items[53]["x"], name)
        for name in key_names().values():
            self.assertLessEqual(items[53]["x"] + menus.text_width(0, name), x + w, name)

    def test_credits_fit_their_panel(self):
        """The credits are centred at x = 320 (ScrollCredits), over the panel."""
        import menus
        from datatree import DataTree
        from generators.world import gen_credits

        with tempfile.TemporaryDirectory() as tmp:
            gen_credits(DataTree(tmp))
            with open(os.path.join(tmp, "DATA", "INTRFACE", "creditslist.txt"), encoding="ascii") as f:
                lines = f.read().split("\n")
        x, _, w, _ = self.menus["Credits"]["panels"]["A"][0]
        self.assertEqual(x + w / 2, 320)
        font, texts = 0, 0
        for line in lines[1:]:
            if line.startswith("FONT "):
                font = int(line[5:])
            elif line and not line.startswith(("SPACE ", "THROB ")):
                texts += 1
                self.assertLess(menus.text_width(font, line), w, line)
        self.assertEqual(texts, int(lines[0]))


class GeneralTests(unittest.TestCase):
    """What the game reads from TEXT.TXT and GENERAL.TXT."""

    def test_no_placeholder_is_shown(self):
        """Each line of TEXT.TXT that the game asks for by a number or a name of eMiscString says something."""
        from generators.core import MISC_STRINGS

        root = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "src", "original")
        with open(os.path.join(root, "include", "carpocalypse2_types.h"), encoding="latin-1") as f:
            names = dict(re.findall(r"\b([ek]MiscString_\w+)\s*=\s*(0x[0-9a-fA-F]+|\d+)", f.read()))
        asked = {}
        for name in sorted(os.listdir(os.path.join(root, "game"))):
            if name.endswith(".c"):
                with open(os.path.join(root, "game", name), encoding="latin-1") as f:
                    text = f.read()
                for m in re.finditer(r"(?:GetMiscString|NetFullScreenMessage)\((0x[0-9a-fA-F]+|\d+)[,)]|\b([ek]MiscString_\w+)", text):
                    number = m.group(1) or names.get(m.group(2))
                    if number is not None:
                        asked[int(number, 0)] = name
        self.assertGreater(len(asked), 100)
        self.assertEqual({n: name for n, name in asked.items() if n not in MISC_STRINGS}, {})
        for text in MISC_STRINGS.values():
            self.assertNotIn("%", text)

    def test_upgrades_can_be_bought(self):
        """A car starts at level 1 of 30, for which its handling is tuned, with room for more at a price that the
        starting money pays, but in a network game, which would raise it to all of its room."""
        from datatree import DataTree
        from generators.core import gen_general

        with tempfile.TemporaryDirectory() as tmp:
            gen_general(DataTree(tmp))
            with open(os.path.join(tmp, "DATA", "GENERAL.TXT"), encoding="ascii") as f:
                lines = f.read().split("\n")

        def values(comment):
            line = next(line for line in lines if line.endswith(comment))
            return {int(n) for n in line.split("//")[0].strip().split(",")}

        for kind in ("armour", "power", "offensive"):
            self.assertEqual(values("// initial %s, each skill level" % kind), {1})
            self.assertEqual(values("// initial potential %s, each skill level" % kind), {10})
            self.assertEqual(values("// max %s, each skill level" % kind), {30})
            self.assertEqual(values("// initial potential %s, each network game type" % kind), {1})
        self.assertLessEqual(max(values("// APO cost, each skill level")), min(values("// starting money, each skill level")))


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
            (_, cy0, cz0), (_, cy1, cz1) = spec["cabin"]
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
