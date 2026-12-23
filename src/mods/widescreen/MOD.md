# Widescreen

On a window wider than 4:3 the race view fills it and shows more to the sides, with the same height (Hor+). The
original always draws a 4:3 view.

- **Switches:** on by default on every platform. `C2_WIDESCREEN=0` turns it off, and so does `C2_CLASSIC=1`, unless
  `C2_WIDESCREEN` is set (`src/mods/mods.h`). The race view is then a 4:3 area in the middle of the window, like the
  HUD and the menus.
- **Renderer:** only with a hardware renderer (SDL3 GPU or OpenGL). When one has opened, the port offers
  `PDSetWidescreenWorld` (`src/original/include/platform.h`) at the seam `HardwareScreenOpened` in
  `src/port/sdl3/sdl3_hwrend.c`, and the mod reads the switch.
- **Why:** the game fills any window or fullscreen shape without stretching. It changes no game state or logic.

## The race view

- **Where:** around `DoARenderPass` (0x004e5680, `src/original/game/graphics.c`), which draws one view of the race. The
  wrapper is in `src/mods/attach.c`, because the draw distance follows the same function. `Widescreen_BeginView` and
  `Widescreen_EndView` are in `widescreen.c`.
- **What differs:** while the view ahead is drawn, the camera's aspect is multiplied by how much wider than 4:3 the
  window is, and the scene goes across the whole window. The aspect is the original's again afterwards. The HUD, the
  menus, the mirror, a cockpit window narrower than the screen and textures that show another camera's view stay as
  they were, in the centred 4:3 area.
- **Pinned by:** `view_gets_wider` and `views_of_the_race` in `tests/mods/widescreen_tests.c`.

## Screen-wide tints

- **Where:** around `RenderTintedPolys` (0x004d8290, `src/original/game/tintedpoly.c`): `RenderTintedPolys` and
  `TintedPolyCoversScreen` in `widescreen.c`.
- **What differs:** the original draws all tinted polys in one scene. A tint that covers the whole game screen (the
  underwater colour, the pulse flash) would leave the sides of a wide view untinted. Those are drawn across the whole
  window first, and the others (map cursor, fire) after them in the 4:3 area. In network games of type 6 and foxy the
  original draws a tint in the middle of the race view. The view is wide again after it.
- **Pinned by:** `tinted_poly_covers_screen`, `screen_wide_tints_fill_the_window` and
  `view_stays_wide_after_a_tint_in_it` in `tests/mods/widescreen_tests.c`.

## Sky curtain

- **Where:** around `DepthEffectSky` (0x00445cb0, `src/original/game/depth.c`), in `widescreen.c`.
- **What differs:** the curtain of the sky ahead is rebuilt (`MungeSkyModel`) when the camera's aspect changes, as well
  as on the original's changes of the field of view and the far plane. The original does not look at the aspect, and with
  widescreen off neither does this. A curtain built for 4:3 ends short of the 16:9 edges, which left black wedges at the sides of the sky.
- **Pinned by:** `sky_follows_the_aspect` in `tests/mods/widescreen_tests.c`. The result was seen in game at 16:9.

## Switches

- **Pinned by:** `switches` in `tests/mods/widescreen_tests.c`.
