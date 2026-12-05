#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <signal.h>
#include <string.h>
#if defined(_WIN32)
#include <windows.h>
#endif
#if defined(SDL_PLATFORM_ANDROID)
#include <unistd.h>
#endif

#include "sdl3.h"
#include "sdl3_android_data.h"
#include "sdl3_android_display.h"
#include "sdl3_hwrend.h"
#include "sdl3_platform.h"

#include "errors.h"
#include "globvars.h"
#include "loading.h"
#include "main.h"
#include "pedestrn.h"

extern int carpocalypse2_MenuQuitRequested(void);
extern void carpocalypse2_RequestQuit(void);

#if defined(_MSC_VER) && defined(_M_X64) && !defined(_M_ARM64EC)
/* ASUS GPU Tweak's OSD (GTIII-OSD64-VK.dll) is injected into every window and
 * allocates 100MB on each Vulkan present without freeing it.
 * MSVC x64 only: the name check uses SEH (__try/__except), and the hook
 * patches LdrLoadDll with an x86-64 absolute jump over a known x64 prologue,
 * so MinGW, 32-bit, ARM64 and ARM64EC (which also defines _M_X64) Windows
 * builds leave ntdll alone. */
typedef long NTSTATUS;
typedef struct {
    unsigned short Length;
    unsigned short MaximumLength;
    wchar_t* Buffer;
} carpocalypse2_UnicodeString;
typedef NTSTATUS(NTAPI* carpocalypse2_LdrLoadDll)(wchar_t*, unsigned long*, carpocalypse2_UnicodeString*, void**);
static carpocalypse2_LdrLoadDll gCarpocalypse2_RealLdrLoadDll;

