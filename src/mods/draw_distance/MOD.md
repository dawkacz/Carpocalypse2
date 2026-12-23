# Draw distance

The race view and the mirror reach twice as far as in the original, so buildings no longer drop out at the edge of the
view.

- **Switches:** `C2_DRAW_DISTANCE` says how many times the original's distance: 2 by default, 1 is the original, 4 the
  most. `C2_CLASSIC=1` gives the original distance too, unless `C2_DRAW_DISTANCE` is set (`src/mods/mods.h`).
- **Renderer:** only with the SDL3 GPU renderer. The mod reads the switch when that renderer opens. Without it the
  distance stays as it was.
- **Why:** a presentation upgrade requested for the port. On modern GPUs the short distance only shows as buildings
  popping out of the sky. It changes no game state or logic.

## The far plane

- **Where:** around `DoARenderPass` (0x004e5680, `src/original/game/graphics.c`), which draws one view of the race. The
  wrapper is in `src/mods/attach.c`, because widescreen follows the same function.
- **What differs:** the original passes 1 as the function's far plane factor (`pYon_factor`) for every view. Here it is
  `gDraw_distance` for the view ahead and the mirror, so track columns (`RenderTrack`) and models reach further.
  - Fog keeps the game's distances: `DepthCueingShiftToDistance` reads `gCamera_yon`, which is unchanged.
  - The mirror gets the same distance because the sky is rebuilt whenever the far plane changes. With two distances that
    would happen twice per frame.
  - A cockpit window narrower than the screen and textures that show another camera's view keep the original distance.
- **Pinned by:** `views_of_the_race` in `tests/mods/widescreen_tests.c`.

## Shadows

- **Where:** the renderer. The mod tells it the factor through `tGpu_options` (`src/port/sdl3/gpu_options.h`), at the
  seam `GpuRendererOpens`: `SDL3GPUREND_SetDrawDistance` and `SDL3GPUREND_ShadowRange` in
  `src/port/render/sdl3gpurend/video.c`.
- **What differs:** the near sun-shadow box is sized from the original far plane, so its shadows stay as sharp. The far
  cascade stretches to the new far plane.

## Switches

- **Pinned by:** `parse_draw_distance` and `switches` in `tests/mods/draw_distance_tests.c`.
