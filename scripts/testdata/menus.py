"""Front-end menu layouts: one INTRFACE/<name>.TXT per tFrontend_spec.

The engine compiles each menu's behaviour (item count, actions, links to other
menus) into a ``tFrontend_spec``. The data file supplies only presentation:
item text, box positions in a 640x480 space, fonts and images, plus the
radio groups, scrollers and level bars the menu's code relies on.
``LoadMenuSettings`` (interface.c) parses it.

Every layout here was worked out from the spec and its handler functions. The
comment on each layout names the handlers and the item indices they touch
(see ``interface-*.c``). Positions are this test data's own.

Text conventions in the file: ``XXX`` means empty and ``_`` becomes a space.
An item whose stringId is below 0x400 shows interface.txt line ``stringId``
(``MENU_STRINGS``) instead of its file text. Items 0x401-0x404 show the file
text, or text the menu code writes at run time.
"""

BACKDROP = "TESTBACK.TIF"

# Poly font slots (kPolyfont_*): menu text pairs an unlit and a lit slot.
# Colours come from make_boot_data.POLY_FONT_COLOURS: off-white items, amber
# when highlighted, orange headings, blue-grey static labels.
FONT_TEXT = (0, 1)       # hand 15pt (14 px): items
FONT_RED = (2, 3)        # hand 15pt: orange, amber when lit
FONT_HEADING = (4, 4)    # serp 15pt (14 px): orange headings, never highlighted
FONT_BIG = (6, 7)        # serp 30pt (21 px): main buttons
FONT_SMALL = (10, 11)    # hand 10pt (14 px): blue-grey items
FONT_STATIC = (10, 10)   # hand 10pt: static labels, never highlighted

# interface.txt lines (IString_Get index -> text) for every stringId below
# 0x400 that a menu spec uses, named after what the item does (for the
# network menus, inferred from the item's position and handler name).
MENU_STRINGS = {
    0: "NEW GAME", 1: "SELECT SKILL LEVEL", 2: "HARD", 3: "NORMAL", 4: "EASY",
    7: "OK", 8: "CANCEL", 9: "ONE PLAYER", 10: "MULTIPLAYER", 12: "PLAYER NAME",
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
    0xfe: "NAME", 0xff: "TIME", 0x100: "APO", 0x101: "REALLY QUIT",
    233: "TARGET 2", 234: "TARGET 3", 235: "TARGET 4",  # 0xe8 by game type
    78: "GROUP",  # also MainMenuInfunc's "<78> <n>" race-group title (0x4e)
    236: "CAR", 247: "CREDITS",
}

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


def wrap_width(space):
    """Box width for a word-wrapped (``wrap=1``) item whose text must stay
    within ``space`` pixels. The wrap code (font.c) measures lines by glyph
    widths alone, but drawing also adds the inter-character spacing: with the
    2x menu fonts a letter measures 11 px (10 + shadow) and advances 13, so
    the box is narrowed by 11/13."""
    return space * 11 // 13


def slider_items(x, y, height=12):
    """Three boxes for a slider track or its fill/knob, all on row ``y``.
    PrepareSliders recomputes their x and widths (8 + 236 + 8) from the
    reference item each time the menu opens, so only y and height matter."""
    return [item(x, y, 8, height, greyed=1), item(x + 8, y, 236, height, greyed=1),
            item(x + 244, y, 8, height, greyed=1)]


def _ok(x=448, y=424, text="XXX"):
    return item(x, y, 168, 32, text=text, font=FONT_BIG)


# --- Reachable menus ---------------------------------------------------------

