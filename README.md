# Carpocalypse 2

<p align="center">
  <img src="packaging/icon_source.png" width="256" />
</p>

Decompilation and native port of 1998's Carmageddon 2.

## Status

Screenshot progress

<img src="https://raw.githubusercontent.com/Link4Electronics/Carpocalypse2/refs/heads/main/reccmp-report/screenshot.png" width="640" />

<img width="50%" src="reccmp-report/progress.svg">

## Running

The port needs the original game data for the retail game. This repository ships none (see Legal).

### Linux (AppImage)

Copy the data from a legally obtained Carmageddon II install in:

   ```
   ~/.local/share/carpocalypse2/DATA/     game data (required)
   ~/.local/share/carpocalypse2/MUSIC/    CD audio as Track02.ogg ... Track08.ogg (optional)
   ```

### Nintendo 3DS (Homebrew Launcher)

Put `carpocalypse2.3dsx` and your own `DATA` directory in `/3ds/carpocalypse2/` on the SD card.
The upper screen shows the race and the touch screen shows the map and controls.
See [building, controls and console checks](packaging/3ds/README.md) for this experimental port.

### Android (APK)

Android **uses the same C game code** as desktop SDL3 (`libcarpocalypse2.so`).
Android-specific custom code (APK assembly/signing, manifest, touch/data
glue, first-run DATA extract) stays **outside** the C reimplementation tree
(`src/original/game/` / matching ports) and lives under `packaging/` and
`src/android/` instead. Full boundary + smoke notes:
[`packaging/android/README.md`](packaging/android/README.md).

CI publishes **per-ABI APKs** (not a fat APK): prefer `Android-arm64-v8a` on
modern devices; use `Android-armeabi-v7a` only for older 32-bit ARM.
Confirm with `adb shell getprop ro.product.cpu.abi`. Artifacts include
`.signing.txt` / `.cert-sha256` sidecars; filenames containing `-debug` are
debug-signed and are not publishable.

