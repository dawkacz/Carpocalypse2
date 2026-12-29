"""Front-end menu layouts: one INTRFACE/<name>.TXT per tFrontend_spec.

The engine compiles each menu's behaviour (item count, actions, links to other
menus) into a ``tFrontend_spec``. The data file supplies only presentation:
item text, box positions in a 640x480 space, fonts and images, plus the
radio groups, scrollers and level bars the menu's code relies on.
``LoadMenuSettings`` (interface.c) parses it.

Every layout here was worked out from the spec and its handler functions. The
comment on each layout names the handlers and the item indices they touch
(see ``interface-*.c``). Positions are this test data's own: each menu leaves
part of its backdrop free of panels, so that there is something to look at.

Text conventions in the file: ``XXX`` means empty and ``_`` becomes a space.
An item whose stringId is below 0x400 shows interface.txt line ``stringId``
(``MENU_STRINGS``) instead of its file text. Items 0x401-0x404 show the file
text, or text the menu code writes at run time.
"""

import hudfont

# The backdrops: INTRFACE/BACKDROP/<name>/. The first two show the street at dusk (assets/menu/street.png and chase.png),
# the others a workshop (garage.png). DUSK has the logo in its sky.
STREET, DUSK, GARAGE, SHOWROOM, GALLERY = "STREET.TIF", "DUSK.TIF", "GARAGE.TIF", "SHOWROOM.TIF", "GALLERY.TIF"
# The dark frames for a menu's pictures (x, y, width, height), painted on its backdrop. The game draws the panels after the
# items, over a half transparent picture as well, so whatever has an image is beside the panels and not on them.
FRAMES = {STREET: [(16, 260, 68, 68), (428, 260, 196, 132)], SHOWROOM: [(222, 102, 196, 132), (16, 260, 68, 68)],
          GALLERY: [(16, 376, 68, 68)]}

# Poly font slots (kPolyfont_*): menu text pairs an unlit and a lit slot.
# Colours come from make_boot_data.POLY_FONT_COLOURS: off-white items, amber
# when highlighted, orange headings, blue-grey static labels.
FONT_TEXT = (0, 1)       # hand 15pt (14 px): items
FONT_RED = (2, 3)        # hand 15pt: orange, amber when lit
FONT_HEADING = (4, 4)    # serp 15pt (14 px): orange headings, never highlighted
FONT_BIG = (6, 7)        # serp 30pt (20 px): titles and buttons
FONT_SMALL = (10, 11)    # hand 10pt (11 px): blue-grey items
FONT_STATIC = (10, 10)   # hand 10pt: static labels, never highlighted

# The lettering of those slots, by directory below FONTS/. SMALL sits on the
# same line as TEXT; BIG is in the middle of a button's 32 rows.
FACES = {"HAND15": hudfont.Face(9, 14, 2, 3), "HAND10": hudfont.Face(8, 11, 2, 2), "SERP15": hudfont.Face(11, 14, 3, 4),
         "SERP30": hudfont.Face(14, 20, 4, 5), "SERP38": hudfont.Face(28, 38, 7, 9)}
FACE_TOP = {"HAND15": 1, "HAND10": 4, "SERP15": 1, "SERP30": 6, "SERP38": 3}   # rows above the letters in their cells
LINE_STEP = {"HAND15": 19, "HAND10": 17, "SERP15": 20, "SERP30": 32, "SERP38": 48}
SPACE_WIDTH = {"HAND15": 6, "HAND10": 5, "SERP15": 7, "SERP30": 8, "SERP38": 14}
SLOT_FACES = {0: "HAND15", 1: "HAND15", 2: "HAND15", 3: "HAND15", 4: "SERP15", 5: "SERP15", 6: "SERP30", 7: "SERP30",
              8: "SERP38", 9: "SERP38", 10: "HAND10", 11: "HAND10"}


def face_name(directory):
    """The entry of ``FACES`` that a font directory uses: HAND15U and HAND15lo have the letters of HAND15."""
    return next(name for name in FACES if directory.startswith(name))


def font_cell(directory, ch, size):
    """The ``size`` x ``size`` RGBA_4444 cell of ``ch`` in a menu font."""
    name = face_name(directory)
    return hudfont.cell(FACES[name], ch, size, top=FACE_TOP[name])


def text_width(font, text):
    """Pixels that ``text`` takes in poly font slot ``font``, as PolyFontTextWidth (font.c) adds them up."""
    name = SLOT_FACES[font]
    return sum(SPACE_WIDTH[name] if ch in " &" else FACES[name].ink_width(ch) + 2 for ch in text)


# Images of MENUIMAGES.TXT: name -> (width, height), powers of two. They get
# the slots after the car's (1-6) and the driver's (7), in this order. An item
# shows its image half transparent, and pulsing when it is selected.
IMAGES = {"MBUTTON": (128, 32), "MPREV": (32, 64), "MNEXT": (32, 64), "MUP": (32, 16), "MDOWN": (32, 16),
          "MTRACK": (8, 16), "MFILL": (8, 16), "MKNOB": (8, 16)}
