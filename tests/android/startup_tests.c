/* Tests for how the game starts on Android (src/android/host.c, first_run_data.c, apk_manifest.h, launch_window.h).
 *
 * The files run here for real, on a computer: this suite includes them under other names, and stands in for the few SDL
 * functions that need a phone. The phone has two storage folders, "external" and "internal", and the files packed in the
 * APK, all three in a folder of this suite's own. As in SDL 3.4, SDL_LoadFile and SDL_GetPathInfo with a relative path
 * look in the internal folder and then in the APK, whatever the current directory is. */
#include "test_harness.h"

#include <SDL3/SDL.h>

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define TEST_FOLDER "c2_startup_tests"

static char g_home[1024];     /* where the suite was started */
static char g_external[1200]; /* the phone's external storage; "" when it has none */
static char g_internal[1200];
static char g_apk[1200];

/* What the player was told last. */
static char g_message[256];

/* The sizes that the window reports, one after the other; the last one stays. */
static const SDL_Point* g_window_sizes;
static int g_window_size_count;
static int g_window_asks;
static int g_fullscreen_asks;

/* The screen's size, or 0. */
static SDL_DisplayMode g_screen;

static const char* Phone_ExternalStoragePath(void) {
    return g_external[0] != '\0' ? g_external : NULL;
}

static const char* Phone_InternalStoragePath(void) {
    return g_internal[0] != '\0' ? g_internal : NULL;
}

/* Writes the path that SDL would use for pPath: itself, or the first of internal storage and APK that has it. */
static int Phone_FindPath(const char* pPath, char* pFound, size_t pSize) {
    struct stat st;

    if (pPath[0] == '/') {
        snprintf(pFound, pSize, "%s", pPath);
        return stat(pFound, &st) == 0;
    }
    snprintf(pFound, pSize, "%s/%s", g_internal, pPath);
    if (stat(pFound, &st) == 0) {
        return 1;
    }
    snprintf(pFound, pSize, "%s/%s", g_apk, pPath);
    return stat(pFound, &st) == 0;
}

static void* Phone_LoadFile(const char* pPath, size_t* pSize) {
    char found[2400];

    return Phone_FindPath(pPath, found, sizeof(found)) ? SDL_LoadFile(found, pSize) : NULL;
}

static bool Phone_GetPathInfo(const char* pPath, SDL_PathInfo* pInfo) {
    char found[2400];

    return Phone_FindPath(pPath, found, sizeof(found)) && SDL_GetPathInfo(found, pInfo);
}

static bool Phone_ShowSimpleMessageBox(SDL_MessageBoxFlags pFlags, const char* pTitle, const char* pMessage, SDL_Window* pWindow) {
    (void)pFlags, (void)pTitle, (void)pWindow;
    snprintf(g_message, sizeof(g_message), "%s", pMessage);
    return true;
}

static SDL_DisplayID Phone_GetPrimaryDisplay(void) {
    return g_screen.w != 0 ? 1 : 0;
}

static const SDL_DisplayMode* Phone_GetDisplayMode(SDL_DisplayID pDisplay) {
    (void)pDisplay;
    return &g_screen;
}

static bool Phone_SetWindowFullscreen(SDL_Window* pWindow, bool pOn) {
    (void)pWindow;
    g_fullscreen_asks += pOn;
    return true;
}

static bool Phone_GetWindowSizeInPixels(SDL_Window* pWindow, int* pWidth, int* pHeight) {
    int i = g_window_asks < g_window_size_count ? g_window_asks : g_window_size_count - 1;

    (void)pWindow;
    *pWidth = g_window_sizes[i].x;
    *pHeight = g_window_sizes[i].y;
    g_window_asks++;
    return true;
}

static void Phone_Nothing(void) {
}

static void Phone_Delay(Uint32 pMilliseconds) {
    (void)pMilliseconds;
}