**Dev builds:** every push to `main` refreshes the **`dev` pre-release** on
the Releases page with that commit's per-ABI APKs (development builds, not
releases). Pick the `arm64-v8a` APK; the `armeabi-v7a` one does not install
on most current phones. Without the release keystore secrets they are `-debug`
APKs signed with the fixed CI debug key (`packaging/android/ci-debug.keystore`),
so each dev build installs over the previous one; a build signed with another
key has to be uninstalled once first. Details: [Development builds](packaging/android/README.md#development-builds-dev-pre-release).

Release/sideload APKs embed a **synthesised** `DATA/` tree from
`scripts/testdata` (copyright-free smoke content, not retail Carmageddon II)
via `packaging/prepare-android-assets.sh`. On first launch the app copies
that tree into its app-specific files directory (`src/android/first_run_data.c`), so
races can start with no `adb push`. Existing `DATA/` (retail or a previous
extract) is left alone. Pass `--no-bundled-data` to `bundle-android.sh` for
a libs-only APK.

1. Install: `adb install -r path/to.apk`
2. Launch once (creates the app files directory and extracts synthesised
   `DATA/` when none is present).
3. Optional — push BYO Carmageddon II data over the synthesised tree (see Legal):

   ```
   adb push /path/to/C2/DATA \
     /sdcard/Android/data/com.carpocalypse2.game/files/DATA
   ```

   The app requests no storage permission and can only read its own
   app-specific directory. Some Android 11+ devices refuse `adb` access to
   `Android/data`; retail import on those devices still needs a future
   in-app importer.

4. Relaunch. Tap menus to select and drag sliders to adjust them. The app
   starts in immersive fullscreen at the device's native resolution and follows
   the landscape sensor. The race can fill the screen while menus stay at 4:3.
   The Android window is non-resizable Vulkan fullscreen and waits for a
   landscape surface before the renderer opens (avoids a black SurfaceView
   on Android 15/16).
   In a race, steer with your left thumb and use the split pedal on the right.

   | Right thumb | Action |
   | --- | --- |
   | Hold the double chevron | Accelerate |
   | Press the lightning bolt above it, or slide up from gas | Accelerate and use the selected powerup together. Slide down to keep just the gas. |
   | Swipe left or right on gas | Select the previous or next powerup while accelerating. Return to the starting point to swipe again. |
   | Tap either arrow above the pedals | Change the selection without pressing gas |
   | Hold the round bolt between the arrows | Use the selected powerup by itself |
   | Hold the down arrow | Brake, then reverse at a stop |
   | Hold H | Apply the handbrake |

   The controls use your keyboard bindings. See the [Android controls and device checks](packaging/android/README.md#race-controls).
   Set `C2_TOUCH_CONTROLS=0` to hide the pads.

Debug-signed builds can only be replaced with `adb install -r` while the
signature still matches — switching to a release-signed build (or another
machine's debug key) requires uninstalling first and wipes app storage.
Stable sideload rehearsals: set release `ANDROID_KEYSTORE_*` secrets, or point
`CARPOCALYPSE2_ANDROID_DEBUG_KEYSTORE` at a durable debug keystore.

Gameplay-oriented Android checks (no retail data): `c2_controls_tests` and
`android_apk_assets_tests` under ctest; host packaging smoke
`packaging/android/host-assets-smoke.sh`; device/emulator
`packaging/android/sideload-smoke.sh --apk …`. Visual pad/menu/LOADSCRN
confirmation stays manual — see the automated table in
[`packaging/android/README.md`](packaging/android/README.md).

### Launcher

`carpocalypse2-launcher` is a small window that sets the renderer, the size of
the window, full screen, the original look and the opening films, remembers
them, and starts the game. Behind the settings runs a small demo in the spirit
of 1998, with the skull of the project's logo: the processor alone draws it. The
**Original 1998 look** switch shows there what it is about. Tab and the arrow
keys work, Enter plays, Escape quits. Keep the launcher next to the game. It is
optional: the game also starts without it. The Windows zip has it, the AppImage
does not yet. To build it, add `-DCARPOCALYPSE2_LAUNCHER=ON`: that needs a C++
compiler, and CMake downloads [FLTK](https://www.fltk.org) and links it
statically. On Linux it also needs the X11 and Xft headers (`libx11-dev libxft-dev` on Ubuntu,
`libx11 libxft` on Arch).

### Gamepads

A gamepad can be plugged in before or while the game runs. The left stick
steers, up is gas and down is brake. As in 1998, the buttons do nothing until
you assign them: in **Options > Controls**, click an action and press the
button. The game remembers the assignments, and the settings of each gamepad
by its name in `JOYSTICK.TXT`. Steering wheels and other joysticks that SDL
does not list as gamepads are not read, and there is no force feedback.

### Films

The game starts with its opening films, `INTERPLAYGO.SMK` and `MIX_INTR.SMK` in
`DATA/CUTSCENE/`, and shows `TOPRANK.SMK` when you have won everything, like
the original. Any key or mouse button skips a film, and the command line option
`-NOCUTSCENES` leaves them all out. Without the files, the game starts with its
menu.

### Action Replay movies

The record button in Action Replay saves the replay as a QuickTime movie,
`MOVIE000.MOV`, `MOVIE001.MOV`, ... in the game directory (or under the
`QuickTimeMoviePathStub` set in `OPTIONS.TXT`), like the original game did.
The port writes the files itself through SDL3, with no QuickTime install
needed. The video is 16-bit and lossless at about 18 fps, using the QuickTime
Animation codec by default or uncompressed video for `QuickTimeCompressor raw`.
There is no sound. VLC, mpv, ffmpeg and QuickTime play the files. To convert
one to MP4:

   ```
   ffmpeg -i MOVIE000.MOV -c:v libx264 -pix_fmt yuv420p MOVIE000.mp4
   ```

## Build requirements

- SDL3
- [glslang](https://github.com/KhronosGroup/glslang): compiles BRender's GLSL
  shaders to SPIR-V for the default SDL3 GPU renderer (`glslang` or
  `glslangValidator` must be on `PATH` when CMake configures)
- 32-bit x86 compiler:
  - MSVC 11.0 (Visual Studio 97 SP3) compiler for matching build, or
  - a modern MinGW or MSVC toolchain
- DirectX SDK: we need `dinput` and `dxguid`.
  - MinGW provides these libraries out-of-the box
  - MSVC does not ship with a *DirectX SDK*: this [time-period correct version on archive.org](https://archive.org/details/MicrosoftDirectX7SDK) works perfect.
- [libtiff](http://www.libtiff.org/): this library is used to convert tiff images to BRender pixelmaps

### Linux

`sudo pacman -S cmake glslang sdl3`
```sh
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make
```

There are four builds of the game, each with a CMake preset (they need Ninja):

| Preset | What it is |
|---|---|
| `enhanced` | the game with our changes, as in a build without a preset |
| `classic` | the original game, without the changes in `src/mods`: no widescreen, longer draw distance, sun shadows, ambient occlusion, fire and car lights, eye adaptation, texture filtering, grading, smooth fonts or developer tools |
| `exact` | the original game with Visual C++ 5, to compare with the original EXE |
| `exact-c` | the same with only C, to score the functions that have the original's assembly in `exact` (`scripts/score_c.py`) |

```sh
cmake --preset classic
cmake --build --preset classic
```

On macOS install glslang with `brew install glslang`; on Windows put
`glslang.exe`/`glslangValidator.exe` from a
[glslang release](https://github.com/KhronosGroup/glslang/releases) on `PATH`
before configuring CMake.

## Goals

- Exact same behavior as the original
- Matching binary

## Credits

- [bojan1986819](https://github.com/bojan1986819) vita port and more functions matches
- [foone](https://github.com/foone) for BRender source code
- [madebr](https://github.com/madebr) for initial decompilation effort
- The launcher is based in part on the work of the [FLTK project](https://www.fltk.org)

## Contributing

Yes this was used AI (free, non-paid agent models), so vibecoded PRs are welcome too, with a small rule:
- Like said above game must behave as original, any quality of life, fixes or modification should come optionally, maybe an ON/OFF toggle or like an optional mod, reason is some people would like to still play the vanilla game

Todo:

- ImGUI menu like [dethrace](https://github.com/Link4Electronics/dethrace)
- 3DFX path for hardware rendering (sdl3gpu and opengl)
- Relax opengl requirement to opengl/es2.0 for low-end android devices
- Dreamcast port
- PSvita port
- PSP/PS2 port (expect struggle perf)
- 3DS port
- Big-endian support (devkitPPC/retro macs/linux)
- FreeBSD
- Haiku port (maybe)

## Legal

Carpocalypse2 is a fan-made reverse-engineering research project,
licensed under the [GNU GPL v3](LICENSE). It contains no original
Carmageddon II game code or assets. Desktop builds and libs-only APKs
still need a legally obtained copy of *Carmageddon II: Carpocalypse Now*
for retail `DATA/`. Sideload Android APKs may embed the project's own
synthesised testdata (`scripts/testdata`) for smoke play only.

This project is not associated with, or endorsed by, SCi, Stainless
Software or THQ Nordic. All trademarks and copyrights related to
Carmageddon are the property of their respective owners.
