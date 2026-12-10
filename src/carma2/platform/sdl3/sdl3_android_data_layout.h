#ifndef CARPOCALYPSE2_SDL3_ANDROID_DATA_LAYOUT_H
#define CARPOCALYPSE2_SDL3_ANDROID_DATA_LAYOUT_H

/*
 * Pure helpers for Android APK-bundled synthesised DATA extract.
 * No SDL / filesystem: safe to include from host unit tests.
 *
 * packaging/prepare-android-assets.sh writes:
 *   C2_APK_DATA_MANIFEST.txt  — one DATA/... path per line
 *   C2_APK_DATA_STAMP.txt     — stamp copied to DATA/.c2_apk_testdata
 *   DATA/...                  — file payloads
 *
 * sdl3_android_data.c stages under _c2_apk_extracting/ then renames to DATA/.
 */

#ifdef __cplusplus
extern "C" {
#endif

#define C2_APK_MANIFEST_NAME "C2_APK_DATA_MANIFEST.txt"
#define C2_APK_STAMP_ASSET "C2_APK_DATA_STAMP.txt"
#define C2_APK_STAMP_FILE "DATA/.c2_apk_testdata"
#define C2_APK_EXTRACT_DIR "_c2_apk_extracting"

/**
 * Advance through a mutable NUL-terminated manifest buffer one line at a time.
 * Strips trailing CR/LF by writing NULs into the buffer. Returns the start of
 * the line, or NULL at end of text. Empty lines and comments are still returned;
 * callers should skip them with C2ApkManifestLineIsSkippable / IsDataPath.
 */
static inline char* C2ApkNextManifestLine(char** cursor) {
    char* start;
    char* p;

    if (cursor == 0 || *cursor == 0 || **cursor == '\0') {
        return 0;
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

/** Skip leading ASCII spaces/tabs; returns pointer into the same string. */
static inline char* C2ApkTrimManifestLine(char* line) {
    if (line == 0) {
        return 0;
    }
    while (*line == ' ' || *line == '\t') {
        line++;
    }
    return line;
}

/** Blank or '#' comment lines are ignored by the extractor. */
static inline int C2ApkManifestLineIsSkippable(const char* line) {
    if (line == 0 || *line == '\0' || *line == '#') {
        return 1;
    }
    return 0;
}

/**
 * Returns 1 when the line starts with "DATA/" (forward slashes): the retail or synthesised game tree.
 */
static inline int C2ApkManifestLineIsDataPath(const char* line) {
    if (line == 0) {
        return 0;
    }
    return line[0] == 'D' && line[1] == 'A' && line[2] == 'T' && line[3] == 'A' && line[4] == '/';
}

/**
 * Returns 1 when the line starts with "MUSIC/" (forward slashes): the CD-audio tracks the game opens as
 * MUSIC/TrackNN.ogg relative to its working directory, next to DATA/ (see sdl3_audio.c).
 */
static inline int C2ApkManifestLineIsMusicPath(const char* line) {
    if (line == 0) {
        return 0;
    }
    return line[0] == 'M' && line[1] == 'U' && line[2] == 'S' && line[3] == 'I' && line[4] == 'C' && line[5] == '/';
}

/**
 * Extractor accepts paths under DATA/ or MUSIC/ and nothing else; anything outside those roots would
 * land outside the staged tree and is rejected up front.
 */
static inline int C2ApkManifestLineIsBundledPath(const char* line) {
    return C2ApkManifestLineIsDataPath(line) || C2ApkManifestLineIsMusicPath(line);
}

/**
 * Count copyable DATA/ and MUSIC/ paths in a mutable NUL-terminated manifest copy.
 * Also reports whether any non-skippable line outside those roots was seen (invalid=1).
 */
static inline int C2ApkCountManifestDataPaths(char* manifest, int* out_invalid) {
    char* cursor;
    char* line;
    int copied = 0;
    int invalid = 0;

    if (out_invalid != 0) {
        *out_invalid = 0;
    }
    if (manifest == 0) {
        return 0;
    }
    cursor = manifest;
    while ((line = C2ApkNextManifestLine(&cursor)) != 0) {
        line = C2ApkTrimManifestLine(line);
        if (C2ApkManifestLineIsSkippable(line)) {
            continue;
        }
        if (!C2ApkManifestLineIsBundledPath(line)) {
            invalid = 1;
            continue;
        }
        copied++;
    }
    if (out_invalid != 0) {
        *out_invalid = invalid;
    }
    return copied;
}

#ifdef __cplusplus
}
#endif

#endif /* CARPOCALYPSE2_SDL3_ANDROID_DATA_LAYOUT_H */
