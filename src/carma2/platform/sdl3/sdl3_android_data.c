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

#include <SDL3/SDL.h>

#if defined(SDL_PLATFORM_ANDROID)

#include <stdio.h>
#include <string.h>

/* Asset paths written by packaging/prepare-android-assets.sh */
#define C2_APK_MANIFEST_NAME "C2_APK_DATA_MANIFEST.txt"
#define C2_APK_STAMP_ASSET "C2_APK_DATA_STAMP.txt"
#define C2_APK_STAMP_FILE "DATA/.c2_apk_testdata"
#define C2_APK_EXTRACT_DIR "_c2_apk_extracting"

/**
 * Return 1 if a DATA directory (any letter case) exists in cwd.
 * Matches the AppImage setup-data.hook case-insensitive check.
 */
static int carpocalypse2_DataDirPresent(void) {
    int count = 0;
    char **entries;
    int i;
    int found = 0;

    entries = SDL_GlobDirectory(".", "*", 0, &count);
    if (entries == NULL) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        const char *name = entries[i];
        const char *base = name;
        const char *slash;
        SDL_PathInfo info;

        slash = SDL_strrchr(name, '/');
        if (slash != NULL) {
            base = slash + 1;
        }
        if (SDL_strcasecmp(base, "DATA") != 0) {
            continue;
        }
        if (SDL_GetPathInfo(name, &info) && info.type == SDL_PATHTYPE_DIRECTORY) {
            found = 1;
            break;
        }
    }
    SDL_free(entries);
    return found;
}

/** Create every parent directory of relpath (cwd-relative), ignoring exists. */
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
            SDL_CreateDirectory(buf);
            *p = '/';
        }
    }
    return 1;
}

/**
 * Copy one APK asset (relative path under assets/) to a cwd-relative dest.
 * Uses SDL_LoadFile so the read hits APK assets; fwrite goes to the
 * filesystem cwd (external or internal app files).
 */
static int carpocalypse2_CopyAssetToPath(const char *asset_path, const char *dest_path) {
    size_t size = 0;
    void *data;
    FILE *out;
    size_t wrote;

    data = SDL_LoadFile(asset_path, &size);
    if (data == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "bundled DATA: cannot read asset '%s' (%s)", asset_path, SDL_GetError());
        return 0;
    }
    if (!carpocalypse2_EnsureParentDirs(dest_path)) {
        SDL_free(data);
        return 0;
    }
    out = fopen(dest_path, "wb");
    if (out == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "bundled DATA: cannot create '%s'", dest_path);
        SDL_free(data);
        return 0;
    }
    wrote = fwrite(data, 1, size, out);
    fclose(out);
    SDL_free(data);
    if (wrote != size) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "bundled DATA: short write to '%s' (%zu of %zu)", dest_path, wrote, size);
        return 0;
    }
    return 1;
}

/** Recursively delete a directory tree (best-effort; used to clear a failed extract). */
static void carpocalypse2_RemoveTree(const char *path) {
    int count = 0;
    char **entries;
    int i;
    char child[1024];

    entries = SDL_GlobDirectory(path, "*", 0, &count);
    if (entries != NULL) {
        for (i = 0; i < count; i++) {
            SDL_PathInfo info;
            const char *name = entries[i];
            const char *base = name;
            const char *slash = SDL_strrchr(name, '/');
            if (slash != NULL) {
                base = slash + 1;
            }
            if (base[0] == '\0' || SDL_strcmp(base, ".") == 0 || SDL_strcmp(base, "..") == 0) {
                continue;
            }
            if (SDL_snprintf(child, sizeof(child), "%s/%s", path, base) >= (int)sizeof(child)) {
                continue;
            }
            if (SDL_GetPathInfo(child, &info) && info.type == SDL_PATHTYPE_DIRECTORY) {
                carpocalypse2_RemoveTree(child);
            } else {
                SDL_RemovePath(child);
            }
        }
        SDL_free(entries);
    }
    SDL_RemovePath(path);
}

/**
 * Extract APK-bundled synthesised DATA into cwd.
 * Stages under _c2_apk_extracting/ then renames to DATA/ so a crashed mid-copy
 * cannot leave a half tree that would block the next launch.
 */
/** Advance through NUL-terminated manifest text one line at a time. */
static char *carpocalypse2_NextManifestLine(char **cursor) {
    char *start;
    char *p;

    if (cursor == NULL || *cursor == NULL || **cursor == '\0') {
        return NULL;
    }
    start = *cursor;
    p = start;
    while (*p != '\0' && *p != '\n' && *p != '\r') {
        p++;
    }
    if (*p == '\r') {
        *p++ = '\0';
    }
    if (*p == '\n') {
        *p++ = '\0';
    } else if (*p != '\0') {
        *p = '\0';
    }
    *cursor = p;
    return start;
}

static int carpocalypse2_ExtractBundledData(void) {
    size_t manifest_size = 0;
    char *manifest;
    char *cursor;
    char *line;
    int copied = 0;
    char dest[1024];
    SDL_PathInfo info;

    carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
    if (!SDL_CreateDirectory(C2_APK_EXTRACT_DIR)) {
        /* Directory may already exist after a partial RemoveTree; continue. */
        SDL_ClearError();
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
    while ((line = carpocalypse2_NextManifestLine(&cursor)) != NULL) {
        while (*line == ' ' || *line == '\t') {
            line++;
        }
        if (*line == '\0' || *line == '#') {
            continue;
        }
        if (SDL_strncmp(line, "DATA/", 5) != 0) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                "bundled DATA: manifest path must start with DATA/: '%s'", line);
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
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "bundled DATA: manifest listed no files");
        carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
        return 0;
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
    if (!SDL_RenamePath(dest, "DATA")) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "bundled DATA: rename to DATA/ failed (%s)", SDL_GetError());
        carpocalypse2_RemoveTree(C2_APK_EXTRACT_DIR);
        return 0;
    }
    SDL_RemovePath(C2_APK_EXTRACT_DIR);

    if (!SDL_GetPathInfo("DATA", &info) || info.type != SDL_PATHTYPE_DIRECTORY) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "bundled DATA: DATA/ missing after rename");
        return 0;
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
        /* Retail adb push or a previous successful extract — do not overwrite. */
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
    if (!carpocalypse2_ExtractBundledData()) {
        return 0;
    }
    return 1;
}

#else /* !SDL_PLATFORM_ANDROID */

int carpocalypse2_EnsureAndroidBundledData(void) {
    return 1;
}

#endif /* SDL_PLATFORM_ANDROID */
