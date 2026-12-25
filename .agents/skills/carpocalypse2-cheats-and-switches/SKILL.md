---
name: carpocalypse2-cheats-and-switches
description: >-
  Carmageddon II / Carpocalypse2 in-race edit mode, cheat hashes, and port
  debug switches. Use whenever the user mentions debug mode, cheats, edit
  mode, flying, lapmylovepump, developer keys, F4 F5 F6 F8 F10 F11, command-line
  flags, or environment variables for this game, or wants those codes to
  actually work. Also use when touching gKev_keys, CheckKevKeys, KevKeyService,
  F4Key, SetFlag, or gI_am_cheating.
---

# Carpocalypse2 Cheats, Edit Mode and Switches

This is about the game's own cheat codes, edit mode, launch flags and environment variables. For debugging the port itself, see `carpocalypse2-runtime-debugging` (crashes, hangs), `carpocalypse2-gameplay-diagnostics` (wrong behaviour) and `carpocalypse2-port-verification` (C vs original asm).

The retail game has a developer edit mode. The SDL port still has the code, and typing the codes does nothing until two bugs below are fixed. Launch flags and environment variables already work. Lead with that split when someone asks whether they can use a debug mode.

## How a typed code is accepted

During a race, `ServiceGameInRace` in `src/original/game/main.c` calls `CheckKevKeys`. That reads `KevKeyService` in `src/original/game/input.c`.

The player must wait a full second with no keys, type the code with less than a second between keypresses, then wait another second. The game hashes physical keys, so capitals and the on-screen keyboard do not matter. Type the code as one word, with no spaces. `lap my love pump` is the phrase; the keys are `lapmylovepump`.

`CheckKevKeys` (`src/original/game/controls.c`) accepts a row of `gKev_keys` only when both hashes match. Hash a candidate with [hash_cheat.py](./scripts/hash_cheat.py). The full table, including the real second hash for every row, is in [cheat-table.md](./references/cheat-table.md).

## Edit mode

`lapmylovepump` is the single-player edit mode. It is the second `gKev_keys` row: first hash `0x398da28c`, real second hash `0x44339dd4`, action `SetFlag`, argument `0x564e78b9`. `SetFlag` stores that argument in `gI_am_cheating` and immediately calls `F4Key`, which is what prints `Edit mode: Cheat`. Typing it again clears the flag and prints `Cheating Off`.

`F4` cycles the only two live modes, Cheat then Options. The other names in `gEdit_mode_names` (Accessories, Pedestrians, Crush Test, and the rest) are Carmageddon 1 leftovers. `gEdit_funcs` has two slots.

Cheat mode keys, once the flag is set and `DoEditModeKey` runs:

| Keys | Effect |
| --- | --- |
| F5 | Instant repair. Ctrl+F5 maxes armour, power, and offense |
| F6 | Cycle invulnerability |
| F7 | Next or previous pedestrian camera |
| F8 | Freeze or thaw the timer. Shift+F8 toggles shadows |
| F10 | Add a lap. Shift+F10 adds a checkpoint |
| F11 | Add 5000 credits. Shift+F11 removes 5000 |
| 0–9 | Grant a powerup. Shift, Ctrl, and Alt select a higher index |

`iwishicouldflyrightuptothesky` is flight, not edit mode. It is `SetFlag2`: real pair `0x7dc510f3` / `0x65c61537`. The HUD says `We have lift off!!`. Ctrl+keypad 1 toggles it off (`Back down to Earth`). Single player only.

`smartbastard` (`0x309e4f55` / `0xecc7daaf`) finishes the race. `ezpzkballxxewazon` is the steel-ball cheat; that spelling is a recovered string that hashes to the retail pair, not a confirmed original phrase. It still triggers because the game compares hashes.

The first table row, argument `0xa11ee75d`, is edit mode that also works in a net game. Its recovered string is `sblqhpsyngswyrzzynbdcpppjnwvzyedtvj` (pair `0xa11ee75d` / `0xf805eddd`). Same caveat: recovered spelling, real hash.

On the main menu, `CheckForCheatingGits` (called from `interface-main.c`) is a different path and its pair is already correct: `0x616fb8e4` / `0x7c6100a8`, recovered string `mwucuzysfuyhtqwxepvu`. It sets `gProgram_state.game_completed` and plays a sound. Leave that function alone when fixing the race table.

## Why the SDL port ignores the codes

Both of these have to be fixed before `lapmylovepump` behaves like retail. The SDL build does not define `CARPOCALYPSE2_MATCHING`, so the C versions run.

1. **Second hash is a copy of the first.** Every `gKev_keys` row stores the same dword in `code` and `code2`. `lapmylovepump` produces `398da28c:44339dd4`, and the table looks for `398da28c:398da28c`. Same bug on flight, finish-race, and every powerup row. When fixing, keep `code`, the function pointer, and `num`. Replace only `code2` from [cheat-table.md](./references/cheat-table.md). Confirm the row's first hash still matches before writing. Do not invent strings; hash them.

2. **`F4Key`'s C condition is inverted.** The matching assembly opens the editor when `gI_am_cheating == 0xa11ee75d`, or when it is `0x564e78b9` and `gNet_mode == eNet_mode_none`. The C says the opposite of the net-mode half, so after `lapmylovepump` sets `0x564e78b9`, F4 clears the mode instead of showing `Edit mode: Cheat`. `DoEditModeKey` already has the assembly condition. Make the C branch match it:

```c
if (gI_am_cheating == 0xa11ee75d || (gI_am_cheating == 0x564e78b9 && gNet_mode == eNet_mode_none)) {
```

Fixing only the table lets Options-mode number keys run, and leaves the player stuck out of Cheat mode because F4 never cycles. Fixing only F4 still does nothing, because the typed code never matches.

