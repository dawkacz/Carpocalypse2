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

These change no original function, only the pictures of our renderers for graphics cards:

- [Texture filtering](../src/mods/texture_filtering/MOD.md): mipmaps, anisotropic filtering, multisampling.
- [Ambient occlusion](../src/mods/ambient_occlusion/MOD.md)
- [Grading](../src/mods/grading/MOD.md): less ambient light, more sun, more contrast.

## Entries

### Android race controls

- **Where** � `PDSetKeysFromJoystick` (0x0045b360), `CheckToggles` and `MungeKeyboardPowerup`, through `src/android/touch.c`.
- **What differs** � The [touch overlay](../packaging/android/README.md#race-controls) can press gas and USE with one finger. Sideways swipes on gas and taps on the inventory arrows send distinct presses of the player's mapped keys for slots 63 and 64.
- **Why** � The other thumb steers. Separating the selection presses by a released poll cycle lets the original toggle handler see rapid taps. The round USE button still works without gas.
- **Pinned by** � `tests/android/touch_tests.c` covers independent fingers, two quick selections through `CheckToggles`, the two pedal highlights, and release on cancellation and replay.

### Nintendo 3DS screens and controls

- **Where** — `RenderAFrame` (0x004e4e40), `FrontEndProcessMenus` (0x0046d8e0) and `PDSetKeysFromJoystick`, through
  `src/port/sdl3/second_screen_hud.c` and `src/n3ds`.
- **What differs** — [The 3DS port](../packaging/3ds/README.md) draws through citro3d, moves race information
  to the touch screen and maps hardware buttons to the player's configured actions. Mirroring keeps the original
  race display. Menus use both screens and a touch acts as the mouse.
- **Why** — The 400 by 240 upper screen has little space for the original HUD. The lower screen can display a
  larger map and accept input without obscuring the road.
- **Pinned by** — `tests/n3ds/panel_tests.c`, `tests/port/pica_pixels_tests.c`, `tests/port/display_tests.c` and
  `tests/android/startup_tests.c`. The console checks in the build instructions cover the physical displays.

### Starting a race on slower hardware

- **Where** — `MungeTrackModel` in `LoadTrack` (0x0050646e) and `ApplyPhysicsToCars` (0x00416340), in `src/port/speed`.
- **What differs** — The port finds nearby vertices and shared edges with hash tables. It treats a first frame
  timestamp preceding the start of the race as zero.
- **Why** — Comparing every face with every other face delays track loading. When the first camera update takes
  long enough, unsigned subtraction puts the physics clock far ahead of the race and the cars cannot move.
- **Pinned by** — `track_edges` compares the flags with the original on both sides of the distance threshold.
  `first_tick` checks the clock after a delayed start and a normal frame. Both are in `tests/port/speed_tests.c`.

### Polygon-font quads cut to the letter

- **Where:** around `CreateFontCharacterModel` (part of `CreatePolyFont`, 0x004643f0, `src/original/game/font.c`), in `src/port/fonts/glyph_quads.c`.
- **What differs:** the original draws every letter as a quad the size of its whole texture cell. The port's quad is only as wide as the letter's own pixels, leaves out an empty last row, and maps just that part of the cell, so the visible texels are the same.
- **Why:** on a window larger than 640 x 480 and with multisampling ([texture filtering](../src/mods/texture_filtering/MOD.md)), pixels on the quad's right and bottom edges sample slightly past it. Past a full cell lies the next letter in the page, which showed as thin stray lines beside and below HUD text.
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

### Where network messages begin

- **Where:** around `NetGetToPlayerContentsSize` (0x004a5140), `NetSendMessageToPlayer` (0x0049ef20) and `NetGuaranteedSendMessageToPlayer` (0x004a5e20) (`src/original/game/network.c`), in `src/port/network/aligned_messages.c`.
- **What differs:** the messages in a packet begin at multiples of 4. The original begins them at any even address. When one ends in between, it now says that it is two bytes longer.
- **Why:** the game reads and writes whole numbers and floats in these messages. An x86 processor takes them from any address. The 32-bit processors of phones end the program at a float that is not at a multiple of 4, which happened after every text on the screen and every loose object that was sent. Whoever receives a packet goes by the length of each message, so nothing else changes. A phone still needs the others in the game to have this version too, as it reads what they send.
- **Pinned by:** `tests/port/network_tests.c`.

### Where the parts of a replay begin

- **Where:** `ARDoSingleVariedSession`, `EndPipingSession2` (0x00402660), `ARScanBuffer` (0x00402e10) and the other functions that write or read the replay's memory; `C2_PIPE_ALIGNMENT` in `src/original/game/piping.h`.
- **What differs:** the parts of a replay begin at multiples of 8. The original puts them behind each other at any even address.
- **Why:** the same as for network messages: the 32-bit processors of phones end the program at a float that is not at a multiple of 4. On 64-bit systems the parts also hold longer pointers. This memory never leaves the game, and a replay holds a little less.
- **Pinned by:** `pipe_sessions_aligned` in `tests/replay_tests.c`.

### Points for the second to the sixth place

- **Where:** `gScores_for_places` (0x00659c18, `src/original/game/network.c`), read by `DeclareWinner` (0x0049a760) and `CalcPlayerScores` (0x0049abf0).
- **What differs:** in a network game only the winner gets points (20). The original also has five numbers for the other places in front of that one. Our sources did not have them, and the port added whatever variable the compiler had put there.
- **Why:** nobody has read the five numbers from the original yet, so they are 0. This prints all six, from the sixth place to the winner; put them into `network.c` and delete this entry:

  ```sh
  python3 - CARMA2_HW.EXE 0x00659c18 6 <<'EOF'
  import struct, sys
  exe, address, count = open(sys.argv[1], 'rb').read(), int(sys.argv[2], 16), int(sys.argv[3])
  pe, = struct.unpack_from('<I', exe, 0x3c)
  sections, optional = struct.unpack_from('<H', exe, pe + 6)[0], struct.unpack_from('<H', exe, pe + 20)[0]
  address -= struct.unpack_from('<I', exe, pe + 52)[0]
  for i in range(sections):
      size, start, raw_size, raw = struct.unpack_from('<4I', exe, pe + 24 + optional + 40 * i + 8)
      if start <= address < start + raw_size:
          print(struct.unpack_from('<%di' % count, exe, raw + address - start))
  EOF
  ```
- **Pinned by:** `points_for_a_place` in `tests/net_tests.c` pins that the points come from this table.

### Bugs of the original that are fixed

All of these are behind `CARPOCALYPSE2_FIX_BUGS`, or `BRENDER_FIX_BUGS` in BRender's code, which are on in every build but the
exact one. `tests/original_only_list.txt` names each spot (kind `fix`). Nearly all are one line that keeps the game from reading
or writing outside of its memory, where the original got away with it because of what lay next to it. Players see no difference,
except in the last three of this list. These are more than one line, have a test of their own, or do more than guard memory:

| Where | What the original does | What ours does | Pinned by |
|---|---|---|---|
| `gTinted_poly_material_tokens` and the two lists after it (0x0065e840, `tintedpoly.c`) | the lists have no end, so BRender reads each on into the next, and then into other data. The opacity in the last one counts | the three are one struct, in the same order, with an end | `tints_share_the_last_opacity` in `tests/hud_tests.c` |
| `ProcessShadow` (0x004e7650, `graphics.c`) | leaves the smoothing groups and flags of the shadow's faces as the stack has them, and BRender reads them | sets them to 0 | `faces_of_a_shadow` in `tests/port/software_tests.c` |
| `AllocateShapePolyhedron` and the other functions that take memory for crash shapes (`physics.c`) | the size and the place of the planes are for pointers of 32 bits; with an odd number of points the planes start in the middle of 8 bytes | sizes for this machine, planes at a multiple of 8 | `polyhedron_blocks_have_room`, `hull_of_eight_points_has_room` in `tests/physics_tests.c` |
| `CalcForce` (0x00418850, `car.c`) | for a car in the air it makes `acc_force` from a vector that it has not set | the vector starts with 0 | `no_road_force_in_the_air` in `tests/car_tests.c` |
| `CalcForce` (0x00418850, `car.c`) | when a wheel's ray misses the box or ball of a movable thing, it takes the distance that it has not set for a hit | a miss is a miss | `car_straddles_a_box` in `tests/car_tests.c` |
| `TopUpRandomRoute` (0x004a93c0, `opponent.c`) | a route without any section goes on from section 0 of the track, wherever the car is; more than 8 sections at a crossing overwrite its own variables | such a route stays empty; only 8 count | `portable_top_up_random_route` in `tests/ai_tests.c` |
| `MungeSoundGenerators` (0x00456ea0, `sound.c`) | writes past the list of sounds near the camera when more than 20 are | stops at 20 | `sounds_of_places` in `tests/s3_tests.c` |
| `AcceleratePed` in `MungePedestrians` (0x004d3740, `pedestrn.c`) | a pedestrian who would slow down below zero within one frame, which takes a frame of a third of a second, gets a speed of four thousand million | the pedestrian stops | none |
| `DropActor` (0x005076a0, `world.c`), a part of the original's editors | ends the name of the model's file at the length of the actor's | at its own length | none |
| `BrRemHead` (0x005299c0), `BrRemTail` (0x005299e0, `brlists.c`) | leave the neighbour of what they take out pointing at it | the list stays whole | `fw_and_std_leaves` in `tests/brender_v1db_tests.c` |
| `BrAssociativeArraySetEntry` (0x00531540), `BrAssociativeArrayRemoveEntry` (0x00531750, `assocarr.c`) | give memory back to the wrong function when the list grows, and close the gap of a removed entry with memory from outside the list | the right function, the next entry | `string_after_a_removed_one` and `fw_and_std_leaves` |
| `BrDevFindMany` (0x00528930, `devlist.c`) | never uses the last place of the list it is given, and calls that a failure | uses it | none |
| `ResSizeTotal` (0x00527ad0, `resource.c`) | adds the size of memory to a pointer instead of the sum, so `BrResSizeTotal` is always 0 | the sum | `fw_and_std_leaves` |
| `BrStdioFailure` (0x0053fa40, `brstddiag.c`) | shuts BRender down before it says what is wrong, which can fail itself | only says it, and ends the program | none |
| `BrTokenValueCompare` (0x0052ee40, `tokenval.c`) | compares a list with itself, so that all lists are the same | compares the two lists | `tokens_are_compared` in `tests/brender_v1db_tests.c` |
| `AddFunkotronics` (0x00474ac0, `world.c`), for mirrors | takes the place of the mirror from its first triangle only, one side of its picture from another direction, and part of its matrix from memory that it has not set | all triangles, the same direction, 0 | `mirrors_reflect` in `tests/world_fx_tests.c` |
| `MungePedestrians` (0x004d3740) and others, `PutOutNapalmedPed` in `pedestrn.c` | when a burning pedestrian goes out, it always puts out the second flame, because it forgets which one it was before it looks | puts out its own flame | `the_right_flame_goes_out` in `tests/pedestrn_tests.c` |
| `DrawMapBlip` (0x00496270, `graphics.c`) | the frame round the player's car on the map changes between a colour and one that it has not set | changes between the car's colour and the opposite one | `frame_round_the_car_on_the_map` in `tests/hud_tests.c` |
