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

Changes that have moved out of the original source are described by a `MOD.md` next to their code, with the same
fields:

- [Developer tools](../src/mods/devtools/MOD.md): the test-drive autopilot, around `PollCarControls` (0x00443e80),
  and the F12 collision overlay, in `DoARenderPass` (0x004e5680) and around `DoCollisions` (0x004ba6b0).

## Entries

### Widescreen race view (Hor+)

- **Where:** `DoACompleteRenderPass` (0x004e54f0) forward render pass in `src/original/game/graphics.c` (port-only `#ifndef CARPOCALYPSE2_MATCHING` block) and `tintedpoly.c`'s wide polys, driven by `PDSetWidescreenWorld` in `src/port/sdl3/sdl3_hwrend.c`.
- **What differs:** the original always renders a 4:3 view. With a hardware renderer and an output wider than 4:3, the port multiplies the camera aspect by the extra width, keeping the vertical field of view and showing more at the sides. The 2D layer (HUD, menus, mirror, cockpit window) stays in the centred 4:3 rect. It is on by default on every platform; `C2_WIDESCREEN=0` restores the original pillarboxed 4:3 view. Alt+Enter toggles borderless fullscreen.
- **Why:** a platform presentation choice: the game fills any window or fullscreen aspect without stretching.
- **Pinned by:** `touch_widescreen_hitbox_mapping` and the `C2AndroidWidescreenEnabled` checks in `controls_tests.c`, plus the widescreen tinted-poly classification in `hud_tests.c`.

### SDL3 GPU texture mipmaps, anisotropic filtering and MSAA

- **Where:** not game code. The port's SDL3 GPU renderer: `uploadRGBA` / `uploadLevels` in `src/port/render/sdl3gpurend/sbuffer.c`, the mip builder in `src/port/render/commonrend/mipgen.h`, `CreateSamplers` / `ChooseSampleCount` / `SetPassColourTarget` in `src/port/render/sdl3gpurend/video.c`, switched in `open_sdl3gpu_screen` (`src/port/sdl3/sdl3_hwrend.c`). The original's hardware path is the 3Dfx/Direct3D driver of `CARMA2_HW.EXE`, which samples one texture level with no anti-aliasing.
- **What differs:** by default static textures get a full mip chain built on the CPU (colour-key texels stay discardable and never darken their neighbours), the linear sampler uses 8x anisotropic filtering, and the 3D/2D target uses 4x MSAA (stepped down to what the GPU supports). Distant textures stop shimmering and polygon edges are smoothed. `C2_MIPMAPS=0`, `C2_ANISOTROPY=0` and `C2_MSAA=0` each restore the original look; all three together give the original single-level, bilinear, aliased output.
- **Why:** a presentation upgrade for modern displays and resolutions. It changes no game state or logic, only how textures and edges are sampled.
- **Pinned by:** `sdl3gpu_mipgen_colour_key` in `brender_v1db_tests.c` (colour key never bleeds, mostly-key blocks stay discardable), and the `C2ParseAnisotropy` / `C2ParseMSAA` / `C2_MIPMAPS` default checks in `controls_tests.c`.

### Polygon-font quads cut to the glyph, and smoothed

- **Where:** `CreatePolyFont` (0x004643f0), `CreateFontCharacterModel`, `CreatePolyMaterial` and `WhitenClearTexels` in `src/original/game/font.c` (port-only `#ifndef CARPOCALYPSE2_MATCHING` code).
- **What differs:** the original draws every glyph as a quad the size of its whole texture cell. The port's quad is only as wide as the glyph's own pixels, leaves out an empty last row, and maps just that part of the cell, so the visible texels are the same. Font materials also use a smoothing (linear) sampler, and clear texels are stored as transparent white instead of black.
- **Why:** with MSAA (see above) and smoothing, pixels on the quad's right and bottom edges sample slightly past it. Past a full cell lies the next glyph in the page, which showed as thin stray lines beside and below HUD text. The original draws at 640x480, one texel per pixel; at higher resolutions unfiltered letters turn blocky, and filtering against black clear texels would give them a dark outline.
- **Pinned by:** `portable_glyph_quad_width`, `portable_glyph_quad_height` and `portable_whiten_clear_texels` in `hud_tests.c`.

### SDL3 GPU sun shadows