#define SDL_GetAndroidExternalStoragePath Phone_ExternalStoragePath
#define SDL_GetAndroidInternalStoragePath Phone_InternalStoragePath
#define SDL_LoadFile Phone_LoadFile
#define SDL_GetPathInfo Phone_GetPathInfo
#define SDL_ShowSimpleMessageBox Phone_ShowSimpleMessageBox
#define SDL_GetPrimaryDisplay Phone_GetPrimaryDisplay
#define SDL_GetCurrentDisplayMode Phone_GetDisplayMode
#define SDL_SetWindowFullscreen Phone_SetWindowFullscreen
#define SDL_GetWindowSizeInPixels Phone_GetWindowSizeInPixels
#define SDL_PumpEvents Phone_Nothing
#define SDL_Delay Phone_Delay

/* The port has its own functions of these names, for the machine that the suite runs on. */
#define gHost gAndroid_host
#define Host_PrepareData Android_PrepareData
#define Host_LaunchWindow Android_LaunchWindow
#define Host_WindowCreated Android_WindowCreated
#define Host_ShowsRacePanel Android_ShowsRacePanel
#define carpocalypse2_EnsureAndroidBundledData Android_EnsureBundledData

#include "android/first_run_data.c"
#include "android/host.c"

/* Invariant: Android launch uses native landscape pixels + fullscreen; optional
 * C2_RESOLUTION overrides size; portrait metrics are swapped to landscape. */
static void test_launch_window_policy(void) {
    int w = 0;
    int h = 0;
    int fs = 0;

    C2AndroidLaunchWindow(1920, 1080, NULL, &w, &h, &fs);
    ExpectInt("native 1080p width", w, 1920);
    ExpectInt("native 1080p height", h, 1080);
    ExpectInt("always fullscreen", fs, 1);

    C2AndroidLaunchWindow(1080, 2400, NULL, &w, &h, &fs);
    ExpectInt("portrait metrics swap to landscape width", w, 2400);
    ExpectInt("portrait metrics swap to landscape height", h, 1080);
    ExpectInt("portrait-swap still fullscreen", fs, 1);

    C2AndroidLaunchWindow(1920, 1080, "1280x720", &w, &h, &fs);
    ExpectInt("C2_RESOLUTION override width", w, 1280);
    ExpectInt("C2_RESOLUTION override height", h, 720);

    C2AndroidLaunchWindow(0, 0, NULL, &w, &h, &fs);
    ExpectInt("unknown display falls back width", w, 640);
    ExpectInt("unknown display falls back height", h, 480);

    C2AndroidLaunchWindow(100, 100, "bad", &w, &h, &fs);
    ExpectInt("tiny/invalid falls back width", w, 640);
    ExpectInt("tiny/invalid falls back height", h, 480);

    ExpectInt("ready landscape pixels", C2AndroidWindowPixelsReady(2400, 1080), 1);
    ExpectInt("reject portrait pixels", C2AndroidWindowPixelsReady(1080, 2400), 0);
    ExpectInt("reject tiny pixels", C2AndroidWindowPixelsReady(16, 16), 0);
}

