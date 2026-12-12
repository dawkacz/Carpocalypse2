#ifndef _BRSDL3GPUREND_H_
#define _BRSDL3GPUREND_H_

#ifndef _BRENDER_H_
#error Please include brender.h first
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Platform callbacks handed to the front screen pixelmap via
 * BRT_SDL3GPU_CALLBACKS_P (the platform layer owns the window and the GPU
 * device). Mirrors the glrend callback procs.
 */
typedef void BR_CALLBACK br_device_sdl3gpu_swapbuffers_cbfn(br_pixelmap* pm);
typedef void* BR_CALLBACK br_device_sdl3gpu_getprocaddress_cbfn(const char* name);
typedef void BR_CALLBACK br_device_sdl3gpu_free_cbfn(br_pixelmap* pm, void* user);
typedef void BR_CALLBACK br_device_sdl3gpu_getviewport_cbfn(int* x, int* y, float* width_multiplier, float* height_multiplier);
typedef void BR_CALLBACK br_device_sdl3gpu_get_window_size_cbfn(int* width, int* height);
typedef void* BR_CALLBACK br_device_sdl3gpu_get_window_cbfn(void);

typedef struct br_device_sdl3gpu_callback_procs {
    br_device_sdl3gpu_getprocaddress_cbfn* get_proc_address;
    br_device_sdl3gpu_getviewport_cbfn* get_viewport;
    br_device_sdl3gpu_swapbuffers_cbfn* swap_buffers;
    br_device_sdl3gpu_free_cbfn* free;
    br_device_sdl3gpu_get_window_size_cbfn* get_window_size;
    br_device_sdl3gpu_get_window_cbfn* get_window;
    /* Handle to the already-loaded SDL3 library, used by the sdl3gpurend
     * driver to resolve its SDL3 function pointers at runtime. May be NULL;
     * linked builds ignore it. */
    void* sdl3_handle;
} br_device_sdl3gpu_callback_procs;

/*
 * SDL3 GPU device info. Pointers refer to SDL3 objects:
 *   gpu_device               -> SDL_GPUDevice*
 *   window                   -> SDL_Window*
 *   swapchain_texture_format -> SDL_GPUTextureFormat (swapchain format)
 */
typedef struct SDL3GPUREND_DeviceInfo {
    void* gpu_device;
    void* window;
    uint32_t swapchain_texture_format;
} SDL3GPUREND_DeviceInfo;

void SDL3GPUREND_GetDeviceInfo(SDL3GPUREND_DeviceInfo* info);

/* Non-zero: 3D draws made from now on are drawn after the 2D overlay (HUD, replay panel) is composited,
 * i.e. on top of it, as the software renderer would when they follow the 2D in the back buffer. Set it
 * around the draws only (the game's replay mouse cursor), then back to 0. */
void SDL3GPUREND_SetDrawAbove2D(int pOn);

/* Anisotropy level (2..16) for the linear-filtered texture sampler, 0 = off (plain bilinear, the
 * original look). Read when the device creates its samplers, so call it before BrDevBeginVar. */
void SDL3GPUREND_SetAnisotropy(int level);

/* Multisample anti-aliasing for the 3D/2D render target: 2, 4 or 8 samples, 0 = off (the original
 * aliased edges). Stepped down to what the GPU supports. Read when the device opens, so call it
 * before BrDevBeginVar. */
void SDL3GPUREND_SetMSAA(int samples);

/* Sun shadows: shadow-map size in texels (512..8192, a power of two), 0 = off (the original look, only
 * the game's own flat car shadows). The platform turns them on by default (C2_SHADOWS). Read when the device opens, so call it before BrDevBeginVar. */
void SDL3GPUREND_SetShadows(int size);

/* Half-width of the shadow box around the camera, in view-space units; 0 = derived from the scene's
 * far plane. Larger covers more of the track at a lower resolution. */
void SDL3GPUREND_SetShadowRange(float range);

/* Screen-space ambient occlusion for the main 3D view: non-zero darkens creases, corners and the ground
 * under cars, the unlit track included; 0 = off (the original look). Read when the device opens, so
 * call it before BrDevBeginVar. */
void SDL3GPUREND_SetSSAO(int enabled);

/* Eye adaptation (C2_EYE_ADAPT): nonzero brightens the main 3D view over a second or so under a roof
 * (tunnels, covered areas; commonrend/shadowmath.h C2EyeTargetBoost). Set before the device opens. */
void SDL3GPUREND_SetEyeAdaptation(int enabled);

/* How much of the sky above the camera is roofed over this frame, 0 (open) .. 1 (tunnel). */
void SDL3GPUREND_SetEyeCover(float cover);

/* The game's forward view reaches this many times its own draw distance (C2_DRAW_DISTANCE). The near sun-
 * shadow box is sized from the original distance (far plane / this), so shadows stay as sharp. */
void SDL3GPUREND_SetDrawDistance(float factor);

/* Non-zero: static textures get a full mip chain built on the CPU with a colour-key-aware filter, so
 * distant surfaces stop shimmering (and C2_ANISOTROPY has levels to work with). 0 = one level, the
 * original look. Read at texture upload, so call it before textures load (before BrDevBeginVar). */
void SDL3GPUREND_SetMipmaps(int on);

/*
 * Screen sprites: images the platform draws over the whole window rather than inside the game's
 * 4:3 2D layer (the Android touch pads, which belong at the physical screen edges on wide panels).
 *
 * SDL3GPUREND_SetScreenSpriteAtlas hands over a BGRA8888 atlas (straight alpha, rows top to
 * bottom). The pixels are uploaded once and must stay valid while the device lives: calling again
 * with the same pointer is free, a new pointer (or a re-created device) uploads again. Pure magenta
 * texels are discarded by the overlay shader, so do not use them. Returns 0 when there is no live
 * sdl3gpurend device (the caller then falls back to its 4:3 drawing), 1 otherwise.
 *
 * SDL3GPUREND_QueueScreenSprite adds one quad to the current frame: x0..x1 / y0..y1 is the screen
 * rect as fractions of the window (0,0 = top left), u0..u1 / v0..v1 the atlas rect as fractions of
 * the atlas (0,0 = top left). Queued quads are drawn in order at the next frame end, on top of the
 * 3D and the HUD, then cleared. Extra quads beyond the per-frame limit are dropped.
 */
int SDL3GPUREND_SetScreenSpriteAtlas(const void* bgra, int width, int height);
void SDL3GPUREND_QueueScreenSprite(float x0, float y0, float x1, float y1,
    float u0, float v0, float u1, float v1);

/*
 * External render callback, invoked inside the driver's frame while a
 * command buffer is active. The first argument is the active
 * SDL_GPUCommandBuffer*; the second is the opaque user pointer.
 */
void SDL3GPUREND_SetExternalRenderCallback(void (*cb)(void* cmd, void* ud), void* ud);

#ifdef __cplusplus
}
#endif

/*
 * Main entry point for device.
 */
#ifndef _NO_PROTOTYPES
struct br_device *BR_EXPORT BrDrv1SDL3GPURENDBegin(const char *arguments);
#endif /* _NO_PROTOTYPES */

#endif /* _BRSDL3GPUREND_H_ */
