# Smooth fonts

The letters of the game's fonts, in the menus and on the race screen, are filtered instead of blocky.

- **Switches:** on by default. `C2_SMOOTH_FONTS=0` turns it off, and so does `C2_CLASSIC=1`, unless `C2_SMOOTH_FONTS` is
  set (`src/mods/mods.h`).
- **Why:** the original draws at 640x480, one texel per pixel. Scaled up to today's windows, unfiltered letters turn
  blocky.
- **Not part of it:** the quads that end where the letter does. They keep stray lines away in every build that uses
  multisampling, so they belong to the port (`src/port/fonts`, see `docs/deviations.md`).

## Filtering

- **Where:** around `CreatePolyMaterial` (0x00464cf0, `src/original/game/font.c`), in `smooth_fonts.c`.
- **What differs:** the materials that the letters share ask for linear filtering of their texture. The original's ask
  for none.
- **Pinned by:** `switches` in `tests/mods/smooth_fonts_tests.c`.

## Clear texels

- **Where:** around `CreatePolyFont` (0x004643f0, `src/original/game/font.c`), in `smooth_fonts.c`: once the original has
  loaded a font, over the texture pages that it filled.
- **What differs:** clear texels are transparent white instead of transparent black. The letters are white and get their
  colour from the vertices of the quad. Filtering against black would give them a dark outline. The part of a page without
  letters turns white too, because filtering reaches around from the top of a page to its bottom. Pages without an alpha
  channel stay as they are.
- **Pinned by:** `switches`, `every_page_of_the_font`, `font_that_fills_its_page` and `font_without_alpha` in
  `tests/mods/smooth_fonts_tests.c`.