/* Invariant: APK manifest parser skips comments/blanks, requires DATA/ paths, counts copyable rows. */
static void test_apk_manifest_line_policy(void) {
    char buf[] = "# header\n\nDATA/a.txt\r\n  DATA/b.bin\nMUSIC/skip\nDATA/c.dat\n";
    char* cursor = buf;
    char* line;
    int n = 0;
    int invalid = 0;
    char count_buf[] = "# hdr\nDATA/one\nnot-data\nDATA/two\n";

    ExpectTrue("manifest name constant", strcmp(C2_APK_MANIFEST_NAME, "C2_APK_DATA_MANIFEST.txt") == 0);
    ExpectTrue("stamp asset constant", strcmp(C2_APK_STAMP_ASSET, "C2_APK_DATA_STAMP.txt") == 0);
    ExpectTrue("stamp file under DATA", strcmp(C2_APK_STAMP_FILE, "DATA/.c2_apk_testdata") == 0);

    while ((line = C2ApkNextManifestLine(&cursor)) != NULL) {
        line = C2ApkTrimManifestLine(line);
        if (C2ApkManifestLineIsSkippable(line)) {
            continue;
        }
        if (C2ApkManifestLineIsDataPath(line)) {
            n++;
        }
    }
    ExpectInt("three DATA paths from mixed manifest", n, 3);

    ExpectInt("count with invalid line", C2ApkCountManifestDataPaths(count_buf, &invalid), 2);
    ExpectInt("invalid non-DATA flagged", invalid, 1);

    ExpectInt("null path reject", C2ApkManifestLineIsDataPath(NULL), 0);
    ExpectInt("empty skippable", C2ApkManifestLineIsSkippable(""), 1);
    ExpectInt("comment skippable", C2ApkManifestLineIsSkippable("# x"), 1);
    ExpectInt("DATA root is path", C2ApkManifestLineIsDataPath("DATA/x"), 1);
    ExpectInt("data lower case reject", C2ApkManifestLineIsDataPath("data/x"), 0);

    /* MUSIC/ tracks are bundled next to DATA/; anything else (including MUSIC without the slash) is refused. */
    ExpectInt("MUSIC root is music path", C2ApkManifestLineIsMusicPath("MUSIC/Track02.ogg"), 1);
    ExpectInt("MUSIC is not a DATA path", C2ApkManifestLineIsDataPath("MUSIC/Track02.ogg"), 0);
    ExpectInt("MUSIC bundled", C2ApkManifestLineIsBundledPath("MUSIC/Track02.ogg"), 1);
    ExpectInt("DATA bundled", C2ApkManifestLineIsBundledPath("DATA/GENERAL.TXT"), 1);
    ExpectInt("bare MUSIC not bundled", C2ApkManifestLineIsBundledPath("MUSIC"), 0);
    ExpectInt("music lower case reject", C2ApkManifestLineIsMusicPath("music/Track02.ogg"), 0);
    ExpectInt("other root not bundled", C2ApkManifestLineIsBundledPath("ACTORS/x"), 0);
    ExpectInt("null music reject", C2ApkManifestLineIsMusicPath(NULL), 0);
}

/* Writes a file below the suite's folder, with the directories on the way. pText is all of it. */
static void PutFile(const char* pFolder, const char* pName, const char* pText) {
    char path[2400];
    char* p;
    FILE* f;

    snprintf(path, sizeof(path), "%s/%s", pFolder, pName);
    for (p = path + 1; (p = strchr(p, '/')) != NULL; p++) {
        *p = '\0';
        mkdir(path, 0700);
        *p = '/';
    }
    f = fopen(path, "wb");
    if (ExpectTrue("test file written", f != NULL)) {
        fputs(pText, f);
        fclose(f);
    }
}

/* The text of a file below pFolder, or "(none)". */
static const char* FileText(const char* pFolder, const char* pName) {
    static char text[256];
    char path[2400];
    size_t n;
    FILE* f;

    snprintf(path, sizeof(path), "%s/%s", pFolder, pName);
    f = fopen(path, "rb");
    if (f == NULL) {
        return "(none)";
    }
    n = fread(text, 1, sizeof(text) - 1, f);
    fclose(f);
    text[n] = '\0';
    return text;
}

static int Exists(const char* pFolder, const char* pName) {
    char path[2400];
    struct stat st;

    snprintf(path, sizeof(path), "%s/%s", pFolder, pName);
    return stat(path, &st) == 0;
}

/* A phone with nothing on it but the app, whose APK has two data files and one track. */
static void NewPhone(void) {
    carpocalypse2_RemoveTree(TEST_FOLDER);
    snprintf(g_external, sizeof(g_external), "%s/" TEST_FOLDER "/external/com.game/files", g_home);
    snprintf(g_internal, sizeof(g_internal), "%s/" TEST_FOLDER "/internal/files", g_home);
    snprintf(g_apk, sizeof(g_apk), "%s/" TEST_FOLDER "/apk", g_home);
    g_message[0] = '\0';
    PutFile(g_apk, C2_APK_MANIFEST_NAME, "# files\nDATA/GENERAL.TXT\nDATA/RACES/A/A.TXT\nMUSIC/Track02.ogg\n");
    PutFile(g_apk, C2_APK_STAMP_ASSET, "stamp");
    PutFile(g_apk, "DATA/GENERAL.TXT", "general");
    PutFile(g_apk, "DATA/RACES/A/A.TXT", "race a");
    PutFile(g_apk, "MUSIC/Track02.ogg", "track 2");
}

