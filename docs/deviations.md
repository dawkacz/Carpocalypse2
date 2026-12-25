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
  the F12 collision overlay, in `DoARenderPass` (0x004e5680) and around `DoCollisions` (0x004ba6b0), starting in a
  race, around `DoOpeningAnimation` (0x0043f330), `DoMainScreen` (0x00494540) and `FillInRaceInfo` (0x0048d0e0), and
  runs that repeat, around `CreateStainlessClasses` (0x0044ca40) and BRender's order of faces (0x00520840).
- [Fire and car lights](../src/mods/lights/MOD.md): around `MungeExplosions` (0x004eaaf0) and in `Explode`
  (0x004ead00).
- [Eye adaptation](../src/mods/eye_adaptation/MOD.md): around `MungeExplosions` (0x004eaaf0).
- [Widescreen](../src/mods/widescreen/MOD.md): around `DoARenderPass` (0x004e5680), `RenderTintedPolys` (0x004d8290) and
  `DepthEffectSky` (0x00445cb0).
- [Draw distance](../src/mods/draw_distance/MOD.md): around `DoARenderPass` (0x004e5680).
- [Sun shadows](../src/mods/sun_shadows/MOD.md): around `RenderShadows` (0x004e74d0) and in `RenderTrack` (0x0040d7c0).
- [Smooth fonts](../src/mods/smooth_fonts/MOD.md): around `CreatePolyMaterial` (0x00464cf0) and `CreatePolyFont`
  (0x004643f0).

## Entries

### SDL3 GPU texture mipmaps, anisotropic filtering and MSAA

- **Where:** not game code. The port's SDL3 GPU renderer: `uploadRGBA` / `uploadLevels` in `src/port/render/sdl3gpurend/sbuffer.c`, the mip builder in `src/port/render/commonrend/mipgen.h`, `CreateSamplers` / `ChooseSampleCount` / `SetPassColourTarget` in `src/port/render/sdl3gpurend/video.c`, switched in `open_sdl3gpu_screen` (`src/port/sdl3/sdl3_hwrend.c`). The original's hardware path is the 3Dfx/Direct3D driver of `CARMA2_HW.EXE`, which samples one texture level with no anti-aliasing.
- **What differs:** by default static textures get a full mip chain built on the CPU (colour-key texels stay discardable and never darken their neighbours), the linear sampler uses 8x anisotropic filtering, and the 3D/2D target uses 4x MSAA (stepped down to what the GPU supports). Distant textures stop shimmering and polygon edges are smoothed. `C2_MIPMAPS=0`, `C2_ANISOTROPY=0` and `C2_MSAA=0` each restore the original look; all three together give the original single-level, bilinear, aliased output.
- **Why:** a presentation upgrade for modern displays and resolutions. It changes no game state or logic, only how textures and edges are sampled.
- **Pinned by:** `sdl3gpu_mipgen_colour_key` in `brender_v1db_tests.c` (colour key never bleeds, mostly-key blocks stay discardable), and the `C2ParseAnisotropy` / `C2ParseMSAA` / `C2_MIPMAPS` default checks in `controls_tests.c`.

### Polygon-font quads cut to the letter

- **Where:** around `CreateFontCharacterModel` (part of `CreatePolyFont`, 0x004643f0, `src/original/game/font.c`), in `src/port/fonts/glyph_quads.c`.
- **What differs:** the original draws every letter as a quad the size of its whole texture cell. The port's quad is only as wide as the letter's own pixels, leaves out an empty last row, and maps just that part of the cell, so the visible texels are the same.
- **Why:** with MSAA (see above), pixels on the quad's right and bottom edges sample slightly past it. Past a full cell lies the next letter in the page, which showed as thin stray lines beside and below HUD text.
- **Pinned by:** `quad_fits_the_letter` in `tests/port/fonts_tests.c`.

### Files in any mix of upper and lower case

