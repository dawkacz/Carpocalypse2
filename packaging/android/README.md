# Android packaging (sideload / dev path)

Gradle-free APK assembly for Carpocalypse2. The native game is built as
`libcarpocalypse2.so` (renamed to `libmain.so` for SDLActivity); this tree
holds the manifest, icon, and docs that `packaging/bundle-android.sh` uses.

## Boundary (same C code; Android-specific code stays outside it)

Android builds and runs **our C game** — the same `carpocalypse2` sources as
the desktop SDL3 port, linked as a shared library. It is not a second
codebase.

| Layer | Where | Rule |
|-------|-------|------|
| Shared C game | `src/original/game/`, matching / `CARPOCALYPSE2_MATCHING` ports, physics/collision/damage, reccmp | Portable logic only. **No** Android-only custom code here. |
| Android-specific | `packaging/` (this tree, `bundle-android.sh`, `prepare-android-assets.sh`), Android CI/actions, Manifest/icons, optional `packaging/android/java/`, and `src/android/`: touch controls (`touch.c`), first-run data (`first_run_data.c`), the window and the settings that differ from a computer's (`host.c`) | Touch overlays, APK/data path wiring, synthesised DATA assets, signing, sideload docs. |
| Shared platform layer | `src/port/sdl3/` | SDL3 on every device. It asks `host.h` and `touch.h` for what differs; no `#if` for Android there. |

**Also out of this sideload path:** Play Store listing, Play App Signing,
privacy forms, and shipping **retail** assets inside the APK (BYO-retail
stays as on desktop). Copyright-free synthesised testdata from
`scripts/testdata` may be embedded for first-run smoke play. Prefer overlays
and packaging scripts over editing `src/original/`.

## Per-ABI APKs (not a fat APK)

CI builds and uploads **one APK per ABI**:

| Artifact name (CI)     | ABI           | Typical devices                          |
|------------------------|---------------|------------------------------------------|
| `Android-arm64-v8a`    | `arm64-v8a`   | Virtually all phones/tablets since ~2017 |
| `Android-armeabi-v7a`  | `armeabi-v7a` | Older 32-bit ARM devices / some TV boxes |

Install the artifact that matches the device (`adb shell getprop ro.product.cpu.abi`).
There is no universal/multi-ABI APK in this path on purpose: each job already
cross-builds one ABI, and sideload testers only need one file. A Play App
Bundle sketch (not wired into CI) lives in `aab-sketch.md`.

Filenames from the bundler:

- Release key: `carpocalypse2-<version>-android-<abi>.apk`
- Debug key: `carpocalypse2-<version>-android-<abi>-debug.apk`

Alongside each APK the bundler writes:

- `<apk-basename>.cert-sha256` — certificate SHA-256 (no colons)
- `<apk-basename>.signing.txt` — ABI, versionCode, signing mode, publishability

## Debug vs release signing

| Mode | When | Update behavior |
|------|------|-----------------|
| **Release** | `--keystore` / `CARPOCALYPSE2_ANDROID_*` keystore secrets | Same cert → `adb install -r` keeps app data |
| **Debug** | No release keystore | Local `~/.android/debug.keystore`, or `CARPOCALYPSE2_ANDROID_DEBUG_KEYSTORE` (+ optional pass/alias env vars) |

CI without `ANDROID_KEYSTORE_*` secrets **debug-signs** and names the APK
with `-debug`. It signs with the fixed, checked-in
`packaging/android/ci-debug.keystore` (alias `androiddebugkey`, store and key
password `android`) through `CARPOCALYPSE2_ANDROID_DEBUG_KEYSTORE`, so CI debug
builds update each other in place. Before that keystore, every runner generated
its own key and each build was a different app to Android
(`INSTALL_FAILED_UPDATE_INCOMPATIBLE` / "App not installed"). Its password is
public, like any debug key: anyone can sign an APK that updates a CI debug
install, which is why these builds stay `-debug` and unpublishable. A local
build without that variable uses `~/.android/debug.keystore`. For publishable
builds configure the release secrets + `ANDROID_EXPECT_CERT`.

`--expect-cert` / `CARPOCALYPSE2_ANDROID_EXPECT_CERT` is **refused** on the
debug path so a misconfigured release expectation cannot silently ship a
debug-signed APK.

## Bundled synthesised DATA