/* Starts the app on it: 1 if the game may go on. The app was somewhere else before. */
static int StartApp(void) {
    ExpectInt("back home", chdir(g_home), 0);
    return Android_PrepareData();
}

static void ThrowPhoneAway(void) {
    ExpectInt("back home", chdir(g_home), 0);
    carpocalypse2_RemoveTree(TEST_FOLDER);
}

/* Invariant: the first start unpacks the APK's files into the external folder, which becomes the current directory, and
 * leaves nothing half done; the second start changes nothing, whatever the player did to the files. */
static void test_first_start_unpacks_data(void) {
    NewPhone();
    if (ExpectInt("starts", StartApp(), 1)) {
        ExpectStr("in the external folder", FileText(".", "DATA/GENERAL.TXT"), "general");
    }
    ExpectStr("data", FileText(g_external, "DATA/GENERAL.TXT"), "general");
    ExpectStr("data in a deeper folder", FileText(g_external, "DATA/RACES/A/A.TXT"), "race a");
    ExpectStr("stamp", FileText(g_external, C2_APK_STAMP_FILE), "stamp");
    ExpectStr("music", FileText(g_external, "MUSIC/Track02.ogg"), "track 2");
    ExpectInt("nothing half done", Exists(g_external, C2_APK_EXTRACT_DIR), 0);
    ExpectInt("internal storage untouched", Exists(g_internal, "DATA"), 0);

    PutFile(g_external, "DATA/GENERAL.TXT", "the player's");
    ExpectInt("starts again", StartApp(), 1);
    ExpectStr("the player's file stays", FileText(g_external, "DATA/GENERAL.TXT"), "the player's");
    ExpectStr("nobody was told off", g_message, "");
    ThrowPhoneAway();
}

/* Invariant: data that the player brought, under any spelling of DATA, is never touched. */
static void test_players_data_stays(void) {
    NewPhone();
    PutFile(g_external, "Data/GENERAL.TXT", "retail");
    ExpectInt("starts", StartApp(), 1);
    ExpectStr("the player's file stays", FileText(g_external, "Data/GENERAL.TXT"), "retail");
    ExpectInt("no second folder", Exists(g_external, "DATA"), 0);
    ExpectInt("no stamp", Exists(g_external, "Data/.c2_apk_testdata"), 0);
    ThrowPhoneAway();
}

/* Invariant: an installation that has its data but no music, because the APK had none at the time or the player brought
 * only DATA, gets the APK's tracks, and keeps its data. Music that is there stays as it is. */
static void test_missing_music_is_added(void) {
    NewPhone();
    PutFile(g_external, "DATA/GENERAL.TXT", "retail");
    ExpectInt("starts", StartApp(), 1);
    ExpectStr("the APK's track", FileText(g_external, "MUSIC/Track02.ogg"), "track 2");
    ExpectStr("the player's data stays", FileText(g_external, "DATA/GENERAL.TXT"), "retail");
    ExpectInt("no more data", Exists(g_external, "DATA/RACES"), 0);
    ExpectInt("nothing half done", Exists(g_external, C2_APK_EXTRACT_DIR), 0);

    PutFile(g_external, "MUSIC/Track02.ogg", "the player's");
    ExpectInt("starts again", StartApp(), 1);
    ExpectStr("the player's track stays", FileText(g_external, "MUSIC/Track02.ogg"), "the player's");
    ThrowPhoneAway();
}

