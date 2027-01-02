/* What host.h asks, answered for computers. */
#include "host.h"

const tHost gHost = {
    .frame_cap = 100, /* the original's own limit: it waits until a frame has taken 10 ms */
    .render_max_height = 0,
    .sdl3gpu_window_flags = 0,
#if defined(SDL_PLATFORM_IOS)
    .gl_profile = SDL_GL_CONTEXT_PROFILE_ES,
    .gl_major = 3,
    .gl_minor = 0,
#else
    .gl_profile = SDL_GL_CONTEXT_PROFILE_CORE,
    .gl_major = 3,
    .gl_minor = 2,
#endif
    .touch_controls = 0,
    .match_path_case = 1,
};

/* The game is started in the directory that holds DATA. */
int Host_PrepareData(void) {
    return 1;
}

/* C2_RESOLUTION=WxH sets the size (e.g. 1920x1080), C2_FULLSCREEN=1 opens it in borderless desktop fullscreen. */
void Host_LaunchWindow(int* pWidth, int* pHeight, SDL_WindowFlags* pFlags) {
    const char* res = SDL_getenv("C2_RESOLUTION");
    const char* fs = SDL_getenv("C2_FULLSCREEN");

    *pWidth = 640;
    *pHeight = 480;
    if (res != NULL && SDL_sscanf(res, "%dx%d", pWidth, pHeight) != 2) {
        *pWidth = 640;
        *pHeight = 480;
    }
    if (*pWidth < 320 || *pHeight < 240) {
        *pWidth = 640;
        *pHeight = 480;
    }
    *pFlags |= SDL_WINDOW_RESIZABLE;
    if (fs != NULL && SDL_atoi(fs) > 0) {
        /* shortcut: desktop resolution only, no exclusive mode switch; add SDL_SetWindowFullscreenMode if needed. */
        *pFlags |= SDL_WINDOW_FULLSCREEN;
    }
}

void Host_WindowCreated(SDL_Window* pWindow) {
    (void)pWindow;
}

int Host_ShowsRacePanel(void) {
    return 0;
}
