#ifndef C2_ANDROID_FIRST_RUN_DATA_H
#define C2_ANDROID_FIRST_RUN_DATA_H

/*
 * Android APK first-run DATA extract (packaging/prepare-android-assets.sh).
 *
 * The bundler embeds synthesised testdata under the APK assets/ tree. After
 * chdir into the writable app files directory, host.c calls
 * carpocalypse2_EnsureAndroidBundledData() so races can start without adb push.
 *
 * Pure manifest helpers live in apk_manifest.h.
 */

/**
 * Ensure a playable DATA/ tree exists in the current working directory.
 *
 * If DATA/ is missing, copy the APK-bundled synthesised testdata from assets
 * using C2_APK_DATA_MANIFEST.txt. Leaves an existing DATA/ alone (retail adb
 * push or a previous extract). Returns 1 on success (DATA present, extracted,
 * or an APK without any), 0 on failure (caller should abort startup).
 */
int carpocalypse2_EnsureAndroidBundledData(void);

#endif /* C2_ANDROID_FIRST_RUN_DATA_H */