/* Invariant: a player who brought only music keeps it, and gets the APK's data. */
static void test_players_music_stays(void) {
    NewPhone();
    PutFile(g_external, "MUSIC/Track02.ogg", "the player's");
    ExpectInt("starts", StartApp(), 1);
    ExpectStr("the player's track stays", FileText(g_external, "MUSIC/Track02.ogg"), "the player's");
    ExpectStr("the APK's data", FileText(g_external, "DATA/GENERAL.TXT"), "general");
    ThrowPhoneAway();
}

/* Invariant: without external storage the game lives in the internal folder; without both it does not start, and says
 * so. */
static void test_which_storage(void) {
    NewPhone();
    g_external[0] = '\0';
    ExpectInt("starts", StartApp(), 1);
    ExpectStr("in the internal folder", FileText(g_internal, "DATA/GENERAL.TXT"), "general");

    NewPhone();
    g_external[0] = g_internal[0] = '\0';
    ExpectInt("does not start", StartApp(), 0);
    ExpectStr("says why", g_message, "No writable data directory on this device.");
    ThrowPhoneAway();
}

/* Invariant: an APK without data (--no-bundled-data) starts the game, which then asks for its files itself. */
static void test_apk_without_data(void) {
    NewPhone();
    ExpectInt("list removed", chdir(g_apk) == 0 && unlink(C2_APK_MANIFEST_NAME) == 0, 1);
    ExpectInt("starts", StartApp(), 1);
    ExpectInt("made no DATA", Exists(g_external, "DATA"), 0);
    ThrowPhoneAway();
}

/* Invariant: when a file is missing from the APK, or its list names a path outside DATA and MUSIC, the game does not
 * start, says so, and leaves no DATA that the next start would take for a complete one. */
static void test_broken_apk(void) {
    NewPhone();
    PutFile(g_apk, C2_APK_MANIFEST_NAME, "DATA/GENERAL.TXT\nDATA/MISSING.TXT\n");
    ExpectInt("missing file: does not start", StartApp(), 0);
    ExpectStr("missing file: says why", g_message, "Failed to extract bundled game data from the APK.");
    ExpectInt("missing file: no DATA", Exists(g_external, "DATA"), 0);
    ExpectInt("missing file: nothing half done", Exists(g_external, C2_APK_EXTRACT_DIR), 0);

    PutFile(g_apk, C2_APK_MANIFEST_NAME, "DATA/GENERAL.TXT\n../elsewhere.txt\n");
    PutFile(g_apk, "../elsewhere.txt", "x");
    ExpectInt("path outside: does not start", StartApp(), 0);
    ExpectInt("path outside: no DATA", Exists(g_external, "DATA"), 0);
    ExpectInt("path outside: not written", Exists(g_external, "elsewhere.txt"), 0);

    PutFile(g_apk, C2_APK_MANIFEST_NAME, "DATA/GENERAL.TXT\n");
    ExpectInt("a good APK starts after that", StartApp(), 1);
    ExpectStr("and unpacks", FileText(g_external, "DATA/GENERAL.TXT"), "general");
    ThrowPhoneAway();
}

/* Invariant: what a start that was killed half way left behind does not end up in DATA. */
static void test_start_killed_half_way(void) {
    NewPhone();
    PutFile(g_external, C2_APK_EXTRACT_DIR "/DATA/LEFTOVER.TXT", "old");
    ExpectInt("starts", StartApp(), 1);
    ExpectStr("unpacked", FileText(g_external, "DATA/GENERAL.TXT"), "general");
    ExpectInt("without the leftover", Exists(g_external, "DATA/LEFTOVER.TXT"), 0);
    ExpectInt("nothing half done", Exists(g_external, C2_APK_EXTRACT_DIR), 0);

    /* The same when there is nothing to unpack. */
    PutFile(g_external, C2_APK_EXTRACT_DIR "/MUSIC/Track02.ogg", "old");
    ExpectInt("starts again", StartApp(), 1);
    ExpectInt("removed", Exists(g_external, C2_APK_EXTRACT_DIR), 0);
    ThrowPhoneAway();
}