def main_menu():
    """gFrontend_MAIN, 26 items (interface-main.c). MainMenuInfunc fills
    items 2 (group title), 4-7 (races of the current group: scroller 0),
    18 (player name), 20 (car name), 22 (race description) and 23 (credits).
    MenuSetCarImage puts the current car's six picture tiles (A-F) into
    items 10-15, so they form a 3x2 grid."""
    items = [
        item(24, 16, 180, 24),                              # 0 one player (9)
        item(216, 16, 180, 24),                             # 1 multiplayer (10)
        item(24, 64, 280, 20, font=FONT_HEADING),           # 2 race group title
        item(24, 88, 280, 18, text="UP"),                   # 3 previous group
    ]
    items += [item(24, 110 + 24 * i, 280, 20, selectable=1, group=1) for i in range(4)]
    items += [
        item(24, 208, 280, 18, text="DOWN"),                # 8 next group
        item(448, 16, 168, 24),                             # 9 options (15)
    ]
    items += [item(336 + 64 * (i % 3), 248 + 64 * (i // 3), 64, 64, image=1 + i) for i in range(6)]
    items += [
        item(24, 248, 200, 20, font=FONT_STATIC),           # 16 "player name" (12)
        item(24, 268, 4, 4),                                # 17 spacer
        item(24, 272, 280, 20),                             # 18 player name entry
        item(24, 304, 200, 20, font=FONT_STATIC),           # 19 "car" (236)
        item(24, 324, 280, 20, font=FONT_STATIC),           # 20 car name
        _ok(),                                              # 21 start (14)
        item(336, 88, wrap_width(280), 96, font=FONT_STATIC, wrap=1),   # 22 race description
        item(336, 208, 280, 20, font=FONT_STATIC),          # 23 credits amount
        item(336, 188, 200, 20, font=FONT_STATIC),          # 24 "total" (247)
        item(552, 248, 64, 64, image=7),                    # 25 driver picture
    ]
    return dict(name="Main", items=items, groups=2, scrollers=[(0, 4, 4, 4, 4, 7, 0, 0, 0, 0, 0)])


def options_menu():
    """gFrontend_OPTIONS, 18 items (interface-options.c). Options_Infunc
    builds the effects-volume slider from track items 6-8 and fill/knob items
    10-12 (reference item 10), and DisplayVolumeSettings selects music on
    (14) or off (15) through radio group 1."""
    items = [item(24, 64 + 36 * i, 280, 24) for i in range(5)]   # 0-4 abort race/game, controls, graphics, load
    items += [item(336, 64, 280, 20, font=FONT_HEADING)]         # 5 "sound"
    items += slider_items(336, 120)                              # 6-8 slider track
    items += [item(336, 92, 280, 20, font=FONT_STATIC)]          # 9 "effects volume"
    items += slider_items(336, 120)                              # 10-12 slider fill and knob
    items += [
        item(336, 148, 280, 20, font=FONT_STATIC),               # 13 "music"
        item(336, 172, 100, 22, selectable=1, group=1),          # 14 music on
        item(448, 172, 100, 22, selectable=1, group=1),          # 15 music off
        _ok(),                                                   # 16 ok
        item(24, 424, 168, 32, font=FONT_BIG),                   # 17 quit
    ]
    return dict(name="Options", items=items, groups=1, radios=[radio(1, 14, 15)])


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
    items[0] = item(24, 12, 592, 28, font=FONT_BIG)
    items[1] = _ok()
    radios = []
    for row, (group, label, first, last) in enumerate(GRAPHICS_GROUPS):
        y = 52 + 26 * row
        items[label] = item(24, y, 200, 22, font=FONT_STATIC)
        for n, idx in enumerate(range(first, last + 1)):
            items[idx] = item(232 + 96 * n, y, 90, 22, selectable=1, group=group)
        radios.append(radio(group, first, last))
    return dict(name="Graphics", items=items, groups=len(GRAPHICS_GROUPS), radios=radios)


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
    items[38] = item(24, 16, 120, 20, font=FONT_STATIC)
    for n in range(4):
        items[39 + n] = item(24 + 72 * n, 40, 64, 20, selectable=1, group=1)
    items[65] = item(24, 72, 180, 18, font=FONT_HEADING)
    items[66] = item(212, 72, 100, 18, font=FONT_HEADING)
    items[63] = item(24, 92, 288, 14, text="UP")
    for n in range(10):
        items[43 + n] = item(24, 108 + 22 * n, 180, 20)
        items[53 + n] = item(212, 108 + 22 * n, 100, 20)
    items[64] = item(24, 330, 288, 14, text="DOWN")
    # Joystick.
    items[10] = item(336, 16, 130, 20)
    items[11] = item(476, 16, 130, 20)
    sliders = [  # (track, reference, label a, label b, caption row start, y)
        (1, 14, 12, 13, 26, 64),
        (4, 19, 17, 18, 29, 128),
        (7, 23, 22, None, 32, 192),
    ]
    for track, ref, label_a, label_b, captions, y in sliders:
        items[label_a] = item(336, y - 20, 140, 18, font=FONT_STATIC)
        if label_b is not None:
            items[label_b] = item(484, y - 20, 132, 18, font=FONT_STATIC)
        items[track:track + 3] = slider_items(336, y)
        items[ref:ref + 3] = slider_items(336, y)
        items[captions] = item(336, y + 16, 60, 16, font=FONT_STATIC)
        items[captions + 1] = item(412, y + 16, 120, 16, font=FONT_STATIC)
        items[captions + 2] = item(556, y + 16, 60, 16, font=FONT_STATIC)
    items[35] = item(336, 248, 140, 20, font=FONT_STATIC)
    items[36] = item(484, 248, 60, 20)
    items[37] = item(552, 248, 60, 20)
    items[67] = _ok()
    return dict(name="Controls", items=items, groups=1, radios=[radio(1, 39, 42), radio(2, 39, 42)])


def change_car_menu():
    """gFrontend_CHANGE_CAR, 15 items (interface-changecar.c). UpdateCarInfo
    writes car name (2), driver (3), three stat lines joined with line
    breaks (4) and a description (5); MenuSetDriverImage/MenuSetCarImage
    fill item 12 and the 3x2 picture grid 6-11."""
    items = [
        item(24, 168, 72, 24, text="PREV"),                 # 0
        item(544, 168, 72, 24, text="NEXT"),                # 1
        item(120, 40, 400, 28, font=FONT_HEADING),          # 2 car name
        item(120, 72, 400, 20, font=FONT_STATIC),           # 3 driver name
        item(120, 276, 216, 80, font=FONT_STATIC, wrap=1),  # 4 stats
        item(352, 276, wrap_width(264), 100, font=FONT_STATIC, wrap=1), # 5 description
    ]
    items += [item(224 + 64 * (i % 3), 112 + 64 * (i // 3), 64, 64, image=1 + i) for i in range(6)]
    items += [
        item(24, 276, 64, 64, image=7),                     # 12 driver picture
        _ok(),                                              # 13 ok
        item(24, 424, 168, 32, font=FONT_BIG),              # 14 cancel
    ]
    return dict(name="ChangeCar", items=items)


def new_game_menu():
    """gFrontend_NEWGAME, 6 items (interface-newgame.c): title, prompt,
    easy/normal/hard (2-4, radio group 1, NewGameInfunc ticks the current
    skill) and OK (5, the default item)."""
    items = [
        item(120, 120, 400, 30, font=FONT_BIG),
        item(120, 160, 400, 20, font=FONT_STATIC),
    ]
    items += [item(200, 196 + 30 * i, 240, 24, selectable=1, group=1) for i in range(3)]
    items += [_ok(236, 300)]
    return dict(name="newgame", items=items, groups=1, radios=[radio(1, 2, 4)])


def quit_menu():
    """gFrontend_QUIT, 3 items (interface-quit.c): question, yes (quits),
    no (back)."""
    return dict(name="Quit", items=[
        item(120, 170, 400, 30, font=FONT_BIG),
        item(140, 240, 160, 30, font=FONT_BIG),
        item(340, 240, 160, 30, font=FONT_BIG),
    ])


def credits_menu():
    """gFrontend_CREDITS, 1 item (interface.c): a back button; the scrolling
    text comes from creditslist.txt (CreditsScreenInfunc)."""
    return dict(name="Credits", items=[item(528, 440, 96, 24, text="BACK")])


def load_game_menu():
    """gFrontend_LOAD_GAME, 19 items (interface.c). LoadGameUpdateFunc draws
    each save directly at y = 125 + 27 * row in columns at x = 42 (date), 120
    (time), 190 (name), 325 (group, right-aligned), 366 (credits) and 450+
    (APO), so items 1-8 are the rows' hit boxes and 9-14 the column headers
    placed over those columns. 15 shows the visible range, 16 cancels, 17/18
    scroll."""
    items = [item(24, 12, 592, 28, font=FONT_BIG)]                     # 0 title
    items += [item(36, 120 + 27 * i, 568, 25) for i in range(8)]       # 1-8 rows
    items += [
        item(42, 96, 70, 18, font=FONT_HEADING),                       # 9 date
        item(120, 96, 64, 18, font=FONT_HEADING),                      # 10 time
        item(262, 96, 64, 18, font=FONT_HEADING),                      # 11 group
        item(358, 96, 96, 18, font=FONT_HEADING),                      # 12 credits
        item(466, 96, 124, 18, font=FONT_HEADING),                     # 13 apo
        item(190, 96, 64, 18, font=FONT_HEADING),                      # 14 name
        item(24, 352, 200, 20, font=FONT_STATIC),                      # 15 range
        item(24, 424, 168, 32, font=FONT_BIG),                         # 16 cancel
        item(560, 64, 56, 20, text="UP"),                              # 17
        item(560, 352, 56, 20, text="DOWN"),                           # 18
    ]
    return dict(name="LoadGame", items=items)


def start_game_menu():
    """gFrontend_START_GAME: no items. StartGameInfunc keeps the previous
    menu's backdrop, so only the header matters."""
    return dict(name="StartGame", items=[])


# --- Network and wreck-gallery menus -----------------------------------------
# gFrontend_NETWORK, _NETSYNC, _NETWORK_OPTIONS, _NETWORK_SUMMARY and
# _WRECKS: plain grids with the right item counts and generic text. Network
# opens from the main menu's Multiplayer button; the others need a network
# game or the wreck gallery, which this data cannot reach.

def _grid(count, columns, top=56, bottom=410, left=24, right=616, labels=None):
    """Placeholder positions for ``count`` items in ``columns`` columns.
    ``labels`` maps item index -> file text, for arrows (0x403 items show
    their file text)."""
    rows = (count + columns - 1) // columns
    cell_w = (right - left) // columns
    cell_h = max(8, min(26, (bottom - top) // max(1, rows)))
    return [item(left + cell_w * (i % columns), top + cell_h * (i // columns), cell_w - 8, cell_h - 2,
                 font=FONT_SMALL, text=(labels or {}).get(i, "XXX")) for i in range(count)]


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
    items[0] = item(24, 12, 280, 24, font=FONT_HEADING)
    items[1] = item(24, 44, 200, 18, font=FONT_STATIC)
    items[2] = item(24, 64, 120, 14, text="UP")
    for n in range(4):
        items[3 + n] = item(24, 80 + 20 * n, 280, 18)
    items[7] = item(24, 160, 120, 14, text="DOWN")
    items[8] = item(24, 184, 200, 18, font=FONT_STATIC)
    items[9] = item(24, 204, 120, 14, text="UP")
    for n in range(4):
        items[10 + n] = item(24, 220 + 20 * n, 280, 18)
    items[14] = item(24, 300, 120, 14, text="DOWN")
    items[15] = item(24, 328, 200, 20)
    items[17] = item(24, 360, 168, 32, font=FONT_BIG)
    items[18] = item(336, 12, 280, 24, font=FONT_HEADING)
    items[19] = item(336, 44, 120, 14, text="UP")
    for n in range(4):
        items[20 + n] = item(336, 60 + 20 * n, 280, 18)
    items[24] = item(336, 140, 120, 14, text="DOWN")
    items[25] = item(336, 168, 200, 18, font=FONT_STATIC)
    items[26] = item(336, 188, 280, 20)
    items[27] = item(552, 216, 64, 64, greyed=1)
    items[30] = item(336, 216, wrap_width(208), 120, font=FONT_STATIC, wrap=1)
    items[29] = item(448, 360, 168, 32, font=FONT_BIG)
    items[16] = item(24, 424, 168, 32, font=FONT_BIG)
    items[28] = item(448, 424, 168, 32, font=FONT_BIG)
    scrollers = [
        (0, NET_GAME_TYPES, 4, 3, 3, 6, 0, 0, 0, 0, 0),
        (1, 4, 4, 10, 10, 13, 0, 0, 0, 0, 0),
        (2, 4, 4, 20, 20, 23, 0, 0, 0, 0, 0),
    ]
    return dict(name="Network", items=items, scrollers=scrollers)


# Network game types the type scroller steps through: LoadRaces takes the
# type + 1 as an index into gRaces_file_names (9 entries), and
# UpdateNetGameTypeScroller skips one type's name, leaving 7.
NET_GAME_TYPES = 7


def net_sync_menu():
    """gFrontend_NETSYNC, 28 items: title, 13 player rows, 12 car pictures,
    start (26) and abort (27)."""
    items = _grid(28, 2)
    items[0] = item(24, 12, 592, 24, font=FONT_HEADING)
    return dict(name="NetSync", items=items)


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
    items[0] = item(24, 12, 592, 24, font=FONT_HEADING)
    radios = []
    for row, (group, label, first, last) in enumerate(NET_OPTION_GROUPS):
        y = 52 + 30 * row
        items[label] = item(24, y, 208, 22, font=FONT_STATIC)
        for n, idx in enumerate(range(first, last + 1)):
            items[idx] = item(240 + 112 * n, y, 104, 22, selectable=1, group=group)
        radios.append(radio(group, first, last))
    for label, value, less, y in ((23, 24, 27, 268), (25, 26, 29, 298)):
        items[label] = item(24, y, 208, 22, font=FONT_STATIC)
        items[less] = item(240, y, 56, 22, text="LESS")
        items[value] = item(304, y, 120, 22, font=FONT_STATIC)
        items[less + 1] = item(432, y, 56, 22, text="MORE")
    items[31] = _ok()
    items[32] = item(24, 424, 168, 32, font=FONT_BIG)
    return dict(name="NetworkOptions", items=items, groups=len(NET_OPTION_GROUPS), radios=radios)


def network_summary_menu():
    """gFrontend_NETWORK_SUMMARY, 80 items: a 60-cell score table, headers
    (60-64), 12 car pictures (65-76) and footer items (77-79)."""
    return dict(name="NetworkSummary", items=_grid(80, 5))


def wrecks_menu():
    """gFrontend_WRECKS, 12 items: title, car picture, name, prev/next
    arrows, price label/value, buy, ok."""
    items = _grid(12, 2, labels={3: "PREV", 4: "NEXT"})
    items[0] = item(24, 12, 592, 24, font=FONT_HEADING)
    return dict(name="Wrecks", items=items)


# Single-player menus, then the network and wreck-gallery ones.
SINGLE_PLAYER_MENUS = [main_menu, options_menu, graphics_menu, controls_menu, change_car_menu,
                       new_game_menu, quit_menu, credits_menu, load_game_menu, start_game_menu]
NETWORK_MENUS = [network_menu, net_sync_menu, network_options_menu, network_summary_menu,
                 wrecks_menu]
# Compiled-in count_items per menu (tFrontend_spec), checked when writing.
ITEM_COUNTS = {
    "Main": 26, "Options": 18, "Graphics": 53, "Controls": 68, "ChangeCar": 15,
    "newgame": 6, "Quit": 3, "Credits": 1, "LoadGame": 19, "StartGame": 0,
    "Network": 31, "NetSync": 28, "NetworkOptions": 33, "NetworkSummary": 80, "Wrecks": 12,
}


def _v(value, comment):
    return "%s\t// %s" % (value, comment)


def menu_file(menu, backdrop=BACKDROP):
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
             _v(menu.get("groups", 0), "group count"), _v(backdrop, "backdrop image")]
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
