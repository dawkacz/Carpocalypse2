# Source layout plan: original, port, mods, Android

**Status:** steps 0 to 2 are done: the directories exist, but our code is not yet out of the original files.
Numbers were measured on `main` at `6df0f44`.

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

**About a third of the functions have two bodies in one file.** In `src/original/game`, 278,000 of the
443,000 lines in `.c` files are x86 assembly copied from the EXE, for functions whose C does not match yet:

```c
void C2_NAKED C2_HOOK_FASTCALL ResetOilSpills(void) {
#ifndef CARPOCALYPSE2_MATCHING
    /* the C reimplementation: what players run */
#else
    __asm { /* the original: what reccmp scores */ }
#endif
}
```

So `#ifndef CARPOCALYPSE2_MATCHING` marks two different things today: the C reimplementation of 1,493
functions, and our mods. That is why the two are hard to tell apart.

It also hides a fidelity gap. For those 1,493 functions reccmp scores the assembly, not the C that players
run. In `game/`, `naked_status.py` finds a C-vs-assembly bench for 246 of 1,011 of them.

**Our code is linked into the exact EXE.** `testdrive.c`, `collision_debug.c` and the car and fire lights
all compile in the matching build.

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

The assembly file keeps `// FUNCTION: CARMA2_HW`. The C body gets a second reccmp target, `CARMA2_C`, so it
can be scored on its own.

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

/* src/mods/lights/lights.c */
void C2_HOOK_FASTCALL MungeExplosions(void) {
    MungeExplosions__original();
    UpdateFireLights();
    UpdateCarLights();
}

/* src/overrides.h: the complete list of what we changed */
#define C2_FN_MungeExplosions C2_BY_MODS(MungeExplosions)
```

In the exact build `C2_FN(name)` is just `name`. In the enhanced build it renames the original, so every
caller reaches the mod, including callers in the same file. Linker tricks (`--wrap`, weak symbols) miss
those callers or do not work on all of Windows, macOS and Android. If the mod is missing, the link fails.
Fixes in `port/fixes/` use the same marker with `C2_BY_PORT`, which is on in classic as well.

A function has one wrapper. When several mods need the same one (lights and eye adaptation both follow
`MungeExplosions`), the wrapper lives in `src/mods/attach.c` and calls each mod in a fixed order.

## Directory layout

This is the goal. After step 2, `original/`, `port/sdl3/` and `port/render/` exist, and `tests/` is still flat
because its suites mix the layers. The other directories come with the steps that fill them.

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
    movie/               sdlmovie.c and the recorder half of video.c
    fixes/               crash and leak fixes for original bugs
  mods/                changes we chose to make, one directory each
    widescreen/  draw_distance/  sun_shadows/  ambient_occlusion/
    lights/  eye_adaptation/  texture_filtering/  grading/  smooth_fonts/
    devtools/            testdrive, collision_debug, test-track entry points
    attach.c             wrappers shared by several mods
  android/             touch controls, first-run data, display setup, packaging
  overrides.h          the one table that joins the layers
tests/
  original/  port/  mods/  android/
```

**Rule:** a layer may use layers above it in this list, never below. `original/` calls the platform only
through `platform.h`, as the 1998 code did.

## Builds

| Profile | Contains | For |
|---|---|---|
| `exact` | original + assembly, Visual C++ 5 | reccmp score |
| `exact-c` | original C only, Visual C++ 5 | scoring the C that players run |
| `classic` | original + port | the original game without our mods, on any platform |
| `enhanced` | classic + mods | default desktop release |
| `android` | enhanced + android | APK |

Each is a CMake preset. `enhanced` and `android` also get one master switch that turns every mod off at
runtime: `C2_CLASSIC=1` on desktop, a setting on Android.

## Where today's changes go

These are the changes to original functions found so far.

| Change | Function touched today | How it attaches |
|---|---|---|
| Widescreen, draw distance | `DoACompleteRenderPass` 0x004e54f0 | wrap `DoARenderPass` |
| Widescreen tints | `RenderTintedPolys` 0x004d8290 | replace |
| Widescreen sky | `DepthEffectSky` 0x00445cb0 | wrap |
| Sun shadows: hide the flat ones | `RenderShadows` 0x004e74d0 | wrap |
| Sun shadows: off-screen casters | `RenderTrack` 0x0040d7c0 | seam |
| Fire and car lights, eye adaptation | `MainGameLoop` 0x00492980 | wrap `MungeExplosions` |
| No light from blood clouds | `Explode` 0x004ead00 | seam |
| Smooth fonts: material | `CreatePolyMaterial` 0x00464cf0 | wrap |
| Smooth fonts: glyph size | `CreatePolyFont` 0x004643f0 | seam |
| Test drive | `PollCarControls` 0x00443e80 | wrap |
| Collision debug: start of frame | `DoCollisions` 0x004ba6b0 | wrap |
| Collision debug: drawing | `DoARenderPass` 0x004e5680 | seam |

