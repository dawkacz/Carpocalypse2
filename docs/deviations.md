# Deviations from the original binary

The reimplemented C game core aims for binary equality with `CARMA2_HW.EXE` (see the Binary
Equivalence Goal in [AGENTS.md](../AGENTS.md)). This file records every intentional difference.
Each entry gives:

- **Where:** original address or symbol, and the source file.
- **What differs:** the observable or structural difference.
- **Why:** the reason it is kept (modernisation, a bug fix in original game code, platform substitution).
- **Pinned by:** the test that guards the new behaviour.

Unintentional non-exact matches are not listed here. They belong in the generated
[reccmp-gaps.md](reccmp-gaps.md) until their cause is known.

## Entries

### Widescreen race view (Hor+)

- **Where:** `DoACompleteRenderPass` (0x004e54f0) forward render pass in `src/carma2/common/graphics.c` (port-only `#ifndef CARPOCALYPSE2_MATCHING` block) and `tintedpoly.c`'s wide polys, driven by `PDSetWidescreenWorld` in `src/carma2/platform/sdl3/sdl3_hwrend.c`.
- **What differs:** the original always renders a 4:3 view. With a hardware renderer and an output wider than 4:3, the port multiplies the camera aspect by the extra width, keeping the vertical field of view and showing more at the sides. The 2D layer (HUD, menus, mirror, cockpit window) stays in the centred 4:3 rect. It is on by default on every platform; `C2_WIDESCREEN=0` restores the original pillarboxed 4:3 view. Alt+Enter toggles borderless fullscreen.
- **Why:** a platform presentation choice: the game fills any window or fullscreen aspect without stretching.
- **Pinned by:** `touch_widescreen_hitbox_mapping` and the `C2AndroidWidescreenEnabled` checks in `controls_tests.c`, plus the widescreen tinted-poly classification in `hud_tests.c`.

### SDL3 GPU texture mipmaps, anisotropic filtering and MSAA

- **Where:** not game code. The port's SDL3 GPU renderer: `uploadRGBA` / `uploadLevels` in `src/brender/drivers/sdl3gpurend/sbuffer.c`, the mip builder in `src/brender/drivers/commonrend/mipgen.h`, `CreateSamplers` / `ChooseSampleCount` / `SetPassColourTarget` in `src/brender/drivers/sdl3gpurend/video.c`, switched in `open_sdl3gpu_screen` (`src/carma2/platform/sdl3/sdl3_hwrend.c`). The original's hardware path is the 3Dfx/Direct3D driver of `CARMA2_HW.EXE`, which samples one texture level with no anti-aliasing.
- **What differs:** by default static textures get a full mip chain built on the CPU (colour-key texels stay discardable and never darken their neighbours), the linear sampler uses 8x anisotropic filtering, and the 3D/2D target uses 4x MSAA (stepped down to what the GPU supports). Distant textures stop shimmering and polygon edges are smoothed. `C2_MIPMAPS=0`, `C2_ANISOTROPY=0` and `C2_MSAA=0` each restore the original look; all three together give the original single-level, bilinear, aliased output.
- **Why:** a presentation upgrade for modern displays and resolutions. It changes no game state or logic, only how textures and edges are sampled.
- **Pinned by:** `sdl3gpu_mipgen_colour_key` in `brender_v1db_tests.c` (colour key never bleeds, mostly-key blocks stay discardable), and the `C2ParseAnisotropy` / `C2ParseMSAA` / `C2_MIPMAPS` default checks in `controls_tests.c`.

### SDL3 GPU sun shadows