- **Where:** around `IsValidFile` (0x00486c00) and `GetLastModificationTime` (0x00486be0) (`src/original/game/world.c`) and `PFfopen` (0x004b4780, `src/original/game/packfile.c`), in `src/port/files/any_case.c`. On Linux and Android the linker also puts the port's `fopen()` and `open()` in place of the C library's (`src/port/sdl3/sdl3_casefix.c`).
- **What differs:** a file that is not there under the name that the game asks for is looked for in any mix of upper and lower case, folders included. The exact name comes first. Android leaves the search out unless `CARPOCALYPSE2_CASEFIX=1` is set, because reading folders is slow there. Windows needs none of this.
- **Why:** the original leaves it to Windows, where the letter case of a name does not matter.
- **Pinned by:** `any_letter_case`, `no_such_file` and `the_right_name_comes_first` in `tests/port/files_tests.c`.

### Material files that name a picture with its extension

- **Where:** in `FopRead_PIXELMAP_REF` (0x005239f0, `src/original/brender/core/v1db/v1dbfile.c`), in `src/port/files/map_names.c`.
- **What differs:** when a binary material file asks for the picture `ROAD1.PIX` and none is loaded under that name, the material gets the one that is loaded as `ROAD1`. The original looks for the name as it is and leaves the material without a picture.
- **Why:** the note that came with the change says that data packs name pictures that way. No file of the synthesised test data does, and it has not been checked with the retail game's.
- **Pinned by:** `map_names_with_an_extension` in `tests/port/files_tests.c`.

### Packs in the folder that they are named after

- **Where:** around `OpenPackFile` (0x004b45b0, `src/original/game/packfile.c`), in `src/port/files/pack_in_folder.c`.
- **What differs:** a pack that is not next to its folder (`DATA.TWT`) is also looked for inside (`DATA/DATA.TWT`).
- **Why:** some copies of the game have it there. The original does not find it.
- **Pinned by:** `pack_in_its_folder` in `tests/port/files_tests.c`.

### Encoded text files

- **Where:** around `GetALineWithNoPossibleService` (0x00490f30, `src/original/game/loading1.c`), in `src/port/files/encoded_text.c`.
- **What differs:** lines that `EncodeFile` (0x00490840) has written, `@` and the encoded text, are decoded. The original passes over them like over comments, although it asks for encoded files as long as `DATA/ACTORS/PROG.ACT` is missing.
- **Why:** the function that did this was still in the first Carmageddon, and is gone from the retail game. The game's own data is plain text, with that file.
- **Pinned by:** `encoded_text_is_read` and `plain_lines_in_encoded_text` in `tests/port/files_tests.c`.

### The game's log

- **Where:** `OpenDiagnostics` (0x0044c580) and `dr_dprintf` (0x0044c590, `src/original/game/errors.c`), in `src/port/files/diagnostics.c`.
- **What differs:** the game writes `DIAGNOST.TXT` into the folder it runs in. In the original both functions are empty.
- **Why:** it is the first thing to look at when something goes wrong. The calls were left in the retail game, only the writing was not.
- **Pinned by:** `log_of_the_game` in `tests/port/files_tests.c`.

### A sky without a material

- **Where:** around `InitDepthEffects` (0x00445620, `src/original/game/depth.c`), in `src/port/files/sky_material.c`.
- **What differs:** data without `HORIZON.MAT` gets one, a material without lighting. The original ends with an error.
- **Why:** the data that we generate did not have it until December 2026, and a phone keeps its data when the app is updated.
- **Pinned by:** `init_depth_effects` in `tests/world_fx_tests.c`.

### Where the game's data is

- **Where:** `GetRegisterSourceLocation` (0x004910d0, `src/original/game/loading1.c`), in `src/port/files/source_location.c`.
- **What differs:** the data is always in the folder `DATA`. The original reads the drive and folder of the CD from the registry, where its installer put them.
- **Why:** the port has no installer and needs no CD. It also leaves the registry alone on Windows, where the original game can be installed on the same computer.
- **Pinned by:** `source_location` in `tests/port/winapi_tests.c`.

### Giving back memory that is not there

