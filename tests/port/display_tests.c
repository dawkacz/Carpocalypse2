/* Tests for the port's display settings (src/port/sdl3): what the environment variables stand for (display_settings.h),
 * which part of the window menus and races fill (display_layout.c of glrend, which sdl3gpurend follows), and what a
 * computer answers in host.h. Android's answers are in tests/android/startup_tests.c. */
#include "render/glrend/include/brgl_display.h"
#include "sdl3/display_settings.h"
#include "sdl3/host.h"

#include "test_harness.h"

#include <SDL3/SDL.h>

/* Invariant: the default renderer is sdl3gpurend, names count in any mix of upper and lower case, and a name that is not
 * known is the software renderer. */
static void test_renderer_names(void) {
    ExpectInt("default is sdl3gpu", C2ParseRenderer(NULL), C2_RENDERER_SDL3GPU);
    ExpectInt("empty is sdl3gpu", C2ParseRenderer(""), C2_RENDERER_SDL3GPU);
    ExpectInt("gl", C2ParseRenderer("gl"), C2_RENDERER_GL);
    ExpectInt("OpenGL", C2ParseRenderer("OpenGL"), C2_RENDERER_GL);
    ExpectInt("sdl3gpu", C2ParseRenderer("sdl3gpu"), C2_RENDERER_SDL3GPU);
    ExpectInt("GPU", C2ParseRenderer("GPU"), C2_RENDERER_SDL3GPU);
    ExpectInt("vulkan", C2ParseRenderer("vulkan"), C2_RENDERER_SDL3GPU);
    ExpectInt("3dfx", C2ParseRenderer("3dfx"), C2_RENDERER_SDL3GPU);
    ExpectInt("d3d", C2ParseRenderer("d3d"), C2_RENDERER_SDL3GPU);
    ExpectInt("software", C2ParseRenderer("software"), C2_RENDERER_SOFTWARE);
    ExpectInt("start of a name", C2ParseRenderer("g"), C2_RENDERER_SOFTWARE);
    ExpectInt("more than a name", C2ParseRenderer("glx"), C2_RENDERER_SOFTWARE);
}

/* Invariant: unset or empty is the default, a positive number is on, 0 and junk are off (C2_SSAO, C2_MIPMAPS). */
static void test_on_off(void) {
    ExpectInt("unset, default on", C2ParseOnOff(NULL, 1), 1);
    ExpectInt("unset, default off", C2ParseOnOff(NULL, 0), 0);
    ExpectInt("empty, default on", C2ParseOnOff("", 1), 1);
    ExpectInt("empty, default off", C2ParseOnOff("", 0), 0);
    ExpectInt("0", C2ParseOnOff("0", 1), 0);
    ExpectInt("1", C2ParseOnOff("1", 0), 1);
    ExpectInt("20", C2ParseOnOff("20", 0), 1);
    ExpectInt("junk", C2ParseOnOff("no", 1), 0);
}

/* Invariant: the texture sharpness and the edge smoothing levels that the GPU accepts, with their defaults. */
static void test_texture_and_edge_levels(void) {
    /* C2_ANISOTROPY: unset/empty takes the default (8x); 0, 1 or junk is the original bilinear sampler (0). */
    ExpectInt("anisotropy default is 8", C2_ANISOTROPY_DEFAULT, 8);
    ExpectInt("anisotropy unset is default", C2ParseAnisotropy(NULL, C2_ANISOTROPY_DEFAULT), 8);
    ExpectInt("anisotropy empty is default", C2ParseAnisotropy("", C2_ANISOTROPY_DEFAULT), 8);
    ExpectInt("anisotropy 0 is off", C2ParseAnisotropy("0", C2_ANISOTROPY_DEFAULT), 0);
    ExpectInt("anisotropy 1 is off", C2ParseAnisotropy("1", C2_ANISOTROPY_DEFAULT), 0);
    ExpectInt("anisotropy garbage is off", C2ParseAnisotropy("8x", C2_ANISOTROPY_DEFAULT), 0);
    ExpectInt("anisotropy 16 parses", C2ParseAnisotropy("16", C2_ANISOTROPY_DEFAULT), 16);
    ExpectInt("anisotropy clamps to 16", C2ParseAnisotropy("64", C2_ANISOTROPY_DEFAULT), 16);
    /* C2_MSAA: unset/empty takes the default (4x); 0, 1 or junk is off; rounded down to 2/4/8. */
    ExpectInt("msaa default is 4", C2_MSAA_DEFAULT, 4);
    ExpectInt("msaa unset is default", C2ParseMSAA(NULL, C2_MSAA_DEFAULT), 4);
    ExpectInt("msaa 0 is off", C2ParseMSAA("0", C2_MSAA_DEFAULT), 0);
    ExpectInt("msaa 1 is off", C2ParseMSAA("1", C2_MSAA_DEFAULT), 0);
    ExpectInt("msaa garbage is off", C2ParseMSAA("4x", C2_MSAA_DEFAULT), 0);
    ExpectInt("msaa 2 parses", C2ParseMSAA("2", C2_MSAA_DEFAULT), 2);
    ExpectInt("msaa 6 rounds down to 4", C2ParseMSAA("6", C2_MSAA_DEFAULT), 4);
    ExpectInt("msaa 16 caps at 8", C2ParseMSAA("16", C2_MSAA_DEFAULT), 8);
}