By default `bundle-android.sh` runs `prepare-android-assets.sh` (which calls
`scripts/testdata/make_boot_data.py`) and packs `DATA/` into APK assets.
On first launch, `src/android/first_run_data.c` extracts that tree into the app files
directory when no `DATA/` is present. Existing `DATA/` is never overwritten.
The app would do the same for tracks in `MUSIC/`, and add them to an installation
that has only `DATA/`, but `prepare-android-assets.sh` does not put any in the
APK yet.
Use `--no-bundled-data` for a libs-only APK, or `--assets-dir` to reuse a
prepared assets tree.

## Renderer / black SurfaceView

Android uses the same **SDL3 GPU (Vulkan)** default as desktop. On Android
15/16 a black SurfaceView after launch is usually a window/surface race:
`SDL_WINDOW_RESIZABLE` combined with immersive fullscreen, portrait-first
display metrics before `sensorLandscape` settles, or claiming Vulkan without
`SDL_WINDOW_VULKAN`. `src/android/host.c` asks for a non-resizable fullscreen
window with the Vulkan flag, waits until landscape pixel size is ready, then
starts the game. `C2_RENDERER=gl` is experimental on Android (glrend/glad still
unreliable on real ES 3.0 contexts).

## Sideload smoke checklist

1. Pick the ABI APK for the device (`arm64-v8a` unless you know otherwise).
2. Read `.signing.txt`: confirm `signingMode` and `certificateSha256`.
3. `adb install -r path/to.apk` (first install may omit `-r`).
4. Launch once: Android creates the app files directory and extracts
   synthesised `DATA/` when none is present (no `adb push` required for smoke).
   Confirm `DATA/64X48X8/PIXELMAP/PIX16/LOADSCRN.PIX` (and PIX8 twin) exist after
   extract — `StartLoadingScreen` blits that splash when starting a race, and
   the SDL3 glue shows it at boot too, from screen creation until just before
   the main menu (`C2_BOOT_SPLASH=0` turns that off).
   Menus should appear after extract (not a permanent black SurfaceView).
5. Optional — push BYO Carmageddon II data over the synthesised tree:
   `adb push /path/to/C2/DATA /sdcard/Android/data/com.carpocalypse2.game/files/DATA`
   (some Android 11+ devices block this path; retail importer is planned).
