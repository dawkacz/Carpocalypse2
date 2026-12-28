"""The generated Action Replay pictures (replay_controls.py) against the game's own tables.

InitializeActionReplayPix (replay.c) does not check what it loads, so a missing picture crashes the game when a replay
opens. The names, the places on the screen and the click areas are read from the C sources, so the pictures and the
game cannot drift apart. No game data needed.
"""
import os
import re
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
GAME = os.path.join(HERE, "..", "..", "src", "original", "game")
sys.path.insert(0, HERE)

import palette  # noqa: E402
import replay_controls as rc  # noqa: E402

TIME_LINE_ROWS = 7  # ActualActionReplayHeadups draws the time line this high


def source(name):
    with open(os.path.join(GAME, name), encoding="latin-1") as f:
        return re.sub(r"/\*.*?\*/|//[^\n]*", "", f.read(), flags=re.S)


def initialiser(text, declaration):
    """What stands between the braces after ``declaration =``."""
    start = text.index("{", text.index(declaration)) + 1
    return text[start:text.index("};", start)]


def numbers(text):
    return [int(n, 0) for n in re.findall(r"\b(?:0x[0-9a-fA-F]+|\d+)\b", text)]


REPLAY_C = source("replay.c")
NAMES = re.findall(r'"([^"]+)"', initialiser(REPLAY_C, "gReplay_pixie_names[11]"))
CLICK_AREAS = numbers(initialiser(REPLAY_C, "gReplay_control_buttons[2][9]"))[9 * 4:]  # the 640x480 half
CLICK_AREAS = [tuple(CLICK_AREAS[i:i + 4]) for i in range(0, len(CLICK_AREAS), 4)]
GRAF_DATA = numbers(initialiser(source("grafdata.c"), "gGraf_data[2]"))
GRAF_DATA = GRAF_DATA[len(GRAF_DATA) // 2:]  # the 640x480 half; tGraf_data holds only ints


def graf(offset):
    """The (x, y) pair at ``offset`` of the 640x480 tGraf_data."""
    return GRAF_DATA[offset // 4], GRAF_DATA[offset // 4 + 1]


# Where ActualActionReplayHeadups finds each button's place, in the order of gReplay_control_buttons.
GRAF_OFFSETS = (0x310, 0x318, 0x320, 0x328, 0x330, 0x338, 0x340, 0x348, 0x358)


def visible(image):
    """The (x, y) of every pixel that the masked copy draws."""
    w, _h, px = image
    return {(i % w, i // w) for i, c in enumerate(px) if c != rc.TRANSPARENT}


class ReplayPictureTests(unittest.TestCase):
    def setUp(self):
        self.images = rc.replay_images()

    def test_the_tables_were_read(self):
        self.assertEqual(GRAF_DATA[:2], [640, 480])
        self.assertEqual(len(NAMES), 11)
        self.assertEqual(len(CLICK_AREAS), 9)

    def test_every_picture_the_game_loads_exists(self):
        self.assertEqual(set(self.images), set(NAMES))

    def test_the_generator_writes_them_in_both_graphics_folders(self):
        from generators import core
        from vehicles.specs import GRAF_DIRS

        written = {}

        class Recorder:
            def image(self, folder, name, width, height, **pixels):
                written[folder, name] = (width, height, pixels.get("rgb"))

            def binary(self, path, data):
                pass

        core.gen_misc_pixelmaps(Recorder())
        for folder in GRAF_DIRS:
            for name in NAMES:
                self.assertEqual(written.get((folder + "/PIXELMAP", name)), self.images[name], (folder, name))

    def test_places_on_the_screen_are_the_games(self):
        self.assertEqual(rc.PANEL_POS, graf(0x300))
        self.assertEqual(list(rc.BUTTONS), NAMES[2:])
        for name, offset in zip(rc.BUTTONS, GRAF_OFFSETS):
            self.assertEqual(rc.BUTTONS[name][0], graf(offset), name)

    def test_buttons_are_drawn_where_the_game_takes_clicks(self):
        """A click on any visible pixel of a button is that button's: the first click area that holds the pixel, as in
        PollActionReplayControls. And the button all but fills its area."""
        for number, (name, (left, top, right, bottom)) in enumerate(zip(rc.BUTTONS, CLICK_AREAS)):
            (bx, by), _colour = rc.BUTTONS[name]
            seen = {(rc.PANEL_POS[0] + bx + x, rc.PANEL_POS[1] + by + y) for x, y in visible(self.images[name])}
            for x, y in seen:
                hit = [i for i, a in enumerate(CLICK_AREAS) if a[0] <= x < a[2] and a[1] <= y < a[3]]
                self.assertEqual(hit[:1], [number], (name, x, y))
            xs, ys = zip(*seen)
            self.assertLessEqual(max(min(xs) - left, right - 1 - max(xs), min(ys) - top, bottom - 1 - max(ys)), 3, name)

    def test_a_lit_button_covers_its_unlit_one(self):
        width, _h, pixels = self.images["RBUTTONS.PIX"]
        for name, ((bx, by), _colour) in rc.BUTTONS.items():
            for x, y in visible(self.images[name]):
                self.assertNotEqual(pixels[(by + y) * width + bx + x], rc.OPAQUE_PANEL, (name, x, y))

    def test_time_line_and_camera_name_are_on_free_parts_of_the_panel(self):
        width, height, pixels = self.images["RBUTTONS.PIX"]
        left = numbers(initialiser(REPLAY_C, "gReplay_timeline_x1[2]"))[1] - 1
        right = numbers(initialiser(REPLAY_C, "gReplay_timeline_x2[2]"))[1]
        top = numbers(initialiser(REPLAY_C, "gReplay_timeline_y[2]"))[1]
        name_x, name_y = graf(0x350)
        for x0, y0, x1, y1 in ((left, top, right + 1, top + TIME_LINE_ROWS), (name_x, name_y, right, name_y + 14)):
            for y in range(y0 - rc.PANEL_POS[1], y1 - rc.PANEL_POS[1]):
                for x in range(x0 - rc.PANEL_POS[0], x1 - rc.PANEL_POS[0]):
                    self.assertTrue(x < width and y < height, (x, y))
                    self.assertEqual(pixels[y * width + x], rc.OPAQUE_PANEL, (x, y))

    def test_pictures_fit_on_the_screen(self):
        for name, (w, h, pixels) in self.images.items():
            self.assertEqual(len(pixels), w * h, name)
            x, y = graf(0x2f8) if name == "REPLAY.PIX" else rc.PANEL_POS
            if name in rc.BUTTONS:
                (bx, by), _colour = rc.BUTTONS[name]
                x, y = x + bx, y + by
            self.assertLessEqual(x + w, 640, name)
            self.assertLessEqual(y + h, 480, name)

    def test_drawn_pixels_stay_visible_in_16_bits(self):
        """The masked copy skips 0, so a dark colour that rounds to 0 would leave a hole."""
        for name, (_w, _h, pixels) in self.images.items():
            for c in set(pixels) - {rc.TRANSPARENT}:
                self.assertEqual(c[3], 255, (name, c))
                self.assertNotEqual(palette.rgb565(*c[:3]), 0, (name, c))


if __name__ == "__main__":
    unittest.main()