**Bug fixes** (`CARPOCALYPSE2_FIX_BUGS`) split by effect. Crash and leak fixes go to `port/fixes/`, so
classic has them. A fix the player could notice is a mod.

**64-bit-safe C stays in `original/`** when it gives the same result on x86, for example `offsetof` in place
of a raw offset. If the result differs, as with 8-byte replay-pipe alignment, it is a setting in a port
header.

**Android** has 16 `#if` blocks across `main.c`, `sdl3_hwrend.c`, `sdl3.c`, `sdl3_touch.c` and
`sdl3_casefix.c`. They become a small table of host callbacks (prepare data, window flags, frame cap, wait
for surface) that `android/` fills in. `sdl3_android_display.h` also holds desktop settings such as MSAA and
draw distance; those move to `port/` or to their mod.

## Steps

Each step is its own pull request and must pass its check before the next starts.

| # | Step | Check |
|---|---|---|
| 0 | Fix the exact build (done). Run it on pull requests (done: "Exact build (Visual C++ 5)" in `reccmp-report.yaml`) and make that check required (repository settings). | new reccmp report as the baseline |
| 1 | Try the assembly switch on one function (done: `GetOilFrictionFactors`). | its reccmp score is unchanged |
| 2 | Move directories (done). Inside C files, only `#include` paths and paths in comments change. Update CMake, `reccmp-project.yml`, scripts, skills. | same scores, tests pass |
| 3 | Extract the assembly with a script. | same scores, identical port object files |
| 4 | Add `C2_FN`, `overrides.h` and the profiles. Move out devtools, the movie writer and the mods in the table above, with their tests. | same scores, classic has no mod symbols |
| 5 | Move Android code to `android/`, with its tests. | APK builds, sideload checklist passes |
| 6 | Review the remaining mixed spots by hand: 287 in 88 files. | same scores; the lint below passes |
| 7 | Split mods out of the GPU renderer and shaders. | screenshots match with every mod off |
| 8 | Turn on `exact-c` and the fidelity test. | see below |

**Step 3 has a known problem to solve.** Moving all 1,063 functions of `game/` and `s3/` at once builds with
Visual C++ 5, and reccmp still finds every function, but 16 others compile differently although their text is
the same. Thirteen have no original address. Two would lose their 100% score: `HasThisSuffix` and
`GetAdditionalFileName`. A third, `RenderRecordedSmokeCircles`, is at 96.9% today. The compiler breaks ties
between registers differently when the file around a function changes. Move the assembly one source file at a
time, compare the machine code after each, and handle `world2.c`, `world3.c` and `spark.c` separately.

Step 3 conflicts with every open branch, so merge pull requests first. It can be re-run on a branch instead of
resolving conflicts by hand. List its commit in `.git-blame-ignore-revs`; step 2 does not need that, because
`git blame` follows moved files. A branch from before step 2 merges normally: git carries its changes over to
the moved files. It puts new files into the new directory too, but stops and asks you to confirm. Merges from
Link4Electronics/Carpocalypse2, if you still take them, would need the same script run on their side first.

Step 3 also has to update the tools that read `__asm` blocks from the C files: `asm_extract.py`,
`naked_status.py`, `clang32_benches.sh` and the `regen_asm_*.sh` scripts. Until then `naked_status.py` does not
count the function moved in step 1. Step 4 rewrites the boundary rules
in `AGENTS.md`, which name today's directories.

Step 7 comes late because it is separating our code from our code. It does not affect how pure
`original/` is.

## Keeping it separated

A lint script in CI fails the build when `src/original/`:

- includes a header from `port/`, `mods/` or `android/`;
- mentions SDL, Android or `getenv`;
- uses an `#if` outside a short allowed list;
- defines a function with no original address, unless it is marked as a helper inlined by the original
  (735 functions in `game/` and `s3/` have no address today and need sorting);
- has a `C2_FN` or seam that is missing from `overrides.h`.

Each mod directory has a `MOD.md` with today's `docs/deviations.md` fields: where, what differs, why, and
the test that pins it. `docs/deviations.md` is then generated from those files.

## Protecting how the game plays

1. **Score the real C.** `exact-c` gives each of the 1,493 C bodies its own reccmp score. A low score means
   an inaccurate port or a hidden mod. Work through them worst first, using the existing benches where C
   cannot match.
2. **Compare classic with enhanced.** Run the test-drive manoeuvres (launch, circle, crash, ram, bumps) in
   both and compare telemetry frame by frame. They must be identical unless a mod says it changes gameplay.
   This needs a fixed time step and random seed, which do not exist yet: the game reads the real clock.
3. **Two rules for mods.** Do not call the game's random functions, because one extra call changes
   everything after it. Do not store data in original structs. One known exception: `Explode` tags a spare
   byte so that replays keep the light type.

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