## Switches that work today

`src/port/sdl3/main.c` accepts these and exits on anything else. The Win32 `WinMain` also accepts `-D3D` and `-SCALEMOUSE` and ignores unknown arguments.

| Argument | Effect |
| --- | --- |
| `-NOCUTSCENE`, `-NOCUTSCENES` | Skip cutscenes |
| `-ZOMBIE`, `-BLOOD`, `-ALIEN` | Alternate pedestrian folders |
| `-AFE` | Alternate spark colors |

| Variable | Effect |
| --- | --- |
| `C2_RENDERER` | `sdl3gpu` (default), `gl` / `opengl`, or `software` |
| `C2_TEST_FPS` | Cap frame rate |
| `C2_GL_SCALE` | OpenGL render scale |
| `C2_RENDER_SCALE` | SDL3 GPU 3D render-target scale, `0.25`–`1`; never below 480 lines. Wins over `C2_RENDER_HEIGHT` |
| `C2_RENDER_HEIGHT` | SDL3 GPU 3D render-target height in lines, aspect kept (`600` = 800x600 widened). Unset: native on desktop, at most 600 lines on Android |
| `C2_WIDESCREEN` | Race view fills wider-than-4:3 windows (Hor+); default on, `0` = original 4:3 pillarbox. HUD/menus stay 4:3 |
| `C2_RESOLUTION` | Starting window size `WxH` (default `640x480`); the window is resizable and Alt+Enter toggles fullscreen |
| `C2_FULLSCREEN=1` | Start in borderless desktop fullscreen |
| `C2_ANISOTROPY` | Anisotropic texture filtering (SDL3 GPU and OpenGL), `2`–`16`; default `8`. Sharper road/walls at grazing angles. `0` = original bilinear |
| `C2_MIPMAPS` | SDL3 GPU texture mipmaps, built so the black colour key never bleeds: distant road, signs and walls stop shimmering. Default on; `0` = original single level |
| `C2_MSAA` | SDL3 GPU multisample anti-aliasing, `2`/`4`/`8`; default `4`. Smooth polygon edges, stepped down to what the GPU supports. `0` = original aliased edges |
| `C2_SHADOWS` | SDL3 GPU sun shadows cast by everything onto everything in the race view: default on (2048 map); a size `512`–`8192` changes the map, `0` = original look (only the game's own car shadows) |
| `C2_SHADOW_RANGE` | Half-width of the `C2_SHADOWS` box around the camera, in view units; default a quarter of the far plane. Bigger covers more track, blurrier |
| `C2_CLASSIC=1` | Turns off every mod in `src/mods` that is on by default, for the look of the original: widescreen, draw distance, sun shadows, ambient occlusion, fire and car lights, eye adaptation, texture filtering (`C2_MIPMAPS`, `C2_ANISOTROPY`, `C2_MSAA`), grading and smooth fonts. A mod's own variable still wins |
| `C2_FIRE_LIGHT` | Explosions and burning cars light their surroundings (warm point lights; SDL3 GPU lights every surface with them per pixel): default on, `0` = original look |
| `C2_CAR_LIGHTS` | Faint headlights and red brake lights (while braking) on the lamp polygons of the 3 cars nearest the camera; cars with painted-on lamps get brake lights only: default on, `0` = original look |
| `C2_SSAO` | SDL3 GPU screen-space ambient occlusion in the race view (creases, wall bases, contact shadows under cars): default on, `0` = original look |
| `C2_GRADING` | Less ambient light, more sun and more contrast in the race view (SDL3 GPU): default on, `0` = original look |
| `C2_EYE_ADAPT` | Eye adaptation: under a roof (tunnels, covered areas, found by rays cast up from the camera) the view brightens over about a second and glares briefly on the way out; open sky stays as drawn, shade or not (SDL3 GPU): default on, `0` = original look |
| `C2_DRAW_DISTANCE` | Forward view and mirror reach this many times the game's draw distance (fog unchanged, SDL3 GPU): default `2`, `1` = original, max `4` |
| `C2_SMOOTH_FONTS` | Filtered letters in menus and on the race screen: default on, `0` = original blocky look |
| `C2_BOOT_SPLASH=0` | Skip the loading screen shown while the game boots |
| `C2_TOUCH_CONTROLS` | On-screen touch pads, `1` on / `0` off (default on only on Android) |
| `C2_TOUCH_EDGE=0` | Keep the touch pads inside the 4:3 HUD rect instead of the screen edges |
| `C2_GL_NOLIGHT=1` | Disable dynamic lighting |
| `C2_NO_FOG=1` | Disable fog |
| `C2_GL_SKIPUNTEX=1` | Skip untextured draws |
| `C2_OBJLOG` | Log hits on windows and panels, their damage levels and the glass they make to `DIAGNOST.TXT` (`src/mods/devtools/object_log.h`); not in the `classic` build |
| `CARPOCALYPSE2_FOPEN_DEBUG` | Log file opens |
| `CARPOCALYPSE2_NO_DIALOG` | Skip the fatal-error message box |
| `C2_RACE` | Start with a race on this track instead of the main menu, e.g. `Newsumo.TXT`; races chosen in the menu afterwards load it too. Not in the `classic` build |
| `C2_TRACE` | Categories for `c2_trace.h` lines, only while they are compiled in (see `carpocalypse2-gameplay-diagnostics`) |
| `C2_PHYS_TRACE=1` | `c2_physics_tests.exe` only: print every body every tick |

`g_wireframe_mode` is read by the OpenGL renderer and nothing sets it. SDL GPU validation (`BRT_SDL3GPU_DEBUG_MODE`) is hardcoded off. Austerity mode is real, and `PDDoWeLeadAnAustereExistance` always returns 0, so it never turns on. There is no command-line debug or cheat flag.