- **Where:** around `DRStdlibFree` (0x0044c990, `src/original/game/drmem.c`), in `src/port/winapi/memory.c`.
- **What differs:** nothing happens. The original ends the game with "NULL POINTER BEING FREED".
- **Why:** it was a help for the original's programmers. The original game does not get there, and neither does ours in a race with the synthesised test data. Where our C is not exact yet it could, and then a player should not lose the race over it.
- **Pinned by:** `free_of_nothing` in `tests/port/winapi_tests.c`.

### Windows calls on other systems

- **Where:** what the original code calls of Windows itself, outside of `win32/`: memory in `drmem.c`, the registry and ini files in `loading1.c` and BRender's `hostcfg.c`, DLLs in BRender's `himage.c` and in `audio.c`. `src/original/include/c2_windows.h` declares it, and `src/port/winapi/winapi.c` has it for systems that are not Windows.
- **What differs:** memory comes from the C library. There is no registry, no ini file and no DLL, so BRender uses its built-in settings and drivers, and QuickTime is not found.
- **Why:** those systems have none of it. The original code stays as it is and goes on as it does on a Windows computer without these things.
- **Pinned by:** the other tests in `tests/port/winapi_tests.c`. On Windows they run against Windows itself.

### Joysticks without DirectInput

- **Where:** the table of joysticks (`gDirectInputJoystickDevices`, `gDirectInputJoystickInfos`), `GetCurrentJoystickName` (0x004599d0) and the rule of `SelectNextDInputJoystick` (0x00459a70), and what reads the current joystick (`PDReadJoysticks`, `PDGetJoy1X`, `PDGetJoy1Y`, `PDSetKeysFromJoystick`, `PDEnableJoysticks`), all of `src/original/win32/win32_dinput.c`, in `src/port/sdl3/joysticks.c`.
- **What differs:**
  - SDL3's gamepads fill the table; other joysticks and wheels are left out. It changes while the game runs: those after an unplugged gamepad move up. When the current one goes, the next one takes over. The original lists the joysticks once.
  - Joysticks are on when `JOYSTICK.TXT` says nothing about the gamepad.
  - The stick steers only once the player has moved it or pressed a button. Until then the keyboard steers as it does without a joystick.
  - A stick at rest is at 0x8000 of 0 to 0xffff, exactly the middle for the game.
  - Turning joysticks on keeps the current one. The original goes back to the first, so its key for the next joystick would never get past the second.
  - Both triggers count as buttons, down from half way.
  - In names, a comma, a slash, an underscore and what is not ASCII become spaces: `JOYSTICK.TXT` could not be read back with them.
- **Why:** SDL3 reads gamepads on every system, and they come and go. A gamepad that is only plugged in should not change how the keyboard feels.
- **Pinned by:** all of `tests/port/joysticks_tests.c`.

### No force feedback

- **Where:** the game asks for effects in `PlayExclusiveFFBEffect` (0x0045c6b0, `src/original/game/joystick.c`), `FUN_0045c5d0` and `FUN_0045c760` (`src/original/game/controls.c`), and for forces on the wheel in `car.c`. What answers is `src/port/sdl3/force_feedback.c` instead of `src/original/win32/win32_dinput.c`.
- **What differs:** no joystick has force feedback, so the game starts no effect.
- **Why:** nobody has written it for SDL3. The original code runs as it does with a joystick that has none.
- **Pinned by:** `no_force_feedback` in `tests/port/directx_tests.c`.

### Sounds without DirectSound

- **Where:** `S3PlaySample` (0x00569865, `src/original/s3/src/sample.c`), in `src/port/sdl3/sdl3_audio.c`.
- **What differs:** each channel plays a sound in an SDL3 audio stream of its own. In the original a sound has one DirectSound buffer, so a second channel that plays it starts the first one over.
- **Why:** DirectSound exists only on Windows.
- **Pinned by:** `play_sound` in `tests/port/directx_tests.c`.

### What BRender tells the hardware renderers

