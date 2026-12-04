# Synthetic test data

`make_boot_data.py` writes a small `DATA/` tree, made from scratch, that takes the SDL3 port from start-up
through `InitialiseApplication` to the interactive front end, with data for every menu. It is for
smoke-testing the engine without the retail game files. It is not a playable game: there is no track or
car, so starting a race fails.

```sh
python3 scripts/testdata/make_boot_data.py <out-dir> [--clean]   # writes <out-dir>/DATA
cd <out-dir> && /path/to/carpocalypse2                            # DATA is resolved from the cwd
```

`smoke_test.sh` generates the tree into a temporary directory and runs the game, under `xvfb-run` when
there is no `DISPLAY`. It passes when the game is still running after N seconds and `DIAGNOST.TXT` has no
fatal error. It can also save a screenshot (this needs `xwd` and ImageMagick):

```sh
scripts/testdata/smoke_test.sh build/carpocalypse2 15 menu.png
```

CTest runs the same check headless, without Xvfb: `testdata_boot` drives the game to the front end with
SDL's offscreen video driver and `C2_CHECK_FRAMES`, and `testdata_formats` checks every generated file
parses in its original format (`scripts/compat/README.md`).

Generation takes about two seconds and writes about 11 MB, so the output is not committed.

The generator must produce what the original data has, in the original formats: when the engine rejects
generated data, fix the generator, never the engine's loaders (`AGENTS.md`, "Original Game Data
Compatibility").

## Where the content comes from

Everything is written by these scripts from the file *formats* the decompiled loaders expect. No bytes,
strings, tables or images are copied from, converted from or derived from the original game data:

| Content | Source |
| --- | --- |
| Text files (`GENERAL.TXT`, `RACES.TXT`, menus…) | Placeholder values chosen only to be valid: zero counts where a list may be empty |
| Palette (`palette.py`) | Own layout: named colours, a 6×6×6 cube and a grey ramp |
| Menu colour scheme, backdrop, car and driver pictures | Own design, drawn from rectangles, ellipses and gradients |
| Fonts (`glyphs.py`) | A hand-drawn 5×7 bitmap font, used for the `.FNT` fonts and the polygon fonts |
| Images, models, materials | Flat colours, gradients, quads and boxes |
| Names | Generic (`Test Race One`, `Test Driver One`, `TESTCAR.TXT`…) |
| Menu text and layouts (`menus.py`) | Labels named after what each item does; positions chosen for this data |
| Key names (`KEYNAMES.TXT`) | The SDL3 port's own key-code table (`sdl3_input.c`) |

Keep it that way. Don't paste values or names from retail files into a generator, even if the engine
would accept them. No legal review has been done on any of this.

## How it is built

- `brfile.py` writes BRender binary datafiles: pixelmaps (indexed, RGB565, RGBX888, RGBA4444), models,
  materials, and `.FNT` bitmap fonts.
- `menus.py` has one layout function per `tFrontend_spec`, the interface strings they show, and the
  `INTRFACE/<name>.TXT` writer.
- `make_boot_data.py` has one `gen_*` function per loader. Each one's docstring names the engine function
  that reads its files, so when a loader changes, the generator to update is easy to find. `GENERATORS`
  lists them in the order the engine reads the files.

Things worth knowing when extending it:

- **Plain-text files.** `OldDRfopen` (`loading1.c`) rejects most unencrypted `.TXT` files. The first
  line of `DATA/ACTORS/PROG.ACT` is `i am fiddling`, which turns that check off (`LoadGeneralParameters`),
  so every text file here is plain.
- **Both colour depths.** The game loads some images while the screen is 8-bit and others once it is
  16-bit. `DataTree.image` therefore writes each image twice, as `PIX8/<stem>.PIX` and
  `PIX16/<stem>.PIX`.
- **Lookups by identifier.** `BrMapFind`, `BrModelFind` and `BrMaterialFind` match the identifier inside
  the file, not the file name.
- **Polygon fonts** are loose per-glyph `<ascii>.P16` files (RGBA4444) under `<mode>/FONTS/<NAME>/`.
  Retail data packs them in `.TWT` archives instead.
- **Model chunk order.** `MATERIAL_INDEX` must come straight before `FACE_MATERIAL`, after `FACES`,
  because of how the loader uses its datafile stack.
- **Menus.** Each `INTRFACE/<name>.TXT` must have exactly the item count compiled into its
  `tFrontend_spec`; `menus.menu_file` refuses to write one that doesn't. The file also supplies the radio
  groups, scrollers and level bars the menu's handlers index into: `SelectThisItemIn(menu, g, item)` uses
  radio group `g`, and the network menu fills `scrollers[0..2]`. Each layout's docstring lists the item
  indices its handlers touch.
- **Menu pictures are RGBA_4444.** The front end copies car and driver pictures byte-for-byte into
  RGBA_4444 textures, so their 16-bit files are written as ARGB4444 (`DataTree.image(..., argb4444=True)`),
  not RGB565.
- **Clicking.** The front end shrinks each item's hit box to its text, so click on the label itself.
- **Backdrop panels** (`MENUMODELS.TXT`) are kept off screen. The engine draws them in black behind the
  menu and expects blending to make them translucent. The software renderer draws them opaque, which
  hides the dark item plates and slider tracks.
- **Text colours are applied twice.** A poly font slot's FontCol colour tints the glyph texels and then
  the text quads' vertex colours, so the screen shows tint²/255. `POLY_FONT_COLOURS` holds the colours
  meant for the screen and `font_tint` stores their square roots.
- **Font metrics.** The menu fonts draw the 5x7 glyphs at 2x with a 1-px drop shadow. FONT.TXT's
  height is also the line step of multi-line text, so it includes leading. There is no space glyph: an
  empty glyph would measure 1 px wide, while a missing one advances by the blank width. Word wrap
  measures lines without the inter-character spacing, so wrapped boxes are narrowed
  (`menus.wrap_width`).

The look: off-white menu items, amber highlights, orange headings and blue-grey labels on a dark slate
backdrop (a dithered RGB565 gradient with a faint grid).

What has been checked in the game (clicking through under Xvfb): Main, Options, Graphics, Controls, Load
Game (no saves), Change Car, New Game, Quit, Network and Network Options, and Credits (through a temporary
patch, because it only appears after the last race group). NetSync, Network Summary and Wrecks need a
network game or a finished race, so their layouts are plain grids that have not been seen in the game.
Network play itself does not start in a sandbox without sockets; the menus still open.

To find the next missing file after changing the engine, run with `CARPOCALYPSE2_FOPEN_DEBUG=1`, which logs
failed opens. Read `DIAGNOST.TXT` in the working directory for the fatal error.