- **Where:** not game code. The port's SDL3 GPU renderer: `SDL3GPUREND_ShadowSceneBegin` / `SDL3GPUREND_QueueShadowed` / `SDL3GPUREND_FlushShadowed` and `CreateShadowResources` in `src/brender/drivers/sdl3gpurend/video.c`, the deferral in `StoredSDL3GPURENDRenderGroup` (`src/brender/drivers/commonrend/modelrender.c`), the projection in `src/brender/drivers/commonrend/shadowmath.h`, `shadow_mode` in `brender.vert.glsl` / `brender.frag.glsl`, switched in `open_sdl3gpu_screen` (`src/carma2/platform/sdl3/sdl3_hwrend.c`). The original only draws flat car shadows (`RenderShadows`, `CARMA2_HW` `graphics.c`), which are unchanged.
- **What differs:** by default (`C2_SHADOWS=0` turns it off; a number sets the map size) the main 3D view's solid draws are recorded, drawn once more into a depth map as seen from a sun with the compass heading of the track's directional light, raised to 50° (the track light only shades cars and often points from below the horizon), then replayed; every depth-tested surface, the unlit track included, keeps about 45% of its colour where the sun is blocked. Cut-out textures (fences, trees) cast shaped shadows; see-through materials cast none. The shadow box follows the camera (`C2_SHADOW_RANGE` sets its half-width; default a quarter of the far plane, read from the draws' projection because the game leaves the scene's yon at 0). The game's flat projected car shadows (`RenderShadows`, 0x004e74d0) are skipped while sun shadows are on (`gRenderer_casts_sun_shadows`, port-only, outside the matching build), so cars do not get two shadows. The mirror and 2D views are untouched. `C2_SHADOWS=0` restores the original look.
- **Why:** a presentation upgrade requested for the port. It changes no game state or logic, only how the frame is shaded, and the game's own car shadows still work (Shift+F8 cycles them).
- **Pinned by:** `sdl3gpu_shadow_matrix` and `sdl3gpu_shadow_sun_direction` in `brender_v1db_tests.c` (box placement, depth direction, extents, sun height), `portable_render_shadows_skipped_for_sun_shadows` in `hud_tests.c` and the `C2ParseShadowMapSize` checks in `controls_tests.c`.

### SDL3 GPU ambient occlusion

- **Where:** not game code. The port's SDL3 GPU renderer: the AO camera-depth pass in `SDL3GPUREND_FlushShadowed` (`src/brender/drivers/sdl3gpurend/video.c`, sharing the sun shadows' recording of solid draws), the AO targets in `CreateOffscreenTargets` / `CreateShadowResources`, `C2AoRect` and the `C2_AO_*` constants in `src/brender/drivers/commonrend/shadowmath.h`, `ambientOcclusion()` and `shadow_mode` 3 in `brender.frag.glsl`, switched in `open_sdl3gpu_screen` (`src/carma2/platform/sdl3/sdl3_hwrend.c`). The original has no ambient occlusion.
- **What differs:** by default (`C2_SSAO=0` turns it off) the main 3D view's solid draws also write their linear camera depth into a half-size texture (single-sampled, so it works with MSAA), and when replayed each fragment tests 16 points in its normal-facing hemisphere (radius 0.35 view units) against it, darkening up to 75% where they are buried: creases, wall bases, kerbs and the ground under cars, the unlit track included. Blended and later draws (glass, water, effects, HUD) get none. Unblurred: the samples spin per pixel on interleaved gradient noise.
- **Why:** a presentation upgrade requested for the port, alongside the sun shadows. It changes no game state or logic, only how the frame is shaded.
- **Pinned by:** `sdl3gpu_ao_rect` in `brender_v1db_tests.c` (viewport to AO texture mapping) and the `C2_SSAO` default checks in `controls_tests.c`.

### Fire lighting (explosions and burning cars)

- **Where:** port-only game code plus the SDL3 GPU renderer. `UpdateFireLights` / `SelectFireLights` and `gRenderer_fire_lights` in `src/carma2/common/explosions.c`, called after `MungeExplosions` (0x004eaaf0) in the race loop (`mainloop.c`, outside the matching build); `fireGlow()` and `fire_glow` in `brender.frag.glsl`, set in `StoredSDL3GPURENDRenderGroup` (`modelrender.c`); switched in `open_sdl3gpu_screen` (`sdl3_hwrend.c`). The original creates no lights for fires: explosions and flames are unlit sprites.
- **What differs:** by default (`C2_FIRE_LIGHT=0` turns it off) a pool of 6 BRender point lights is moved each frame onto the visible explosions and burning-car flames nearest the camera: warm orange, explosions fading with their animation and reaching 5 world units, flames flickering slightly and reaching 3. Lit materials (cars) get them through the normal BRender lighting; the SDL3 GPU renderer also adds them to unlit, non-blended main-view surfaces (the track), after the sun shadow and AO darkening so a fire lights its own shaded corner. Unused pool lights are taken out of the world, so they never light anything.
- **Why:** a presentation upgrade requested for the port. It changes no game state or logic: the lights live under `gNon_track_actor` and only affect shading.
- **Pinned by:** `select_fire_lights_nearest_first` in `world_fx_tests.c` (pool goes to the nearest live fires).

Candidates to document when they are decided:

- Action Replay movie export: the SDL3 QuickTime `.MOV` writer (`sdlmovie.c`, see `movie_tests.c`) is a deviation if it is replaced by a more modern format.
- Original game bugs that are fixed rather than reproduced: record the original bug and the fixed behaviour.