/* Invariant: C2_RENDER_SCALE parses as a factor in [C2_RENDER_SCALE_MIN, 1] (0 = automatic) and
 * C2_RENDER_HEIGHT as whole lines (0 = automatic); a cap of 600 lines, as on phones, keeps the window's
 * aspect; an explicit scale wins over the cap; no scale drops the target below the 640x480 2D layer's
 * 480 lines; no cap (0) keeps the window. */
static void test_render_target_scale(void) {
    int w = 0, h = 0;

    ExpectTrue("unset scale is automatic", C2ParseRenderScale(NULL) == 0.f);
    ExpectTrue("empty scale is automatic", C2ParseRenderScale("") == 0.f);
    ExpectTrue("garbage scale is automatic", C2ParseRenderScale("half") == 0.f);
    ExpectTrue("comma decimal is automatic", C2ParseRenderScale("0,5") == 0.f);
    ExpectTrue("zero scale is automatic", C2ParseRenderScale("0") == 0.f);
    ExpectTrue("0.5 parses", C2ParseRenderScale("0.5") > 0.499f && C2ParseRenderScale("0.5") < 0.501f);
    ExpectTrue(".75 parses", C2ParseRenderScale(".75") > 0.749f && C2ParseRenderScale(".75") < 0.751f);
    ExpectTrue("above 1 clamps to 1", C2ParseRenderScale("2") == 1.f);
    ExpectTrue("tiny clamps to minimum", C2ParseRenderScale("0.01") == C2_RENDER_SCALE_MIN);
    ExpectInt("render height parses", C2ParseRenderHeight("600"), 600);
    ExpectInt("render height unset", C2ParseRenderHeight(NULL), 0);
    ExpectInt("render height empty", C2ParseRenderHeight(""), 0);
    ExpectInt("render height garbage", C2ParseRenderHeight("600p"), 0);
    ExpectInt("render height huge", C2ParseRenderHeight("99999999999"), 0);

    C2RenderTargetSize(2400, 1080, NULL, 600, &w, &h);
    ExpectInt("2400x1080 capped width", w, 1333);
    ExpectInt("2400x1080 capped height", h, 600);
    C2RenderTargetSize(3200, 1440, NULL, 600, &w, &h);
    ExpectInt("3200x1440 capped width", w, 1333);
    ExpectInt("3200x1440 capped height", h, 600);
    C2RenderTargetSize(1067, 600, NULL, 600, &w, &h);
    ExpectInt("600-line panel stays native width", w, 1067);
    ExpectInt("600-line panel stays native height", h, 600);
    C2RenderTargetSize(1920, 1080, NULL, C2ParseRenderHeight("720"), &w, &h);
    ExpectInt("C2_RENDER_HEIGHT=720 width", w, 1280);
    ExpectInt("C2_RENDER_HEIGHT=720 height", h, 720);
    C2RenderTargetSize(1920, 1080, "1", C2ParseRenderHeight("600"), &w, &h);
    ExpectInt("explicit scale beats C2_RENDER_HEIGHT", h, 1080);
    C2RenderTargetSize(2400, 1080, "1", 600, &w, &h);
    ExpectInt("explicit 1 keeps native width", w, 2400);
    ExpectInt("explicit 1 keeps native height", h, 1080);
    C2RenderTargetSize(2400, 1080, "0.5", 600, &w, &h);
    ExpectInt("explicit 0.5 width", w, 1200);
    ExpectInt("explicit 0.5 height", h, 540);
    C2RenderTargetSize(2400, 1080, "0.25", 600, &w, &h);
    ExpectInt("2D layer floor height", h, C2_RENDER_SCALE_MIN_HEIGHT);
    ExpectInt("2D layer floor keeps aspect", w, 1067);
    C2RenderTargetSize(640, 400, "0.5", 0, &w, &h);
    ExpectInt("window under the floor keeps width", w, 640);
    ExpectInt("window under the floor keeps height", h, 400);
    C2RenderTargetSize(1920, 1080, NULL, 0, &w, &h);
    ExpectInt("no cap keeps width", w, 1920);
    ExpectInt("no cap keeps height", h, 1080);
    C2RenderTargetSize(0, 0, "0.5", 600, &w, &h);
    ExpectInt("unknown window passes through width", w, 0);
    ExpectInt("unknown window passes through height", h, 0);
}

