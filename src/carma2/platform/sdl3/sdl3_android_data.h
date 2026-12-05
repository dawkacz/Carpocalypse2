#ifndef C2_SDL3_ANDROID_DATA_H
#define C2_SDL3_ANDROID_DATA_H

/*
 * Android APK first-run DATA extract (packaging/prepare-android-assets.sh).
 *
 * The bundler embeds synthesised testdata under the APK assets/ tree. After
 * chdir into the writable app files directory, call
 * carpocalypse2_EnsureAndroidBundledData() so races can start without adb
 * push. No-ops on non-Android builds.
 *
 * Pure manifest helpers live in sdl3_android_data_layout.h (host unit tests).
 */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Ensure a playable DATA/ tree exists in the current working directory.
 *
 * On Android: if DATA/ is missing, copy the APK-bundled synthesised testdata
 * from assets using C2_APK_DATA_MANIFEST.txt. Leaves an existing DATA/ alone
 * (retail adb push or a previous extract). Returns 1 on success (DATA present
 * or extracted), 0 on failure (caller should abort startup).
 *
 * On other platforms: always returns 1.
 */
int carpocalypse2_EnsureAndroidBundledData(void);

#ifdef __cplusplus
}
#endif

#endif /* C2_SDL3_ANDROID_DATA_H */