IMAGE_SLOTS = {name: 8 + n for n, name in enumerate(IMAGES)}
BUTTON_W, BUTTON_H = IMAGES["MBUTTON"]
BUTTON_EDGE = 6   # the stripe at a button's left end


# The game drops spaces at the start of a line. A character without a glyph is as wide as one and stays.
PAD = "&"


def _button_text(text):
    """``text`` with the ``PAD`` in front that put it in the middle of a button: the game starts it at the left edge."""
    font = FONT_BIG[0]
    left = BUTTON_EDGE + (BUTTON_W - BUTTON_EDGE - text_width(font, text)) / 2
    return PAD * round(left / SPACE_WIDTH[SLOT_FACES[font]]) + text


# interface.txt lines (IString_Get index -> text) for every stringId below
# 0x400 that a menu spec uses, named after what the item does (for the
# network menus, inferred from the item's position and handler name).
MENU_STRINGS = {
    0: "NEW GAME", 1: "SELECT SKILL LEVEL", 2: "HARD", 3: "NORMAL", 4: "EASY",
    7: "OK", 8: "CANCEL", 9: "ONE PLAYER", 10: "MULTIPLAYER", 12: "DRIVER",
    14: "START", 15: "OPTIONS",
    0x14: "ABORT RACE", 0x15: "ABORT GAME", 0x16: "CONTROLS", 0x18: "LOAD GAME",
    0x19: "SOUND", 0x1a: "EFFECTS VOLUME", 0x1b: "MUSIC", 0x1c: "QUIT",
    0x22: "CAR DETAIL", 0x23: "SHADOWS", 0x24: "VIEW DISTANCE", 0x25: "DETAIL DISTANCE",
    0x26: "SKY TEXTURE", 0x27: "DEPTH CUEING", 0x28: "SOUND DETAIL", 0x29: "DRONES",
    0x2a: "BLOOD", 0x2b: "NONE", 0x2c: "SOME", 0x2d: "LOTS",
    0x2e: "ANIMALS", 0x2f: "NAPALM",
    0x34: "BEST", 0x35: "GOOD", 0x36: "FAST", 0x37: "FASTEST",
    0x38: "ON", 0x39: "OFF",
    0x3b: "ALL", 0x3c: "OWN CAR", 0x3d: "NONE",
    0x40: "MAX", 0x41: "HIGH", 0x42: "LOW", 0x43: "MIN",
    0x44: "HIGH", 0x45: "MEDIUM", 0x46: "LOW",
    0x4b: "DATE", 0x4e: "GROUP", 0x4f: "CREDITS",
    0x56: "STICK ON", 0x57: "STICK OFF",
    0x59: "STEERING", 0x5a: "THROTTLE", 0x5b: "X AXIS", 0x5c: "Y AXIS",
    0x5f: "SENSITIVITY", 0x60: "STRENGTH", 0x61: "MIN", 0x62: "MAX",
    0x63: "FORCE FEEDBACK", 0x68: "KEY SET",
    0x97: "JOIN GAME", 0x98: "HOST GAME", 0x99: "JOIN", 0x9a: "HOST",
    0x9c: "NETWORK OPTIONS", 0x9e: "OPEN", 0x9f: "CLOSED",
    0xa3: "GAME TYPE", 0xa7: "OPEN GAME", 0xab: "WAITING FOR PLAYERS",
    0xb6: "SCORE", 0xb7: "NEXT", 0xb8: "PLAYED", 0xb9: "PLAYER", 0xbb: "WON",
    0xc6: "IN ORDER", 0xc7: "RANDOM", 0xc8: "STARTING CREDITS",
    0xcd: "PLAYERS ON MAP", 0xcf: "POWERUP RESPAWN", 0xd0: "RACE ORDER", 0xd1: "RANDOM CAR",
    0xd3: "MODE 1", 0xd4: "MODE 2", 0xd5: "MODE 3",
    0xd7: "WRECK GALLERY", 0xd9: "PRICE", 0xdd: "BUY",
    0xe2: "AUTO LOAD", 0xe3: "AMBIENT SOUND", 0xe4: "RACE", 0xe5: "GAME OPTIONS",
    0xe6: "GRID START", 253: "NO GAMES FOUND", 0xe7: "CAR CHOICE", 0xe8: "TARGET",
    0xec: "CAR", 0xed: "GRAPHICS", 0xee: "ACTION", 0xef: "JOYPAD DPAD",
    0xf0: "KEY", 0xf1: "YES", 0xf2: "NO",
    0xf3: "SET 1", 0xf4: "SET 2", 0xf5: "SET 3", 0xf6: "SET 4",
    0xf7: "TOTAL", 0xf8: "MINES", 0xf9: "GRAPHICS AND DETAIL", 0xfc: "RESULTS",
    0xfe: "NAME", 0xff: "TIME", 0x100: "APO", 0x101: "REALLY QUIT?",
    179: "LEAVE", 250: "WAITING FOR THE HOST",
    233: "TARGET 2", 234: "TARGET 3", 235: "TARGET 4",  # 0xe8 by game type
    78: "GROUP",  # also MainMenuInfunc's "<78> <n>" race-group title (0x4e)
    236: "CAR", 247: "CREDITS",
}
# The strings that stand on buttons (``button``).
BUTTON_STRINGS = (7, 8, 14, 0x1c, 0xdd)