static int carpocalypse2_IsGpuTweakOsd(carpocalypse2_UnicodeString* name) {
    int i, n;
    if (name == NULL || name->Buffer == NULL || name->Length < 10 || name->Length > 1024) {
        return 0;
    }
    n = (int)(name->Length / 2);
    __try {
        for (i = 0; i + 4 < n; i++) {
            wchar_t c = name->Buffer[i];
            if (c != L'G' && c != L'g') {
                continue;
            }
            if ((name->Buffer[i + 1] == L'T' || name->Buffer[i + 1] == L't') && name->Buffer[i + 2] == L'I' && name->Buffer[i + 3] == L'I' && name->Buffer[i + 4] == L'I') {
                return 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
    return 0;
}

static NTSTATUS NTAPI carpocalypse2_LdrLoadDllHook(wchar_t* path, unsigned long* flags, carpocalypse2_UnicodeString* name, void** out) {
    if (carpocalypse2_IsGpuTweakOsd(name)) {
        return (NTSTATUS)0xC0000135; /* STATUS_DLL_NOT_FOUND */
    }
    return gCarpocalypse2_RealLdrLoadDll(path, flags, name, out);
}

static void carpocalypse2_BlockGpuTweakOsd(void) {
    BYTE* target;
    BYTE* tramp;
    DWORD old;
    /* First 18 bytes of this ntdll build have no RIP-relative instruction.
     * shortcut: if a Windows update changes LdrLoadDll's prologue, skip the block. */
    static const BYTE kPrologue[18] = {
        0x4c, 0x8b, 0xdc, 0x49, 0x89, 0x5b, 0x10, 0x56, 0x57, 0x41, 0x56,
        0x48, 0x81, 0xec, 0xd0, 0x00, 0x00, 0x00
    };

    target = (BYTE*)GetProcAddress(GetModuleHandleA("ntdll.dll"), "LdrLoadDll");
    if (target == NULL || memcmp(target, kPrologue, sizeof(kPrologue)) != 0) {
        return;
    }
    tramp = (BYTE*)VirtualAlloc(NULL, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (tramp == NULL) {
        return;
    }
    memcpy(tramp, target, sizeof(kPrologue));
    tramp[18] = 0xFF;
    tramp[19] = 0x25;
    *(int*)(tramp + 20) = 0;
    *(void**)(tramp + 24) = target + sizeof(kPrologue);
    gCarpocalypse2_RealLdrLoadDll = (carpocalypse2_LdrLoadDll)tramp;
    if (!VirtualProtect(target, sizeof(kPrologue), PAGE_EXECUTE_READWRITE, &old)) {
        return;
    }
    target[0] = 0xFF;
    target[1] = 0x25;
    *(int*)(target + 2) = 0;
    *(void**)(target + 6) = (void*)carpocalypse2_LdrLoadDllHook;
    target[14] = target[15] = target[16] = target[17] = 0x90;
    VirtualProtect(target, sizeof(kPrologue), old, &old);
    FlushInstructionCache(GetCurrentProcess(), target, sizeof(kPrologue));
}
#endif

static void carpocalypse2_SignalHandler(int sig) {
    (void)sig;
    carpocalypse2_RequestQuit();
}

#if defined(SDL_PLATFORM_ANDROID)
// Android starts an app with "/" as the working directory, which is
// read-only, and the engine resolves everything against the working
// directory: PDBuildAppPath() below is SDL_GetCurrentDirectory() + "DATA",
// MUSIC/TrackNN.ogg is opened relative to it, and DATA/OPTIONS.TXT,
// DATA/SAVEDGAMES.ARS and DIAGNOST.TXT are written back into the same tree.
// So the process has to chdir into storage it owns before GameMain runs.
//
// Prefer the app's own external files directory
// (/storage/emulated/0/Android/data/com.carpocalypse2.game/files): it needs
// no storage permission and it is where the APK's install notes tell the
// player to push retail DATA/ and MUSIC/ with adb when not using the
// synthesised tree bundled in the APK. Fall back to the internal files
// directory if the external one cannot be entered (unmounted card, locked
// profile). After chdir, carpocalypse2_EnsureAndroidBundledData() (in
// sdl3_android_data.c — platform/SDL3 glue only) extracts APK assets into
// DATA/ on first run when none is present.
//
// SDL_CreateDirectory() makes exactly one level and reports an
// already-present directory as a failure, so walk the path creating each
// level and ignore those returns: chdir() is what decides.
static int carpocalypse2_TryDataDir(const char *root) {
    char buf[1024];
    char *p;
    size_t len;

    len = SDL_strlen(root);
    if (len == 0 || len >= sizeof(buf)) {
        return 0;
    }
    SDL_memcpy(buf, root, len + 1);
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

static int carpocalypse2_EnterAndroidDataDir(void) {
    const char *root;

    // Called after SDL_Init: both accessors go through SDL's JNI binding.
    root = SDL_GetAndroidExternalStoragePath();
    if (root != NULL && carpocalypse2_TryDataDir(root)) {
        return 1;
    }
    root = SDL_GetAndroidInternalStoragePath();
    if (root != NULL && carpocalypse2_TryDataDir(root)) {
        return 1;
    }
    return 0;
}
#endif

int main(int argc, char *argv[]) {
    int i;
    char *path;

#if defined(_MSC_VER) && defined(_M_X64) && !defined(_M_ARM64EC)
    carpocalypse2_BlockGpuTweakOsd();
#endif
    signal(SIGINT, carpocalypse2_SignalHandler);
    signal(SIGTERM, carpocalypse2_SignalHandler);

    gAFE = 0;
    SetDefaultPedFolderNames();
    for (i = 1; i < argc; i++) {
        if (SDL_strcmp(argv[i], "-NOCUTSCENE") == 0 || SDL_strcmp(argv[i], "-NOCUTSCENES") == 0) {
            gNoCutscenes = 1;
        } else if (SDL_strcmp(argv[i], "-ZOMBIE") == 0) {
            ConfigurePedZombiePaths();
        } else if (SDL_strcmp(argv[i], "-BLOOD") == 0) {
            ConfigurePedBloodPaths();
        } else if (SDL_strcmp(argv[i], "-ALIEN") == 0) {
            ConfigurePedAlienPaths();
        } else if (SDL_strcmp(argv[i], "-AFE") == 0) {
            gAFE = 1;
//        } else if (SDL_strcmp(argv[i], "-SCALEMOUSE") == 0) {
//            gScaleMouse = 1;
        } else {
            dr_dprintf("Unknown argument: \"%s\"", argv[i]);
            return 1;
        }
    }

    // Before the first path lookup: on Android this chdirs into the data
    // directory, and SDL_GetCurrentDirectory() below must report where the
    // game actually runs from afterwards.
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_Init failed (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL_Init failed", SDL_GetError(), NULL);
        return 1;
    }

#if defined(SDL_PLATFORM_ANDROID)
    if (!carpocalypse2_EnterAndroidDataDir()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "No writable data directory (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "carpocalypse2",
            "No writable data directory on this device.", NULL);
        SDL_Quit();
        return 1;
    }
    /* Platform/SDL3 glue only: extract synthesised DATA from APK assets when
     * the writable tree has none yet (see sdl3_android_data.c). */
    if (!carpocalypse2_EnsureAndroidBundledData()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to extract bundled DATA (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "carpocalypse2",
            "Failed to extract bundled game data from the APK.", NULL);
        SDL_Quit();
        return 1;
    }
#endif

    path = SDL_GetCurrentDirectory();
    if (path == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_GetCurrentDirectory() failed (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL_GetCurrentDirectory failed", SDL_GetError(), NULL);
        SDL_Quit();
        return 1;
    }
    SDL_strlcpy(gPathNetworkIni, path, SDL_arraysize(gPathNetworkIni));
#if defined(SDL_PLATFORM_ANDROID)
    /* Strip a trailing slash so PathCat does not produce files//DATA/... */
    {
        size_t n = SDL_strlen(gPathNetworkIni);
        while (n > 1 && (gPathNetworkIni[n - 1] == '/' || gPathNetworkIni[n - 1] == '\\')) {
            gPathNetworkIni[--n] = '\0';
        }
    }
#endif
    SDL_free(path);

    g_PerformanceFrequency = SDL_GetPerformanceFrequency();

    {
        /* C2_RESOLUTION=WxH sets the starting window size (e.g. 1920x1080); C2_FULLSCREEN=1 starts in
         * borderless desktop fullscreen. The game still works in 640x480 coordinates: hardware renderers
         * draw the 3D at the window's pixel size and scale the 2D, so this only changes the output.
         *
         * Android: always immersive fullscreen at the device native pixel size (landscape). Race /
         * gameplay may Hor+ fill that aspect when widescreen is on; frontend menus stay in a 4:3
         * pillar/letterbox (C2GLUIRect) and are never stretched. */
        int win_w = 640, win_h = 480;
        const char* res = SDL_getenv("C2_RESOLUTION");
        SDL_WindowFlags flags = carpocalypse2_RendererWindowFlags();

#if defined(SDL_PLATFORM_ANDROID)
        {
            SDL_DisplayID display = SDL_GetPrimaryDisplay();
            const SDL_DisplayMode* dm = NULL;
            int display_w = 0;
            int display_h = 0;
            int want_fs = 1;

            /* Immersive fullscreen must not also be RESIZABLE: on API 35/36 that
             * combination races SurfaceView teardown during sensorLandscape and
             * leaves Vulkan/GLES presenting black. */
            if (display != 0) {
                dm = SDL_GetCurrentDisplayMode(display);
                if (dm == NULL) {
                    dm = SDL_GetDesktopDisplayMode(display);
                }
            }
            if (dm != NULL) {
                display_w = dm->w;
                display_h = dm->h;
            }
            C2AndroidLaunchWindow(display_w, display_h, res, &win_w, &win_h, &want_fs);
            if (want_fs) {
                flags |= SDL_WINDOW_FULLSCREEN;
            }
            SDL_Log("carpocalypse2: Android launch %dx%d fullscreen (native display %dx%d)",
                win_w, win_h, display_w, display_h);
        }
#else
        {
            const char* fs = SDL_getenv("C2_FULLSCREEN");

            flags |= SDL_WINDOW_RESIZABLE;
            if (res != NULL && SDL_sscanf(res, "%dx%d", &win_w, &win_h) != 2) {
                win_w = 640;
                win_h = 480;
            }
            if (win_w < 320 || win_h < 240) {
                win_w = 640;
                win_h = 480;
            }
            if (fs != NULL && SDL_atoi(fs) > 0) {
                /* shortcut: desktop resolution only, no exclusive mode switch; add SDL_SetWindowFullscreenMode if needed. */
                flags |= SDL_WINDOW_FULLSCREEN;
            }
        }
#endif
        g_SDL_Window = SDL_CreateWindow("carpocalypse2", win_w, win_h, flags);
    }
    if (g_SDL_Window == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateWindow failed (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL_CreateWindow failed", SDL_GetError(), NULL);
        SDL_Quit();
        return 1;
    }
#if defined(SDL_PLATFORM_ANDROID)
    /* Reinforce immersive fullscreen, then wait until the SurfaceView reports
     * a stable landscape pixel size. Opening sdl3gpurend against a still-portrait
     * or mid-rotation buffer is a common Android 16 black-screen path. */
    if (!SDL_SetWindowFullscreen(g_SDL_Window, true)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "SDL_SetWindowFullscreen failed (%s)", SDL_GetError());
    }
    {
        int i;
        int px_w = 0;
        int px_h = 0;
        int stable = 0;
        int last_w = -1;
        int last_h = -1;

        for (i = 0; i < 90; i++) {
            SDL_PumpEvents();
            SDL_GetWindowSizeInPixels(g_SDL_Window, &px_w, &px_h);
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
        SDL_Log("carpocalypse2: Android surface ready %dx%d after %d waits (stable=%d)",
            px_w, px_h, i, stable);
    }
#endif
    gHWnd = g_SDL_Window;

    const char* args[] = { "carpocalypse2", NULL };

    GameMain(1, args);

    SDL_Quit();
    return 0;
}