- **Where:** not game code. The port's SDL3 GPU renderer: `SDL3GPUREND_ShadowSceneBegin` / `SDL3GPUREND_QueueShadowed` / `SDL3GPUREND_FlushShadowed` and `CreateShadowResources` in `src/port/render/sdl3gpurend/video.c`, the deferral in `StoredSDL3GPURENDRenderGroup` (`src/port/render/commonrend/modelrender.c`), the projection in `src/port/render/commonrend/shadowmath.h`, `shadow_mode` in `brender.vert.glsl` / `brender.frag.glsl`, switched in `open_sdl3gpu_screen` (`src/port/sdl3/sdl3_hwrend.c`). The original only draws flat car shadows (`RenderShadows`, `CARMA2_HW` `graphics.c`), which are unchanged.
- **What differs:** by default (`C2_SHADOWS=0` turns it off; a number sets the map size) the main 3D view's solid draws are recorded, drawn once more into a depth map as seen from a sun with the compass heading of the track's directional light, raised to 50° (the track light only shades cars and often points from below the horizon), then replayed; every depth-tested surface, the unlit track included, keeps about 60% of its colour where the sun is blocked. Cut-out textures (fences, trees) cast shaped shadows; see-through materials cast none. In the near cascade, shadow cast by something within about 0.7 world units of the surface (a car over the road, a wall's foot) darkens further, to about a third of the colour: a second shadow test with a bias that skips close occluders picks it out. Shadow lookups move 1.5 shadow-map texels off the surface along the triangle's facing instead of using a large depth bias, so a shadow touches the foot of the box or pole that casts it (a depth bias left a gap that made it look shifted). Casters nearer the sun than a cascade box are flattened onto its sun side in the depth pass rather than clipped, so they still shade everything in it. The shadow box follows the camera (`C2_SHADOW_RANGE` sets its half-width; default a quarter of the far plane, read from the draws' projection because the game leaves the scene's yon at 0). A second, coarser map (0.6 of the far plane, the right half of the same texture) carries shadows on to the far plane, the sharp near map handing over to it toward its edge. World up for the sun comes from BRender's view-to-environment matrix (the game makes the world its environment), so the sun no longer tilts with whichever draw is largest; when the scene has no such matrix, world up is the model-view Y axis shared by the most draws (the track's). All of the scene's draws are recorded in game order, the solid ones as shadow casters, so a blended or 2D draw mid-scene no longer cuts the shadow map short. The sky curtain (`DepthEffectSky`, which moves it onto the camera every frame, so it is the draw whose view-space origin is the camera) neither casts nor receives sun shadows and takes no AO or fire light: its panorama of distant buildings is a backdrop, and shading it like a wall put shadows on the skyline. While sun shadows are on, the renderer's bounds test (`boundsTest` in `commonrend/renderer.c`, behind `BrOnScreenCheck`) keeps off-screen models whose shadow can land in the far shadow box (tested against the previous scene's box, with 10% slack for camera motion; before the first box, within 1.5 near-box widths of its centre), so an overpass above, a sign overhead or a building behind the camera still casts; the GPU clips them out of the frame. For the same reason `RenderTrack` (0x0040d7c0, `brucetrk.c`, port-only branch outside the matching build) also submits the track columns within the view distance around the camera while `gRenderer_casts_sun_shadows` is set (`ExpandColumnRangeForShadows`), instead of only the columns under the view; the original drops a column behind the camera whole, so its signs and bridges could not cast. The game's flat projected car shadows (`RenderShadows`, 0x004e74d0) are skipped while sun shadows are on (`gRenderer_casts_sun_shadows`, port-only, outside the matching build), so cars do not get two shadows. The mirror and 2D views are untouched. `C2_SHADOWS=0` restores the original look.
- **Why:** a presentation upgrade requested for the port. It changes no game state or logic, only how the frame is shaded, and the game's own car shadows still work (Shift+F8 cycles them).
- **Pinned by:** `sdl3gpu_shadow_matrix` and `sdl3gpu_shadow_sun_direction` in `brender_v1db_tests.c` (box placement, depth direction, extents, sun height), `sdl3gpu_shadow_cascade_and_reach` (far cascade, off-screen caster reach), `expand_column_range_for_shadows` in `world_fx_tests.c`, `portable_render_shadows_skipped_for_sun_shadows` in `hud_tests.c` and the `C2ParseShadowMapSize` checks in `controls_tests.c`.

### SDL3 GPU ambient occlusion

- **Where:** not game code. The port's SDL3 GPU renderer: the AO camera-depth pass in `SDL3GPUREND_FlushShadowed` (`src/port/render/sdl3gpurend/video.c`, sharing the sun shadows' recording of solid draws), the AO targets in `CreateOffscreenTargets` / `CreateShadowResources`, `C2AoRect` and the `C2_AO_*` constants in `src/port/render/commonrend/shadowmath.h`, `ambientOcclusion()` and `shadow_mode` 3 in `brender.frag.glsl`, switched in `open_sdl3gpu_screen` (`src/port/sdl3/sdl3_hwrend.c`). The original has no ambient occlusion.
- **What differs:** by default (`C2_SSAO=0` turns it off) the main 3D view's solid draws also write their linear camera depth into a half-size texture (single-sampled, so it works with MSAA), and when replayed each fragment tests 16 points in the hemisphere over its triangle's true facing (from screen derivatives; smoothed vertex normals flipped toward the camera made road triangles bury themselves in camera-following wedges) (radius 0.25 view units) against it, darkening up to 50% where they are buried: creases, wall bases, kerbs and the ground under cars, the unlit track included. A sample only counts as buried when the surface in front of it is less than four radii in front, fading out as that surface lies one to four radii from the fragment in 3D (its view position is rebuilt from the depth texture). Screen-space lineups otherwise darkened open road: a bridge's far edge at nearly the road's depth, or the player's car, whose pixels the samples of ground well beside it landed on, in bands and wedges that followed the camera. Blended and later draws (glass, water, effects, HUD) get none. Unblurred: the samples spin per pixel on interleaved gradient noise.
- **Why:** a presentation upgrade requested for the port, alongside the sun shadows. It changes no game state or logic, only how the frame is shaded.
- **Pinned by:** `sdl3gpu_ao_rect` in `brender_v1db_tests.c` (viewport to AO texture mapping) and the `C2_SSAO` default checks in `controls_tests.c`.

