# Android App Bundle sketch (not the sideload path)

The supported developer path is **per-ABI signed APKs** from
`packaging/bundle-android.sh` (GitHub Releases / `adb install`). This note is
a cheap sketch of what a Play App Bundle would look like later — it is **not**
wired into CI and must not be mistaken for store readiness.

## Why APKs first

- Sideload and GitHub Releases consume APKs directly.
- The Gradle-free bundler already produces aligned, 16 KB page-size-safe,
  signed APKs with cert sidecars.
- Play App Signing, asset packs, listing assets, and retail-data legality are
  separate product/legal work (out of scope for the Android sidecar).

## Sketch steps (manual / future)

If someone later needs an `.aab` for an internal Play track:

1. Build each ABI shared library the same way CI does today
   (`arm64-v8a`, optionally `armeabi-v7a`).
2. Stage a **base module** directory shaped like:
   ```
   base/
     manifest/AndroidManifest.xml   # from packaging/android/, versionCode set
     dex/classes.dex                # SDL Java via javac+d8 (same as the APK path)
     lib/arm64-v8a/*.so             # libmain.so, libSDL3.so, libc++_shared.so
     lib/armeabi-v7a/*.so           # optional second ABI
     res/…                          # strings + mipmap icon
     assets/…                       # only if/when in-APK DATA exists
   ```
3. Compile resources with `aapt2` and link a proto/binary base zip.
4. `bundletool build-bundle --modules base.zip --output carpocalypse2.aab`.
5. Sign the AAB for upload (Play App Signing usually re-signs the install
   split); keep the upload keystore in `ANDROID_KEYSTORE_*` secrets.

Do **not** invent a second packaging stack inside this repo until a store
track is actually required. Prefer extending `bundle-android.sh` or a sibling
script that reuses its Java/DEX/native staging over adding Gradle for its own
sake.

## Explicit non-goals of this sketch

- No CI job, no artifact named `Android-AAB`, no Play Console checklist.
- No shipping of original Carmageddon II `DATA/` inside the bundle.
- No change to physics / matching C ports.
