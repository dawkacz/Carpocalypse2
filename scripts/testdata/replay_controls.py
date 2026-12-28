"""The Action Replay's control panel for the synthetic test data, drawn from scratch.

``InitializeActionReplayPix`` (replay.c) loads eleven pictures by name
(``gReplay_pixie_names``) and does not check that they exist, so opening a
replay without them crashes. ``ActualActionReplayHeadups``
(replay_callbacks.c) then puts them on the 640x480 screen:

* ``RBUTTONS.PIX``, the panel with every button unlit, at ``PANEL_POS``;
* on top of it the lit picture of the button in use, at its ``BUTTONS`` offset;
* the time line and the camera's name, which the game draws on the panel itself;
* ``REPLAY.PIX``, blinking in the top left corner.

The game takes a click for a button inside ``gReplay_control_buttons``
(replay.c): 24x24 pixels, ``CLICK_DROP`` below the top of the lit picture. The
buttons are drawn in those places, so a lit picture has that many empty rows
on top. test_replay_controls.py checks all this against the C sources.

The copy skips pixels equal to 0, so ``TRANSPARENT`` shows the world behind.
There is no half-transparent colour here.
"""
import math

import glyphs

TRANSPARENT = (0, 0, 0, 0)
OPAQUE_PANEL = (14, 22, 40, 255)
BORDER = (120, 190, 255, 255)
BORDER_DIM = (70, 110, 160, 255)
LABEL = (200, 220, 245, 255)
WHITE = (255, 255, 255, 255)
AMBER = (255, 200, 50, 255)
GREEN = (70, 235, 100, 255)
RED = (255, 70, 55, 255)
UNLIT = (36, 48, 68, 255)

# Offsets in tGraf_data for 640x480 (grafdata.c: field_0x300 and on).
PANEL_POS = (430, 350)
BUTTONS = {  # picture: (x, y) in the panel, the colour it lights up in
    "REWSTART.PIX": ((89, 35), AMBER),   # rewind to the start
    "REW.PIX": ((112, 12), AMBER),       # rewind
    "REVPLAY.PIX": ((116, 58), GREEN),   # play backwards
    "PAUSE.PIX": ((125, 35), AMBER),
    "PLAY.PIX": ((136, 58), GREEN),
    "FFWD.PIX": ((139, 12), AMBER),      # fast forward
    "FWDEND.PIX": ((165, 35), AMBER),    # forward to the end
    "CAMERA.PIX": ((17, 55), BORDER),    # next camera
    "RECORD.PIX": ((51, 57), RED),       # record a movie
}
CLICK_DROP = 10  # rows between the top of a button's picture and its click area
BUTTON_SIZE = 24  # width and height of a click area

# The panel's own rectangle in RBUTTONS.PIX. The time line ends at x = 182, and
# the camera's name starts at y = 111.
PANEL_RECT = (0, 8, 200, 120)
PANEL_SIZE = (200, 128)

FACE = (30, 46, 78, 255)  # a button that is not in use
ICON_DARK = (10, 14, 26, 255)  # the icon on a lit button


class Canvas:
    """A small RGBA raster with hard edges."""

    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [TRANSPARENT] * (w * h)

    def set(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y * self.w + x] = c

    def rect(self, x, y, w, h, c):
        for yy in range(y, y + h):
            for xx in range(x, x + w):
                self.set(xx, yy, c)

    def panel(self, x, y, w, h, r, fill, edge):
        """Rounded rectangle (corner radius r) with a 1-px edge."""
        for yy in range(y, y + h):
            for xx in range(x, x + w):
                # Distance outside the inner (un-rounded) rectangle.
                dx = max(x + r - xx - 0.5, 0, xx + 0.5 - (x + w - r))
                dy = max(y + r - yy - 0.5, 0, yy + 0.5 - (y + h - r))
                d = math.hypot(dx, dy)
                if d <= r:
                    on_edge = d > r - 1.2 or xx in (x, x + w - 1) or yy in (y, y + h - 1)
                    self.set(xx, yy, edge if on_edge else fill)

    def text(self, x, y, s, c, scale=1):
        """5x7 test-font text, top-left at (x, y)."""
        table = glyphs.glyph_table()
        for n, ch in enumerate(s):
            for gy, row in enumerate(table.get(ord(ch), table[ord(" ")])):
                for gx, ink in enumerate(row):
                    if ink == "#":
                        self.rect(x + (n * (glyphs.GLYPH_W + 1) + gx) * scale, y + gy * scale, scale, scale, c)

    def image(self):
        return self.w, self.h, self.px