/* Invariant: the window opens fullscreen in the size of the screen lying on its side, and is not resizable. */
static void test_opens_fullscreen(void) {
    SDL_WindowFlags flags = SDL_WINDOW_VULKAN;
    int w = 0, h = 0;

    g_screen.w = 1080;
    g_screen.h = 2400;
    Android_LaunchWindow(&w, &h, &flags);
    ExpectInt("width", w, 2400);
    ExpectInt("height", h, 1080);
    ExpectTrue("fullscreen, and the flag from before", flags == (SDL_WINDOW_VULKAN | SDL_WINDOW_FULLSCREEN));

    g_screen.w = g_screen.h = 0;
    Android_LaunchWindow(&w, &h, &flags);
    ExpectInt("no screen: width", w, 640);
    ExpectInt("no screen: height", h, 480);
}

/* Invariant: the game waits until the window lies on its side and has kept its size for three looks, and gives up after
 * 90. */
static void test_waits_for_the_surface(void) {
    static const SDL_Point turning[] = { { 1080, 2400 }, { 1080, 2400 }, { 1080, 2400 }, { 1080, 2400 }, { 1080, 2400 }, { 2400, 1000 }, { 2400, 1080 } };
    static const SDL_Point upright[] = { { 1080, 2400 } };

    g_window_sizes = turning;
    g_window_size_count = 7;
    g_window_asks = g_fullscreen_asks = 0;
    Android_WindowCreated(NULL);
    ExpectInt("asks for fullscreen again", g_fullscreen_asks, 1);
    ExpectInt("final size, and the same three times more", g_window_asks, 10);

    g_window_sizes = upright;
    g_window_size_count = 1;
    g_window_asks = 0;
    Android_WindowCreated(NULL);
    ExpectInt("gives up", g_window_asks, 90);
}

/* Invariant: a phone draws at most 600 lines and 60 frames per second, has the on-screen controls, an OpenGL ES 3.0
 * context and a Vulkan window, and does not search directories for other spellings of a path. */
static void test_android_answers(void) {
    ExpectInt("frame cap", gAndroid_host.frame_cap, 60);
    ExpectInt("lines", gAndroid_host.render_max_height, 600);
    ExpectInt("on-screen controls", gAndroid_host.touch_controls, 1);
    ExpectInt("race information stays on the phone's screen", Android_ShowsRacePanel(), 0);
    ExpectInt("path as it is", gAndroid_host.match_path_case, 0);
    ExpectTrue("Vulkan window", gAndroid_host.sdl3gpu_window_flags == SDL_WINDOW_VULKAN);
    ExpectInt("OpenGL ES", gAndroid_host.gl_profile, SDL_GL_CONTEXT_PROFILE_ES);
    ExpectInt("version 3.0", gAndroid_host.gl_major * 10 + gAndroid_host.gl_minor, 30);
}

static const tC2_test g_tests[] = {
    C2_TEST(launch_window_policy),
    C2_TEST(apk_manifest_line_policy),
    C2_TEST(first_start_unpacks_data),
    C2_TEST(players_data_stays),
    C2_TEST(missing_music_is_added),
    C2_TEST(players_music_stays),
    C2_TEST(which_storage),
    C2_TEST(apk_without_data),
    C2_TEST(broken_apk),
    C2_TEST(start_killed_half_way),
    C2_TEST(opens_fullscreen),
    C2_TEST(waits_for_the_surface),
    C2_TEST(android_answers),
};

int main(int argc, char** argv) {
    if (getcwd(g_home, sizeof(g_home)) == NULL) {
        perror("getcwd");
        return 1;
    }
    SDL_UnsetEnvironmentVariable(SDL_GetEnvironment(), "C2_RESOLUTION");
    SDL_SetLogPriorities(SDL_LOG_PRIORITY_CRITICAL); /* the broken APKs are on purpose */
    return C2_RUN_TESTS("startup", g_tests, argc, argv, NULL);
}