/* Invariant: menus and HUD keep their designed 4:3; a race fills a wide window, and keeps 4:3 in a tall one. */
static void test_menu_and_race_area(void) {
    int mx, my, mw, mh;
    int rx, ry, rw, rh;

    C2GLUIRect(1920, 1080, &mx, &my, &mw, &mh);
    ExpectInt("menu 16:9 pillarbox x", mx, (1920 - 1440) / 2);
    ExpectInt("menu 16:9 pillarbox y", my, 0);
    ExpectInt("menu 16:9 width", mw, 1440);
    ExpectInt("menu 16:9 height", mh, 1080);
    ExpectInt("menu stays 4:3", mw * 3 == mh * 4, 1);

    C2GLFitOutput(1920, 1080, &rx, &ry, &rw, &rh);
    ExpectInt("race fills 16:9 x", rx, 0);
    ExpectInt("race fills 16:9 y", ry, 0);
    ExpectInt("race fills 16:9 width", rw, 1920);
    ExpectInt("race fills 16:9 height", rh, 1080);

    C2GLUIRect(1080, 1920, &mx, &my, &mw, &mh);
    ExpectInt("menu tall letterbox keeps 4:3", mw * 3 == mh * 4, 1);
    ExpectInt("menu tall width uses panel width", mw, 1080);

    C2GLFitOutput(1080, 1920, &rx, &ry, &rw, &rh);
    ExpectInt("race on a tall window keeps 4:3", rw * 3 == rh * 4, 1);
    ExpectInt("race tall centred", ry, (1920 - 810) / 2);

    C2GLUIRect(640, 480, &mx, &my, &mw, &mh);
    ExpectInt("menu exact 4:3 x", mx, 0);
    ExpectInt("menu exact 4:3 w", mw, 640);
    ExpectInt("menu exact 4:3 h", mh, 480);
}

#if !defined(SDL_PLATFORM_ANDROID)
static void Setenv(const char* pName, const char* pValue) {
    if (pValue != NULL) {
        SDL_SetEnvironmentVariable(SDL_GetEnvironment(), pName, pValue, true);
    } else {
        SDL_UnsetEnvironmentVariable(SDL_GetEnvironment(), pName);
    }
}

/* Invariant: on a computer the game opens a 640x480 window that can be resized; C2_RESOLUTION sets another size unless
 * it is junk or tiny, C2_FULLSCREEN=1 fills the screen; the flags that were there stay. */
static void test_desktop_window(void) {
    static const struct {
        const char* resolution;
        int width, height;
    } cases[] = {
        { NULL, 640, 480 },
        { "1920x1080", 1920, 1080 },
        { "320x240", 320, 240 },
        { "319x240", 640, 480 },
        { "1920", 640, 480 },
        { "big", 640, 480 },
    };
    SDL_WindowFlags flags;
    size_t i;
    int w, h;

    Setenv("C2_FULLSCREEN", NULL);
    for (i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        w = h = -1;
        flags = SDL_WINDOW_OPENGL;
        Setenv("C2_RESOLUTION", cases[i].resolution);
        Host_LaunchWindow(&w, &h, &flags);
        ExpectInt("width", w, cases[i].width);
        ExpectInt("height", h, cases[i].height);
        ExpectTrue("resizable, and the flag from before", flags == (SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE));
    }
    Setenv("C2_RESOLUTION", NULL);

    flags = 0;
    Setenv("C2_FULLSCREEN", "1");
    Host_LaunchWindow(&w, &h, &flags);
    ExpectTrue("fullscreen", flags == (SDL_WINDOW_RESIZABLE | SDL_WINDOW_FULLSCREEN));
    flags = 0;
    Setenv("C2_FULLSCREEN", "0");
    Host_LaunchWindow(&w, &h, &flags);
    ExpectTrue("C2_FULLSCREEN=0", flags == SDL_WINDOW_RESIZABLE);
    Setenv("C2_FULLSCREEN", NULL);
}

/* Invariant: a computer draws every line of its window, at the original's 100 frames per second at most, without
 * on-screen controls, and finds files in any mix of upper and lower case. */
static void test_desktop_answers(void) {
    ExpectInt("frame cap", gHost.frame_cap, 100);
    ExpectInt("no cap on the lines", gHost.render_max_height, 0);
    ExpectInt("no on-screen controls", gHost.touch_controls, 0);
    ExpectInt("any case of a path", gHost.match_path_case, 1);
    ExpectTrue("no window flag for the GPU renderer", gHost.sdl3gpu_window_flags == 0);
    ExpectInt("data is where the game starts", Host_PrepareData(), 1);
}
#endif

static const tC2_test g_tests[] = {
    C2_TEST(renderer_names),
    C2_TEST(on_off),
    C2_TEST(texture_and_edge_levels),
    C2_TEST(render_target_scale),
    C2_TEST(menu_and_race_area),
#if !defined(SDL_PLATFORM_ANDROID)
    C2_TEST(desktop_window),
    C2_TEST(desktop_answers),
#endif
};

int main(int argc, char** argv) {
    return C2_RUN_TESTS("display", g_tests, argc, argv, NULL);
}
