/*
 * BRender hardware output for the SDL3 platform.
 *
 * The retail game's screen setup (PDAllocateScreenAndBack) is the 3dfx path:
 * it opens a BRender device and then assumes an accelerated Voodoo-like
 * screen. Until now this port satisfied it with softrend plus sdl3_plib, a
 * memory screen whose primitives are emulated in software and which is known
 * to be broken. This module opens a real BRender hardware driver instead:
 *
 *   C2_RENDERER=sdl3gpu (default)  drivers/sdl3gpurend
 *   C2_RENDERER=gl                 drivers/glrend / GLES
 *   C2_RENDERER=software           softrend + SDLREND (legacy fallback)
 *
 * Both hardware drivers share drivers/commonrend and expose the same
 * presentation contract: a front screen device pixelmap, offscreen pixelmaps
 * with a CPU overlay, and a swap callback once a frame has been presented.
 */
#include "sdl3_hwrend.h"

#include "sdl3.h"
#include "sdl3_android_display.h"

#include <SDL3/SDL.h>

#include <brender/brender.h>
#include "drivers/ddi/brender14.h"

/* glrend entry point / callbacks (src/brender/drivers/glrend/include). */
#ifndef BR_EXPORT
#define BR_EXPORT C2_HOOK_CDECL
#endif
#include "brglrend.h"
#include "brgl_display.h"

/* sdl3gpurend entry point / callbacks (src/brender/drivers/sdl3gpurend). */
#include "brsdl3gpurend.h"

#include "core/fw/devlist.h"
#include "core/fw/devsetup.h"

extern SDL_Window* g_SDL_Window;
extern int gRenderer_casts_sun_shadows; /* common/graphics.c */
extern float gRenderer_draw_distance;   /* common/graphics.c */
extern int gRenderer_eye_adapt;         /* common/graphics.c */
extern float gRenderer_eye_cover;       /* common/graphics.c */
extern int gRenderer_fire_lights; /* common/explosions.c */
extern int gRenderer_car_lights;  /* common/explosions.c */

/* Read by glrend: wireframe debug view and texture anisotropy (0 = off). */
int g_wireframe_mode = 0;
int gAnisotropy_level = 8;
/* Back buffer scale; 0 lets the platform derive it from the window size. */
int gGLRenderScale = 0;

static carpocalypse2_renderer g_renderer = (carpocalypse2_renderer)-1;
/* Set once a hardware device has actually been opened. Until then the
 * predicates below report "software" so the game keeps the memory-screen
 * paths if the hardware driver fails to start. */
static int g_hardware_active = 0;
static SDL_GLContext g_gl_context;

static const char* renderer_name(carpocalypse2_renderer r) {
    switch (r) {
    case C2_RENDERER_GL:
        return "glrend";
    case C2_RENDERER_SDL3GPU:
        return "sdl3gpurend";
    default:
        return "softrend";
    }
}

carpocalypse2_renderer carpocalypse2_GetRenderer(void) {
    if (g_renderer != (carpocalypse2_renderer)-1) {
        return g_renderer;
    }

    {
        const char* e = SDL_getenv("C2_RENDERER");

#if defined(SDL_PLATFORM_ANDROID)
        /* Same tokens as desktop; default is still Vulkan (see
         * C2AndroidDefaultRenderer). Window flags + surface wait in main.c
         * address the Android 16 black-SurfaceView race. */
        switch (C2AndroidDefaultRenderer(e)) {
        case 1:
            g_renderer = C2_RENDERER_GL;
            break;
        case 2:
            g_renderer = C2_RENDERER_SDL3GPU;
            break;
        default:
            g_renderer = C2_RENDERER_SOFTWARE;
            break;
        }
#else
        if (e == NULL || e[0] == '\0') {
            /* The software screen is the broken path; default to hardware. */
            g_renderer = C2_RENDERER_SDL3GPU;
        } else if (SDL_strcasecmp(e, "gl") == 0 || SDL_strcasecmp(e, "opengl") == 0) {
            g_renderer = C2_RENDERER_GL;
        } else if (SDL_strcasecmp(e, "sdl3gpu") == 0 || SDL_strcasecmp(e, "gpu") == 0
                || SDL_strcasecmp(e, "vulkan") == 0 || SDL_strcasecmp(e, "3dfx") == 0
                || SDL_strcasecmp(e, "d3d") == 0) {
            g_renderer = C2_RENDERER_SDL3GPU;
        } else {
            g_renderer = C2_RENDERER_SOFTWARE;
        }
#endif
    }

    SDL_Log("carpocalypse2: renderer '%s' (C2_RENDERER=%s)", renderer_name(g_renderer),
        g_renderer == C2_RENDERER_SOFTWARE ? "software" : (g_renderer == C2_RENDERER_GL ? "gl" : "sdl3gpu"));
    return g_renderer;
}

