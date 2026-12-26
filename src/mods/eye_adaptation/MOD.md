# Eye adaptation

Under a roof the race view brightens over a second or so, as if the eye opened up in a tunnel, and glares for a moment
on the way out. The original has no exposure control.

- **Switches:** on by default. `C2_EYE_ADAPT=0` turns it off, and so does `C2_CLASSIC=1`, unless `C2_EYE_ADAPT` is set
  (`src/mods/mods.h`).
- **Renderer:** only with the SDL3 GPU renderer. The mod reads the switch when that renderer opens. Without it the mod
  stays off.
- **Why:** a presentation upgrade requested for the port. It changes no game state or logic.

## Finding the roof

- **Where:** around `MungeExplosions` (0x004eaaf0, `src/original/game/explosions.c`), which runs once per race frame.
  `src/mods/attach.c` has the wrapper, because the lights follow the same function. `UpdateEyeCover` and
  `EyeCoverFraction` are in `eye_adaptation.c`.
- **What differs:** the game casts five rays 2.5 world units up from the camera through the track (`FindFace`,
  0x0041e340): one straight up, four tilted 20 degrees. The fraction that hit a roof is the cover, 0 to 1.
- **Pinned by:** `eye_cover_fraction` and `roof_over_the_camera` in `tests/mods/eye_adaptation_tests.c`.

## Brightening the view

- **Where:** the renderer. `eye_adaptation.c` asks for it through `tGpu_options`
  (`src/port/render/sdl3gpurend/gpu_options.h`), at the seams `GpuRendererOpens` (on or off) and `GpuFrameShown` (the
  cover, for the next frame) in `src/port/sdl3/sdl3_hwrend.c`. The part in the renderer is `gpu_eye_adaptation.c`, called
  by `src/mods/gpu_effects.c`, with the numbers in `eye_math.h` and the shader in `eye_adaptation.frag.glsl`.
- **What differs:** the cover sets the main view's brightening, up to 1.6x in a tunnel. The eye opens up over about
  1.2 s and closes again over about 0.7 s. Open sky gives no boost, shade or not: an earlier version metered the
  picture's brightness, which pumped in shady streets and could not tell a tunnel with lamps from daylight. The HUD and
  2D screens are never touched, and the eye starts fresh after any screen without a 3D view.
- **Pinned by:** `eye_opens_and_closes` in `tests/mods/eye_adaptation_tests.c` (open sky untouched, proportional to
  cover, cap, open-slow/close-fast, no overshoot), and `the_eye_takes_its_time` in `tests/mods/gpu_effects_tests.c`.

## Switches

- **Pinned by:** `switches` in `tests/mods/eye_adaptation_tests.c`.
