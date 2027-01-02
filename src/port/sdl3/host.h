#ifndef C2_HOST_H
#define C2_HOST_H

/* What depends on the kind of device the game runs on. The rest of this directory asks here and knows no device by
 * name. host_desktop.c answers for computers, src/android/host.c for Android, src/n3ds/host.c for
 * the Nintendo 3DS; src/CMakeLists.txt builds one of them. */

#include <SDL3/SDL.h>

typedef struct tHost {
    int frame_cap;         /* frames per second when C2_TEST_FPS is not set. The game records one action-replay frame for
                            * each frame it draws and was timed for at most 100 */
    int render_max_height; /* sdl3gpurend draws at most this many lines when neither C2_RENDER_SCALE nor C2_RENDER_HEIGHT
                            * is set, and stretches the picture over the window; 0: as many as the window has */
    SDL_WindowFlags sdl3gpu_window_flags; /* what the window needs from the start for sdl3gpurend */
    SDL_GLProfile gl_profile;             /* the OpenGL context that glrend gets */
    int gl_major, gl_minor;
    int touch_controls;  /* nonzero: the on-screen controls are on when C2_TOUCH_CONTROLS is not set */
    int match_path_case; /* nonzero: a file or directory that is not found is looked for in any mix of upper and lower case */
} tHost;

extern const tHost gHost;

/* Makes the directory that holds the game's DATA the current one, and fills it if that is this device's way. SDL is
 * running. Returns 0 when the game cannot start; the player has been told why. */
int Host_PrepareData(void);

/* The size to open the window with, in *pWidth and *pHeight, and the flags to add to *pFlags. */
void Host_LaunchWindow(int* pWidth, int* pHeight, SDL_WindowFlags* pFlags);

/* Runs once the window exists, before a renderer uses it. Returns when the window has its final size. */
void Host_WindowCreated(SDL_Window* pWindow);

/* Nonzero while a second screen of the device shows the map and the numbers of the race, so that the game's own screen can
 * do without them. */
int Host_ShowsRacePanel(void);

#endif