### SDL3 GPU eye adaptation

- **Where:** `UpdateEyeCover` / `EyeCoverFraction` and `gRenderer_eye_cover` (`src/original/game/graphics.c`, port-only, called from the main loop outside the matching build); the step in `SDL3GPUREND_Present` (`src/port/render/sdl3gpurend/video.c`), `C2EyeTargetBoost` / `C2EyeAdaptStep` and the `C2_EYE_*` constants in `src/port/render/commonrend/shadowmath.h`, `exposure_boost` in `brender.frag.glsl` (set in `modelrender.c`); switched in `open_sdl3gpu_screen` and handed over each frame in `renderer_gpu_swap_buffers` (`src/port/sdl3/sdl3_hwrend.c`). The original has no exposure control.
- **What differs:** by default (`C2_EYE_ADAPT=0` turns it off) the game casts five rays 2.5 world units up from the camera through the track (`FindFace`: one straight up, four tilted 20°) every frame; the fraction that hit a roof sets the main view's brightening, up to 1.6x in a tunnel. The eye opens up over about 1.2 s and closes again over about 0.7 s, so driving out of a tunnel glares for a moment. Open sky gives no boost, shade or not: an earlier version metered the picture's brightness, which pumped in shady streets and could not tell a tunnel with lamps from daylight. The HUD and 2D screens are never touched, and the eye starts fresh after any screen without a 3D view.
- **Why:** a presentation upgrade requested for the port. It changes no game state or logic.
- **Pinned by:** `sdl3gpu_eye_adaptation` in `brender_v1db_tests.c` (open sky untouched, proportional to cover, cap, open-slow/close-fast, no overshoot) and `eye_cover_fraction` in `world_fx_tests.c`.

### SDL3 GPU main-view grading (less ambient, more sun, more contrast)

