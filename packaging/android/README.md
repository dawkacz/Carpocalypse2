# Android packaging (sideload / dev path)

Gradle-free APK assembly for Carpocalypse2. The native game is built as
`libcarpocalypse2.so` (renamed to `libmain.so` for SDLActivity); this tree
holds the manifest, icon, and docs that `packaging/bundle-android.sh` uses.

## Boundary (Android sidecar vs C reimplementation)

**In scope for Android packaging / platform glue**

- `packaging/` (this directory, `bundle-android.sh`, AppImage helpers)
- `.github/workflows` Android jobs and `.github/actions/setup-sdl3-android`
- `src/carma2/platform/sdl3/` input/UI glue (touch overlay, path wiring)
- AndroidManifest, icons, asset-bundling scripts for testdata / BYO `DATA/`

**Out of scope**

- Ports under `CARPOCALYPSE2_MATCHING` / reccmp / asm parity work
- Physics, collision, damage, or other gameplay C reimplementation
- Play Store listing, Play App Signing, privacy forms, or shipping retail
  assets inside the APK (legal BYO-retail model stays as on desktop)

Prefer overlays and packaging scripts over changing core game modules.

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
with `-debug`. Fresh runners get a fresh debug key, so those APKs cannot
update each other. For stable sideload rehearsals, point
`CARPOCALYPSE2_ANDROID_DEBUG_KEYSTORE` at a checked-out or secret-backed
keystore, or configure the release secrets + `ANDROID_EXPECT_CERT`.

`--expect-cert` / `CARPOCALYPSE2_ANDROID_EXPECT_CERT` is **refused** on the
debug path so a misconfigured release expectation cannot silently ship a
debug-signed APK.

## Sideload smoke checklist

1. Pick the ABI APK for the device (`arm64-v8a` unless you know otherwise).
2. Read `.signing.txt`: confirm `signingMode` and `certificateSha256`.
3. `adb install -r path/to.apk` (first install may omit `-r`).
4. Launch once so Android creates the app files directory.
5. Push BYO Carmageddon II data:
   `adb push /path/to/C2/DATA /sdcard/Android/data/com.carpocalypse2.game/files/DATA`
   (some Android 11+ devices block this path; in-app importer is planned).
6. Relaunch: menus should accept touch-as-pointer; race controls expect a
   gamepad until a touch overlay lands (separate sidecar task).
7. Confirm landscape lock and that uninstalling is required before switching
   between debug-signed and release-signed builds (saves are wiped).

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
```

APK packaging in CI runs on version tags and `workflow_dispatch` only; every
PR still compiles both ABIs without packaging.
