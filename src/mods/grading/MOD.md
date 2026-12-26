# Grading

In the race view, faces that look away from the sun are darker, sunlit ones are brighter, and there is more contrast.

- **Switches:** on by default. `C2_GRADING=0` turns it off, and so does `C2_CLASSIC=1`, unless `C2_GRADING` is set
  (`src/mods/mods.h`).
- **Renderer:** only with the SDL3 GPU renderer. The mod reads the switch when that renderer opens.
- **Why:** requested for the port, because the original looks flat on modern displays: the game's white sun and the
  ambient light of each material make most lit faces as bright as they can be. The picture stays about as bright overall
  (measured on City race 1: 83 on average without, 89 with it). It changes no game state or logic.

## The light and the contrast

- **Where:** the renderer. `grading.c` asks for it through `tGpu_options`
  (`src/port/render/sdl3gpurend/gpu_options.h`), at the seam `GpuRendererOpens`. `src/mods/gpu_effects.c` marks the draws
  of the view ahead (`scene_grade`), and the shaders are `grading.vert.glsl` and `grading.frag.glsl`.
- **What differs:** all light but the sun's is scaled to 0.85, the sun's to 1.35, and a sunlit face can be up to 1.2 times
  as bright as its texture. The finished colour then goes through a curve around mid grey, each side raised to the power
  of 1.15, so that dark walls keep their detail instead of turning black. The mirror, menus and the HUD are drawn as
  before.
- **Pinned by:** `marks_of_the_view_ahead`, `other_scenes` and `nothing_asked_for` in `tests/mods/gpu_effects_tests.c`
  (which draws). What it looks like was only checked by eye.

## Switches

- **Pinned by:** `switches` in `tests/mods/grading_tests.c`.