- **Where:** not game code. `scene_grade` (set in `modelrender.c` on the main 3D view's depth-tested draws), `PORT_AMBIENT_SCALE` / `PORT_SUN_SCALE` / `PORT_LIT_MAX` in `brender.vert.glsl`, `PORT_CONTRAST` in `brender.frag.glsl` (`src/port/render/commonrend/`).
- **What differs:** the game's white sun plus each material's ambient saturate most lit faces to flat full brightness. On the main view, everything but the directional (sun) light is scaled to 0.85 and the sun to 1.35, and a sunlit face may lift its texture up to 1.2x, so faces turned from the sun read darker and sunlit ones brighter. The final colour then gets a contrast curve around mid grey (each side raised to the power 1.15, so dark walls keep their detail instead of crushing to black). Mirrors, 2D screens and the HUD are drawn as before.
- **Why:** requested for the port: the original looks flat under modern displays; the frame stays as bright overall (measured on City race 1: average 83 before, 89 after).
- **Pinned by:** seen in game (shader constants; no unit test reaches the shaders).

### Fire lighting (explosions and burning cars)

- **Where:** port-only game code plus the SDL3 GPU renderer. `UpdateFireLights` / `SelectFireLights` and `gRenderer_fire_lights` in `src/original/game/explosions.c`, called after `MungeExplosions` (0x004eaaf0) in the race loop (`mainloop.c`, outside the matching build); `fireGlow()` and `fire_glow` in `brender.frag.glsl`, set in `StoredSDL3GPURENDRenderGroup` (`modelrender.c`); switched in `open_sdl3gpu_screen` (`sdl3_hwrend.c`). The original creates no lights for fires: explosions and flames are unlit sprites.
- **What differs:** by default (`C2_FIRE_LIGHT=0` turns it off) a pool of 6 BRender point lights is moved each frame onto the visible explosions and burning-car flames nearest the camera: warm orange, explosions at full brightness for the first third of their animation, then fading, reaching 10 world units; flames flickering slightly and reaching 5. The powerup pickup burst (the explosion animation the track file stores on `gPowerup_pickup_smashable`) lights cold blue-white instead (about 9000 K), reaching 6, as a short pulse (60% at the bang, falling with the fourth power of the remaining animation, so nearly gone by its middle): `Explode` records each slot's light kind (`ExplosionLightKind`) in its spare byte `field_0xb`, pinned by `test_explosion_light_kind`. On the SDL3 GPU renderer every non-blended main-view surface, lit or unlit, takes these lights per pixel (`fireGlow()`, gain 1.5, squared falloff; kept low so a light never makes the daylit world around it look dim), after the sun shadow and AO darkening so a fire lights its own shaded corner; the vertex shader skips point and spot lights on those surfaces so they are not counted twice. Per-pixel matters because most tracks are drawn lit, and their triangles are far larger than a light's reach, so per-vertex lighting barely showed. Other renderers light lit materials through the normal BRender lighting. Unused pool lights are taken out of the world, so they never light anything. With sun shadows on, the fire light that reaches furthest past its distance from the camera (point lights reaching at least 2 units, so not brake lights) also casts shadows: the solid draws are drawn a third time, into six 90-degree perspective faces around it (the bottom half of the shadow texture, `C2FireFaceMatrix` in `commonrend/shadowmath.h`), and `fireGlow()` dims that light where a face shows something nearer to it. Casters within 0.35 units of the light are clipped, so the burning car around its own flames does not black everything out. Surfaces lit per vertex (cars) still take the fire unshadowed. Pinned by `test_sdl3gpu_fire_face_matrix`.
- **Why:** a presentation upgrade requested for the port. It changes no game state or logic: the lights live under `gNon_track_actor` and only affect shading.
- **Pinned by:** `select_fire_lights_nearest_first` in `world_fx_tests.c` (pool goes to the nearest live fires).

### Car headlights and brake lights

- **Where:** port-only game code plus the shared BRender shaders. `UpdateCarLights`, `IsCarLightMaterialName`, `CarLightSpotsFromPoints`, `CarHeadlightFrame` and `gRenderer_car_lights` in `src/original/game/explosions.c`, called after `UpdateFireLights` in the race loop (`mainloop.c`, outside the matching build); switched in `open_sdl3gpu_screen` (`sdl3_hwrend.c`). Spot lights in `brender.vert.glsl` (`spotCone`, `lightingColourSpot*`, stubs before) and `fireGlow()` in `brender.frag.glsl`; `ProcessSceneLights` (`commonrend/cache.c`) now passes the spot cone as the cosines `BrSetupLights` already supplies. The original creates no car lights.
- **What differs:** by default (`C2_CAR_LIGHTS=0` turns it off) the 3 intact cars nearest the camera get lights on their own lamp polygons. These are the faces of every part of the car whose material name holds `lit`, `light`, `tail` or `brake` (EALITR, 37backlit, SKFLITL, clights, wbhlite, BGBRAKE, Jktailt...), clustered at the very front and rear. The front lamps carry one faint warm-white spot, aimed 8 degrees down with a 14 to 28 degree cone and a reach of six car lengths. It is kept faint because every track is daylit (all share the same `GLOBAL LIGHTING` data). While the car's `brake_force` is above zero, the rear lamps carry a red point light reaching 0.8 of a car length. Several cars, the Eagle among them, have their lamps painted into the body texture. Without front lamp polygons a car gets no headlight, since some cars really have none. Without rear lamp polygons the brake light sits at the middle of the body's rear face, 45% up, since almost every car has tail lights. At most 6 lights, which leaves room in BRender's 16 with the 6 fire lights and the track's own.
- **Why:** a presentation upgrade requested for the port. It changes no game state or logic: the lights live under `gNon_track_actor` and only affect shading.
- **Pinned by:** `car_light_placement` in `world_fx_tests.c` (lamp names, front/rear clustering, cars without lamps, beam direction).

### Pedestrian blood clouds cast no fire light

- **Where:** `Explode` (0x004ead00, `explosions.c`, port body outside the matching build) and `UpdateFireLights`.
- **What differs:** `Explode` writes 1 (`C2_EXPLOSION_LIGHT_NONE`) into the spare byte `field_0xb` of an explosion slot spawned from a pedestrian blood-cloud animation (`IsBloodExplosion`), 2 for the powerup pickup burst (cold light) and 0 otherwise; the fire lighting skips slots marked 1. The byte travels with the slot into the action-replay pipe.
- **Why:** pedestrian deaths use `Explode` like real explosions, so each kill flashed like a bang.
- **Pinned by:** `blood_explosions_cast_no_light` in `world_fx_tests.c`.

### Doubled draw distance

- **Where:** the forward-view and mirror calls of `DoARenderPass` (0x004e5680) in the render-scene code of `graphics.c` (port-only branch outside the matching build), `gRenderer_draw_distance`; `SDL3GPUREND_SetDrawDistance` / `SDL3GPUREND_ShadowRange` (`src/port/render/sdl3gpurend/video.c`); `C2ParseDrawDistance` (`sdl3_android_display.h`), switched in `open_sdl3gpu_screen` (`sdl3_hwrend.c`).
- **What differs:** by default (`C2_DRAW_DISTANCE=1` is the original; up to 4) the full-width forward view and the mirror are drawn with the camera's far plane at twice the game's own (`DoARenderPass`'s yon factor, 1 in the original). Track columns (`RenderTrack`) and models reach twice as far, so buildings no longer drop out at the edge of the view. Fog keeps the game's distances: `DepthCueingShiftToDistance` reads `gCamera_yon`, which is unchanged. The near sun-shadow box is sized from the original far plane so shadows stay as sharp; the far cascade stretches to the new far plane. A narrower cockpit window and render-to-texture passes keep the original distance.
- **Why:** a presentation upgrade requested for the port; on modern GPUs the original's short distance only shows as buildings popping out of the sky. It changes no game state or logic.
- **Pinned by:** the `C2_DRAW_DISTANCE` parse checks in `controls_tests.c`; the view itself is seen in game.

### Sky curtain rebuilt for the widescreen aspect

- **Where:** `DepthEffectSky` (0x00445cb0, `depth.c`), port-only block outside the matching build.
- **What differs:** the forward sky curtain is rebuilt (`MungeSkyModel`) when the camera aspect changes, as well as on the original's field-of-view and yon changes.
- **Why:** the port's widescreen view (`C2_WIDESCREEN`, `graphics.c`) widens the camera aspect for the forward pass only. The curtain built at start-up for 4:3 then ended short of the 16:9 edges, leaving black wedges at the sides of the sky. The original never changes the aspect mid-race, so this only fires for the port's widening.
- **Pinned by:** not unit-tested (needs a camera and the sky model); seen in game at 16:9.

### Action Replay movies without QuickTime

- **Where:** `InitQuickTimeStuff` (0x004e1700), `InitMovie` (0x004e0f20), `CreateMovie` (0x004e0fe0), `GenerateOneMovieFrame` (0x004e1c70), `FreeOffQTshite` (part of 0x004e1da0) and the end of `MovieStopRecordingIfNecessary` (0x004e1a20). The recorder is `src/port/movie/recorder.c`, the file writer `sdlmovie.c` next to it. Also part of the classic build.
- **What differs:** the original records with QuickTime 3, into a temporary file that it flattens into `<stem><NNN>.MOV` at the end. The port writes the same kind of file itself: one 16-bit video track, 55 ms per frame, no sound (the original has none either). In detail:
  - Only the Animation and "raw" compressors exist. The others (video, jpeg, cinepak, ...) record with Animation. The "quality" option is only stored in the file, because Animation loses nothing.
  - There is no `QTTMP` temporary file. A recording aborted by an error leaves a playable movie of the frames so far, and the next one gets a new number.
  - A banner picture that is missing or not 320x200 is skipped, where the original quits the game.
  - A build without SDL3 (the Win32 platform) cannot record, and the record button stays disabled.
- **Why:** QuickTime for Windows no longer exists on today's machines, and never did on the other platforms.
- **Pinned by:** `tests/port/movie_tests.c`.

Candidates to document when they are decided:

- Original game bugs that are fixed rather than reproduced: record the original bug and the fixed behaviour.