int carpocalypse2_UseHardwareRenderer(void) {
    return g_hardware_active;
}

int carpocalypse2_UseGL(void) {
    return g_hardware_active && g_renderer == C2_RENDERER_GL;
}

int carpocalypse2_UseSDL3GPU(void) {
    return g_hardware_active && g_renderer == C2_RENDERER_SDL3GPU;
}

SDL_WindowFlags carpocalypse2_RendererWindowFlags(void) {
    carpocalypse2_renderer r = carpocalypse2_GetRenderer();

#if defined(SDL_PLATFORM_ANDROID)
    /* On Android the SurfaceView backend is sticky: creating without the
     * matching flag (OPENGL vs VULKAN) lets EGL own the native window and
     * Vulkan ClaimWindow then fails with NATIVE_WINDOW_IN_USE — or worse,
     * presents black. Request the right API up front. */
    if (r == C2_RENDERER_SDL3GPU) {
        return SDL_WINDOW_VULKAN;
    }
#endif

    if (r != C2_RENDERER_GL) {
        return 0;
    }

#if defined(SDL_PLATFORM_ANDROID) || defined(SDL_PLATFORM_IOS)
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
#else
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
#endif
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    return SDL_WINDOW_OPENGL;
}

/* Default frame cap. The game records one action-replay frame per rendered frame into a fixed buffer (and
 * replays one per rendered frame), and its timing was built for at most 100fps (the original 10ms frame-period
 * floor). Uncapped, races ran at ~1000fps and filled the replay buffer in a few seconds.
 *
 * Android defaults to 60: sdl3gpurend prefers MAILBOX (non-blocking) present, so without a tighter
 * cap the CPU/GPU race at native resolution (~100fps target) and hitch under GC / FUSE I/O. Desktop
 * keeps 100. C2_TEST_FPS always wins when set. */
#if defined(SDL_PLATFORM_ANDROID)
#define RENDERER_DEFAULT_FPS_CAP 60
#else
#define RENDERER_DEFAULT_FPS_CAP 100
#endif

/* Caps the frame rate: RENDERER_DEFAULT_FPS_CAP, or C2_TEST_FPS=n (n > 0 caps at n, e.g. 30 to match a slow
 * target; 0 turns the cap off). Sleeps until 1/fps seconds have passed since the previous frame. */
static void renderer_frame_limit(void) {
    static int fps = -1;
    static Uint64 last;

    if (fps < 0) {
        const char* e = SDL_getenv("C2_TEST_FPS");
        fps = e != NULL ? SDL_atoi(e) : RENDERER_DEFAULT_FPS_CAP;
    }
    if (fps > 0) {
        /* Nanoseconds: whole milliseconds would round 100fps to 10ms but 60fps to 16ms (62.5fps). */
        Uint64 frame = SDL_NS_PER_SECOND / (Uint64)fps;
        Uint64 now = SDL_GetTicksNS();
        if (last != 0 && now - last < frame) {
            SDL_DelayPrecise(frame - (now - last));
        }
        last = SDL_GetTicksNS();
    }
}

/* Present the expanded world; UI is proportionally mapped inside this area. */
static void C2_HOOK_CDECL renderer_get_viewport(int* x, int* y, float* width_multiplier, float* height_multiplier) {
    int w = 640, h = 480;

    if (g_SDL_Window != NULL) {
        SDL_GetWindowSizeInPixels(g_SDL_Window, &w, &h);
    }
    {
        int vw, vh;
        C2GLFitOutput(w, h, x, y, &vw, &vh);
        gGLPresentationAspect = (float)vw / (float)vh;
        *width_multiplier = (float)vw / 640.f;
        *height_multiplier = (float)vh / 480.f;
    }
}

/* C2_WIDESCREEN lets the main forward 3D view fill a window wider than 4:3 (Hor+: same vertical field
 * of view, more to the sides), so the race view follows any window or fullscreen aspect. On by default
 * on every platform; C2_WIDESCREEN=0 restores the original 4:3 pillarbox. Frontend menus and the HUD
 * still use the 4:3 UI rect (C2GLUIRect / C2AndroidMenuOutputRect) and are never stretched. */
