#ifndef C2_LAUNCHER_CHOICES_H
#define C2_LAUNCHER_CHOICES_H

/* What the launcher's lists offer. C without FLTK, so that tests/port/display_tests.c can check that the game takes
 * every value. */

/* Window sizes, for C2_RESOLUTION. */
static const char* const kLauncher_sizes[] = {
    "640x480", "800x600", "1024x768", "1280x720", "1280x960", "1600x900", "1920x1080", "2560x1440", "3840x2160",
};

/* Renderers: the name in the list, and the value for C2_RENDERER. The software renderer is not here, because its screen is
 * broken (sdl3/display_settings.h). */
static const struct {
    const char* label;
    const char* value;
} kLauncher_renderers[] = {
    { "SDL3 GPU", "sdl3gpu" },
    { "OpenGL", "gl" },
};

#endif