# TEXT.TXT lines 140..168: the 29 rebindable controls listed by the Controls
# menu (RefreshScrollSet reads GetMiscString(140 + row)), in the order of
# gControls_frontend_to_key_mapping_lut (interface.c). What each does is in
# PollCarControls and gToggle_array (controls.c). At most 14 characters, so a
# name fits in front of the column with the keys.
CONTROL_NAMES_FIRST = 140
CONTROL_NAMES = [
    "ACCELERATE", "BRAKE", "LEFT", "RIGHT", "HANDBRAKE", "REPAIR", "RECOVER",
    "ACTION REPLAY", "WHEEL SPIN", "COCKPIT VIEW", "MAP", "BUY ARMOUR",
    "BUY POWER", "BUY OFFENSE", "SEND MESSAGE", "USE POWERUP", "POWERUP LIST",
    "PREV POWERUP", "NEXT POWERUP", "DOORS", "HORN", "VIEW PLAYER", "CAMERA",
    "CYCLE TARGET", "CAMERA MODE", "HUD LEVEL", "MINI MAP", "SMALLER VIEW",
    "LARGER VIEW",
]


def interface_string(n):
    """Line ``n`` of interface.txt as it is written, or None."""
    text = MENU_STRINGS.get(n)
    return _button_text(text) if n in BUTTON_STRINGS else text


def item(x, y, w, h, text="XXX", font=FONT_TEXT, image=0, greyed=0, selectable=0,
         group=0, level_bar=0, wrap=0, no_glow=0):
    """One menu item: a box at (x, y) of w x h in 640x480 menu space.
    ``font`` is an (unlit, lit) poly font slot pair, ``image`` a
    gFrontend_images slot (0 none), ``selectable`` 1 for radio options."""
    return dict(text=text, x=x, y=y, w=w, h=h, unlit=font[0], lit=font[1], map=image,
                greyed=greyed, selectable=selectable, group=group, level_bar=level_bar,
                wrap=wrap, no_glow=no_glow)


def radio(group, first, last, selected=None):
    """Radio group ``group`` over items first..last (radios[group - 1]; the
    menu code finds a group's items through this table in SelectThisItemIn).
    No grey box is requested."""
    return (group, last - first + 1, first, last, first if selected is None else selected, 0, 0, 0, 0, 0)


def button(x, y):
    """A button with its text (one of ``BUTTON_STRINGS``) in the middle. ``wrap`` keeps the box as wide as the picture:
    the game shrinks the others to their text (FuckWithWidths, interface.c)."""
    return item(x, y, BUTTON_W, BUTTON_H, font=FONT_BIG, image=IMAGE_SLOTS["MBUTTON"], wrap=1)


def arrow(name, x, y):
    """An arrow to click on: MPREV, MNEXT, MUP or MDOWN. It has no text, so it is for items whose text comes from the file."""
    return item(x, y, *IMAGES[name], image=IMAGE_SLOTS[name])


def slider_items(x, y, fill=False):
    """Three boxes for a slider's track, or for its fill and knob (``fill``), all on row ``y``.
    PrepareSliders recomputes their x and widths (8 + 236 + 8) from the
    reference item each time the menu opens, so only y and height matter."""
    images = [IMAGE_SLOTS[name] for name in (("MFILL", "MFILL", "MKNOB") if fill else ("MTRACK",) * 3)]
    return [item(x + dx, y, w, 12, image=image) for dx, w, image in zip((0, 8, 244), (8, 236, 8), images)]


# --- Reachable menus ---------------------------------------------------------

