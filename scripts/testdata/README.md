# Synthetic test data

`make_boot_data.py` writes a small `DATA/` tree, made from scratch, that takes the SDL3 port from start-up
through `InitialiseApplication` to the interactive main menu. It is for smoke-testing the engine without
the retail game files. It is not a playable game: there is no track or car, so starting a race fails.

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

Generation takes about two seconds and writes about 11 MB, so the output is not committed.

## Where the content comes from

Everything is written by these scripts from the file *formats* the decompiled loaders expect. No bytes,
strings, tables or images are copied from, converted from or derived from the original game data:

| Content | Source |
| --- | --- |
| Text files (`GENERAL.TXT`, `RACES.TXT`, menus…) | Placeholder values chosen only to be valid: zero counts where a list may be empty |
| Palette (`palette.py`) | Own layout: named colours, a 6×6×6 cube and a grey ramp |
| Fonts (`glyphs.py`) | A hand-drawn 5×7 bitmap font, used for the `.FNT` fonts and the polygon fonts |
| Images, models, materials | Flat colours, gradients, quads and boxes |
| Names | Generic (`Test Race One`, `Test Driver One`, `TESTCAR.TXT`…) |

Keep it that way. Don't paste values or names from retail files into a generator, even if the engine
would accept them. No legal review has been done on any of this.

## How it is built

- `brfile.py` writes BRender binary datafiles: pixelmaps (indexed, RGB565, RGBX888, RGBA4444), models,
  materials, and `.FNT` bitmap fonts.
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
  `tFrontend_spec`. Only `Main` is generated so far, so the other menus still fail to load.

To find the next missing file after changing the engine, run with `CARPOCALYPSE2_FOPEN_DEBUG=1`, which logs
failed opens. Read `DIAGNOST.TXT` in the working directory for the fatal error.