static int widescreen_enabled(void) {
    static int enabled = -1;

    if (enabled < 0) {
        enabled = C2AndroidWidescreenEnabled(SDL_getenv("C2_WIDESCREEN"), 1);
        SDL_Log("carpocalypse2: widescreen world view %s (C2_WIDESCREEN)", enabled ? "on" : "off");
    }
    return enabled;
}

/* Automatic render-target height cap for sdl3gpurend: Android renders at most 600 lines and upscales in the
 * present blit (see C2RenderTargetSize); desktop keeps the window size. C2_RENDER_HEIGHT overrides it. */
#if defined(SDL_PLATFORM_ANDROID)
#define RENDERER_AUTO_RENDER_MAX_HEIGHT C2_RENDER_SCALE_AUTO_MAX_HEIGHT
#else
#define RENDERER_AUTO_RENDER_MAX_HEIGHT 0
#endif

/* Size, in pixels, of sdl3gpurend's offscreen render target: the window's pixel size scaled by
 * C2_RENDER_SCALE (or the automatic cap above). The driver sizes its colour/depth targets from this
 * (get_window_size callback) and stretches the target over the whole swapchain image when it presents. */
static void renderer_gpu_render_size(int* width, int* height) {
    static int logged_w, logged_h;
    int w = 640, h = 480;

    if (g_SDL_Window != NULL) {
        SDL_GetWindowSizeInPixels(g_SDL_Window, &w, &h);
    }
    {
        int max_h = C2ParseRenderHeight(SDL_getenv("C2_RENDER_HEIGHT"));
        C2RenderTargetSize(w, h, SDL_getenv("C2_RENDER_SCALE"),
            max_h > 0 ? max_h : RENDERER_AUTO_RENDER_MAX_HEIGHT, width, height);
    }
    if (*width != logged_w || *height != logged_h) {
        /* Once per size change (start-up, rotation, window resize), not per frame. */
        logged_w = *width;
        logged_h = *height;
        SDL_Log("sdl3gpurend: 3D render target %dx%d for a %dx%d window (C2_RENDER_SCALE / C2_RENDER_HEIGHT)", *width, *height, w, h);
    }
}

/* Viewport of the 4:3 UI area, or of the widescreen world pass, in a w x h pixel surface, with
 * game-pixel -> surface-pixel scales. The 2D layer (overlay, text, HUD and every sub-scene) is always the
 * 4:3 area centred in the surface (pillar- or letterboxed), matching SDL3GPUREND_LetterboxViewport; only
 * the widescreen world pass (gGLWorldRendering, set by PDSetWidescreenWorld) spans the full width, which
 * the widened camera aspect compensates for. */
static void gpu_viewport_in(int w, int h, int* x, int* y, float* width_multiplier, float* height_multiplier) {
    int vw, vh;

    if (gGLWorldRendering) {
        C2GLFitOutput(w, h, x, y, &vw, &vh);
    } else {
        C2GLUIRect(w, h, x, y, &vw, &vh);
    }
    *width_multiplier = (float)vw / 640.f;
    *height_multiplier = (float)vh / 480.f;
}

/* sdl3gpurend viewport callback: in render-target pixels, because that is the surface the driver draws
 * into (renderer_gpu_render_size). */
static void C2_HOOK_CDECL renderer_gpu_get_viewport(int* x, int* y, float* width_multiplier, float* height_multiplier) {
    int w, h;

    renderer_gpu_render_size(&w, &h);
    gpu_viewport_in(w, h, x, y, width_multiplier, height_multiplier);
}

float C2_HOOK_FASTCALL PDSetWidescreenWorld(int pOn) {
    int w = 640, h = 480, x, y, vw, vh;
    float factor;

    gGLWorldRendering = 0;
    if (!pOn || !widescreen_enabled() || !carpocalypse2_UseHardwareRenderer()) {
        return 1.f;
    }
    if (g_SDL_Window != NULL) {
        SDL_GetWindowSizeInPixels(g_SDL_Window, &w, &h);
    }
    C2GLFitOutput(w, h, &x, &y, &vw, &vh);
    /* How much wider than 4:3 the output is: 1.333 for 16:9, 1.778 for 32:9. */
    factor = (float)vw * 3.f / ((float)vh * 4.f);
    if (factor <= 1.001f) {
        return 1.f;
    }
    /* glrend reads the same flag: it skips squeezing these draws into the 4:3 UI area. */
    gGLWorldRendering = 1;
    return factor;
}

