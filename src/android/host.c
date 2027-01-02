/* What the port asks of the device it runs on (src/port/sdl3/host.h), answered for Android. */
#include "sdl3/host.h"

#include "first_run_data.h"
#include "launch_window.h"

#include <unistd.h>

const tHost gHost = {
    /* sdl3gpurend prefers the MAILBOX present mode, which does not wait for the screen. At 100 the processors race each
     * other at the panel's resolution and stumble over file access and garbage collection. */
    .frame_cap = 60,
    /* 800x600, widened to the panel's shape: 2400x1080 gives 1333x600, 3.2 times fewer pixels. A phone has as many
     * pixels as a computer's screen, but a fraction of its fill rate and memory bandwidth, and every fragment of the
     * BRender shader can `discard` (colour key), which turns off the early depth test of these GPUs. The cost is per
     * pixel, so this is the one lever that scales with the panel. The game's own 2D is 640x480, so the HUD and the menus
     * are still enlarged, never shrunk. */
    .render_max_height = 600,
    /* The window's surface belongs to the first API that asks. Without this flag EGL gets it, and Vulkan's claim then
     * fails with NATIVE_WINDOW_IN_USE, or worse, shows black. */
    .sdl3gpu_window_flags = SDL_WINDOW_VULKAN,
    .gl_profile = SDL_GL_CONTEXT_PROFILE_ES,
    .gl_major = 3,
    .gl_minor = 0,
    .touch_controls = 1,
    /* The files that the APK unpacks have the original's upper-case names. Reading every directory on the way to a file
     * that is not there freezes the picture for tens to hundreds of milliseconds here, whenever the game looks for an
     * optional one, and an app may not read all of them, which cuts the search for a directory short.
     * CARPOCALYPSE2_CASEFIX=1 still turns it on for files, for data with lower-case names (sdl3_casefix.c). */
    .match_path_case = 0,
};

/* Makes pRoot, and the directories above it, and enters it. SDL_CreateDirectory() would make those above too, but gives up
 * at the first one it cannot make. Here every level gets its try and no result matters: chdir() decides. */
static int EnterDirectory(const char* pRoot) {
    char buf[1024];
    char* p;
    size_t len;

    len = SDL_strlen(pRoot);
    if (len == 0 || len >= sizeof(buf)) {
        return 0;
    }
    SDL_memcpy(buf, pRoot, len + 1);
    for (p = buf + 1; *p != '\0'; p++) {
        if (*p == '/') {
            *p = '\0';
            SDL_CreateDirectory(buf);
            *p = '/';
        }
    }
    SDL_CreateDirectory(buf);
    return chdir(buf) == 0;
}

/* Android starts an app with "/" as the working directory, which is read-only, and the game resolves everything against
 * the working directory: PDBuildAppPath() is SDL_GetCurrentDirectory() + "DATA", MUSIC/TrackNN.ogg is opened relative to
 * it, and DATA/OPTIONS.TXT, DATA/SAVEDGAMES.ARS and DIAGNOST.TXT are written back into the same tree. So the process
 * has to enter storage it owns before the game starts.
 *
 * Prefer the app's own external files directory (/storage/emulated/0/Android/data/com.carpocalypse2.game/files): it
 * needs no storage permission, and it is where the APK's install notes tell the player to push retail DATA/ and MUSIC/
 * with adb. Fall back to the internal files directory if the external one cannot be entered (unmounted card, locked
 * profile). SDL knows both only after SDL_Init(). */
static int EnterFilesDirectory(void) {
    const char* root = SDL_GetAndroidExternalStoragePath();

    if (root != NULL && EnterDirectory(root)) {
        return 1;
    }
    root = SDL_GetAndroidInternalStoragePath();
    return root != NULL && EnterDirectory(root);
}

int Host_PrepareData(void) {
    if (!EnterFilesDirectory()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "No writable data directory (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "carpocalypse2",
            "No writable data directory on this device.", NULL);
        return 0;
    }
    if (!carpocalypse2_EnsureAndroidBundledData()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to extract bundled DATA (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "carpocalypse2",
            "Failed to extract bundled game data from the APK.", NULL);
        return 0;
    }
    return 1;
}

/* Always fullscreen, at the panel's own pixel size, lying on its side; C2_RESOLUTION replaces the size. Never
 * SDL_WINDOW_RESIZABLE: on API 35 and 36 that and fullscreen race each other to take down the surface while the screen
 * turns, and Vulkan and GLES then show black. */
void Host_LaunchWindow(int* pWidth, int* pHeight, SDL_WindowFlags* pFlags) {
    SDL_DisplayID display = SDL_GetPrimaryDisplay();
    const SDL_DisplayMode* mode = NULL;
    int display_w = 0;
    int display_h = 0;
    int fullscreen = 1;

    if (display != 0) {
        mode = SDL_GetCurrentDisplayMode(display);
        if (mode == NULL) {
            mode = SDL_GetDesktopDisplayMode(display);
        }
    }
    if (mode != NULL) {
        display_w = mode->w;
        display_h = mode->h;
    }
    C2AndroidLaunchWindow(display_w, display_h, SDL_getenv("C2_RESOLUTION"), pWidth, pHeight, &fullscreen);
    if (fullscreen) {
        *pFlags |= SDL_WINDOW_FULLSCREEN;
    }
    SDL_Log("carpocalypse2: Android launch %dx%d fullscreen (native display %dx%d)",
        *pWidth, *pHeight, display_w, display_h);
}

/* Asks for fullscreen once more, then waits until the surface has kept a landscape size for a few frames. Opening
 * sdl3gpurend on one that still stands upright, or is being turned, is a common way to a black screen on Android 16. */
void Host_WindowCreated(SDL_Window* pWindow) {
    int i;
    int px_w = 0;
    int px_h = 0;
    int stable = 0;
    int last_w = -1;
    int last_h = -1;

    if (!SDL_SetWindowFullscreen(pWindow, true)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "SDL_SetWindowFullscreen failed (%s)", SDL_GetError());
    }
    for (i = 0; i < 90; i++) {
        SDL_PumpEvents();
        SDL_GetWindowSizeInPixels(pWindow, &px_w, &px_h);
        if (C2AndroidWindowPixelsReady(px_w, px_h) && px_w == last_w && px_h == last_h) {
            stable++;
            if (stable >= 3) {
                break;
            }
        } else {
            stable = 0;
        }
        last_w = px_w;
        last_h = px_h;
        SDL_Delay(16);
    }
    SDL_Log("carpocalypse2: Android surface ready %dx%d after %d waits (stable=%d)", px_w, px_h, i, stable);
}

int Host_ShowsRacePanel(void) {
    return 0;
}