def _triangle(c, x, cy, size, direction, colour):
    """A triangle of ``size`` columns that points right (1) or left (-1).
    ``x`` is its left column and ``cy`` the row it is centred on."""
    for i in range(size):
        half = i if direction < 0 else size - 1 - i
        c.rect(x + i, cy - half, 1, 2 * half + 1, colour)


def _draw_icon(c, name, x, y, colour):
    """The icon of one button. (x, y) is the top left of its 24x24 square."""
    cy = y + BUTTON_SIZE // 2
    if name == "REWSTART.PIX":
        c.rect(x + 6, cy - 5, 2, 11, colour)
        _triangle(c, x + 9, cy, 7, -1, colour)
    elif name == "FWDEND.PIX":
        _triangle(c, x + 8, cy, 7, 1, colour)
        c.rect(x + 16, cy - 5, 2, 11, colour)
    elif name == "REW.PIX":
        _triangle(c, x + 4, cy, 6, -1, colour)
        _triangle(c, x + 11, cy, 6, -1, colour)
    elif name == "FFWD.PIX":
        _triangle(c, x + 7, cy, 6, 1, colour)
        _triangle(c, x + 14, cy, 6, 1, colour)
    elif name == "REVPLAY.PIX":
        _triangle(c, x + 6, cy, 8, -1, colour)
    elif name == "PLAY.PIX":
        _triangle(c, x + 10, cy, 8, 1, colour)
    elif name == "PAUSE.PIX":
        c.rect(x + 7, cy - 5, 4, 11, colour)
        c.rect(x + 13, cy - 5, 4, 11, colour)
    elif name == "CAMERA.PIX":
        c.rect(x + 5, cy - 3, 9, 8, colour)
        c.rect(x + 7, cy - 5, 4, 2, colour)
        _triangle(c, x + 14, cy + 1, 5, -1, colour)
    elif name == "RECORD.PIX":
        for yy in range(BUTTON_SIZE):
            for xx in range(BUTTON_SIZE):
                if math.hypot(xx + 0.5 - 12, yy + 0.5 - 12) <= 5:
                    c.set(x + xx, y + yy, colour)
    else:
        raise ValueError("no icon for " + name)


def _shape(name):
    """The pixels of a button inside its 24x24 square: a disc, one pixel clear
    of the square, because neighbours' click areas overlap by a row or a column.
    The two play buttons are closer still, so each has a flat side there."""
    first, last = {"REVPLAY.PIX": (0, 21), "PLAY.PIX": (3, 23)}.get(name, (0, 23))
    middle = BUTTON_SIZE / 2
    return {(x, y) for y in range(BUTTON_SIZE) for x in range(first, last + 1)
            if math.hypot(x + 0.5 - middle, y + 0.5 - middle) <= 11.2}


def _draw_button(c, name, x, y, lit):
    """One button in the 24x24 square at (x, y): dark with a light icon, or
    filled with its own colour (``lit``)."""
    colour = BUTTONS[name][1]
    face, edge, icon = (colour, WHITE, ICON_DARK) if lit else (FACE, BORDER_DIM, RED if name == "RECORD.PIX" else LABEL)
    shape = _shape(name)
    for xx, yy in shape:
        inside = {(xx - 1, yy), (xx + 1, yy), (xx, yy - 1), (xx, yy + 1)} <= shape
        c.set(x + xx, y + yy, face if inside else edge)
    _draw_icon(c, name, x, y, icon)


def lit_button(name):
    """The picture of the button in use, which covers its unlit one."""
    c = Canvas(BUTTON_SIZE, CLICK_DROP + BUTTON_SIZE)
    _draw_button(c, name, 0, CLICK_DROP, True)
    return c.image()


def panel():
    """RBUTTONS.PIX: the panel with all nine buttons unlit."""
    c = Canvas(*PANEL_SIZE)
    x, y, w, h = PANEL_RECT
    c.panel(x, y, w, h, 8, OPAQUE_PANEL, BORDER)
    for name, ((bx, by), _colour) in BUTTONS.items():
        _draw_button(c, name, bx, by + CLICK_DROP, False)
    return c.image()


def replay_sign():
    """REPLAY.PIX: the word that blinks while a replay is on the screen."""
    c = Canvas(110, 24)
    c.text(2, 2, "REPLAY", UNLIT, 3)
    c.text(0, 0, "REPLAY", AMBER, 3)
    return c.image()


def replay_images():
    """Every picture that InitializeActionReplayPix loads:
    ``{file name: (w, h, rgba pixels)}``."""
    images = {"REPLAY.PIX": replay_sign(), "RBUTTONS.PIX": panel()}
    images.update((name, lit_button(name)) for name in BUTTONS)
    return images