void carpocalypse2_WindowToGamePosition(float pWindow_x, float pWindow_y, int* pGame_x, int* pGame_y) {
    int x = 0, y = 0;
    int win_w = 640, win_h = 480, pix_w = 640, pix_h = 480;
    float rx = 1.f, ry = 1.f;

    if (g_SDL_Window != NULL) {
        SDL_GetWindowSize(g_SDL_Window, &win_w, &win_h);
        SDL_GetWindowSizeInPixels(g_SDL_Window, &pix_w, &pix_h);
    }
    /* Mouse events are in window coordinates, the presentation rect in pixels. */
    if (win_w > 0) {
        pWindow_x *= (float)pix_w / (float)win_w;
    }
    if (win_h > 0) {
        pWindow_y *= (float)pix_h / (float)win_h;
    }
    /* The 2D layer is the pillarboxed 4:3 area on both glrend and sdl3gpurend (the mouse is never read
     * during the world pass, so this is the UI mapping). Window pixels, not the (possibly smaller)
     * sdl3gpurend render target: the pointer is in window space. */
    gpu_viewport_in(pix_w, pix_h, &x, &y, &rx, &ry);
    *pGame_x = (int)SDL_floorf((pWindow_x - (float)x) / (rx > 0.f ? rx : 1.f));
    *pGame_y = (int)SDL_floorf((pWindow_y - (float)y) / (ry > 0.f ? ry : 1.f));
}

int carpocalypse2_ScreenSpriteAtlas(const void* bgra, int width, int height) {
    if (!g_hardware_active || carpocalypse2_GetRenderer() != C2_RENDERER_SDL3GPU) {
        return 0;
    }
    return SDL3GPUREND_SetScreenSpriteAtlas(bgra, width, height);
}

void carpocalypse2_ScreenSprite(float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1) {
    if (g_hardware_active && carpocalypse2_GetRenderer() == C2_RENDERER_SDL3GPU) {
        SDL3GPUREND_QueueScreenSprite(x0, y0, x1, y1, u0, v0, u1, v1);
    }
}

static void renderer_swap_done(void) {
    gGLFrameHasWorld = 0;
    gGLFrameHasWide = 0;
}

/* ---------------------------------------------------------------- glrend --- */

static void* renderer_gl_get_proc_address(const char* name) {
    return (void*)SDL_GL_GetProcAddress(name);
}

static void C2_HOOK_CDECL renderer_gl_swap_buffers(br_pixelmap* pm) {
    (void)pm;
    if (g_SDL_Window != NULL) {
        SDL_GL_SwapWindow(g_SDL_Window);
    }
    renderer_swap_done();
    renderer_frame_limit();
}

static br_device_gl_callback_procs g_gl_callbacks = {
    renderer_gl_get_proc_address,
    renderer_get_viewport,
    renderer_gl_swap_buffers,
};

static br_error open_gl_screen(br_pixelmap** screen) {
    br_error r;

    g_gl_context = SDL_GL_CreateContext(g_SDL_Window);
    if (g_gl_context == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_GL_CreateContext failed (%s)", SDL_GetError());
        return 0x1002; /* BRE_FAIL */
    }
    SDL_GL_MakeCurrent(g_SDL_Window, g_gl_context);
    SDL_GL_SetSwapInterval(1);

    /* Render the 3D at desktop resolution so a maximised/fullscreen window
     * stays sharp. C2_GL_SCALE overrides the automatic choice. */
    {
        const char* e = SDL_getenv("C2_GL_SCALE");
        const SDL_DisplayMode* dm = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
        gGLRenderScale = dm != NULL ? SDL_max((dm->h + 479) / 480, (dm->w + 639) / 640) : 2;
        if (e != NULL && SDL_atoi(e) > 0) {
            gGLRenderScale = SDL_atoi(e);
        }
    }

    BrDevAddStatic(NULL, BrDrv1GLBegin, NULL);
    r = BrDevBeginVar(screen, "glrend",
        BRT_WIDTH_I32, 640,
        BRT_HEIGHT_I32, 480,
        BRT_PIXEL_BITS_I32, 16,
        BRT_PIXEL_TYPE_U8, BR_PMT_RGB_565,
        BRT_OPENGL_CALLBACKS_P, &g_gl_callbacks,
        BR_NULL_TOKEN);
    SDL_Log("glrend: BrDevBeginVar -> %d (GL %s / %s)", (int)r,
        SDL_GL_GetCurrentContext() != NULL ? "context ok" : "no context",
        SDL_GetCurrentVideoDriver());
    return r;
}

