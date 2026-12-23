/*
 * First-run extract of synthesised DATA/ from the Android APK assets tree.
 *
 * packaging/bundle-android.sh embeds the output of
 * packaging/prepare-android-assets.sh (make_boot_data.py) as APK assets:
 *   C2_APK_DATA_MANIFEST.txt  — one DATA/... path per line
 *   C2_APK_DATA_STAMP.txt     — stamp written into DATA/.c2_apk_testdata
 *   DATA/...                  — the file payloads
 *
 * The engine resolves DATA relative to cwd and also writes OPTIONS.TXT /
 * SAVEDGAMES.ARS there, so assets alone are not enough: copy into the
 * writable app files directory once, then leave an existing tree alone
 * (including retail data pushed with adb).
 *
 * SDL 3.4.x: SDL_LoadFile on a relative path checks internal storage then
 * falls through to APK assets — which is how we read the manifest and each
 * payload without needing the assets:// prefix (SDL 3.6+).
 */

#include "sdl3_android_data.h"
#include "sdl3_android_data_layout.h"

#include <SDL3/SDL.h>

#if defined(SDL_PLATFORM_ANDROID)

#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/**
 * Return 1 if a real filesystem DATA directory exists in cwd.
 *
 * Must NOT use SDL_GetPathInfo / SDL_GlobDirectory here: on Android those
 * fall through to APK assets, so assets/DATA would look "present" and the
 * extract would be skipped while fopen("DATA/GENERAL.TXT") still fails.
 * POSIX stat/opendir see only the writable app files tree after chdir.
 */
static int carpocalypse2_DataDirPresent(void) {
    struct stat st;
    DIR *dir;
    struct dirent *ent;
    int found = 0;

    if (stat("DATA", &st) == 0 && S_ISDIR(st.st_mode)) {
        return 1;
    }
    if (stat("data", &st) == 0 && S_ISDIR(st.st_mode)) {
        return 1;
    }

    dir = opendir(".");
    if (dir == NULL) {
        return 0;
    }
    while ((ent = readdir(dir)) != NULL) {
        if (SDL_strcasecmp(ent->d_name, "DATA") != 0) {
            continue;
        }
        if (stat(ent->d_name, &st) == 0 && S_ISDIR(st.st_mode)) {
            found = 1;
            break;
        }
    }
    closedir(dir);
    return found;
}

/**
 * Create every parent directory of an absolute or cwd-relative path.
 * Uses POSIX mkdir: SDL_CreateDirectory on Android has been observed to leave
 * nested relative trees incomplete under app external storage, which then
 * makes the subsequent write fail with ENOENT.
 */
static int carpocalypse2_EnsureParentDirs(const char *relpath) {
    char buf[1024];
    char *p;
    size_t len;

    len = SDL_strlen(relpath);
    if (len == 0 || len >= sizeof(buf)) {
        return 0;
    }
    SDL_memcpy(buf, relpath, len + 1);
    for (p = buf + 1; *p != '\0'; p++) {
        if (*p == '/') {
            *p = '\0';
            if (mkdir(buf, 0755) != 0 && errno != EEXIST) {
                /* Keep walking: a later component may still be creatable. */
            }
            *p = '/';
        }
    }
    return 1;
}

/**
 * Copy one APK asset (relative path under assets/) to a cwd-relative dest.
 * Reads via SDL_LoadFile (assets fallback); writes via SDL_SaveFile so the
 * same storage backend is used for create+write on Android.
 */
static int carpocalypse2_CopyAssetToPath(const char *asset_path, const char *dest_path) {
    size_t size = 0;
    void *data;
    char abs_dest[1024];
    char cwd[512];

    data = SDL_LoadFile(asset_path, &size);
    if (data == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "bundled DATA: cannot read asset '%s' (%s)", asset_path, SDL_GetError());
        return 0;
    }

    /* Prefer an absolute dest: relative fopen/SaveFile after chdir has been
     * flaky on Android 15 emulator external storage (FUSE). */
    abs_dest[0] = '\0';
    if (dest_path[0] == '/') {
        SDL_strlcpy(abs_dest, dest_path, sizeof(abs_dest));
    } else if (getcwd(cwd, sizeof(cwd)) != NULL) {
        if (SDL_snprintf(abs_dest, sizeof(abs_dest), "%s/%s", cwd, dest_path)
            >= (int)sizeof(abs_dest)) {
            abs_dest[0] = '\0';
        }
    }
    if (abs_dest[0] == '\0') {
        SDL_strlcpy(abs_dest, dest_path, sizeof(abs_dest));
    }

    if (!carpocalypse2_EnsureParentDirs(abs_dest)) {
        SDL_free(data);
        return 0;
    }
    if (!SDL_SaveFile(abs_dest, data, size)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "bundled DATA: cannot create '%s' (errno=%d %s; SDL=%s)",
            abs_dest, errno, strerror(errno), SDL_GetError());
        SDL_free(data);
        return 0;
    }
    SDL_free(data);
    return 1;
}

