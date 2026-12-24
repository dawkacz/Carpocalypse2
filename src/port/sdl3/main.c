#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <signal.h>
#include <string.h>
#if defined(_WIN32)
#include <windows.h>
#endif

#include "host.h"
#include "sdl3.h"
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

    // Before the first path lookup: Host_PrepareData() needs SDL and can change
    // the current directory, and SDL_GetCurrentDirectory() below must report
    // where the game actually runs from afterwards.
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_Init failed (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL_Init failed", SDL_GetError(), NULL);
        return 1;
    }

    if (!Host_PrepareData()) {
        SDL_Quit();
        return 1;
    }

    path = SDL_GetCurrentDirectory();
    if (path == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_GetCurrentDirectory() failed (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL_GetCurrentDirectory failed", SDL_GetError(), NULL);
        SDL_Quit();
        return 1;
    }
    SDL_strlcpy(gPathNetworkIni, path, SDL_arraysize(gPathNetworkIni));
    SDL_free(path);

    g_PerformanceFrequency = SDL_GetPerformanceFrequency();

    {
        /* The game still works in 640x480 coordinates: hardware renderers draw the 3D at the window's pixel size and
         * scale the 2D, so the window's size only changes the output. */
        int win_w, win_h;
        SDL_WindowFlags flags = carpocalypse2_RendererWindowFlags();

        Host_LaunchWindow(&win_w, &win_h, &flags);
        g_SDL_Window = SDL_CreateWindow("carpocalypse2", win_w, win_h, flags);
    }
    if (g_SDL_Window == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateWindow failed (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL_CreateWindow failed", SDL_GetError(), NULL);
        SDL_Quit();
        return 1;
    }
    Host_WindowCreated(g_SDL_Window);
    gHWnd = g_SDL_Window;

    const char* args[] = { "carpocalypse2", NULL };

    GameMain(1, args);

    SDL_Quit();
    return 0;
}