/* ------------------------------------------------------------ sdl3gpurend --- */

static void C2_HOOK_CDECL renderer_gpu_swap_buffers(br_pixelmap* pm) {
    (void)pm;
    /* sdl3gpurend already blitted into the swapchain and submitted; the
     * callback only runs the shared presentation bookkeeping. */
    SDL3GPUREND_SetEyeCover(gRenderer_eye_cover); /* the roof the game found this frame, for the next */
    renderer_swap_done();
    renderer_frame_limit();
}

/* The driver's "window size" is its render-target size: it creates (and on a change re-creates) the
 * offscreen colour and depth targets at this size and blits them onto the swapchain. Pixels, scaled by
 * C2_RENDER_SCALE: see renderer_gpu_render_size. */
static void C2_HOOK_CDECL renderer_gpu_get_window_size(int* width, int* height) {
    renderer_gpu_render_size(width, height);
}

static void* C2_HOOK_CDECL renderer_gpu_get_window(void) {
    return g_SDL_Window;
}

static br_device_sdl3gpu_callback_procs g_gpu_callbacks = {
    NULL, /* get_proc_address: linked build binds SDL3 directly */
    renderer_gpu_get_viewport,
    renderer_gpu_swap_buffers,
    NULL, /* free */
    renderer_gpu_get_window_size,
    renderer_gpu_get_window,
    NULL, /* sdl3_handle: driver uses the SDL3 symbols it was linked against */
};