6. Relaunch. Check tap and drag in the menus, then try the [race controls](#race-controls).
   A physical gamepad works too. Its left stick steers, up is gas and down is
   brake. Assign buttons in Options > Controls.
7. Confirm landscape lock at the device native resolution (immersive
   fullscreen — no portrait letterbox of the whole app). Race/gameplay may
   fill the wide aspect; frontend menus must stay 4:3 (pillar/letterboxed,
   not stretched). Uninstalling is required before switching between
   debug-signed and release-signed builds (saves are wiped).
8. Perf smoke (Android 15/16): after first-run DATA extract finishes, race
   should stay playable without multi-second freezes. Cheap stalls fixed in
   platform glue — no FUSE casefix walk on missing probes (opt-in with
   `CARPOCALYPSE2_CASEFIX=1`), default present cap 60fps (`C2_TEST_FPS`),
   MAILBOX swapchain when supported. First-run extract I/O is still heavy
   once; mid-race freezes that recover are the regression to watch.
   Frame rate: the 3D view renders into a target of at most 600 lines (an
   800x600-style target widened to the panel) and is stretched to the panel
   (logcat: `sdl3gpurend: 3D render target 1333x600 for a 2400x1080
   window`). Phones have a desktop-like pixel count with a fraction of the
   fill rate, so native-resolution rendering was GPU-bound.
   `C2_RENDER_HEIGHT` (lines) or `C2_RENDER_SCALE` (`0.25`–`1`; never below
   480 lines) override the cap where an environment can be set. The race HUD
   must stay crisp (it is composited at 600 lines, above its 480-line source).

### Automated checks (no retail data)

| Layer | Command | What it covers |
|-------|---------|----------------|
| C unit (ctest) | `c2_touch_tests` | Split throttle, swipe and double tap through the inventory handlers, steering during boost, key bindings, button artwork, layout, menus and replay |
| C unit (ctest, not on Windows) | `c2_startup_tests` | How the app starts, with `src/android/host.c` and `first_run_data.c` running on a pretend phone: which storage folder, first-run extract, the player's own `DATA/`, a broken APK, a start that was killed half way, the window and the wait for its surface |
| Python (ctest) | `android_apk_assets_tests` | LOADSCRN under every graf tree, manifest DATA/-only paths, host extract simulation (stage → `DATA/`, no overwrite) |
| Host packaging | `packaging/android/host-assets-smoke.sh` | Full `prepare-android-assets.sh` (~tens of seconds) + LOADSCRN in manifest + extract simulation |
| Device / emulator | `packaging/android/sideload-smoke.sh --apk path/to.apk` | `adb install`, launch, best-effort `DATA/` + LOADSCRN + logcat probe |

`prepare-android-assets.sh` itself refuses to finish if `LOADSCRN.PIX` is missing from any `GRAF_DIRS` PIX8/PIX16 tree.

**Still manual on device:** confirming menus respond to taps/drags, race pads feel right, LOADSCRN is *visible* when starting a race, landscape lock, and debug↔release uninstall. CI does not boot an emulator; PR jobs compile both ABIs, and tag/`workflow_dispatch`/`main` packaging embeds synthesised DATA.

## Race controls

The upper left pair pauses and changes camera. The upper right pair repairs
and recovers the car. A thumb on the steering disc controls left and right.
The lower right has a split throttle alongside two independent brakes. Hold the
down arrow to brake and keep holding at a stop to reverse. H is the handbrake.

On a device, start a race with at least two inventory items, including an afterburner.

1. Select the afterburner with the arrows above the pedals. Two fast taps
   should move the selection twice if there are enough items.
2. Hold the upper half of the throttle (bolt with a chevron). Both halves
   light up. Check that the car accelerates and the afterburner fires.
3. Slide down onto the double chevron. Gas stays on while the afterburner
   stops. Slide back up to engage it again. Keep steering with the other thumb.
4. On plain gas, swipe left or right for the previous or next item. Hold
   the thumb there to verify that the selection changes just once. Return
   to the starting position before swiping again.
5. Lift the thumb. The round bolt between the arrows should use the current
   item without adding gas. Enter replay and check that the pedals disappear
   and their old area responds to the replay controls.

The pads follow the player's `KEYMAP_*.TXT` assignments. SDL3 GPU places them
at the physical screen edges. With `C2_TOUCH_EDGE=0`, OpenGL or software rendering,
they use the 4:3 HUD rectangle instead. Centre taps drive the pointer.
`C2_TOUCH_CONTROLS=0` disables the overlay.

## Local bundle

After an NDK CMake build of `libcarpocalypse2.so` and an SDL3 Android prefix:

```sh
packaging/bundle-android.sh \
  --lib build/libcarpocalypse2.so \
  --version "$(git describe --tags --always)" \
  --version-code "$(git rev-list --count HEAD)" \
  --arch arm64-v8a \
  --build-dir build \
  --sdk-root "$ANDROID_SDK_ROOT" \
  --sdl3-java-src /path/to/SDL \
  --sdl3-lib /path/to/prefix/lib/libSDL3.so \
  --output-dir dist
# optional: --assets-dir /path/to/prepared-assets
# optional: --no-bundled-data
```

APK packaging in CI runs on version tags, `workflow_dispatch`, and every push
to `main`; every PR still compiles both ABIs without packaging.

## Development builds (`dev` pre-release)

Each push to `main` republishes the rolling **`dev`** pre-release on the
repository's Releases page (CI job `dev-release`): the per-ABI APKs of that
commit plus their `.cert-sha256`, `.signing.txt` and README sidecars. The
release and its `dev` tag are deleted and recreated each time, so only the
newest `main` build is listed. `versionName` is `<last version tag>-<commits>-g<hash>`
(only `0.58`/`v1.0`-style tags count, so `dev` and ad-hoc tags never name a
build; the short hash until a version tag exists) and `versionCode` is the commit
count, so a newer dev build always installs over an older one with the same key.

Download the **`arm64-v8a`** APK for any current phone. The `armeabi-v7a` one
is for old 32-bit ARM devices only. Many current phones run no 32-bit code at
all and refuse it as incompatible. File managers truncate the long names, so
the two can look alike: the 32-bit APK is the smaller file.

Without the `ANDROID_KEYSTORE_*` secrets the dev APKs are debug-signed
(`-debug` suffix) with the fixed CI debug key, so each one installs over the
previous dev build. A build signed with any other key (dev builds from before
that key, a local build, the old `android-sideload-debug` pre-release) has to be
uninstalled once first, which wipes app storage. With the release secrets set
they update in place like tag releases. Smoke a dev build with the
checklist above, the same as a tag build.
