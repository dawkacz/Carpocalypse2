# Source layout plan: original, port, mods, Android

**Status:** all steps are done (December 2026). What remains is ongoing work, not reorganization: making the C bodies match
([Scoring the C that players run](#scoring-the-c-that-players-run)). Numbers in the text were measured on `main` at `6df0f44`,
before step 1, unless it says otherwise.

## Goal

1. The reimplemented 1998 game lives in its own directory, with none of our code in its files.
2. Portability code, our mods and the Android app each live in their own directory.
3. The exact build (Visual C++ 5, scored by reccmp) still builds, and scores the same.
4. Anyone can play the game without our mods, and CI proves the mods do not change how it plays.

## Where the code stands

**The exact build broke on 6 December and compiles again with the two fixes below.** `reccmp-report` failed
on every push to `main` in between, so the last good report is from 5 December. Both causes were in code we
added:

| Where | Problem for Visual C++ 5 | Now caught before the exact build by |
|---|---|---|
| `src/original/brender/drivers/softrend/zsrmacro.h` | plain `inline` | the `matching_inline_tests` test |
| `src/original/game/explosions.c` | declaration after a statement | a compile error in the gcc and clang builds |

With both fixed, all 347 build steps pass under Visual C++ 5 (run on Linux through Wine) and the EXE links.
The 22 December report is the baseline: 4,085 functions at 100%, the same ones as on 5 December.

Port code in a shared header can change an original function nobody touched. The first new report had
`DoACompleteRenderPass` at 96.6%, with two registers swapped, only because `graphics.h` had gained port-only
declarations. They are now hidden from the exact build, and the function is back at 100%.

**"Exact" means per function, not a byte-identical EXE.** The baseline report has 4,085 functions at
100%, out of 4,864 compared and 5,162 in the game. Functions are also linked in a different order from the
original. This plan keeps that result; it does not improve it.

**About a third of the functions had two bodies in one file until step 3.** In `src/original/game`, 278,000 of the
443,000 lines in `.c` files were x86 assembly copied from the EXE, for functions whose C does not match yet:

```c
void C2_NAKED C2_HOOK_FASTCALL ResetOilSpills(void) {
#ifndef CARPOCALYPSE2_MATCHING
    /* the C reimplementation: what players run */
#else
    __asm { /* the original: what reccmp scores */ }
#endif
}
```

So `#ifndef CARPOCALYPSE2_MATCHING` marked two different things: the C reimplementation of 1,493
functions, and our mods. That is why the two were hard to tell apart.

It also hides a fidelity gap. For those 1,493 functions reccmp scores the assembly, not the C that players
run. In `game/`, `naked_status.py` finds a C-vs-assembly bench for 246 of 1,011 of them.

**Our code was linked into the exact EXE.** The car and fire lights compiled in the matching build, and so did
`testdrive.c` and `collision_debug.c`, until step 4 moved them to `src/mods/`.

## The idea

**Give each original function one address and several possible bodies, each in its own directory. The build
profile picks one.**

| Body | Directory | Used by |
|---|---|---|
| C reimplementation | `src/original/` | every build, unless something below replaces it |
| Original assembly | `src/original/asm/` | exact build only, until the C matches |
| Port or mod version | `src/port/`, `src/mods/` | classic and enhanced builds |

### Assembly: included in place

Each assembly body moves to its own file. The C file keeps only a switch:

```c
#ifdef C2_USE_ASM
#include "asm/game/oil/004a7530_GetOilFrictionFactors.c"
#else
// FUNCTION: CARMA2_C 0x004a7530
void C2_HOOK_FASTCALL GetOilFrictionFactors(tCar_spec* pCar, /* ... */) {
    /* the C reimplementation */
}
#endif
```

This one is real: it is the function moved in step 1. `C2_USE_ASM` is set by the matching build.

The assembly has to stay in the same translation unit. In a separate one, Visual C++ 5 would see the C body
and could inline it into callers that match today.

The assembly file keeps `// FUNCTION: CARMA2_HW`. The C body has `// FUNCTION: CARMA2_C`, which reccmp ignores:
`scripts/score_c.py` scores it.

### Mods: wrap, replace, or seam

In order of preference:

1. **Wrap.** The mod defines the function and calls the original from it.
2. **Replace.** The mod defines the function and does not call the original. For small functions only.
3. **Seam.** A named, empty call inside an original function, for changes that must happen in the middle.
   It compiles to nothing in the exact and classic builds.

Wrapping needs one marker on the original definition:

```c
/* src/original/game/explosions.c */
void C2_HOOK_FASTCALL C2_FN(MungeExplosions)(void) { ... }

/* src/mods/attach.c */
void C2_HOOK_FASTCALL MungeExplosions(void) {
    MungeExplosions__original();
    UpdateFireLights();
    UpdateCarLights();
    UpdateEyeCover();
}

/* src/overrides.h: the complete list of what we changed */
#define C2_FN_MungeExplosions C2_BY_MODS(MungeExplosions)
void C2_HOOK_FASTCALL C2_BY_MODS(MungeExplosions)(void);
```

The second line in `overrides.h` lets the compiler check the original and the mod against the same declaration.

A seam also has its entry there. This is the collision overlay's:

```c
/* src/original/game/graphics.c, in DoARenderPass */
    C2_SEAM(RenderPassScene);

/* src/overrides.h */
#define C2_SEAM_RenderPassScene C2_IN_MODS(CollisionDebug_Draw())
void C2_HOOK_FASTCALL CollisionDebug_Draw(void);
```

`tests/overrides_tests.py` checks that the table, the markers, the seams and the mods agree.

In the exact build `C2_FN(name)` is just `name`. In the enhanced build it renames the original, so every
caller reaches the mod, including callers in the same file. Linker tricks (`--wrap`, weak symbols) miss
those callers or do not work on all of Windows, macOS and Android. If the mod is missing, the link fails.
What the port has to replace uses the same marker with `C2_BY_PORT`, which is on in classic as well: the movie
recorder in `port/movie/`, the letters' quads in `port/fonts/`, file names in any letter case in `port/files/`
and what BRender has to tell the hardware renderers in `port/render/scene/` today, fixes in `port/fixes/` later.

A function has one wrapper. When several mods need the same one (lights and eye adaptation both follow
`MungeExplosions`), the wrapper lives in `src/mods/attach.c` and calls each mod in a fixed order.

A mod asks the SDL3 GPU renderer for something through `tGpu_options` (`src/port/render/sdl3gpurend/gpu_options.h`),
which the port offers at the seams `GpuRendererOpens` and `GpuFrameShown`. All zero is the original look.

What the mods do inside that renderer works the same way. The renderer has seams where a scene begins and ends, where a
draw is made, and so on. They lead to `src/mods/gpu_effects.c`, which calls the mods' own parts (`gpu_*.c`) in a fixed
order. Those files are compiled into the renderer's library, because they use its private headers. The renderer's two
main shaders have the same split: between `##ifdef MODS` and `##endif` they take in `gpu_effects.vert.glsl` and
`gpu_effects.frag.glsl`, which put the mods' `*.glsl` files together. The classic build has shaders without them.

## Directory layout

All of this exists, but for `tests/original/` and `port/fixes/`. The suites of the game's code are directly in `tests/`,
because some mix the layers. The fixes are single lines inside original functions, so they stay there (step 6).

```
src/
  original/            the 1998 game, nothing of ours
    game/                from carma2/common
    s3/                  from carma2/s3
    brender/             from brender/core, include, softrend, d3d, ddi, dll
    win32/               from carma2/platform/win32
    include/             from carma2/include and carma2/hooks, plus platform.h
    asm/                 one file per function, plus matching_globals.c
    msvc500/             from src/msvc500
  port/                same game, on today's machines
    sdl3/                from carma2/platform/sdl3
    render/              from brender/drivers/commonrend, sdl3gpurend, glrend
      scene/               what BRender has to tell those about a scene
    files/               file names in any mix of upper and lower case, pictures named with their extension, where the data is
    fonts/               text on large and multisampled screens
    movie/               the .MOV writer and the recorder that replaces QuickTime, the player of the game's films
    winapi/              the few functions of Windows that the original code calls itself, for other systems
    fixes/               crash and leak fixes for original bugs
  mods/                changes we chose to make, one directory each
    widescreen/  draw_distance/  sun_shadows/  ambient_occlusion/
    lights/  eye_adaptation/  texture_filtering/  grading/  smooth_fonts/
    devtools/            testdrive, collision_debug, race_start
    attach.c             wrappers shared by several mods
    gpu_effects.c        the mods' part of the SDL3 GPU renderer, with gpu_effects.*.glsl for its shaders
  android/             touch controls, first-run data, the window
  overrides.h          the one table that joins the layers
tests/
  original/  port/  mods/  android/
```

**Rule:** a layer may use layers above it in this list, never below. `original/` calls the platform only
through `platform.h`, as the 1998 code did. Where that code called Windows itself, it still does, through
`c2_windows.h`: Windows' own header there, and the names that `port/winapi/` has on other systems. `c2_dinput.h` does
the same for the few names of the joystick code in `win32/` that the game uses itself.

## Builds

| Profile | Contains | For |
|---|---|---|
| `exact` | original + assembly, Visual C++ 5 | reccmp score |
| `exact-c` | original C only, Visual C++ 5 | scoring the C that players run |
| `classic` | original + port | the original game without our mods, on any platform |
| `enhanced` | classic + mods | default desktop release |
| `android` | enhanced + android | APK |

`exact`, `exact-c`, `classic` and `enhanced` are CMake presets. The option behind the last two is `CARPOCALYPSE2_MODS`, and
`exact-c` is `exact` with `CARPOCALYPSE2_ORIGINAL_ASM=OFF`.
`CARPOCALYPSE2_DEVTOOLS` adds the tools in `mods/devtools/` to classic, without the other mods. `enhanced` also has one
master switch that turns every mod off at runtime: `C2_CLASSIC=1` (`src/mods/mods.h`). It draws the same pictures as the
classic build, pixel by pixel. A mod's own variable still wins, so `C2_CLASSIC=1 C2_FIRE_LIGHT=1` runs just that one mod.
Android has no such switch: a phone has no environment variables, and a setting in the app was not wanted.

## Where today's changes go

These are the changes to original functions found so far.

| Change | Function touched today | How it attaches |
|---|---|---|
| Widescreen, draw distance (done) | `DoACompleteRenderPass` 0x004e54f0 | wrap `DoARenderPass` |
| Widescreen tints (done) | `RenderTintedPolys` 0x004d8290 | wrap |
| Widescreen sky (done) | `DepthEffectSky` 0x00445cb0 | wrap |
| Sun shadows: hide the flat ones (done) | `RenderShadows` 0x004e74d0 | wrap |
| Sun shadows: off-screen casters (done) | `RenderTrack` 0x0040d7c0 | seam |
| Fire and car lights (done) | `MainGameLoop` 0x00492980 | wrap `MungeExplosions` |
| No light from blood clouds (done) | `Explode` 0x004ead00 | seam |
| Eye adaptation (done) | `MainGameLoop` 0x00492980 | wrap `MungeExplosions` |
| Smooth fonts: material (done) | `CreatePolyMaterial` 0x00464cf0 | wrap |
| Smooth fonts: clear texels (done) | `CreatePolyFont` 0x004643f0 | wrap |
| Letters' quads, in the port: MSAA needs them in classic too (done) | `CreatePolyFont` 0x004643f0 | wrap `CreateFontCharacterModel` |
| Test drive (done) | `PollCarControls` 0x00443e80 | wrap |
| Texture filtering, ambient occlusion, grading (done) | none: only our renderers | seams in `port/render/` and `port/sdl3/` |
| Collision debug: start of a physics step (done) | `DoCollisions` 0x004ba6b0 | wrap |
| Collision debug: drawing (done) | `DoARenderPass` 0x004e5680 | seam |
| Starting in a race: skip the films and the first menu (done) | `DoProgram` 0x00503c50 | wrap `DoOpeningAnimation`, `DoMainScreen` |
| Starting in a race: which file (done) | `FillInRaceInfo` 0x0048d0e0 | wrap |
| Runs that repeat: clock, seeds, order of faces (done) | `CreateStainlessClasses` 0x0044ca40, `FacesCompare` 0x00520840 and others | wraps and seams |

**Bug fixes** (`CARPOCALYPSE2_FIX_BUGS`) split by effect. Crash and leak fixes go to `port/fixes/`, so
classic has them. A fix the player could notice is a mod.

**64-bit-safe C stays in `original/`** when it gives the same result on x86, for example `offsetof` in place
of a raw offset. If the result differs, as with 8-byte replay-pipe alignment, it is a setting in a port
header.

**Android** had 16 `#if` blocks across `main.c`, `sdl3_hwrend.c`, `sdl3.c`, `sdl3_touch.c` and
`sdl3_casefix.c`. They became a small table and three functions in `port/sdl3/host.h` (done). A computer's answers are
in `port/sdl3/host_desktop.c`, Android's in `android/host.c`, and CMake builds one of the two. Our code in `port/` has
no `#if` for Android left. The display settings that were in `sdl3_android_display.h` are in
`port/sdl3/display_settings.h`, and those for multisampling and anisotropy in `mods/texture_filtering/`. The touch controls are part of every SDL3 build, because `C2_TOUCH_CONTROLS=1` turns
them on on a computer too. The packaging scripts stay in `packaging/`, next to those of the other platforms.

## Steps

Each step is its own pull request and must pass its check before the next starts.

| # | Step | Check |
|---|---|---|
| 0 | Fix the exact build (done). Run it on pull requests (done: "Exact build (Visual C++ 5)" in `reccmp-report.yaml`) and make that check required (repository settings). | new reccmp report as the baseline |
| 1 | Try the assembly switch on one function (done: `GetOilFrictionFactors`). | its reccmp score is unchanged |
| 2 | Move directories (done). Inside C files, only `#include` paths and paths in comments change. Update CMake, `reccmp-project.yml`, scripts, skills. | same scores, tests pass |
| 3 | Extract the assembly with a script (done: `scripts/extract_asm.py`). | same scores, identical port object files |
| 4 | Add `C2_FN`, `overrides.h` and the profiles (done). Move out devtools (done: test drive, collision debug, starting in a race), the movie writer (done) and the mods in the table above (done: lights, eye adaptation, widescreen, draw distance, sun shadows, smooth fonts), with their tests, one pull request each. | same scores, classic has no mod symbols |
| 5 (done) | Move Android code to `android/`, with its tests. | APK builds, sideload checklist passes |
| 6 (done) | Check that nothing new gets in (`tests/original_only_tests.py`). Move out what was ours and still in the original's files. | same scores; the list gets shorter |
| 7 (done) | Split mods out of the GPU renderer and shaders: shadows of the sun and of fires, ambient occlusion, eye adaptation, grading, texture filtering. | the pictures are the same as before pixel by pixel; those of classic and of `C2_CLASSIC=1` too |
| 8 (done) | Turn on `exact-c` (`scripts/score_c.py`) and the fidelity test (`compare_runs.py`). | see below |

**What step 6 left.** `tests/original_only_list.txt` has every spot, by function. In December 2026 the list started with 150 spots
with port code, 90 bug fixes and 79 that depend on the platform. 20, 73 and 26 are left, and they stay:

| Group | Examples | Why it stays |
|---|---|---|
| Pointers of 64 bits (`port`) | conversions in `tokenval.c`, alignment in `piping.c` | the same game on another machine |
| Macros (`port`) | `c2_fn.h`, `c2_hooks.h` | they are how the port and the mods get in |
| Bug fixes (`fix`) | mostly one line in the middle of a function | only crashes; one that a player could notice would be a mod |
| Compilers and systems (`platform`) | `strcasecmp` for `_stricmp` | the same thing by another name |
| Functions without an address (`helper`) | `GetFourFloats` | nearly all are pieces that the original compiler put into their callers |

Things to know when taking something out:

- Try the game without it first. The HUD texts were drawn a second time because they were plain pixels once. They had long
  become letter shapes in the same scene as the panels, so the second time only did harm: darker edges, and the race's
  texts over a replay.
- Look at the original assembly too, when there is some. A line marked as ours that gave BRender the depth buffer of a
  race turned out to be in the original (`BrZbsSceneRenderBegin`): the C had left it out.
- Compile the C of a function that still has assembly, and compare. `FUN_0045c5d0` only had the wrong variable, and
  `S3PlaySample` was right but for the names of two of its own, which decide where Visual C++ 5 puts them on the stack.
- Where the C has the original's lines for the exact build and others for the rest, ask why. In `DoProgram` and
  `DoMainScreen` there was no reason: the port had left out the opening films, the menu's music, the saved volumes and
  the last saved game, and films could not play at all, because the player took libsmacker's 0, "no error", for a
  failure. `InitDepthEffects` had a home-made body that left out `GenerateSmokeShades`: all smoke and dust was black.
- Look for the cause behind a workaround. Three functions of `loading.c` had been rewritten because `strtok` lost its
  place in a line. The culprit was our own file opener, which used `strtok` too.
- A declaration that goes from a header can change the code of other functions, because Visual C++ 5 depends on the names
  it has seen, and on the folder that it compiles in. So compare the whole exact build, and let the scoring run
  (`reccmp-report.yaml`) have the last word. Taking two false declarations out of `displays.h` cost
  `DoACompleteRenderPass` its exact match, until two functions that the header lacked took their place.

**What step 3 moved.** 1,448 functions of `game/`, `s3/`, `brender/` and `win32/`, each to
`src/original/asm/<source without .c>/<address>_<name>.c`. Two groups stay in their C files:

- 23 functions listed in `KEEP` in `scripts/extract_asm.py`. Visual C++ 5 numbers all symbols of a source file
  in one sequence, and an included file that defines a function takes a number. The compiler breaks ties between
  registers by those numbers, so each moved function can change the code of a later one that has nothing to do
  with it. Five original functions change: `HasThisSuffix`, `GetAdditionalFileName` and `OpLineClip` (100% today),
  `RenderRecordedSmokeCircles` (96.9%) and `BrMatrix4Mul34` (93.8%). Keeping enough assembly in front of them
  avoids that. It also changes 15 functions of our own that the original does not have, which does not matter.
- 50 functions with a different shape, 40 of them DOS and CPU access in `brender/core/host`: step 6.

Expect the same effect in later steps: removing or adding declarations above a function in the exact build can
change its code. Compare the reccmp report after every step.

`git blame` skips the extraction commit with `git config blame.ignoreRevsFile .git-blame-ignore-revs`; GitHub does
so by itself. A branch from before step 3 conflicts where it touches a moved function. Instead of resolving that
by hand, undo the extraction on `main`'s side, merge, and run the script again:

```sh
git checkout -b merge-help origin/main
python3 scripts/extract_asm.py --join src/original && git commit -qam "Join the assembly"
git merge <your branch>
python3 scripts/extract_asm.py src/original && git add -A src/original && git commit -qm "Extract the assembly"
```

A branch from before step 2 merges normally into the moved directories: git carries its changes over. It puts new
files into the new directory too, but stops and asks you to confirm. Merges from Link4Electronics/Carpocalypse2, if
you still take them, need the commands above.

Tools that read the assembly (`asm_extract.py`, `naked_status.py`, and through them `tests/regen_asm_*.sh`) see both
bodies in place, through `joined_source()` in `scripts/extract_asm.py`. Step 4 rewrites the boundary rules in
`AGENTS.md`, which name today's directories.

Step 7 came late because it separated our code from our code. It does not affect how pure `original/` is. Until then the
classic build still had multisampling, anisotropy, mipmaps, ambient occlusion and grading; now it looks like the original.

## Keeping it separated

Two tests in ctest, and so in CI, fail when `src/original/`:

- includes a header from `port/`, `mods/` or `android/`;
- uses SDL, tests for Android or calls `getenv`;
- has an `#if` for port code, a bug fix or a platform that is not in `tests/original_only_list.txt`;
- defines a function with no original address that is not in that list (1,155 are: pieces that the original compiler
  inlined, functions nobody has found in the original yet, and ours. They need sorting);
- has a `C2_FN` or seam that is missing from `overrides.h`.

The first four are `tests/original_only_tests.py`, the last is `tests/overrides_tests.py`. The list also fails the test
when it names something that is gone, so it always says how much is left.

Each mod directory has a `MOD.md` with today's `docs/deviations.md` fields: where, what differs, why, and
the test that pins it. `docs/deviations.md` is then generated from those files.

## Protecting how the game plays

1. **Score the real C.** `exact-c` gives the C bodies a score of their own, see below. A low score can mean an
   inaccurate port or a hidden mod.
2. **Compare classic with enhanced.** Run the test-drive manoeuvres (launch, circle, crash, ram, bumps) in
   both and compare telemetry frame by frame. They must be identical unless a mod says it changes gameplay.
   Done: `scripts/testdata/tools/compare_runs.py`, also in CI on Linux. The game read the real clock and seeded its
   random numbers with it and with addresses, so `C2_FRAME_TIME` gives it a fixed frame time and seed
   ([`src/mods/devtools/MOD.md`](../src/mods/devtools/MOD.md), "Runs that repeat"). Classic has the test drive with
   `-DCARPOCALYPSE2_DEVTOOLS=ON`.
3. **Two rules for mods.** Do not call the game's random functions, because one extra call changes
   everything after it. Do not store data in original structs. One known exception: `Explode` tags a spare
   byte so that replays keep the light type.

## Scoring the C that players run

1,366 functions have two bodies: reccmp scores the assembly, players run the C. `scripts/score_c.py` compares the two, from the
object files of `exact` and `exact-c`. It scores as reccmp does, and needs neither the original EXE nor reccmp:

```sh
cmake --preset exact && cmake --build --preset exact
cmake --preset exact-c && cmake --build --preset exact-c
python3 scripts/score_c.py build-exact build-exact-c                      # summary, lowest scores
python3 scripts/score_c.py build-exact build-exact-c --show ApplySound    # the differences in one function
```

CI does this in the job of the exact build. Pull requests show in its summary which scores they change against
`reccmp-report/c-bodies.json`, which every push to `main` updates.

The first run had 1,442 functions and found 87 whose C gives the original's code. 76 of these dropped their assembly, so
reccmp now scores their C. The other 11 are the original's code only as long as all the C around them is compiled: next to the
assembly of a function, the compiler can no longer put that function into its callers, or puts others into them that the
original did not. So after dropping an assembly body, compare the reccmp scores of the whole file.

A score says how alike the code is, not whether it does the same. Of the low ones, most call a function that the original
compiler put into the caller, or use the registers in another order. Reading the constants, calls and variables that only
one body has is what finds mistakes. The first pass, over all functions, found twelve:

| Function | What was wrong in the C |
|---|---|
| `ApplySound` 0x004c9370 | in replays, every sound with a place in the world came from the left speaker only |
| `PangToCamera` 0x004121b0 | the replay's camera for incidents looked past them |
| `PipeNonCarObject` 0x004207a0 | recorded moving objects in a session of its own, inside an open one |
| `MakeCharacterPhysicsSetup` 0x004087b0 | pedestrians were 40 times as hard to turn |
| `GetObjectNetworkStuff` 0x0049c0d0 | sent the first number of an orientation in place of the third |
| `ActuallySmashCarPart` 0x004ed2b0 | broken glass was scaled instead of mirrored |
| `StartFlic` 0x00461ad0 | read packed animations with `fread` |
| `ControlOurCar` 0x00414cb0 | the key that rights the car looked at the wrong axle |
| `DisposeSoundSources` 0x00455de0 | stopped the driver's sounds instead of the engines |
| `PowerupCancel` 0x004dff30 | dropped the mutant tail without its sound |
| `DoDroneFunkyGroovyThings` 0x00451e70 | front wheels of drones: 1/69 for 1/70 |
| `SmoothificatePowerupMaterial` 0x004f6a20 | 0.999 for 0.9999 |

Not read line by line: `IncidentCam`, and the large functions with a score below 0.5. In these a mistake that uses the same
constants and calls as the original, such as a wrong sign, can still hide.

## What has been tested

A prototype split was run on a copy of the tree, outside the repository.

| Check | Result |
|---|---|
| Assembly bodies moved by script | 1,452 of 1,494; source files shrink from 549,960 to 213,142 lines |
| Preprocessed text before and after, exact and port views | 534 of 534 identical |
| Port object files before and after (gcc) | 253 of 258 identical; 5 not compiled (missing headers in the test setup) |
| Checker catches a deliberately changed instruction | yes |
| reccmp's parser on the split tree | same 4,802 `CARMA2_HW` addresses, no duplicates |
| `C2_FN` with gcc and clang, `-O0` and `-O2` | same-file callers reach the mod; exact and classic objects identical |

Step 1 added these, with Visual C++ 5 under Wine:

| Check | Result |
|---|---|
| One function moved: machine code before and after | 5,876 of 5,876 functions identical |
| One function moved: port object file (gcc) | identical |
| reccmp's marker lookup, run without the original EXE | all 4,611 line-matched markers find the same function |
| Same lookup without `src/original` in `reccmp-project.yml` | the moved function is not found, so the entry is needed |
| Editing an assembly file | recompiles the C file that includes it |
| All of `game/` and `s3/` moved, on a copy | builds; 16 functions change, see step 3 |

Step 2 moved 840 files:

| Check | Result |
|---|---|
| Exact build: machine code before and after | 5,874 of 5,874 functions identical, all at the same address |
| Exact build: what else changed in the EXE | one string, the path of `loading2.c` (`__FILE__`) |
| Port (gcc): object files | all 456 have identical code; only source paths and the build time differ |
| Compiler flags, both builds | identical for all 823 files; the game no longer sees the port's headers |
| reccmp's marker lookup | all 4,611 line-matched markers find the same function |