def main_menu():
    """gFrontend_MAIN, 26 items (interface-main.c). MainMenuInfunc fills
    items 2 (group title), 4-7 (races of the current group: scroller 0),
    18 (player name), 20 (car name), 22 (race description) and 23 (credits).
    MenuSetCarImage puts the current car's six picture tiles (A-F) into
    items 10-15, so they form a 3x2 grid."""
    items = [
        item(28, 17, 180, 19),                              # 0 one player (9)
        item(232, 17, 180, 19),                             # 1 multiplayer (10)
        item(28, 60, 240, 20, font=FONT_HEADING),           # 2 race group title
        arrow("MUP", 288, 58),                              # 3 previous group
    ]
    items += [item(40, 86 + 24 * i, 228, 19, selectable=1, group=1) for i in range(4)]
    items += [
        arrow("MDOWN", 288, 168),                           # 8 next group
        item(530, 17, 90, 19),                              # 9 options (15)
    ]
    items += [item(430 + 64 * (i % 3), 262 + 64 * (i // 3), 64, 64, image=1 + i) for i in range(6)]
    items += [
        item(104, 268, 66, 17, font=FONT_STATIC),           # 16 "driver" (12)
        item(100, 330, 150, 17, font=FONT_STATIC, text="ARM    POW    OFF"),   # 17 above the bars for the three
        item(176, 268, 240, 19),                            # 18 player name entry
        item(104, 292, 66, 17, font=FONT_STATIC),           # 19 "car" (236)
        item(176, 292, 240, 19),                            # 20 car name
        button(496, 432),                                   # 21 start (14)
        item(28, 384, 376, 68, font=FONT_STATIC, wrap=1),   # 22 race description
        item(280, 346, 130, 19),                            # 23 credits amount
        item(280, 330, 130, 17, font=FONT_STATIC),          # 24 "credits" (247)
        item(18, 262, 64, 64, image=7),                     # 25 driver picture
    ]
    return dict(name="Main", items=items, groups=2, backdrop=STREET, scrollers=[(0, 4, 4, 4, 4, 7, 0, 0, 0, 0, 0)],
                panels=dict(A=[(16, 52, 264, 138)], B=[(92, 260, 328, 110), (16, 378, 404, 86)], C=[(16, 12, 608, 28)]))


def options_menu():
    """gFrontend_OPTIONS, 18 items (interface-options.c). Options_Infunc
    builds the effects-volume slider from track items 6-8 and fill/knob items
    10-12 (reference item 10), and DisplayVolumeSettings selects music on
    (14) or off (15) through radio group 1."""
    items = [item(356, 36 + 28 * i, 252, 19) for i in range(5)]  # 0-4 abort race/game, controls, graphics, load
    items += [item(356, 208, 252, 20, font=FONT_HEADING)]        # 5 "sound"
    items += slider_items(356, 254)                              # 6-8 slider track
    items += [item(356, 232, 252, 17, font=FONT_STATIC)]         # 9 "effects volume"
    items += slider_items(356, 254, fill=True)                   # 10-12 slider fill and knob
    items += [
        item(356, 274, 252, 17, font=FONT_STATIC),               # 13 "music"
        item(356, 293, 60, 19, selectable=1, group=1),           # 14 music on
        item(436, 293, 60, 19, selectable=1, group=1),           # 15 music off
        button(496, 424),                                        # 16 ok
        button(340, 424),                                        # 17 quit
    ]
    return dict(name="Options", items=items, groups=1, radios=[radio(1, 14, 15)], backdrop=DUSK,
                panels=dict(A=[(340, 24, 284, 162), (340, 200, 284, 51), (340, 269, 284, 52)]))


# Graphics radio groups: (group, label item, first option, last option), as
# GetGraphicsSettingsData (interface-graphics.c) selects them.
GRAPHICS_GROUPS = [
    (1, 2, 3, 6), (2, 7, 8, 11), (3, 12, 13, 16), (4, 17, 18, 20), (5, 21, 22, 24),
    (6, 25, 26, 28), (7, 29, 30, 31), (8, 32, 33, 34), (9, 35, 36, 37), (10, 38, 39, 40),
    (11, 41, 42, 43), (12, 44, 45, 46), (13, 47, 48, 49), (14, 50, 51, 52),
]


def graphics_menu():
    """gFrontend_GRAPHICS, 53 items (interface-graphics.c): title (0), ok
    (1), then 14 settings, each a label followed by its options in one radio
    group (GRAPHICS_GROUPS). One row per setting."""
    items = [None] * 53
    items[0] = item(28, 10, 580, 32, font=FONT_BIG)
    items[1] = button(496, 432)
    radios = []
    for row, (group, label, first, last) in enumerate(GRAPHICS_GROUPS):
        y = 58 + 26 * row
        items[label] = item(28, y, 200, 17, font=FONT_STATIC)
        for n, idx in enumerate(range(first, last + 1)):
            items[idx] = item(232 + 98 * n, y, 90, 19, selectable=1, group=group)
        radios.append(radio(group, first, last))
    return dict(name="Graphics", items=items, groups=len(GRAPHICS_GROUPS), radios=radios, backdrop=GARAGE,
                panels=dict(A=[(16, 10, 608, 34), (16, 52, 608, 372)]))


def controls_menu():
    """gFrontend_CONTROLS, 68 items (interface.c, Controls_Infunc).

    * Keyboard (left): key-set radio 39-42 (selected through radio 1 by the
      infunc and radio 2 by Controls_SwitchKeymapSet, so both cover them), a
      10-row list of actions (43-52) and their keys (53-62) scrolled by
      63/64, column headers 65/66.
    * Joystick (right): on/off 10/11, three sliders (tracks 1-3, 4-6, 7-9;
      fill/knob 14-16, 19-21, 23-25), their labels (12, 13, 17, 18, 22) and
      min/name/max captions (26-34), D-pad on/off 36/37 with label 35.
    * 0 is an invisible spare; 67 is OK."""
    items = [None] * 68
    items[0] = item(0, 0, 4, 4)
    # Keyboard.
    items[38] = item(28, 20, 120, 17, font=FONT_STATIC)
    for n in range(4):
        items[39 + n] = item(28 + 62 * n, 38, 58, 19, selectable=1, group=1)
    items[65] = item(28, 68, 170, 20, font=FONT_HEADING)
    items[66] = item(176, 68, 60, 20, font=FONT_HEADING)
    items[63] = arrow("MUP", 288, 72)
    for n in range(10):
        items[43 + n] = item(28, 94 + 22 * n, 150, 19)
        items[53 + n] = item(176, 94 + 22 * n, 100, 19)
    items[64] = arrow("MDOWN", 288, 296)
    # Joystick.
    items[10] = item(340, 20, 130, 19)
    items[11] = item(480, 20, 130, 19)
    sliders = [  # (track, reference, label a, label b, caption row start, y)
        (1, 14, 12, 13, 26, 72),
        (4, 19, 17, 18, 29, 140),
        (7, 23, 22, None, 32, 208),
    ]
    for track, ref, label_a, label_b, captions, y in sliders:
        items[label_a] = item(340, y - 20, 140, 17, font=FONT_STATIC)
        if label_b is not None:
            items[label_b] = item(484, y - 20, 126, 17, font=FONT_STATIC)
        items[track:track + 3] = slider_items(340, y)
        items[ref:ref + 3] = slider_items(340, y, fill=True)
        items[captions] = item(340, y + 13, 50, 17, font=FONT_STATIC)
        items[captions + 1] = item(412, y + 13, 120, 17, font=FONT_STATIC)
        items[captions + 2] = item(560, y + 13, 50, 17, font=FONT_STATIC)
    items[35] = item(340, 256, 140, 17, font=FONT_STATIC)
    items[36] = item(484, 256, 60, 19)
    items[37] = item(552, 256, 60, 19)
    items[67] = button(496, 424)
    return dict(name="Controls", items=items, groups=1, radios=[radio(1, 39, 42), radio(2, 39, 42)], backdrop=GARAGE,
                panels=dict(A=[(16, 12, 268, 308), (328, 12, 296, 57), (328, 87, 296, 50), (328, 155, 296, 50), (328, 223, 296, 58)]))


def change_car_menu():
    """gFrontend_CHANGE_CAR, 15 items (interface-changecar.c). UpdateCarInfo
    writes car name (2), driver (3), three stat lines joined with line
    breaks (4) and a description (5); MenuSetDriverImage/MenuSetCarImage
    fill item 12 and the 3x2 picture grid 6-11."""
    items = [
        arrow("MPREV", 168, 136),                           # 0
        arrow("MNEXT", 440, 136),                           # 1
        item(172, 30, 296, 20, font=FONT_HEADING),          # 2 car name
        item(172, 52, 296, 17, font=FONT_STATIC),           # 3 driver name
        item(104, 268, 232, 102, font=FONT_STATIC, wrap=1), # 4 stats
        item(348, 268, 264, 136, font=FONT_STATIC, wrap=1), # 5 description
    ]
    items += [item(224 + 64 * (i % 3), 104 + 64 * (i // 3), 64, 64, image=1 + i) for i in range(6)]
    items += [
        item(18, 262, 64, 64, image=7),                     # 12 driver picture
        button(496, 424),                                   # 13 ok
        button(16, 424),                                    # 14 cancel
    ]
    return dict(name="ChangeCar", items=items, backdrop=SHOWROOM,
                panels=dict(A=[(160, 22, 320, 54), (92, 260, 532, 152)]))


def new_game_menu():
    """gFrontend_NEWGAME, 6 items (interface-newgame.c): title, prompt,
    easy/normal/hard (2-4, radio group 1, NewGameInfunc ticks the current
    skill) and OK (5, the default item)."""
    items = [
        item(356, 156, 252, 32, font=FONT_BIG),
        item(356, 192, 252, 17, font=FONT_STATIC),
    ]
    items += [item(372, 216 + 26 * i, 236, 19, selectable=1, group=1) for i in range(3)]
    items += [button(496, 320)]
    return dict(name="newgame", items=items, groups=1, radios=[radio(1, 2, 4)], backdrop=DUSK, panels=dict(A=[(340, 148, 284, 160)]))


def quit_menu():
    """gFrontend_QUIT, 3 items (interface-quit.c): question, yes (quits),
    no (back)."""
    return dict(name="Quit", items=[
        item(356, 196, 252, 32, font=FONT_BIG),
        item(372, 240, 100, 32, font=FONT_BIG),
        item(504, 240, 100, 32, font=FONT_BIG),
    ], backdrop=DUSK, panels=dict(A=[(340, 188, 284, 96)]))


def credits_menu():
    """gFrontend_CREDITS, 1 item (interface.c): a back button; the scrolling
    text comes from creditslist.txt (CreditsScreenInfunc)."""
    return dict(name="Credits", items=[item(556, 440, 60, 19, text="BACK")], backdrop=GARAGE, panels=dict(A=[(100, 16, 440, 448)]))


def load_game_menu():
    """gFrontend_LOAD_GAME, 19 items (interface.c). LoadGameUpdateFunc draws
    each save directly at y = 125 + 27 * row in columns at x = 42 (date), 120
    (time), 190 (name), 325 (group, right-aligned), 366 (credits) and 450+
    (APO), so items 1-8 are the rows' hit boxes and 9-14 the column headers
    placed over those columns. 15 shows the visible range, 16 cancels, 17/18
    scroll."""
    items = [item(28, 13, 580, 32, font=FONT_BIG)]                     # 0 title
    items += [item(36, 120 + 27 * i, 568, 25) for i in range(8)]       # 1-8 rows
    items += [
        item(42, 96, 70, 17, font=FONT_STATIC),                        # 9 date
        item(120, 96, 64, 17, font=FONT_STATIC),                       # 10 time
        item(274, 96, 64, 17, font=FONT_STATIC),                       # 11 group
        item(366, 96, 80, 17, font=FONT_STATIC),                       # 12 credits
        item(450, 96, 100, 17, font=FONT_STATIC),                      # 13 apo
        item(190, 96, 64, 17, font=FONT_STATIC),                       # 14 name
        item(28, 342, 200, 19),                                        # 15 range
        button(16, 424),                                               # 16 cancel
        arrow("MUP", 594, 92),                                         # 17
        arrow("MDOWN", 594, 348),                                      # 18
    ]
    return dict(name="LoadGame", items=items, backdrop=GARAGE, panels=dict(B=[(16, 12, 608, 34), (16, 88, 576, 280)]))


def start_game_menu():
    """gFrontend_START_GAME: no items. StartGameInfunc keeps the previous
    menu's backdrop, so only the header matters."""
    return dict(name="StartGame", items=[])


# --- Network and wreck-gallery menus -----------------------------------------
# Network opens from the main menu's Multiplayer button. The others need a
# network game or cars that were wrecked in the race.

def network_menu():
    """gFrontend_NETWORK, 31 items (frontend_network.c), opened by the main
    menu's Multiplayer button. Host side (left): title 0, "game type" 1 and
    its scroller (arrows 2/7, types 3-6), "race" 8 and its scroller (arrows
    9/14, races 10-13), game options 15, host 17. Join side (right): title
    18, joinable games scroller (arrows 19/24, games 20-23), player name
    label/entry 25/26, picture 27, join 29, description 30 (game type or race
    text, may hold line breaks). Cancel 16 and options 28 along the bottom.

    The handlers address the lists as scrollers[0] (game types; the count
    is the number of selectable types), scrollers[1] (races; the count is
    reset to the race total when a type is picked) and scrollers[2] (games
    found on the network)."""
    items = [None] * 31
    items[0] = item(28, 18, 240, 20, font=FONT_HEADING)
    items[1] = item(28, 42, 200, 17, font=FONT_STATIC)
    items[2] = arrow("MUP", 288, 64)
    for n in range(4):
        items[3 + n] = item(28, 62 + 20 * n, 240, 19)
    items[7] = arrow("MDOWN", 288, 122)
    items[8] = item(28, 150, 200, 17, font=FONT_STATIC)
    items[9] = arrow("MUP", 288, 172)
    for n in range(4):
        items[10 + n] = item(28, 170 + 20 * n, 240, 19)
    items[14] = arrow("MDOWN", 288, 230)
    items[15] = item(28, 262, 200, 19)
    items[17] = item(28, 288, 168, 32, font=FONT_BIG)
    items[18] = item(336, 18, 240, 20, font=FONT_HEADING)
    items[19] = arrow("MUP", 594, 50)
    for n in range(4):
        items[20 + n] = item(336, 48 + 20 * n, 240, 19)
    items[24] = arrow("MDOWN", 594, 108)
    items[29] = item(336, 134, 168, 32, font=FONT_BIG)
    items[25] = item(336, 190, 200, 17, font=FONT_STATIC)
    items[26] = item(336, 208, 200, 19)
    items[27] = item(548, 196, 64, 64)
    items[30] = item(336, 236, 276, 85, font=FONT_STATIC, wrap=1)
    items[16] = button(16, 424)
    items[28] = item(504, 424, 120, 32, font=FONT_BIG)
    scrollers = [
        (0, NET_GAME_TYPES, 4, 3, 3, 6, 0, 0, 0, 0, 0),
        (1, 4, 4, 10, 10, 13, 0, 0, 0, 0, 0),
        (2, 4, 4, 20, 20, 23, 0, 0, 0, 0, 0),
    ]
    return dict(name="Network", items=items, scrollers=scrollers, backdrop=GARAGE,
                panels=dict(A=[(16, 12, 268, 316)], B=[(328, 12, 260, 160)], C=[(328, 184, 296, 144)]))


# Network game types the type scroller steps through: LoadRaces takes the
# type + 1 as an index into gRaces_file_names (9 entries), and
# UpdateNetGameTypeScroller skips one type's name, leaving 7.
NET_GAME_TYPES = 7


def net_sync_menu():
    """gFrontend_NETSYNC, 28 items: title 0, what is played 1, a player in each
    of 2-13 and that player's car in 14-25, start 26 and abort 27. NetSync_Draw
    puts the car's icon at (115, 99 + 26 * row) and the player's state on the
    same row, up to x = 520."""
    items = [item(28, 14, 580, 32, font=FONT_BIG), item(28, 46, 580, 17, font=FONT_STATIC)]
    items += [item(140, 96 + 26 * i, 220, 19) for i in range(12)]
    items += [item(115, 99 + 26 * i, 16, 16) for i in range(12)]
    items += [button(496, 424), item(28, 424, 170, 32, font=FONT_BIG)]
    return dict(name="NetSync", items=items, backdrop=GARAGE, panels=dict(B=[(16, 12, 608, 58), (100, 86, 436, 326)]))


# Network options radio groups: (group, label item, first option, last
# option), as DisplayNetworkOptions (frontend_network_options.c) selects
# them: players on map, powerup respawn, open game, grid start, race order,
# random car, car choice.
NET_OPTION_GROUPS = [
    (1, 1, 2, 3), (2, 4, 5, 6), (3, 7, 8, 9), (4, 10, 11, 12), (5, 13, 14, 15),
    (6, 16, 17, 18), (7, 19, 20, 22),
]


def network_options_menu():
    """gFrontend_NETWORK_OPTIONS, 33 items (frontend_network_options.c):
    title 0, seven settings as a label and a radio group each
    (NET_OPTION_GROUPS), starting credits (label 23, value 24, rollers 27/28)
    and target (label 25, whose string the infunc picks by game type, value
    26, rollers 29/30), OK 31 and cancel 32."""
    items = [None] * 33
    items[0] = item(28, 10, 580, 32, font=FONT_BIG)
    radios = []
    for row, (group, label, first, last) in enumerate(NET_OPTION_GROUPS):
        y = 60 + 30 * row
        items[label] = item(28, y, 208, 17, font=FONT_STATIC)
        for n, idx in enumerate(range(first, last + 1)):
            items[idx] = item(240 + 112 * n, y, 104, 19, selectable=1, group=group)
        radios.append(radio(group, first, last))
    for label, value, less, y in ((23, 24, 27, 270), (25, 26, 29, 300)):
        items[label] = item(28, y, 208, 17, font=FONT_STATIC)
        items[less] = item(240, y, 56, 19, text="LESS")
        items[value] = item(312, y, 110, 17, font=FONT_STATIC)
        items[less + 1] = item(432, y, 56, 19, text="MORE")
    items[31] = button(496, 424)
    items[32] = button(16, 424)
    return dict(name="NetworkOptions", items=items, groups=len(NET_OPTION_GROUPS), radios=radios, backdrop=GARAGE,
                panels=dict(B=[(16, 10, 608, 34), (16, 52, 608, 280)]))


def network_summary_menu():
    """gFrontend_NETWORK_SUMMARY, 80 items: five columns of 12 (0-59: name,
    races, wins, score, share), title 60, headers 61-64 and 77, car pictures
    65-76, what was played 78 and next 79. NetSummary_MenuHandler puts the
    cars' icons at (88, 112 + 24 * row). The header of the share is the line
    that the Controls menu shows above its keys, so it is off the screen."""
    columns = (112, 312, 388, 448, 520)
    items = [item(x, 109 + 24 * row, 60, 19) for x in columns for row in range(12)]
    items += [item(28, 14, 580, 32, font=FONT_BIG), item(700, 88, 40, 17, font=FONT_STATIC)]    # 60 title, 61 share
    items += [item(x, 88, 60, 17, font=FONT_STATIC) for x in (112, 388, 448)]                   # 62 name, 63 wins, 64 score
    items += [item(88, 112 + 24 * row, 16, 16) for row in range(12)]
    items += [item(312, 88, 60, 17, font=FONT_STATIC), item(28, 46, 580, 17, font=FONT_STATIC), # 77 races, 78 game
              item(528, 424, 96, 32, font=FONT_BIG)]                                            # 79 next
    return dict(name="NetworkSummary", items=items, backdrop=GARAGE, panels=dict(B=[(16, 12, 608, 58), (76, 80, 492, 330)]))


def wrecks_menu():
    """gFrontend_WRECKS, 12 items (frontend_wrecks.c): title, the window with
    the wrecks (1: 510 x 312 at (65, 55)), name and description of the car
    in the middle, prev/next arrows, credits label/value, price label/value
    or why it is not for sale, buy, ok, driver picture."""
    items = [
        item(76, 12, 480, 32, font=FONT_BIG),               # 0 title
        item(65, 55, 510, 312),                             # 1 the wrecks
        item(104, 382, 364, 51, font=FONT_STATIC, wrap=1),  # 2 name, and the description from the next line on
        arrow("MPREV", 24, 180),                            # 3
        arrow("MNEXT", 584, 180),                           # 4
        item(104, 445, 66, 17, font=FONT_STATIC),           # 5 "credits"
        item(172, 444, 70, 19),                             # 6
        item(242, 445, 48, 17, font=FONT_STATIC),           # 7 "price"
        item(292, 444, 184, 19),                            # 8
        button(496, 384), button(496, 432),                 # 9 buy, 10 ok
        item(18, 378, 64, 64, image=7),                     # 11 driver picture
    ]
    return dict(name="Wrecks", items=items, backdrop=GALLERY, panels=dict(B=[(65, 55, 510, 312), (92, 376, 392, 92)]))


# Single-player menus, then the network and wreck-gallery ones.
SINGLE_PLAYER_MENUS = [main_menu, options_menu, graphics_menu, controls_menu, change_car_menu,
                       new_game_menu, quit_menu, credits_menu, load_game_menu, start_game_menu]
NETWORK_MENUS = [network_menu, net_sync_menu, network_options_menu, network_summary_menu,
                 wrecks_menu]
# Which panel models a menu shows (tFrontend_spec.model_[ABC]_index): set -> index -> menu.
PANEL_MODELS = {
    "A": {2: "Main", 3: "Network", 5: "ChangeCar", 6: "Options", 7: "Controls", 8: "Graphics", 10: "newgame", 11: "Credits", 12: "Quit"},
    "B": {2: "Main", 3: "Network", 5: "NetworkOptions", 6: "NetSync", 7: "NetworkSummary", 8: "Wrecks", 9: "LoadGame"},
    "C": {1: "Main", 2: "Network"},
}
# Compiled-in count_items per menu (tFrontend_spec), checked when writing.
ITEM_COUNTS = {
    "Main": 26, "Options": 18, "Graphics": 53, "Controls": 68, "ChangeCar": 15,
    "newgame": 6, "Quit": 3, "Credits": 1, "LoadGame": 19, "StartGame": 0,
    "Network": 31, "NetSync": 28, "NetworkOptions": 33, "NetworkSummary": 80, "Wrecks": 12,
}


def _v(value, comment):
    return "%s\t// %s" % (value, comment)


def menu_file(menu):
    """Lines of INTRFACE/<name>.TXT for ``menu`` (a dict from a layout
    function), in LoadMenuSettings order: VERSION 3, name, item count, group
    count, backdrop, the items, then scrollers (11 ints: id, count, shown at
    once, top item, first/last scrollable item, greyed backdrop, grey area
    x, y, w, h), radio groups (10 ints: id, count, first/last item, selected,
    greybox requested, greybox x, y, w, h) and level bars (4 ints).

    Raises ValueError if the item count differs from the compiled spec, which
    LoadMenuSettings would report as a fatal mismatch."""
    items = menu["items"]
    if len(items) != ITEM_COUNTS[menu["name"]] or any(it is None for it in items):
        raise ValueError("menu %s: %d items, spec has %d" % (menu["name"], len(items), ITEM_COUNTS[menu["name"]]))
    lines = ["VERSION 3", _v(menu["name"], "menu name"), _v(len(items), "item count"),
             _v(menu.get("groups", 0), "group count"), _v(menu.get("backdrop", STREET), "backdrop image")]
    for i, it in enumerate(items):
        if any(c in it["text"] for c in ",/\t"):
            raise ValueError("menu %s item %d: text %r has a separator" % (menu["name"], i, it["text"]))
        lines += [
            "// item %d" % i,
            _v(it["text"].replace(" ", "_"), "text"),
            "%d,%d" % (it["x"], it["y"]),
            "%d,%d" % (it["w"], it["h"]),
            "%d,%d" % (it["unlit"], it["lit"]),
            _v(it["map"], "image index"),
            _v(it["greyed"], "greyed backdrop"),
            _v(it["selectable"], "selectable type"),
            _v(it["group"], "group"),
            _v(it["level_bar"], "level bar id"),
            _v(it["wrap"], "wrap text"),
            _v(it["no_glow"], "glow disabled"),
        ]

    def pairs(values):
        return ["%d,%d" % (values[k], values[k + 1]) for k in range(0, len(values) - 1, 2)]

    scrollers = menu.get("scrollers", [])
    lines.append(_v(len(scrollers), "scrollers"))
    for sc in scrollers:
        lines += pairs(sc[0:6]) + [str(sc[6])] + pairs(sc[7:11])
    radios = menu.get("radios", [])
    lines.append(_v(len(radios), "radio groups"))
    for r in radios:
        lines += pairs(r)
    levels = menu.get("levels", [])
    lines.append(_v(len(levels), "level bars"))
    for lv in levels:
        lines += pairs(lv)
    return lines


def all_menus():
    """Every menu layout: single-player menus first."""
    return [f() for f in SINGLE_PLAYER_MENUS + NETWORK_MENUS]