/** Recursively delete a directory tree (best-effort; used to clear a failed extract). */
static void carpocalypse2_RemoveTree(const char *path) {
    DIR *dir;
    struct dirent *ent;
    char child[1024];
    struct stat st;

    /* POSIX only: SDL_GlobDirectory on Android can mix in APK asset names. */
    dir = opendir(path);
    if (dir != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            if (ent->d_name[0] == '.'
                && (ent->d_name[1] == '\0'
                    || (ent->d_name[1] == '.' && ent->d_name[2] == '\0'))) {
                continue;
            }
            if (SDL_snprintf(child, sizeof(child), "%s/%s", path, ent->d_name) >= (int)sizeof(child)) {
                continue;
            }
            if (stat(child, &st) == 0 && S_ISDIR(st.st_mode)) {
                carpocalypse2_RemoveTree(child);
            } else {
                unlink(child);
            }
        }
        closedir(dir);
    }
    rmdir(path);
}

/**
 * Move the staged MUSIC/ tree (if the manifest bundled any) to MUSIC/ in cwd.
 * Unlike DATA/ it is optional: nothing to move, or an existing MUSIC/ (retail adb push), is left alone.
 * A failed rename only costs audio, so it is logged and extraction still succeeds.
 */
static void carpocalypse2_AdoptStagedMusic(void) {
    char staged[1024];
    struct stat st;

    if (SDL_snprintf(staged, sizeof(staged), "%s/MUSIC", C2_APK_EXTRACT_DIR) >= (int)sizeof(staged)) {
        return;
    }
    if (stat(staged, &st) != 0 || !S_ISDIR(st.st_mode) || stat("MUSIC", &st) == 0) {
        return;
    }
    if (rename(staged, "MUSIC") != 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "bundled MUSIC: rename %s -> MUSIC/ failed (errno=%d %s)", staged, errno, strerror(errno));
    }
}

/**
 * Extract APK-bundled DATA/ (and optional MUSIC/) into cwd.
 * Stages under _c2_apk_extracting/ then renames to DATA/ so a crashed mid-copy
 * cannot leave a half tree that would block the next launch.
 *
 * music_only != 0 copies only the MUSIC/ lines and never touches DATA/. It is used
 * when DATA/ already exists (an earlier extract before MUSIC/ was bundled, or a
 * retail push) so those installs still get the CD-audio tracks.
 */