- **Where:** around `BrDbSceneRenderBegin` (0x00521c10, `src/original/brender/core/v1db/render.c`) and `renderFaces` (0x00525fc0, `modrend.c` there), in `src/port/render/scene/scene.c`.
- **What differs:** the port's OpenGL and SDL3 GPU renderers also hear when a scene starts and which material the actor has whose stored model is drawn. The software renderer is told nothing new. All of our renderers take the colours of a texture from a palette for the hardware that it brings along, as the 3Dfx driver did, before those of the screen (`Scene_TexturePalette`): the films need it.
- **Why:** both come from BRender 1.4, whose core told a renderer these things. The one of 1998 does not.
- **Pinned by:** `a_scene_starts`, `other_renderers`, `one_flush_ends_a_scene`, `default_state_of_a_model` and `palette_of_a_texture` in `tests/port/scene_tests.c`.

### SDL3 GPU ambient occlusion

- **Where:** not game code. The port's SDL3 GPU renderer: the AO camera-depth pass in `SDL3GPUREND_FlushShadowed` (`src/port/render/sdl3gpurend/video.c`, sharing the sun shadows' recording of solid draws), the AO targets in `CreateOffscreenTargets` / `CreateShadowResources`, `C2AoRect` and the `C2_AO_*` constants in `src/port/render/commonrend/shadowmath.h`, `ambientOcclusion()` and `shadow_mode` 3 in `brender.frag.glsl`, switched in `open_sdl3gpu_screen` (`src/port/sdl3/sdl3_hwrend.c`). The original has no ambient occlusion.
- **What differs:** by default (`C2_SSAO=0` turns it off) the main 3D view's solid draws also write their linear camera depth into a half-size texture (single-sampled, so it works with MSAA), and when replayed each fragment tests 16 points in the hemisphere over its triangle's true facing (from screen derivatives; smoothed vertex normals flipped toward the camera made road triangles bury themselves in camera-following wedges) (radius 0.25 view units) against it, darkening up to 50% where they are buried: creases, wall bases, kerbs and the ground under cars, the unlit track included. A sample only counts as buried when the surface in front of it is less than four radii in front, fading out as that surface lies one to four radii from the fragment in 3D (its view position is rebuilt from the depth texture). Screen-space lineups otherwise darkened open road: a bridge's far edge at nearly the road's depth, or the player's car, whose pixels the samples of ground well beside it landed on, in bands and wedges that followed the camera. A sample also has to lie deeper than its own surface can reach within one texel of that texture (`C2AoMargin`), which grows with distance and at low angles: without it, distant hillsides and lawns were striped. Blended and later draws (glass, water, effects, HUD) get none. Unblurred: the samples spin per pixel on interleaved gradient noise.
- **Why:** a presentation upgrade requested for the port, alongside the sun shadows. It changes no game state or logic, only how the frame is shaded.
- **Pinned by:** `sdl3gpu_ao_rect` (viewport to AO texture mapping) and `sdl3gpu_ao_margin` (a slope does not occlude itself) in `brender_v1db_tests.c` and the `C2_SSAO` default checks in `controls_tests.c`.

### SDL3 GPU main-view grading (less ambient, more sun, more contrast)