static br_error open_sdl3gpu_screen(br_pixelmap** screen) {
    br_error r;

    BrDevAddStatic(NULL, BrDrv1SDL3GPURENDBegin, NULL);
    {
        /* C2_ANISOTROPY=2..16 sharpens textures seen at grazing angles (default 8x); 0 = original bilinear. */
        int aniso = C2ParseAnisotropy(SDL_getenv("C2_ANISOTROPY"), C2_ANISOTROPY_DEFAULT);
        SDL3GPUREND_SetAnisotropy(aniso);
        SDL_Log("sdl3gpurend: texture anisotropy %dx (C2_ANISOTROPY)", aniso);
    }
    {
        /* C2_MSAA=2/4/8 smooths jagged polygon edges (default 4x); 0 = original aliased edges. */
        int msaa = C2ParseMSAA(SDL_getenv("C2_MSAA"), C2_MSAA_DEFAULT);
        SDL3GPUREND_SetMSAA(msaa);
        SDL_Log("sdl3gpurend: requested MSAA %dx (C2_MSAA)", msaa);
    }
    {
        /* Sun shadows cast by everything, on by default (2048 map); C2_SHADOWS=0 is the original look,
         * a number 512..8192 picks the map size.
         * C2_SHADOW_RANGE sets the shadow box half-width in view units (default: from the far plane). */
        int shadows = C2ParseShadowMapSize(SDL_getenv("C2_SHADOWS"));
        const char* range = SDL_getenv("C2_SHADOW_RANGE");
        SDL3GPUREND_SetShadows(shadows);
        SDL3GPUREND_SetShadowRange(range != NULL ? (float)SDL_atof(range) : 0.f);
        /* The sun shadows replace the game's flat car shadows; Shift+F8 still cycles the level, unseen.
         * shortcut: if the shadow map later fails to allocate, cars have no shadow at all; report the
         * map's real state back from sdl3gpurend if that ever shows up in the logs. */
        gRenderer_casts_sun_shadows = shadows > 0;
        SDL_Log("sdl3gpurend: sun shadows %s (C2_SHADOWS)", shadows ? "on" : "off");
    }
    {
        /* Screen-space ambient occlusion (creases, corners, under cars), on by default; C2_SSAO=0 is the
         * original look. */
        int ssao = C2AndroidWidescreenEnabled(SDL_getenv("C2_SSAO"), 1);
        SDL3GPUREND_SetSSAO(ssao);
        SDL_Log("sdl3gpurend: ambient occlusion %s (C2_SSAO)", ssao ? "on" : "off");
    }
    {
        /* Draw distance: twice the game's own by default, so buildings stop vanishing at the far plane;
         * C2_DRAW_DISTANCE=1 is the original. The sharp shadow box stays sized from the original distance. */
        float draw = C2ParseDrawDistance(SDL_getenv("C2_DRAW_DISTANCE"));
        gRenderer_draw_distance = draw;
        SDL3GPUREND_SetDrawDistance(draw);
        SDL_Log("sdl3gpurend: draw distance x%.2f (C2_DRAW_DISTANCE)", draw);
    }
    {
        /* Eye adaptation: under a roof (tunnels, covered areas) the view opens up over a second, as the eye
         * adjusts, and glares briefly on the way out; open sky is left as drawn, shade or not. On by default;
         * C2_EYE_ADAPT=0 is the original look. */
        int eye = C2AndroidWidescreenEnabled(SDL_getenv("C2_EYE_ADAPT"), 1);
        gRenderer_eye_adapt = eye;
        SDL3GPUREND_SetEyeAdaptation(eye);
        SDL_Log("sdl3gpurend: eye adaptation %s (C2_EYE_ADAPT)", eye ? "on" : "off");
    }
    {
        /* Explosions and burning cars light their surroundings, on by default; C2_FIRE_LIGHT=0 is the
         * original look (fires glow but light nothing). */
        int fire = C2AndroidWidescreenEnabled(SDL_getenv("C2_FIRE_LIGHT"), 1);
        gRenderer_fire_lights = fire;
        SDL_Log("sdl3gpurend: fire lighting %s (C2_FIRE_LIGHT)", fire ? "on" : "off");
    }
    {
        /* Headlights and brake lights light the road and other cars, on by default; C2_CAR_LIGHTS=0 is
         * the original look (cars cast no light). */
        int car_lights = C2AndroidWidescreenEnabled(SDL_getenv("C2_CAR_LIGHTS"), 1);
        gRenderer_car_lights = car_lights;
        SDL_Log("sdl3gpurend: car lights %s (C2_CAR_LIGHTS)", car_lights ? "on" : "off");
    }
    {
        /* Colour-key-aware mip chains, on by default; C2_MIPMAPS=0 keeps the original single level. */
        int mips = C2AndroidWidescreenEnabled(SDL_getenv("C2_MIPMAPS"), 1);
        SDL3GPUREND_SetMipmaps(mips);
        SDL_Log("sdl3gpurend: texture mipmaps %s (C2_MIPMAPS)", mips ? "on" : "off");
    }
    r = BrDevBeginVar(screen, "sdl3gpurend",
        BRT_WIDTH_I32, 640,
        BRT_HEIGHT_I32, 480,
        BRT_PIXEL_BITS_I32, 16,
        BRT_PIXEL_TYPE_U8, BR_PMT_RGB_565,
        BRT_SDL3GPU_CALLBACKS_P, &g_gpu_callbacks,
        BR_NULL_TOKEN);
    SDL_Log("sdl3gpurend: BrDevBeginVar -> %d", (int)r);
    return r;
}

/* ------------------------------------------------------------------ API --- */

br_error carpocalypse2_OpenHardwareScreen(br_pixelmap** screen) {
    br_error r;
    carpocalypse2_renderer preferred = carpocalypse2_GetRenderer();

    switch (preferred) {
    case C2_RENDERER_GL:
        r = open_gl_screen(screen);
        break;
    case C2_RENDERER_SDL3GPU:
        r = open_sdl3gpu_screen(screen);
        break;
    default:
        return 0x1002;
    }

    if (r == 0 && *screen != NULL) {
        g_hardware_active = 1;
    } else {
        /* Never leave a half-open device behind: the caller falls back to the
         * software screen and its palette/swap paths. */
        *screen = NULL;
        if (r == 0) {
            r = 0x1002;
        }
    }
    return r;
}

void C2_HOOK_FASTCALL PDDrawAbove2D(int pOn) {
    /* shortcut: sdl3gpu only; glrend and softrend keep drawing the cursor in game order (under the 2D
     * on glrend). Add a glrend post-overlay queue if the cursor matters there. */
    if (carpocalypse2_UseSDL3GPU()) {
        SDL3GPUREND_SetDrawAbove2D(pOn);
    }
}

void PDDisplayFlush(br_pixelmap* pm) {
    if (carpocalypse2_UseHardwareRenderer() && pm != NULL) {
        BrPixelmapFlush(pm);
    }
}