static int carpocalypse2_ExtractBundledData(int music_only) {
    size_t manifest_size = 0;
    char *manifest;
    char *cursor;
    char *line;
    int copied = 0;
    char dest[1024];

    carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
    if (mkdir(C2_APK_EXTRACT_DIR, 0755) != 0 && errno != EEXIST) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "bundled DATA: cannot mkdir %s (errno=%d %s)",
            C2_APK_EXTRACT_DIR, errno, strerror(errno));
        /* Continue: EnsureParentDirs on the first file may still succeed. */
    }

    manifest = (char *)SDL_LoadFile(C2_APK_MANIFEST_NAME, &manifest_size);
    if (manifest == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "bundled DATA: no %s in APK assets (%s)", C2_APK_MANIFEST_NAME, SDL_GetError());
        return 0;
    }

    /* SDL_LoadFile does not guarantee a trailing NUL; make a mutable C string. */
    {
        char *owned = (char *)SDL_malloc(manifest_size + 1);
        if (owned == NULL) {
            SDL_free(manifest);
            return 0;
        }
        SDL_memcpy(owned, manifest, manifest_size);
        owned[manifest_size] = '\0';
        SDL_free(manifest);
        manifest = owned;
    }

    cursor = manifest;
    while ((line = C2ApkNextManifestLine(&cursor)) != NULL) {
        line = C2ApkTrimManifestLine(line);
        if (C2ApkManifestLineIsSkippable(line)) {
            continue;
        }
        if (music_only && !C2ApkManifestLineIsMusicPath(line)) {
            continue;
        }
        if (!C2ApkManifestLineIsBundledPath(line)) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                "bundled DATA: manifest path must start with DATA/ or MUSIC/: '%s'", line);
            SDL_free(manifest);
            carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
            return 0;
        }
        if (SDL_snprintf(dest, sizeof(dest), "%s/%s", C2_APK_EXTRACT_DIR, line) >= (int)sizeof(dest)) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "bundled DATA: path too long: %s", line);
            SDL_free(manifest);
            carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
            return 0;
        }
        if (!carpocalypse2_CopyAssetToPath(line, dest)) {
            SDL_free(manifest);
            carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
            return 0;
        }
        copied++;
    }
    SDL_free(manifest);

    if (copied <= 0) {
        /* A DATA-only APK legitimately has no MUSIC/ lines, so that is not an error here. */
        if (!music_only) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "bundled DATA: manifest listed no files");
        }
        carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
        return 0;
    }

    if (music_only) {
        /* DATA/ is owned by someone else: move only the MUSIC/ tree, then drop the rest of staging. */
        carpocalypse2_AdoptStagedMusic();
        carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
        SDL_Log("bundled MUSIC: extracted %d files next to existing DATA/", copied);
        return 1;
    }

    /* Stamp last so a partial tree never looks "complete". */
    if (SDL_snprintf(dest, sizeof(dest), "%s/%s", C2_APK_EXTRACT_DIR, C2_APK_STAMP_FILE)
        >= (int)sizeof(dest)) {
        carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
        return 0;
    }
    if (!carpocalypse2_CopyAssetToPath(C2_APK_STAMP_ASSET, dest)) {
        carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
        return 0;
    }

    if (SDL_snprintf(dest, sizeof(dest), "%s/DATA", C2_APK_EXTRACT_DIR) >= (int)sizeof(dest)) {
        carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
        return 0;
    }
    if (carpocalypse2_DataDirPresent()) {
        /* Race with another process or a tree created during extract — refuse. */
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "bundled DATA: DATA/ appeared during extract; leaving staged tree");
        carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
        return 0;
    }
    /* POSIX rename: SDL_RenamePath on Android 15 emulator FUSE returned
     * "No such file or directory" for a staged directory that stat(2) sees. */
    if (rename(dest, "DATA") != 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "bundled DATA: rename %s -> DATA/ failed (errno=%d %s)",
            dest, errno, strerror(errno));
        carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
        return 0;
    }
    carpocalypse2_AdoptStagedMusic();
    {
        struct stat st;
        if (rmdir(C2_APK_EXTRACT_DIR) != 0 && errno != ENOENT) {
            /* Non-empty leftover is OK; next launch clears via RemoveTree. */
            SDL_ClearError();
        }
        if (stat("DATA", &st) != 0 || !S_ISDIR(st.st_mode)) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "bundled DATA: DATA/ missing after rename");
            return 0;
        }
    }

    SDL_Log("bundled DATA: extracted %d synthesised files into DATA/", copied);
    return 1;
}

int carpocalypse2_EnsureAndroidBundledData(void) {
    SDL_PathInfo info;

    /* Clear a crashed previous attempt so the next launch can retry. */
    if (SDL_GetPathInfo(C2_APK_EXTRACT_DIR, &info)) {
        SDL_Log("bundled DATA: removing incomplete extract %s", C2_APK_EXTRACT_DIR);
        carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
    }

    if (carpocalypse2_DataDirPresent()) {
        /* Retail adb push or a previous extract: never overwrite DATA/. An install
         * whose DATA/ predates the bundled MUSIC/ still needs the tracks, so fill those in. */
        SDL_PathInfo music_info;
        if (!SDL_GetPathInfo("MUSIC", &music_info)) {
            SDL_ClearError();
            carpocalypse2_ExtractBundledData(1);
        }
        return 1;
    }

    {
        size_t probe_size = 0;
        void *probe = SDL_LoadFile(C2_APK_MANIFEST_NAME, &probe_size);
        if (probe == NULL) {
            /* Libs-only APK (--no-bundled-data): same situation as before this work. */
            SDL_Log("bundled DATA: no APK assets manifest; DATA/ must be provided externally");
            SDL_ClearError();
            return 1;
        }
        SDL_free(probe);
    }

    SDL_Log("bundled DATA: no DATA/ yet; extracting synthesised testdata from APK");
    if (!carpocalypse2_ExtractBundledData(0)) {
        return 0;
    }
    return 1;
}

#else /* !SDL_PLATFORM_ANDROID */

int carpocalypse2_EnsureAndroidBundledData(void) {
    return 1;
}

#endif /* SDL_PLATFORM_ANDROID */