- **Where:** not game code. `scene_grade` (set in `modelrender.c` on the main 3D view's depth-tested draws), `PORT_AMBIENT_SCALE` / `PORT_SUN_SCALE` / `PORT_LIT_MAX` in `brender.vert.glsl`, `PORT_CONTRAST` in `brender.frag.glsl` (`src/port/render/commonrend/`).
- **What differs:** the game's white sun plus each material's ambient saturate most lit faces to flat full brightness. On the main view, everything but the directional (sun) light is scaled to 0.85 and the sun to 1.35, and a sunlit face may lift its texture up to 1.2x, so faces turned from the sun read darker and sunlit ones brighter. The final colour then gets a contrast curve around mid grey (each side raised to the power 1.15, so dark walls keep their detail instead of crushing to black). Mirrors, 2D screens and the HUD are drawn as before.
- **Why:** requested for the port: the original looks flat under modern displays; the frame stays as bright overall (measured on City race 1: average 83 before, 89 after).
- **Pinned by:** seen in game (shader constants; no unit test reaches the shaders).

### Action Replay movies without QuickTime

- **Where:** `InitQuickTimeStuff` (0x004e1700), `InitMovie` (0x004e0f20), `CreateMovie` (0x004e0fe0), `GenerateOneMovieFrame` (0x004e1c70), `FreeOffQTshite` (part of 0x004e1da0) and the end of `MovieStopRecordingIfNecessary` (0x004e1a20). The recorder is `src/port/movie/recorder.c`, the file writer `sdlmovie.c` next to it. Also part of the classic build.
- **What differs:** the original records with QuickTime 3, into a temporary file that it flattens into `<stem><NNN>.MOV` at the end. The port writes the same kind of file itself: one 16-bit video track, 55 ms per frame, no sound (the original has none either). In detail:
  - Only the Animation and "raw" compressors exist. The others (video, jpeg, cinepak, ...) record with Animation. The "quality" option is only stored in the file, because Animation loses nothing.
  - There is no `QTTMP` temporary file. A recording aborted by an error leaves a playable movie of the frames so far, and the next one gets a new number.
  - A banner picture that is missing or not 320x200 is skipped, where the original quits the game.
  - A build without SDL3 (the Win32 platform) cannot record, and the record button stays disabled.
- **Why:** QuickTime for Windows no longer exists on today's machines, and never did on the other platforms.
- **Pinned by:** `tests/port/movie_tests.c`.

### Films without RAD's DLL

- **Where:** the functions of `smackw32.dll` that `PlaySmackerFile` (0x0043e770, `src/original/game/cutscene.c`) calls, in `src/port/movie/smackw32.c`, on libsmacker (`external/libsmacker`) and SDL. Also part of the classic build. `PlaySmackerFile` itself is the original's.
- **What differs:** nothing that one should see or hear: the game draws the pictures and keeps the time as in 1998, and the sound plays by itself, now through SDL. The DLL can do more than the game asks for, such as scaling and drawing into a window, and that is left out. So is the game's own second way to play a film, which it takes when the screen does not have 16 bits per pixel. Ours always has.
- **Why:** the DLL is closed, for 32-bit Windows, and draws and plays through DirectX.
- **Pinned by:** `tests/port/films_tests.c`, and `film_on_the_screen` in `tests/port/software_tests.c`.

### Bugs of the original that are fixed

All of these are behind `CARPOCALYPSE2_FIX_BUGS`, which is on in every build but the exact one. `tests/original_only_list.txt`
names each spot (kind `fix`). Nearly all are one line that keeps the game from reading or writing outside of its memory,
where the original got away with it because of what lay next to it. Players see no difference. These are more than one line, or have a test of their own:

| Where | What the original does | What ours does | Pinned by |
|---|---|---|---|
| `gTinted_poly_material_tokens` and the two lists after it (0x0065e840, `tintedpoly.c`) | the lists have no end, so BRender reads each on into the next, and then into other data. The opacity in the last one counts | the three are one struct, in the same order, with an end | `tints_share_the_last_opacity` in `tests/hud_tests.c` |
| `ProcessShadow` (0x004e7650, `graphics.c`) | leaves the smoothing groups and flags of the shadow's faces as the stack has them, and BRender reads them | sets them to 0 | `faces_of_a_shadow` in `tests/port/software_tests.c` |
| `CalcForce` (0x00418850, `car.c`) | for a car in the air it makes `acc_force` from a vector that it has not set | the vector starts with 0 | `no_road_force_in_the_air` in `tests/car_tests.c` |
| `AllocateShapePolyhedron` and the other functions that take memory for crash shapes (`physics.c`) | the size and the place of the planes are for pointers of 32 bits; with an odd number of points the planes start in the middle of 8 bytes | sizes for this machine, planes at a multiple of 8 | `polyhedron_blocks_have_room`, `hull_of_eight_points_has_room` in `tests/physics_tests.c` |
