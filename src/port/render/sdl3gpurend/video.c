/*
 * SDL3 GPU video driver for BRender.
 *
 * Rendering model: every render pass targets an offscreen
 * (transferTexture + depthTexture) so the depth attachment and all pipeline
 * formats are fixed for the lifetime of the window; the frame is blitted to
 * the swapchain texture at present. SDL3 GPU inserts the necessary layout
 * transitions, so this driver needs no explicit barriers.
 */

#include <stdlib.h>
#include <string.h>

#include "drv.h"
#include "drv_ip.h"
#include "brsdl3gpurend.h"
#include "gstored.h"
#include "sdl3_shaders.h"
#include "sdl3gpurend_shader_formats.h"
#include "video.h"
#include "shadowmath.h"

#define SDL3GPUREND_DEFAULT_RING_VBO_CAPACITY (512 * 1024)
#define SDL3GPUREND_DEFAULT_RING_IBO_CAPACITY (256 * 1024)
#define SDL3GPUREND_DEFAULT_STAGING_CAPACITY  (16 * 1024 * 1024)

#define SDL3GPUREND_OVERLAY_QUAD_VERTS   4
#define SDL3GPUREND_OVERLAY_QUAD_INDICES 6

/* Set by the platform before the device opens (C2_EYE_ADAPT). */
static int g_sdl3gpurend_eye_adapt = 0;

void SDL3GPUREND_SetEyeAdaptation(int enabled) {
    g_sdl3gpurend_eye_adapt = enabled;
}

/* How much of the sky above the camera is roofed over, 0..1 (set each frame by the platform). */
static float g_sdl3gpurend_eye_cover = 0.f;

void SDL3GPUREND_SetEyeCover(float cover) {
    g_sdl3gpurend_eye_cover = cover;
}


static HVIDEO g_sdl3gpurend_video = NULL;
static void (*g_sdl3gpurend_external_cb)(void* cmd, void* ud) = NULL;
static void* g_sdl3gpurend_external_ud = NULL;

static void WaitFence(SDL_GPUDevice* device, SDL_GPUFence* fence) {
    if (!fence) return;
    SDL_GPUFence* fences[1] = { fence };
    SDL3_WaitForGPUFences(device, true, fences, 1);
    SDL3_ReleaseGPUFence(device, fence);
}

int SDL3GPUREND_UploadBufferToBuffer(HVIDEO hVideo, SDL_GPUBuffer* buffer, const void* hostData, size_t size);

static int g_sdl3gpurend_ssao; /* C2_SSAO, defined with its setter below */

static int CreateOffscreenTargets(HVIDEO hVideo) {
    SDL_GPUTextureCreateInfo ti = {0};
    ti.type = SDL_GPU_TEXTURETYPE_2D;
    ti.format = hVideo->swapchainTextureFormat;
    ti.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    ti.width = hVideo->windowWidth;
    ti.height = hVideo->windowHeight;
    ti.layer_count_or_depth = 1;
    ti.num_levels = 1;
    ti.sample_count = SDL_GPU_SAMPLECOUNT_1;

    hVideo->transferTexture = SDL3_CreateGPUTexture(hVideo->device, &ti);
    if (!hVideo->transferTexture) {
        BR_FATAL("SDL3GPU: Failed to create transfer texture.");
        return 0;
    }

    /* The depth attachment must match the colour attachment's sample count. */
    ti.sample_count = hVideo->sampleCount;
    if (hVideo->sampleCount != SDL_GPU_SAMPLECOUNT_1) {
        ti.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
        hVideo->msaaColorTexture = SDL3_CreateGPUTexture(hVideo->device, &ti);
        if (!hVideo->msaaColorTexture) {
            BR_FATAL("SDL3GPU: Failed to create MSAA colour texture.");
            return 0;
        }
    }

    ti.format = hVideo->depthFormat;
    ti.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    hVideo->depthTexture = SDL3_CreateGPUTexture(hVideo->device, &ti);
    if (!hVideo->depthTexture) {
        BR_FATAL("SDL3GPU: Failed to create depth texture.");
        return 0;
    }

    /* AO camera depth at half size, single-sampled whatever C2_MSAA is (multisampled textures cannot
     * be sampled). Not fatal: without it the scene simply has no AO. */
    if (g_sdl3gpurend_ssao) {
        ti.width = hVideo->windowWidth / 2 > 0 ? hVideo->windowWidth / 2 : 1;
        ti.height = hVideo->windowHeight / 2 > 0 ? hVideo->windowHeight / 2 : 1;
        ti.sample_count = SDL_GPU_SAMPLECOUNT_1;
        ti.format = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
        ti.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
        hVideo->aoTexture = SDL3_CreateGPUTexture(hVideo->device, &ti);
        ti.format = SDL_GPU_TEXTUREFORMAT_D16_UNORM;
        ti.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
        hVideo->aoDepth = SDL3_CreateGPUTexture(hVideo->device, &ti);
        if (!hVideo->aoTexture || !hVideo->aoDepth) {
            BrLogPrintf("SDL3GPU: ambient occlusion unavailable (%s)\n", SDL_GetError());
            if (hVideo->aoTexture) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->aoTexture); hVideo->aoTexture = NULL; }
            if (hVideo->aoDepth) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->aoDepth); hVideo->aoDepth = NULL; }
        } else {
            hVideo->aoWidth = (int)ti.width;
            hVideo->aoHeight = (int)ti.height;
        }
    }
    return 1;
}

static void ReleaseOffscreenTargets(HVIDEO hVideo) {
    if (hVideo->aoTexture) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->aoTexture); hVideo->aoTexture = NULL; }
    if (hVideo->aoDepth) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->aoDepth); hVideo->aoDepth = NULL; }
    if (hVideo->msaaColorTexture) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->msaaColorTexture); hVideo->msaaColorTexture = NULL; }
    if (hVideo->depthTexture) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->depthTexture); hVideo->depthTexture = NULL; }
    if (hVideo->transferTexture) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->transferTexture); hVideo->transferTexture = NULL; }
}

/* Colour attachment for a pass: with MSAA the multisampled target, resolved
 * into transferTexture (what Present blits) every time the pass ends. */
static void SetPassColourTarget(HVIDEO hVideo, SDL_GPUColorTargetInfo* color) {
    if (hVideo->msaaColorTexture) {
        color->texture = hVideo->msaaColorTexture;
        color->resolve_texture = hVideo->transferTexture;
        color->store_op = SDL_GPU_STOREOP_RESOLVE_AND_STORE;
    } else {
        color->texture = hVideo->transferTexture;
        color->store_op = SDL_GPU_STOREOP_STORE;
    }
}

/* Set by the platform before the device opens (C2_MSAA): 2, 4 or 8 samples, 0 = off. */
static int g_sdl3gpurend_msaa = 0;

/* Set by the platform before the device opens (C2_SHADOWS / C2_SHADOW_RANGE): shadow-map size, 0 = off,
 * and the shadow box half-width in view units, 0 = derived from the far plane. */
static int g_sdl3gpurend_shadows = 0;
static float g_sdl3gpurend_shadow_range = 0.f;

void SDL3GPUREND_SetShadows(int size) {
    g_sdl3gpurend_shadows = size;
}

void SDL3GPUREND_SetShadowRange(float range) {
    g_sdl3gpurend_shadow_range = range;
}

static float g_sdl3gpurend_draw_distance = 1.f;

void SDL3GPUREND_SetDrawDistance(float factor) {
    g_sdl3gpurend_draw_distance = factor >= 1.f ? factor : 1.f;
}

float SDL3GPUREND_ShadowRange(float far_z) {
    if (!(far_z > 0.f))
        return 0.f;
    /* From the game's own far plane: a longer C2_DRAW_DISTANCE must not blur the near shadows. */
    return g_sdl3gpurend_shadow_range > 0.f ? g_sdl3gpurend_shadow_range
                                            : far_z / g_sdl3gpurend_draw_distance * C2_SHADOW_RANGE_OF_FAR;
}

/* Set by the platform before the device opens (C2_SSAO): ambient occlusion on/off. */
static int g_sdl3gpurend_ssao = 0;

void SDL3GPUREND_SetSSAO(int enabled) {
    g_sdl3gpurend_ssao = enabled != 0;
}

void SDL3GPUREND_SetMSAA(int samples) {
    g_sdl3gpurend_msaa = samples;
}

/* Picks the colour/depth sample count once per device, before any pipeline is
 * built (pipelines bake it in): the requested C2_MSAA count, stepped down to
 * the largest one both target formats support, or 1. */
static void ChooseSampleCount(HVIDEO hVideo) {
    static const struct { int n; SDL_GPUSampleCount c; } counts[] = {
        { 8, SDL_GPU_SAMPLECOUNT_8 }, { 4, SDL_GPU_SAMPLECOUNT_4 }, { 2, SDL_GPU_SAMPLECOUNT_2 },
    };
    hVideo->sampleCount = SDL_GPU_SAMPLECOUNT_1;
    for (size_t i = 0; i < sizeof(counts) / sizeof(counts[0]); i++) {
        if (counts[i].n > g_sdl3gpurend_msaa)
            continue;
        if (SDL3_GPUTextureSupportsSampleCount(hVideo->device, hVideo->swapchainTextureFormat, counts[i].c)
            && SDL3_GPUTextureSupportsSampleCount(hVideo->device, hVideo->depthFormat, counts[i].c)) {
            hVideo->sampleCount = counts[i].c;
            BrLogPrintf("SDL3GPU: MSAA %dx\n", counts[i].n);
            return;
        }
    }
    if (g_sdl3gpurend_msaa > 1)
        BrLogPrintf("SDL3GPU: MSAA %dx not supported, off\n", g_sdl3gpurend_msaa);
}

/* Set by the platform before the device opens (C2_ANISOTROPY); 0 = off. */
static int g_sdl3gpurend_anisotropy = 0;

void SDL3GPUREND_SetAnisotropy(int level) {
    g_sdl3gpurend_anisotropy = level;
}

static int CreateSamplers(HVIDEO hVideo) {
    SDL_GPUSamplerCreateInfo si = {0};
    si.min_filter = SDL_GPU_FILTER_LINEAR;
    si.mag_filter = SDL_GPU_FILTER_LINEAR;
    si.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_LINEAR;
    si.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
    si.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
    si.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.compare_op = SDL_GPU_COMPAREOP_INVALID;
    /* Let C2_MIPMAPS textures reach their small levels; a 1-level texture still
     * samples level 0, so this changes nothing when mipmaps are off. */
    si.max_lod = 1000.0f;
    /* Textures have no mip chain (colour-keyed black texels would bleed into the
     * averaged levels), so anisotropy is what cuts the shimmer of minified road
     * and wall textures at grazing angles: extra taps along the long axis of
     * the pixel footprint. Only the linear sampler; nearest stays original. */
    si.max_anisotropy = (float)g_sdl3gpurend_anisotropy;
    si.enable_anisotropy = g_sdl3gpurend_anisotropy > 1;

    hVideo->samplerLinear = SDL3_CreateGPUSampler(hVideo->device, &si);
    si.max_anisotropy = 0.0f;
    si.enable_anisotropy = false;
    if (!hVideo->samplerLinear) {
        BR_FATAL("SDL3GPU: Failed to create linear sampler.");
        return 0;
    }

    si.min_filter = SDL_GPU_FILTER_NEAREST;
    si.mag_filter = SDL_GPU_FILTER_NEAREST;
    si.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
    hVideo->samplerNearest = SDL3_CreateGPUSampler(hVideo->device, &si);
    if (!hVideo->samplerNearest) {
        BR_FATAL("SDL3GPU: Failed to create nearest sampler.");
        return 0;
    }

    hVideo->overlaySampler = hVideo->samplerLinear;
    return 1;
}

/* The shadow slot (fragment sampler 1) of the brender shader: a compare sampler, a 1x1 depth texture
 * for when no map is sampled and, with C2_SHADOWS, the map itself and its depth-only pipeline (the
 * brender shaders in shadow_mode 2, no colour target, slope-scaled bias against shadow acne).
 * Returns 0 on failure. */
static int CreateShadowResources(HVIDEO hVideo, const SDL_GPUVertexBufferDescription* bindingDesc,
    const SDL_GPUVertexAttribute* attrDescs, uint32_t attrCount) {
    SDL_GPUSamplerCreateInfo si = {0};
    SDL_GPUTextureCreateInfo ti = {0};

    si.min_filter = SDL_GPU_FILTER_LINEAR; /* linear compare: hardware 2x2 PCF */
    si.mag_filter = SDL_GPU_FILTER_LINEAR;
    si.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
    si.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.enable_compare = true;
    si.compare_op = SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
    hVideo->shadowSampler = SDL3_CreateGPUSampler(hVideo->device, &si);

    /* D16 is the one depth format every SDL3 GPU backend can both render and sample. */
    ti.type = SDL_GPU_TEXTURETYPE_2D;
    ti.format = SDL_GPU_TEXTUREFORMAT_D16_UNORM;
    ti.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    ti.width = 1;
    ti.height = 1;
    ti.layer_count_or_depth = 1;
    ti.num_levels = 1;
    ti.sample_count = SDL_GPU_SAMPLECOUNT_1;
    hVideo->shadowDummy = SDL3_CreateGPUTexture(hVideo->device, &ti);
    if (!hVideo->shadowSampler || !hVideo->shadowDummy)
        return 0;

    /* AO: a plain nearest sampler and 1x1 dummy for the AO slot, which the brender fragment shader
     * always declares; the camera-depth pipeline only when C2_SSAO is on. */
    {
        SDL_GPUSamplerCreateInfo ai = {0};
        SDL_GPUTextureCreateInfo di = ti;
        ai.min_filter = SDL_GPU_FILTER_NEAREST;
        ai.mag_filter = SDL_GPU_FILTER_NEAREST;
        ai.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
        ai.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
        ai.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
        ai.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
        hVideo->aoSampler = SDL3_CreateGPUSampler(hVideo->device, &ai);
        di.format = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
        di.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
        hVideo->aoDummy = SDL3_CreateGPUTexture(hVideo->device, &di);
        if (!hVideo->aoSampler || !hVideo->aoDummy)
            return 0;
    }
    if (g_sdl3gpurend_ssao) {
        SDL_GPUColorTargetDescription target = {0};
        SDL_GPUGraphicsPipelineCreateInfo ci = {0};
        target.format = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
        ci.vertex_shader = hVideo->brenderVertShader;
        ci.fragment_shader = hVideo->brenderFragShader;
        ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
        ci.vertex_input_state.num_vertex_buffers = 1;
        ci.vertex_input_state.vertex_buffer_descriptions = bindingDesc;
        ci.vertex_input_state.num_vertex_attributes = attrCount;
        ci.vertex_input_state.vertex_attributes = attrDescs;
        ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
        ci.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
        ci.rasterizer_state.front_face = SDL_GPU_FRONTFACE_CLOCKWISE;
        ci.rasterizer_state.enable_depth_clip = true;
        ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
        ci.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
        ci.depth_stencil_state.enable_depth_test = true;
        ci.depth_stencil_state.enable_depth_write = true;
        ci.target_info.num_color_targets = 1;
        ci.target_info.color_target_descriptions = &target;
        ci.target_info.depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D16_UNORM;
        ci.target_info.has_depth_stencil_target = true;
        hVideo->aoPipe = SDL3_CreateGPUGraphicsPipeline(hVideo->device, &ci);
        if (!hVideo->aoPipe)
            BrLogPrintf("SDL3GPU: ambient occlusion unavailable (%s)\n", SDL_GetError());
        else
            BrLogPrintf("SDL3GPU: ambient occlusion on\n");
    }

    hVideo->shadowSize = g_sdl3gpurend_shadows;
    if (hVideo->shadowSize <= 0)
        return 1;
    /* Two sun cascades side by side in the top half (near left, far right); the fire light's six
     * faces, half-size, 4 x 2 in the bottom half. */
    ti.width = (Uint32)hVideo->shadowSize * 2;
    ti.height = (Uint32)hVideo->shadowSize * 2;
    hVideo->shadowTexture = SDL3_CreateGPUTexture(hVideo->device, &ti);

    {
        SDL_GPUGraphicsPipelineCreateInfo ci = {0};
        ci.vertex_shader = hVideo->brenderVertShader;
        ci.fragment_shader = hVideo->brenderFragShader;
        ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
        ci.vertex_input_state.num_vertex_buffers = 1;
        ci.vertex_input_state.vertex_buffer_descriptions = bindingDesc;
        ci.vertex_input_state.num_vertex_attributes = attrCount;
        ci.vertex_input_state.vertex_attributes = attrDescs;
        ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
        ci.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE; /* the track has one-sided walls facing away */
        ci.rasterizer_state.front_face = SDL_GPU_FRONTFACE_CLOCKWISE;
        ci.rasterizer_state.enable_depth_clip = true;
        ci.rasterizer_state.enable_depth_bias = true;
        /* Small and clamped: a large slope bias on faces steep to the light pushed a box's depth far behind
         * it, so its shadow started away from its base and looked shifted (peter-panning). */
        ci.rasterizer_state.depth_bias_constant_factor = 2.0f;
        ci.rasterizer_state.depth_bias_slope_factor = 1.0f;
        ci.rasterizer_state.depth_bias_clamp = 0.0005f;
        ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
        ci.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_LESS;
        ci.depth_stencil_state.enable_depth_test = true;
        ci.depth_stencil_state.enable_depth_write = true;
        ci.target_info.num_color_targets = 0;
        ci.target_info.depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D16_UNORM;
        ci.target_info.has_depth_stencil_target = true;
        hVideo->shadowPipe = SDL3_CreateGPUGraphicsPipeline(hVideo->device, &ci);
    }
    if (!hVideo->shadowTexture || !hVideo->shadowPipe) {
        /* Not fatal: the game still runs, with only its own shadows. */
        BrLogPrintf("SDL3GPU: sun shadows unavailable (%s)\n", SDL_GetError());
        if (hVideo->shadowPipe) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->shadowPipe); hVideo->shadowPipe = NULL; }
        if (hVideo->shadowTexture) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->shadowTexture); hVideo->shadowTexture = NULL; }
        hVideo->shadowSize = 0;
    } else {
        BrLogPrintf("SDL3GPU: sun shadows on, 2 cascades of %dx%d\n", hVideo->shadowSize, hVideo->shadowSize);
    }
    return 1;
}

static void ReleaseShadowResources(HVIDEO hVideo) {
    if (hVideo->aoPipe) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->aoPipe); hVideo->aoPipe = NULL; }
    if (hVideo->aoDummy) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->aoDummy); hVideo->aoDummy = NULL; }
    if (hVideo->aoSampler) { SDL3_ReleaseGPUSampler(hVideo->device, hVideo->aoSampler); hVideo->aoSampler = NULL; }
    if (hVideo->shadowPipe) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->shadowPipe); hVideo->shadowPipe = NULL; }
    if (hVideo->shadowTexture) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->shadowTexture); hVideo->shadowTexture = NULL; }
    if (hVideo->shadowDummy) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->shadowDummy); hVideo->shadowDummy = NULL; }
    if (hVideo->shadowSampler) { SDL3_ReleaseGPUSampler(hVideo->device, hVideo->shadowSampler); hVideo->shadowSampler = NULL; }
}

/* Binds the AO depth slot of the current pass (the dummy when texture is NULL). */
static void BindAoSlot(HVIDEO hVideo, SDL_GPUTexture* texture) {
    SDL_GPUTextureSamplerBinding b;
    if (!hVideo->currentPass || !hVideo->aoSampler)
        return;
    b.texture = texture ? texture : hVideo->aoDummy;
    b.sampler = hVideo->aoSampler;
    SDL3_BindGPUFragmentSamplers(hVideo->currentPass, SDL3GPUREND_FRAGMENT_SAMPLER_SLOT + 2, &b, 1);
}

/* Binds the shadow slot of the current pass, and the AO slot to its dummy: the brender fragment
 * shader declares both, so every pass that can run it needs something bound there even when they
 * are off. */
static void BindShadowSlot(HVIDEO hVideo, SDL_GPUTexture* texture) {
    SDL_GPUTextureSamplerBinding b;
    if (!hVideo->currentPass || !hVideo->shadowSampler)
        return;
    b.texture = texture ? texture : hVideo->shadowDummy;
    b.sampler = hVideo->shadowSampler;
    SDL3_BindGPUFragmentSamplers(hVideo->currentPass, SDL3GPUREND_FRAGMENT_SAMPLER_SLOT + 1, &b, 1);
    BindAoSlot(hVideo, NULL);
}

static int CreateDefaultTexture(HVIDEO hVideo) {
    SDL_GPUTextureCreateInfo ti = {0};
    ti.type = SDL_GPU_TEXTURETYPE_2D;
    ti.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    ti.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    ti.width = 1;
    ti.height = 1;
    ti.layer_count_or_depth = 1;
    ti.num_levels = 1;
    ti.sample_count = SDL_GPU_SAMPLECOUNT_1;

    hVideo->defaultTexture = SDL3_CreateGPUTexture(hVideo->device, &ti);
    if (!hVideo->defaultTexture) {
        BR_FATAL("SDL3GPU: Failed to create default texture.");
        return 0;
    }

    const uint32_t white = 0xFFFFFFFF;
    if (SDL3GPUREND_UploadBufferToImage(hVideo, hVideo->defaultTexture, 1, 1, 0, 0,
            &white, sizeof(white)) != 0)
        return 0;

    return 1;
}

static int CreateOverlayQuad(HVIDEO hVideo) {
    float quad[] = {
         1.0f, -1.0f,   1.0f, 1.0f,
         1.0f,  1.0f,   1.0f, 0.0f,
        -1.0f,  1.0f,   0.0f, 0.0f,
        -1.0f, -1.0f,   0.0f, 1.0f,
    };
    uint16_t quadIdx[] = {0, 1, 3, 1, 2, 3};

    SDL_GPUBufferCreateInfo bi = {0};
    bi.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
    bi.size = sizeof(quad);
    hVideo->overlayQuadVbo = SDL3_CreateGPUBuffer(hVideo->device, &bi);
    if (!hVideo->overlayQuadVbo) {
        BR_FATAL("SDL3GPU: Failed to create overlay quad VBO.");
        return 0;
    }

    bi.usage = SDL_GPU_BUFFERUSAGE_INDEX;
    bi.size = sizeof(quadIdx);
    hVideo->overlayQuadIbo = SDL3_CreateGPUBuffer(hVideo->device, &bi);
    if (!hVideo->overlayQuadIbo) {
        BR_FATAL("SDL3GPU: Failed to create overlay quad IBO.");
        return 0;
    }

    /* Static resources upload through the staging path (fills slot 0; its
     * fence is waited in the first SDL3GPUREND_EnsureRecording). */
    if (SDL3GPUREND_UploadBufferToBuffer(hVideo, hVideo->overlayQuadVbo, quad, sizeof(quad)) != 0)
        return 0;
    if (SDL3GPUREND_UploadBufferToBuffer(hVideo, hVideo->overlayQuadIbo, quadIdx, sizeof(quadIdx)) != 0)
        return 0;

    return 1;
}

/*
 * Ensures the current frame slot has a mapped staging transfer buffer with at
 * least `need` free bytes. Grows (waits the slot's pending upload first) when
 * the current staging buffer is exhausted.
 */
static int EnsureStagingCapacity(HVIDEO hVideo, size_t need) {
    uint32_t f = hVideo->currentFrame;

    if (hVideo->stagingTransfer[f] &&
        hVideo->stagingMapped[f] &&
        hVideo->stagingOffset[f] + need <= hVideo->stagingSize[f]) {
        return 1;
    }

    if (hVideo->uploadFence[f]) {
        WaitFence(hVideo->device, hVideo->uploadFence[f]);
        hVideo->uploadFence[f] = NULL;
    }
    if (hVideo->stagingMapped[f]) {
        SDL3_UnmapGPUTransferBuffer(hVideo->device, hVideo->stagingTransfer[f]);
        hVideo->stagingMapped[f] = NULL;
    }

    size_t newSize = hVideo->stagingSize[f] ? hVideo->stagingSize[f] * 2 : SDL3GPUREND_DEFAULT_STAGING_CAPACITY;
    while (newSize < need) newSize *= 2;

    SDL_GPUTransferBufferCreateInfo tci = {0};
    tci.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    tci.size = newSize;
    SDL_GPUTransferBuffer* tb = SDL3_CreateGPUTransferBuffer(hVideo->device, &tci);
    if (!tb) {
        BR_FATAL("SDL3GPU: Failed to create staging transfer buffer.");
        return 0;
    }

    if (hVideo->stagingTransfer[f])
        SDL3_ReleaseGPUTransferBuffer(hVideo->device, hVideo->stagingTransfer[f]);
    hVideo->stagingTransfer[f] = tb;
    hVideo->stagingSize[f] = newSize;
    hVideo->stagingOffset[f] = 0;
    hVideo->stagingMapped[f] = SDL3_MapGPUTransferBuffer(hVideo->device, tb, false);
    if (!hVideo->stagingMapped[f]) {
        BR_FATAL("SDL3GPU: Failed to map staging transfer buffer.");
        return 0;
    }
    return 1;
}

static int EnsureStagingMapped(HVIDEO hVideo, uint32_t f) {
    if (hVideo->stagingMapped[f]) return 1;
    if (!hVideo->stagingTransfer[f])
        return EnsureStagingCapacity(hVideo, SDL3GPUREND_DEFAULT_STAGING_CAPACITY);
    hVideo->stagingMapped[f] = SDL3_MapGPUTransferBuffer(hVideo->device, hVideo->stagingTransfer[f], false);
    return hVideo->stagingMapped[f] != NULL;
}

/* One copy pass per frame. Submitting each copy made the CPU wait, and cycling the buffer leaked memory. */
static SDL_GPUCommandBuffer* g_upload_cmd;
static SDL_GPUCopyPass* g_upload_copy;

static void FlushStagingUploads(HVIDEO hVideo) {
    uint32_t f;

    if (g_upload_cmd == NULL)
        return;
    f = hVideo->currentFrame;
    if (hVideo->stagingMapped[f]) {
        SDL3_UnmapGPUTransferBuffer(hVideo->device, hVideo->stagingTransfer[f]);
        hVideo->stagingMapped[f] = NULL;
    }
    SDL3_EndGPUCopyPass(g_upload_copy);
    g_upload_copy = NULL;
    if (hVideo->uploadFence[f] != NULL) {
        WaitFence(hVideo->device, hVideo->uploadFence[f]);
        hVideo->uploadFence[f] = NULL;
    }
    hVideo->uploadFence[f] = SDL3_SubmitGPUCommandBufferAndAcquireFence(g_upload_cmd);
    g_upload_cmd = NULL;
    if (!hVideo->uploadFence[f])
        BR_FATAL1("SDL3GPU: Failed to submit upload command buffer (%s).", SDL3_GetError());
    hVideo->stagingOffset[f] = 0;
}

static int QueueStagingCopy(HVIDEO hVideo, const void* hostData, size_t size, SDL_GPUTexture* texture,
    SDL_GPUBuffer* buffer, Uint32 width, Uint32 height, Uint32 dstX, Uint32 dstY, Uint32 mipLevel) {
    uint32_t f = hVideo->currentFrame;
    size_t offset;

    offset = (hVideo->stagingOffset[f] + 255u) & ~(size_t)255u;
    if (hVideo->stagingTransfer[f] == NULL || offset + size > hVideo->stagingSize[f]) {
        FlushStagingUploads(hVideo);
        offset = 0;
        if (!EnsureStagingCapacity(hVideo, size))
            return -1;
    }
    if (!hVideo->stagingMapped[f]) {
        hVideo->stagingMapped[f] = SDL3_MapGPUTransferBuffer(hVideo->device, hVideo->stagingTransfer[f], false);
        if (!hVideo->stagingMapped[f])
            return -1;
    }
    memcpy((char*)hVideo->stagingMapped[f] + offset, hostData, size);
    hVideo->stagingOffset[f] = offset + size;
    if (g_upload_cmd == NULL) {
        g_upload_cmd = SDL3_AcquireGPUCommandBuffer(hVideo->device);
        if (!g_upload_cmd) {
            BR_FATAL1("SDL3GPU: Failed to acquire upload command buffer (%s).", SDL3_GetError());
            return -1;
        }
        g_upload_copy = SDL3_BeginGPUCopyPass(g_upload_cmd);
    }
    if (texture != NULL) {
        SDL_GPUTextureTransferInfo src = {0};
        SDL_GPUTextureRegion dst = {0};
        src.transfer_buffer = hVideo->stagingTransfer[f];
        src.offset = (Uint32)offset;
        dst.texture = texture;
        dst.mip_level = mipLevel;
        dst.w = width;
        dst.h = height;
        dst.d = 1;
        dst.x = dstX;
        dst.y = dstY;
        SDL3_UploadToGPUTexture(g_upload_copy, &src, &dst, false);
    } else {
        SDL_GPUTransferBufferLocation src = { hVideo->stagingTransfer[f], (Uint32)offset };
        SDL_GPUBufferRegion dst = { buffer, 0, (Uint32)size };
        SDL3_UploadToGPUBuffer(g_upload_copy, &src, &dst, false);
    }
    return 0;
}

int SDL3GPUREND_UploadBufferToBuffer(HVIDEO hVideo, SDL_GPUBuffer* buffer, const void* hostData, size_t size) {
    if (!hostData || size == 0) return -1;
    return QueueStagingCopy(hVideo, hostData, size, NULL, buffer, 0, 0, 0, 0, 0);
}

static int CreateRings(HVIDEO hVideo) {
    hVideo->dynVboCapacity = SDL3GPUREND_DEFAULT_RING_VBO_CAPACITY;
    hVideo->dynIboCapacity = SDL3GPUREND_DEFAULT_RING_IBO_CAPACITY;

    for (uint32_t f = 0; f < MAX_FRAMES_IN_FLIGHT; f++) {
        SDL_GPUBufferCreateInfo bi = {0};
        bi.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
        bi.size = hVideo->dynVboCapacity;
        hVideo->dynVbo[f] = SDL3_CreateGPUBuffer(hVideo->device, &bi);
        if (!hVideo->dynVbo[f]) {
            BR_FATAL("SDL3GPU: Failed to create dynamic VBO.");
            return 0;
        }

        bi.usage = SDL_GPU_BUFFERUSAGE_INDEX;
        bi.size = hVideo->dynIboCapacity;
        hVideo->dynIbo[f] = SDL3_CreateGPUBuffer(hVideo->device, &bi);
        if (!hVideo->dynIbo[f]) {
            BR_FATAL("SDL3GPU: Failed to create dynamic IBO.");
            return 0;
        }

        SDL_GPUTransferBufferCreateInfo tci = {0};
        tci.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        tci.size = hVideo->dynVboCapacity;
        hVideo->dynVboTransfer[f] = SDL3_CreateGPUTransferBuffer(hVideo->device, &tci);
        if (!hVideo->dynVboTransfer[f]) {
            BR_FATAL("SDL3GPU: Failed to create dynamic VBO transfer buffer.");
            return 0;
        }
        hVideo->dynVboMapped[f] = SDL3_MapGPUTransferBuffer(hVideo->device, hVideo->dynVboTransfer[f], false);
        if (!hVideo->dynVboMapped[f]) {
            BR_FATAL("SDL3GPU: Failed to map dynamic VBO transfer buffer.");
            return 0;
        }

        tci.size = hVideo->dynIboCapacity;
        hVideo->dynIboTransfer[f] = SDL3_CreateGPUTransferBuffer(hVideo->device, &tci);
        if (!hVideo->dynIboTransfer[f]) {
            BR_FATAL("SDL3GPU: Failed to create dynamic IBO transfer buffer.");
            return 0;
        }
        hVideo->dynIboMapped[f] = SDL3_MapGPUTransferBuffer(hVideo->device, hVideo->dynIboTransfer[f], false);
        if (!hVideo->dynIboMapped[f]) {
            BR_FATAL("SDL3GPU: Failed to map dynamic IBO transfer buffer.");
            return 0;
        }

        tci.size = SDL3GPUREND_DEFAULT_STAGING_CAPACITY;
        hVideo->stagingTransfer[f] = SDL3_CreateGPUTransferBuffer(hVideo->device, &tci);
        if (!hVideo->stagingTransfer[f]) {
            BR_FATAL("SDL3GPU: Failed to create staging transfer buffer.");
            return 0;
        }
        hVideo->stagingMapped[f] = SDL3_MapGPUTransferBuffer(hVideo->device, hVideo->stagingTransfer[f], false);
        if (!hVideo->stagingMapped[f]) {
            BR_FATAL("SDL3GPU: Failed to map staging transfer buffer.");
            return 0;
        }
        hVideo->stagingSize[f] = SDL3GPUREND_DEFAULT_STAGING_CAPACITY;
    }
    return 1;
}

static void ReleaseRings(HVIDEO hVideo) {
    SDL_GPUDevice* device = hVideo->device;
    if (!device) return;
    for (uint32_t f = 0; f < MAX_FRAMES_IN_FLIGHT; f++) {
        if (hVideo->dynVboMapped[f]) { SDL3_UnmapGPUTransferBuffer(device, hVideo->dynVboTransfer[f]); hVideo->dynVboMapped[f] = NULL; }
        if (hVideo->dynIboMapped[f]) { SDL3_UnmapGPUTransferBuffer(device, hVideo->dynIboTransfer[f]); hVideo->dynIboMapped[f] = NULL; }
        if (hVideo->stagingMapped[f]) { SDL3_UnmapGPUTransferBuffer(device, hVideo->stagingTransfer[f]); hVideo->stagingMapped[f] = NULL; }
        if (hVideo->dynVboTransfer[f]) { SDL3_ReleaseGPUTransferBuffer(device, hVideo->dynVboTransfer[f]); hVideo->dynVboTransfer[f] = NULL; }
        if (hVideo->dynIboTransfer[f]) { SDL3_ReleaseGPUTransferBuffer(device, hVideo->dynIboTransfer[f]); hVideo->dynIboTransfer[f] = NULL; }
        if (hVideo->stagingTransfer[f]) { SDL3_ReleaseGPUTransferBuffer(device, hVideo->stagingTransfer[f]); hVideo->stagingTransfer[f] = NULL; }
        if (hVideo->dynVbo[f]) { SDL3_ReleaseGPUBuffer(device, hVideo->dynVbo[f]); hVideo->dynVbo[f] = NULL; }
        if (hVideo->dynIbo[f]) { SDL3_ReleaseGPUBuffer(device, hVideo->dynIbo[f]); hVideo->dynIbo[f] = NULL; }
    }
}

/* SDL3GPUREND_CreateShader with an explicit fragment sampler count: the brender fragment shader has
 * two (main_texture, shadow_map), every other one has main_texture only. */
static SDL_GPUShader* CreateShaderWithSamplers(HVIDEO hVideo, const SDL3GPUREND_ShaderSource* source,
    SDL_GPUShaderStage stage, Uint32 fragUniformBuffers, Uint32 fragSamplers);

SDL_GPUShader* SDL3GPUREND_CreateShader(HVIDEO hVideo, const SDL3GPUREND_ShaderSource* source, SDL_GPUShaderStage stage,
    Uint32 fragUniformBuffers) {
    return CreateShaderWithSamplers(hVideo, source, stage, fragUniformBuffers, 1);
}

static SDL_GPUShader* CreateShaderWithSamplers(HVIDEO hVideo, const SDL3GPUREND_ShaderSource* source,
    SDL_GPUShaderStage stage, Uint32 fragUniformBuffers, Uint32 fragSamplers) {
    SDL_GPUShaderCreateInfo ci = {0};

    /* Select the source for the device's backend. The Metal backend always
     * takes MSL source (the format mask is MSL | METALLIB); the D3D12 and
     * Vulkan backends take DXIL and SPIR-V respectively. */
    if (hVideo->shaderFormat & SDL_GPU_SHADERFORMAT_SPIRV) {
        ci.format = SDL_GPU_SHADERFORMAT_SPIRV;
        ci.code = (const Uint8*)source->spirv;
        ci.code_size = source->spirv_size;
        ci.entrypoint = "main";
    } else if (hVideo->shaderFormat & SDL_GPU_SHADERFORMAT_MSL) {
        ci.format = SDL_GPU_SHADERFORMAT_MSL;
        ci.code = (const Uint8*)source->msl;
        ci.code_size = source->msl_size;
        ci.entrypoint = "main0";
    } else if (hVideo->shaderFormat & SDL_GPU_SHADERFORMAT_DXIL) {
        ci.format = SDL_GPU_SHADERFORMAT_DXIL;
        ci.code = (const Uint8*)source->dxil;
        ci.code_size = source->dxil_size;
        ci.entrypoint = "main";
    } else {
        BR_FATAL1("SDL3GPU: Unsupported device shader format 0x%x.", hVideo->shaderFormat);
        return NULL;
    }

    if (!ci.code || ci.code_size == 0) {
        BR_FATAL2("SDL3GPU: No %s shader source for device format 0x%x (not built into this binary).",
            stage == SDL_GPU_SHADERSTAGE_VERTEX ? "vertex" : "fragment", ci.format);
        return NULL;
    }

    ci.stage = stage;
    ci.num_samplers = 0;
    ci.num_storage_textures = 0;
    ci.num_storage_buffers = 0;
    ci.num_uniform_buffers = 0;

    if (stage == SDL_GPU_SHADERSTAGE_VERTEX) {
        /* set1: model + scene UBOs. */
        ci.num_uniform_buffers = 2;
    } else {
        /* set2: main_texture sampler; set3: model + scene UBOs (+ text colour
         * at slot 2 for the text shader). */
        ci.num_samplers = fragSamplers;
        ci.num_uniform_buffers = fragUniformBuffers;
    }

    SDL_GPUShader* shader = SDL3_CreateGPUShader(hVideo->device, &ci);
    if (!shader) {
        BR_FATAL("SDL3GPU: Failed to create shader.");
        return NULL;
    }
    return shader;
}

SDL_GPUGraphicsPipeline* SDL3GPUREND_CreateGraphicsPipeline(HVIDEO hVideo,
    SDL_GPUShader* vertModule, SDL_GPUShader* fragModule,
    const SDL_GPUVertexBufferDescription* bindingDesc,
    const SDL_GPUVertexAttribute* attrDescs, uint32_t attrCount,
    uint32_t width, uint32_t height, bool blendEnable,
    bool depthTestEnable, bool depthWriteEnable,
    SDL_GPUCompareOp compareOp, SDL_GPUCullMode cullMode, SDL_GPUFrontFace frontFace) {

    (void)width;
    (void)height;

    SDL_GPUGraphicsPipelineCreateInfo ci = {0};
    ci.vertex_shader = vertModule;
    ci.fragment_shader = fragModule;
    ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;

    ci.vertex_input_state.num_vertex_buffers = bindingDesc ? 1 : 0;
    ci.vertex_input_state.vertex_buffer_descriptions = bindingDesc;
    ci.vertex_input_state.num_vertex_attributes = attrCount;
    ci.vertex_input_state.vertex_attributes = attrDescs;

    ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    ci.rasterizer_state.cull_mode = cullMode;
    ci.rasterizer_state.front_face = frontFace;
    ci.rasterizer_state.enable_depth_clip = true;
    ci.rasterizer_state.enable_depth_bias = false;
    ci.rasterizer_state.depth_bias_constant_factor = 0.0f;
    ci.rasterizer_state.depth_bias_clamp = 0.0f;
    ci.rasterizer_state.depth_bias_slope_factor = 0.0f;

    ci.multisample_state.sample_count = hVideo->sampleCount; /* must match the pass targets (C2_MSAA) */
    ci.multisample_state.sample_mask = 0;
    ci.multisample_state.enable_mask = false;
    ci.multisample_state.enable_alpha_to_coverage = false;

    ci.depth_stencil_state.compare_op = compareOp;
    ci.depth_stencil_state.enable_depth_test = depthTestEnable;
    ci.depth_stencil_state.enable_depth_write = depthWriteEnable;
    ci.depth_stencil_state.enable_stencil_test = false;
    ci.depth_stencil_state.compare_mask = 0xFF;
    ci.depth_stencil_state.write_mask = 0xFF;

    SDL_GPUColorTargetBlendState blend = {0};
    blend.color_write_mask = SDL_GPU_COLORCOMPONENT_R | SDL_GPU_COLORCOMPONENT_G |
                             SDL_GPU_COLORCOMPONENT_B | SDL_GPU_COLORCOMPONENT_A;
    blend.enable_blend = blendEnable;
    blend.enable_color_write_mask = false;
    if (blendEnable) {
        blend.src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA;
        blend.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        blend.color_blend_op = SDL_GPU_BLENDOP_ADD;
        blend.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        blend.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        blend.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    }

    /* Pipelines always declare the depth attachment: every render pass targets
     * transferTexture + depthTexture, and depth testing simply stays disabled
     * when the flags say so (mirrors the VK driver). */
    SDL_GPUColorTargetDescription target = {0};
    target.format = hVideo->swapchainTextureFormat;
    target.blend_state = blend;

    ci.target_info.color_target_descriptions = &target;
    ci.target_info.num_color_targets = 1;
    ci.target_info.depth_stencil_format = hVideo->depthFormat;
    ci.target_info.has_depth_stencil_target = true;

    SDL_GPUGraphicsPipeline* pipeline = SDL3_CreateGPUGraphicsPipeline(hVideo->device, &ci);
    if (!pipeline) {
        BR_FATAL("SDL3GPU: Failed to create graphics pipeline.");
        return NULL;
    }
    return pipeline;
}

static const char* SDL3GPUREND_ShaderFormatName(SDL_GPUShaderFormat format) {
    if (format & SDL_GPU_SHADERFORMAT_SPIRV) return "Vulkan (SPIR-V)";
    if (format & SDL_GPU_SHADERFORMAT_MSL) return "Metal (MSL)";
    if (format & SDL_GPU_SHADERFORMAT_DXIL) return "D3D12 (DXIL)";
    return "unknown";
}

HVIDEO SDL3GPUREND_VideoOpen(HVIDEO hVideo, void* parent,
    const SDL3GPUREND_ShaderSource brender[2],
    const SDL3GPUREND_ShaderSource overlay[2],
    const SDL3GPUREND_ShaderSource defaultShaders[2],
    br_device_sdl3gpu_callback_procs* callbacks, int width, int height,
    bool debug_mode) {

    if (hVideo == NULL) {
        BR_FATAL("VIDEO: Invalid handle.");
        return NULL;
    }

    memset(hVideo, 0, sizeof(VIDEO));
    hVideo->res = parent;

    /* Resolve the SDL3 symbol table before the first SDL3 call. Standalone
     * builds bind the pointers at compile time; dynamic builds (dethrace)
     * resolve them from the SDL3 library handle the host passed in the
     * callbacks structure (or load SDL3 themselves if none was given). */
    if (SDL3GPUREND_LoadSDLSymbols(callbacks ? callbacks->sdl3_handle : NULL) != 0) {
        return NULL;
    }

    if (callbacks) {
        hVideo->get_window_size = callbacks->get_window_size;
        hVideo->get_viewport = callbacks->get_viewport;
    }

    /* Fall back to the embedded sources (sdl3_shaders.c) when the caller does
     * not supply shaders. */
    if (!brender) brender = brender_shaders;
    if (!overlay) overlay = overlay_shaders;
    if (!defaultShaders) defaultShaders = brender_shaders;

    hVideo->window = callbacks && callbacks->get_window ? (SDL_Window*)callbacks->get_window() : NULL;
    if (hVideo->window == NULL) {
        BR_FATAL("SDL3GPU: No window provided (get_window callback missing).");
        return NULL;
    }

    /* Request every shader format this build embeds, so whichever backend SDL3
     * GPU picks, its shader format is supported. On Metal the returned mask is
     * MSL | METALLIB; we create MSL shaders (SDL3 accepts MSL source whenever
     * the MSL bit is set). */
    SDL_GPUShaderFormat shaderFormats = SDL_GPU_SHADERFORMAT_SPIRV;
#if SDL3GPUREND_SHADERFORMAT_MSL_AVAILABLE
    shaderFormats |= SDL_GPU_SHADERFORMAT_MSL;
#endif
#if SDL3GPUREND_SHADERFORMAT_DXIL_AVAILABLE
    shaderFormats |= SDL_GPU_SHADERFORMAT_DXIL;
#endif

    hVideo->device = SDL3_CreateGPUDevice(shaderFormats, debug_mode, NULL);
    if (!hVideo->device) {
        BR_FATAL("SDL3GPU: Failed to create GPU device.");
        return NULL;
    }
    if (debug_mode) {
        BrLogPrintf("SDL3GPU: device created with debug/validation enabled\n");
    }
    hVideo->shaderFormat = SDL3_GetGPUShaderFormats(hVideo->device);
    if ((hVideo->shaderFormat & SDL_GPU_SHADERFORMAT_SPIRV) == 0 &&
        (hVideo->shaderFormat & SDL_GPU_SHADERFORMAT_MSL) == 0 &&
        (hVideo->shaderFormat & SDL_GPU_SHADERFORMAT_DXIL) == 0) {
        BR_FATAL1("SDL3GPU: Device backend needs shader format 0x%x, which this build does not provide.",
            hVideo->shaderFormat);
        return NULL;
    }

    if (!SDL3_ClaimWindowForGPUDevice(hVideo->device, hVideo->window)) {
        BR_FATAL("SDL3GPU: Failed to claim window for GPU device.");
        return NULL;
    }
    /* Vsync queues a late frame and the next one waits a whole refresh. Mailbox
     * replaces that pending image, so a short stall does not double up. */
    if (SDL3_WindowSupportsGPUPresentMode(hVideo->device, hVideo->window, SDL_GPU_PRESENTMODE_MAILBOX))
        SDL3_SetGPUSwapchainParameters(hVideo->device, hVideo->window,
            SDL_GPU_SWAPCHAINCOMPOSITION_SDR, SDL_GPU_PRESENTMODE_MAILBOX);

    hVideo->swapchainTextureFormat = SDL3_GetGPUSwapchainTextureFormat(hVideo->device, hVideo->window);
    hVideo->depthFormat = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;

    if (width <= 0 || height <= 0) {
        SDL3_GetWindowSizeInPixels(hVideo->window, &width, &height);
    }
    hVideo->windowWidth = width;
    hVideo->windowHeight = height;

    ChooseSampleCount(hVideo);
    if (!CreateOffscreenTargets(hVideo))
        goto cleanup;
    if (!CreateSamplers(hVideo))
        goto cleanup;
    if (!CreateRings(hVideo))
        goto cleanup;
    if (!CreateOverlayQuad(hVideo))
        goto cleanup;
    if (!CreateDefaultTexture(hVideo))
        goto cleanup;

    hVideo->brenderVertShader = SDL3GPUREND_CreateShader(hVideo, &brender[SDL3GPUREND_STAGE_VERTEX], SDL_GPU_SHADERSTAGE_VERTEX, 2);
    hVideo->brenderFragShader = CreateShaderWithSamplers(hVideo, &brender[SDL3GPUREND_STAGE_FRAGMENT], SDL_GPU_SHADERSTAGE_FRAGMENT, 2, 3);
    hVideo->overlayVertShader = SDL3GPUREND_CreateShader(hVideo, &overlay[SDL3GPUREND_STAGE_VERTEX], SDL_GPU_SHADERSTAGE_VERTEX, 2);
    hVideo->overlayFragShader = SDL3GPUREND_CreateShader(hVideo, &overlay[SDL3GPUREND_STAGE_FRAGMENT], SDL_GPU_SHADERSTAGE_FRAGMENT, 2);
    if (!hVideo->brenderVertShader || !hVideo->brenderFragShader ||
        !hVideo->overlayVertShader || !hVideo->overlayFragShader)
        goto cleanup_shaders;

    {
        SDL_GPUVertexBufferDescription bindingDesc = {0};
        bindingDesc.slot = 0;
        bindingDesc.pitch = sizeof(sdl3_vertex_f);
        bindingDesc.input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
        bindingDesc.instance_step_rate = 0;

        SDL_GPUVertexAttribute attrDescs[4] = {0};
        attrDescs[0].location = 0;
        attrDescs[0].buffer_slot = 0;
        attrDescs[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
        attrDescs[0].offset = offsetof(sdl3_vertex_f, p);
        attrDescs[1].location = 1;
        attrDescs[1].buffer_slot = 0;
        attrDescs[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
        attrDescs[1].offset = offsetof(sdl3_vertex_f, map);
        attrDescs[2].location = 2;
        attrDescs[2].buffer_slot = 0;
        attrDescs[2].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
        attrDescs[2].offset = offsetof(sdl3_vertex_f, n);
        attrDescs[3].location = 3;
        attrDescs[3].buffer_slot = 0;
        attrDescs[3].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4;
        attrDescs[3].offset = offsetof(sdl3_vertex_f, c);

        SDL_GPUCullMode cull_mode[3] = {
            SDL_GPU_CULLMODE_NONE, SDL_GPU_CULLMODE_BACK, SDL_GPU_CULLMODE_BACK
        };
        SDL_GPUFrontFace front_face[3] = {
            SDL_GPU_FRONTFACE_CLOCKWISE, SDL_GPU_FRONTFACE_CLOCKWISE, SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE
        };
        int ci;
        for (ci = 0; ci < 3; ci++) {
            hVideo->brenderPipe[ci] = SDL3GPUREND_CreateGraphicsPipeline(hVideo,
                hVideo->brenderVertShader, hVideo->brenderFragShader,
                &bindingDesc, attrDescs, 4,
                hVideo->windowWidth, hVideo->windowHeight, false, true, true,
                SDL_GPU_COMPAREOP_LESS, cull_mode[ci], front_face[ci]);
            hVideo->brenderPipeNoDepth[ci] = SDL3GPUREND_CreateGraphicsPipeline(hVideo,
                hVideo->brenderVertShader, hVideo->brenderFragShader,
                &bindingDesc, attrDescs, 4,
                hVideo->windowWidth, hVideo->windowHeight, false, false, false,
                SDL_GPU_COMPAREOP_LESS, cull_mode[ci], front_face[ci]);
            hVideo->brenderPipeLE[ci] = SDL3GPUREND_CreateGraphicsPipeline(hVideo,
                hVideo->brenderVertShader, hVideo->brenderFragShader,
                &bindingDesc, attrDescs, 4,
                hVideo->windowWidth, hVideo->windowHeight, false, true, true,
                SDL_GPU_COMPAREOP_LESS_OR_EQUAL, cull_mode[ci], front_face[ci]);
            hVideo->brenderBlendPipe[ci] = SDL3GPUREND_CreateGraphicsPipeline(hVideo,
                hVideo->brenderVertShader, hVideo->brenderFragShader,
                &bindingDesc, attrDescs, 4,
                hVideo->windowWidth, hVideo->windowHeight, true, true, false,
                SDL_GPU_COMPAREOP_LESS, cull_mode[ci], front_face[ci]);
            hVideo->brenderBlendPipeNoDepth[ci] = SDL3GPUREND_CreateGraphicsPipeline(hVideo,
                hVideo->brenderVertShader, hVideo->brenderFragShader,
                &bindingDesc, attrDescs, 4,
                hVideo->windowWidth, hVideo->windowHeight, true, false, false,
                SDL_GPU_COMPAREOP_LESS, cull_mode[ci], front_face[ci]);
            hVideo->brenderBlendPipeLE[ci] = SDL3GPUREND_CreateGraphicsPipeline(hVideo,
                hVideo->brenderVertShader, hVideo->brenderFragShader,
                &bindingDesc, attrDescs, 4,
                hVideo->windowWidth, hVideo->windowHeight, true, true, false,
                SDL_GPU_COMPAREOP_LESS_OR_EQUAL, cull_mode[ci], front_face[ci]);
            if (!hVideo->brenderPipe[ci] || !hVideo->brenderPipeNoDepth[ci] || !hVideo->brenderPipeLE[ci]
                || !hVideo->brenderBlendPipe[ci] || !hVideo->brenderBlendPipeNoDepth[ci]
                || !hVideo->brenderBlendPipeLE[ci])
                goto cleanup_shaders;
        }
        if (!CreateShadowResources(hVideo, &bindingDesc, attrDescs, 4))
            goto cleanup_shaders;
    }

    /* Default shaders/pipeline alias the brender ones unless the caller
     * supplied a distinct pair. */
    if (defaultShaders != brender_shaders) {
        hVideo->defaultVertShader = SDL3GPUREND_CreateShader(hVideo, &defaultShaders[SDL3GPUREND_STAGE_VERTEX], SDL_GPU_SHADERSTAGE_VERTEX, 2);
        hVideo->defaultFragShader = SDL3GPUREND_CreateShader(hVideo, &defaultShaders[SDL3GPUREND_STAGE_FRAGMENT], SDL_GPU_SHADERSTAGE_FRAGMENT, 2);
    }
    hVideo->defaultPipeline = hVideo->brenderPipe[0];

    {
        SDL_GPUVertexBufferDescription bindingDesc = {0};
        bindingDesc.slot = 0;
        bindingDesc.pitch = 4 * sizeof(float);
        bindingDesc.input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
        bindingDesc.instance_step_rate = 0;

        SDL_GPUVertexAttribute attrDescs[2] = {0};
        attrDescs[0].location = 0;
        attrDescs[0].buffer_slot = 0;
        attrDescs[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
        attrDescs[0].offset = 0;
        attrDescs[1].location = 1;
        attrDescs[1].buffer_slot = 0;
        attrDescs[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
        attrDescs[1].offset = 2 * sizeof(float);

        hVideo->overlayPipeline = SDL3GPUREND_CreateGraphicsPipeline(hVideo,
            hVideo->overlayVertShader, hVideo->overlayFragShader,
            &bindingDesc, attrDescs, 2,
            hVideo->windowWidth, hVideo->windowHeight, true, false, false,
            SDL_GPU_COMPAREOP_LESS, SDL_GPU_CULLMODE_NONE, SDL_GPU_FRONTFACE_CLOCKWISE);
        if (!hVideo->overlayPipeline)
            goto cleanup_shaders;
    }

    /* Text pipeline: glyph quads (same vertex layout as the overlay) sampled
     * through text.vert/text.frag. The text colour block lives at fragment
     * uniform slot 2, so the fragment shader needs 3 uniform slots. */
    hVideo->textVertShader = SDL3GPUREND_CreateShader(hVideo, &text_shaders[SDL3GPUREND_STAGE_VERTEX],
        SDL_GPU_SHADERSTAGE_VERTEX, 2);
    hVideo->textFragShader = SDL3GPUREND_CreateShader(hVideo, &text_shaders[SDL3GPUREND_STAGE_FRAGMENT],
        SDL_GPU_SHADERSTAGE_FRAGMENT, 3);
    if (!hVideo->textVertShader || !hVideo->textFragShader)
        goto cleanup_shaders;

    {
        SDL_GPUVertexBufferDescription bindingDesc = {0};
        bindingDesc.slot = 0;
        bindingDesc.pitch = 4 * sizeof(float);
        bindingDesc.input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
        bindingDesc.instance_step_rate = 0;

        SDL_GPUVertexAttribute attrDescs[2] = {0};
        attrDescs[0].location = 0;
        attrDescs[0].buffer_slot = 0;
        attrDescs[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
        attrDescs[0].offset = 0;
        attrDescs[1].location = 1;
        attrDescs[1].buffer_slot = 0;
        attrDescs[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
        attrDescs[1].offset = 2 * sizeof(float);

        hVideo->textPipeline = SDL3GPUREND_CreateGraphicsPipeline(hVideo,
            hVideo->textVertShader, hVideo->textFragShader,
            &bindingDesc, attrDescs, 2,
            hVideo->windowWidth, hVideo->windowHeight, true, false, false,
            SDL_GPU_COMPAREOP_LESS, SDL_GPU_CULLMODE_NONE, SDL_GPU_FRONTFACE_CLOCKWISE);
        if (!hVideo->textPipeline)
            goto cleanup_shaders;
    }

    BrLogPrintf("SDL3GPU: GPU device initialized (%s, framebuffer %dx%d)\n",
        SDL3GPUREND_ShaderFormatName(hVideo->shaderFormat),
        hVideo->windowWidth, hVideo->windowHeight);

    g_sdl3gpurend_video = hVideo;
    return hVideo;

cleanup_shaders:
    ReleaseShadowResources(hVideo);
    if (hVideo->textPipeline) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->textPipeline); hVideo->textPipeline = NULL; }
    if (hVideo->textFragShader) { SDL3_ReleaseGPUShader(hVideo->device, hVideo->textFragShader); hVideo->textFragShader = NULL; }
    if (hVideo->textVertShader) { SDL3_ReleaseGPUShader(hVideo->device, hVideo->textVertShader); hVideo->textVertShader = NULL; }
    if (hVideo->overlayVertShader) SDL3_ReleaseGPUShader(hVideo->device, hVideo->overlayVertShader);
    if (hVideo->overlayFragShader) SDL3_ReleaseGPUShader(hVideo->device, hVideo->overlayFragShader);
    if (hVideo->brenderFragShader) SDL3_ReleaseGPUShader(hVideo->device, hVideo->brenderFragShader);
    if (hVideo->brenderVertShader) SDL3_ReleaseGPUShader(hVideo->device, hVideo->brenderVertShader);
cleanup:
    ReleaseRings(hVideo);
    if (hVideo->overlayQuadIbo) { SDL3_ReleaseGPUBuffer(hVideo->device, hVideo->overlayQuadIbo); hVideo->overlayQuadIbo = NULL; }
    if (hVideo->overlayQuadVbo) { SDL3_ReleaseGPUBuffer(hVideo->device, hVideo->overlayQuadVbo); hVideo->overlayQuadVbo = NULL; }
    if (hVideo->samplerNearest) { SDL3_ReleaseGPUSampler(hVideo->device, hVideo->samplerNearest); hVideo->samplerNearest = NULL; }
    if (hVideo->samplerLinear) { SDL3_ReleaseGPUSampler(hVideo->device, hVideo->samplerLinear); hVideo->samplerLinear = NULL; }
    ReleaseOffscreenTargets(hVideo);
    if (hVideo->window) { SDL3_ReleaseWindowFromGPUDevice(hVideo->device, hVideo->window); }
    if (hVideo->device) { SDL3_DestroyGPUDevice(hVideo->device); hVideo->device = NULL; }
    hVideo->window = NULL;
    return NULL;
}

void SDL3GPUREND_VideoClose(HVIDEO hVideo) {
    if (!hVideo || !hVideo->device) return;

    for (uint32_t f = 0; f < MAX_FRAMES_IN_FLIGHT; f++) {
        WaitFence(hVideo->device, hVideo->frameFence[f]);
        hVideo->frameFence[f] = NULL;
        WaitFence(hVideo->device, hVideo->ringUploadFence[f]);
        hVideo->ringUploadFence[f] = NULL;
        WaitFence(hVideo->device, hVideo->uploadFence[f]);
        hVideo->uploadFence[f] = NULL;
    }

    /* Drain any submitted command buffer whose fence we may no longer hold
     * (e.g. an upload fence overwritten by a later upload) so every resource
     * is released before the device is destroyed. */
    SDL3_WaitForGPUIdle(hVideo->device);

    SDL3GPUREND_ReleaseImmediateScrap(hVideo->device);
    free(hVideo->transparent);
    hVideo->transparent = NULL;
    hVideo->transparentCount = 0;
    hVideo->transparentCap = 0;
    free(hVideo->postOverlay);
    hVideo->postOverlay = NULL;
    hVideo->postOverlayCount = 0;
    hVideo->postOverlayCap = 0;
    free(hVideo->opaque);
    hVideo->opaque = NULL;
    hVideo->opaqueCount = 0;
    hVideo->opaqueCap = 0;
    ReleaseShadowResources(hVideo);
    ReleaseRings(hVideo);

    if (hVideo->defaultFragShader && hVideo->defaultFragShader != hVideo->brenderFragShader)
        SDL3_ReleaseGPUShader(hVideo->device, hVideo->defaultFragShader);
    if (hVideo->defaultVertShader && hVideo->defaultVertShader != hVideo->brenderVertShader)
        SDL3_ReleaseGPUShader(hVideo->device, hVideo->defaultVertShader);
    if (hVideo->overlayPipeline) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->overlayPipeline); hVideo->overlayPipeline = NULL; }
    {
        int ci;
        for (ci = 0; ci < 3; ci++) {
            if (hVideo->brenderBlendPipeLE[ci]) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->brenderBlendPipeLE[ci]); hVideo->brenderBlendPipeLE[ci] = NULL; }
            if (hVideo->brenderBlendPipeNoDepth[ci]) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->brenderBlendPipeNoDepth[ci]); hVideo->brenderBlendPipeNoDepth[ci] = NULL; }
            if (hVideo->brenderBlendPipe[ci]) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->brenderBlendPipe[ci]); hVideo->brenderBlendPipe[ci] = NULL; }
            if (hVideo->brenderPipeLE[ci]) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->brenderPipeLE[ci]); hVideo->brenderPipeLE[ci] = NULL; }
            if (hVideo->brenderPipeNoDepth[ci]) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->brenderPipeNoDepth[ci]); hVideo->brenderPipeNoDepth[ci] = NULL; }
            if (hVideo->brenderPipe[ci]) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->brenderPipe[ci]); hVideo->brenderPipe[ci] = NULL; }
        }
    }
    hVideo->defaultPipeline = NULL;
    if (hVideo->textPipeline) { SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, hVideo->textPipeline); hVideo->textPipeline = NULL; }
    if (hVideo->textFragShader) { SDL3_ReleaseGPUShader(hVideo->device, hVideo->textFragShader); hVideo->textFragShader = NULL; }
    if (hVideo->textVertShader) { SDL3_ReleaseGPUShader(hVideo->device, hVideo->textVertShader); hVideo->textVertShader = NULL; }
    if (hVideo->overlayFragShader) { SDL3_ReleaseGPUShader(hVideo->device, hVideo->overlayFragShader); hVideo->overlayFragShader = NULL; }
    if (hVideo->overlayVertShader) { SDL3_ReleaseGPUShader(hVideo->device, hVideo->overlayVertShader); hVideo->overlayVertShader = NULL; }
    if (hVideo->brenderFragShader) { SDL3_ReleaseGPUShader(hVideo->device, hVideo->brenderFragShader); hVideo->brenderFragShader = NULL; }
    if (hVideo->brenderVertShader) { SDL3_ReleaseGPUShader(hVideo->device, hVideo->brenderVertShader); hVideo->brenderVertShader = NULL; }
    if (hVideo->overlayTexture) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->overlayTexture); hVideo->overlayTexture = NULL; }
    if (hVideo->spriteAtlas) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->spriteAtlas); hVideo->spriteAtlas = NULL; }
    hVideo->spriteAtlasSource = NULL;
    hVideo->spriteCount = 0;
    for (int i = 0; i < SDL3GPUREND_BG_POOL; i++) {
        if (hVideo->bgTexture[i]) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->bgTexture[i]); hVideo->bgTexture[i] = NULL; }
    }
    for (int i = 0; i < TEXT_ATLAS_CACHE_MAX; i++) {
        if (hVideo->textAtlas[i].texture) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->textAtlas[i].texture); hVideo->textAtlas[i].texture = NULL; }
    }
    if (hVideo->defaultTexture) { SDL3_ReleaseGPUTexture(hVideo->device, hVideo->defaultTexture); hVideo->defaultTexture = NULL; }
    if (hVideo->overlayQuadIbo) { SDL3_ReleaseGPUBuffer(hVideo->device, hVideo->overlayQuadIbo); hVideo->overlayQuadIbo = NULL; }
    if (hVideo->overlayQuadVbo) { SDL3_ReleaseGPUBuffer(hVideo->device, hVideo->overlayQuadVbo); hVideo->overlayQuadVbo = NULL; }
    if (hVideo->samplerNearest) { SDL3_ReleaseGPUSampler(hVideo->device, hVideo->samplerNearest); hVideo->samplerNearest = NULL; }
    if (hVideo->samplerLinear) { SDL3_ReleaseGPUSampler(hVideo->device, hVideo->samplerLinear); hVideo->samplerLinear = NULL; }
    ReleaseOffscreenTargets(hVideo);

    if (hVideo->window) SDL3_ReleaseWindowFromGPUDevice(hVideo->device, hVideo->window);
    SDL3_DestroyGPUDevice(hVideo->device);
    hVideo->device = NULL;
    hVideo->window = NULL;

    if (g_sdl3gpurend_video == hVideo) g_sdl3gpurend_video = NULL;
}

void SDL3GPUREND_VideoResize(HVIDEO hVideo) {
    int w = hVideo->windowWidth, h = hVideo->windowHeight;
    if (hVideo->get_window_size) {
        hVideo->get_window_size(&w, &h);
    } else if (hVideo->window) {
        SDL3_GetWindowSizeInPixels(hVideo->window, &w, &h);
    }
    if (w <= 0 || h <= 0) return;

    ReleaseOffscreenTargets(hVideo);

    hVideo->windowWidth = w;
    hVideo->windowHeight = h;

    if (!CreateOffscreenTargets(hVideo)) {
        BR_FATAL("SDL3GPU: Failed to recreate offscreen targets after resize.");
    }
}

/* One deferred blended draw (SDL3GPUREND_QueueTransparent). */
typedef struct sdl3_transparent_draw {
    SDL_GPUGraphicsPipeline* pipeline;
    SDL_GPUBuffer* vbo;
    size_t vboOffset;
    SDL_GPUBuffer* ibo;
    size_t iboOffset;
    SDL_GPUTexture* texture;
    SDL_GPUSampler* sampler;
    uint32_t indexCount;
    uint32_t firstIndex;
    float view_z;
    int seq; /* queue order: keeps equal depths in game order */
    int caster; /* shadowed scenes: solid, so it goes into the sun and AO depth passes */
    float bound[4]; /* view-space bounding sphere (x, y, z, radius) for fire shadow culling; radius < 0 = unknown */
    shader_data_model model;
} sdl3_transparent_draw;

bool SDL3GPUREND_QueueTransparent(HVIDEO hVideo, SDL_GPUGraphicsPipeline* pipeline,
    SDL_GPUBuffer* vbo, size_t vboOffset, SDL_GPUBuffer* ibo, size_t iboOffset,
    SDL_GPUTexture* texture, SDL_GPUSampler* sampler, uint32_t indexCount, uint32_t firstIndex,
    const shader_data_model* model, float view_z) {
    sdl3_transparent_draw* d;
    if (hVideo->transparentCount == hVideo->transparentCap) {
        int cap = hVideo->transparentCap ? hVideo->transparentCap * 2 : 64;
        sdl3_transparent_draw* grown = realloc(hVideo->transparent, (size_t)cap * sizeof(*grown));
        if (grown == NULL)
            return false;
        hVideo->transparent = grown;
        hVideo->transparentCap = cap;
    }
    d = &hVideo->transparent[hVideo->transparentCount];
    d->pipeline = pipeline;
    d->vbo = vbo;
    d->vboOffset = vboOffset;
    d->ibo = ibo;
    d->iboOffset = iboOffset;
    d->texture = texture;
    d->sampler = sampler;
    d->indexCount = indexCount;
    d->firstIndex = firstIndex;
    d->view_z = view_z;
    d->bound[3] = -1.f;
    d->seq = hVideo->transparentCount;
    d->model = *model;
    hVideo->transparentCount++;
    return true;
}

/* Farthest (most negative view z) first; ties keep queue order. */
static int CompareTransparent(const void* a, const void* b) {
    const sdl3_transparent_draw* x = a;
    const sdl3_transparent_draw* y = b;
    if (x->view_z != y->view_z)
        return x->view_z < y->view_z ? -1 : 1;
    return x->seq - y->seq;
}

void SDL3GPUREND_FlushTransparent(HVIDEO hVideo) {
    int i;
    int n;
    /* Solid draws of a shadowed scene go first, as they would have without the deferral. */
    SDL3GPUREND_FlushShadowed(hVideo);
    n = hVideo->transparentCount;
    if (n == 0)
        return;
    /* Empty first, so nothing below can draw the queue twice. */
    hVideo->transparentCount = 0;
    if (!hVideo->currentPass || !hVideo->commandBuffer)
        return;
    qsort(hVideo->transparent, (size_t)n, sizeof(hVideo->transparent[0]), CompareTransparent);
    for (i = 0; i < n; i++) {
        const sdl3_transparent_draw* d = &hVideo->transparent[i];
        if (d->pipeline != hVideo->lastPipeline) {
            SDL3_BindGPUGraphicsPipeline(hVideo->currentPass, d->pipeline);
            hVideo->lastPipeline = d->pipeline;
        }
        if (d->vbo != hVideo->lastVbo || d->vboOffset != hVideo->lastVboOffset ||
            d->ibo != hVideo->lastIbo || d->iboOffset != hVideo->lastIboOffset) {
            SDL_GPUBufferBinding vb = { d->vbo, (Uint32)d->vboOffset };
            SDL_GPUBufferBinding ib = { d->ibo, (Uint32)d->iboOffset };
            SDL3_BindGPUVertexBuffers(hVideo->currentPass, 0, &vb, 1);
            SDL3_BindGPUIndexBuffer(hVideo->currentPass, &ib, SDL_GPU_INDEXELEMENTSIZE_16BIT);
            hVideo->lastVbo = d->vbo;
            hVideo->lastVboOffset = d->vboOffset;
            hVideo->lastIbo = d->ibo;
            hVideo->lastIboOffset = d->iboOffset;
        }
        if (d->texture != NULL && (d->texture != hVideo->lastTexture || d->sampler != hVideo->lastSampler)) {
            SDL_GPUTextureSamplerBinding tsb = { d->texture, d->sampler };
            SDL3_BindGPUFragmentSamplers(hVideo->currentPass, SDL3GPUREND_FRAGMENT_SAMPLER_SLOT, &tsb, 1);
            hVideo->lastTexture = d->texture;
            hVideo->lastSampler = d->sampler;
        }
        SDL3GPUREND_PushModel(hVideo, &d->model, sizeof(d->model));
        SDL3_DrawGPUIndexedPrimitives(hVideo->currentPass, d->indexCount, 1, d->firstIndex, 0, 0);
    }
}

/* Appends one draw to a deferred-draw array, growing it as needed. */
static sdl3_transparent_draw* AppendDeferredDraw(sdl3_transparent_draw** pArray, int* pCount, int* pCap) {
    if (*pCount == *pCap) {
        int cap = *pCap ? *pCap * 2 : 64;
        sdl3_transparent_draw* grown = realloc(*pArray, (size_t)cap * sizeof(*grown));
        if (grown == NULL)
            return NULL;
        *pArray = grown;
        *pCap = cap;
    }
    return &(*pArray)[(*pCount)++];
}

bool SDL3GPUREND_QueuePostOverlay(HVIDEO hVideo, SDL_GPUGraphicsPipeline* pipeline,
    SDL_GPUBuffer* vbo, size_t vboOffset, SDL_GPUBuffer* ibo, size_t iboOffset,
    SDL_GPUTexture* texture, SDL_GPUSampler* sampler, uint32_t indexCount, uint32_t firstIndex,
    const shader_data_model* model) {
    sdl3_transparent_draw* d = AppendDeferredDraw(&hVideo->postOverlay, &hVideo->postOverlayCount, &hVideo->postOverlayCap);
    if (d == NULL)
        return false;
    d->pipeline = pipeline;
    d->vbo = vbo;
    d->vboOffset = vboOffset;
    d->ibo = ibo;
    d->iboOffset = iboOffset;
    d->texture = texture;
    d->sampler = sampler;
    d->indexCount = indexCount;
    d->firstIndex = firstIndex;
    d->view_z = 0.f;
    d->seq = hVideo->postOverlayCount - 1;
    d->model = *model;
    /* shortcut: one scene uniform block / viewport for the whole queue (the last recorder wins); fine for
     * the replay cursor, which is the only user. Store them per draw if more scenes start using it. */
    hVideo->postOverlayScene = hVideo->sceneData;
    hVideo->postOverlayViewport = hVideo->sceneViewport;
    hVideo->postOverlayScissor = hVideo->sceneScissor;
    return true;
}

void SDL3GPUREND_ShadowSceneBegin(HVIDEO hVideo, int main_view) {
    const shader_data_scene* sc = &hVideo->sceneData;
    uint32_t i, n;

    hVideo->shadowScene = 0;
    hVideo->shadowRendered = 0;
    hVideo->shadowSun = 0;
    hVideo->fireLight = 0;
    hVideo->shadowUpValid = 0; /* set by the caller after this, from the renderer's matrices */
    hVideo->opaqueCount = 0;
    hVideo->mainScene = main_view;
    if (!main_view)
        return;
    hVideo->eyeMainDrawn = 1;
    /* AO alone also needs the solid draws recorded (for its camera-depth pass). */
    hVideo->shadowScene = hVideo->aoTexture != NULL && hVideo->aoPipe != NULL;
    if (!hVideo->shadowTexture)
        return;
    n = sc->num_lights < SHADER_MAX_LIGHTS ? sc->num_lights : SHADER_MAX_LIGHTS;
    {
        /* The fire that lights the most around the camera: largest reach past its distance. Point
         * lights only (car headlights are spots), and big ones (not brake lights). */
        float best = 0.f;
        for (i = 0; i < n; i++) {
            const shader_data_light* l = &sc->lights[i];
            float score;
            if (l->colour.v[3] != 0.f || l->position.v[3] == 0.f || l->spot_angles.v[0] != 0.f ||
                l->spot_angles.v[1] != 0.f || l->iclq.v[3] < C2_FIRE_SHADOW_MIN_RADIUS)
                continue;
            score = l->iclq.v[3] - sqrtf(l->position.v[0] * l->position.v[0] +
                l->position.v[1] * l->position.v[1] + l->position.v[2] * l->position.v[2]);
            if (score > best) {
                best = score;
                hVideo->fireLight = (int)i + 1;
                memcpy(hVideo->fireLightPos, l->position.v, sizeof(hVideo->fireLightPos));
                hVideo->fireLightRadius = l->iclq.v[3];
            }
        }
        if (hVideo->fireLight)
            hVideo->shadowScene = 1;
    }
    for (i = 0; i < n; i++) {
        const shader_data_light* l = &sc->lights[i];
        /* Directional: no ambient flag (colour.w) and no position (position.w), as brender.vert tests. */
        if (l->colour.v[3] != 0.f || l->position.v[3] != 0.f)
            continue;
        if (l->direction.v[0] == 0.f && l->direction.v[1] == 0.f && l->direction.v[2] == 0.f)
            continue;
        memcpy(hVideo->shadowDir, l->direction.v, sizeof(hVideo->shadowDir));
        /* The box itself is built at the flush: the game leaves the scene's yon at 0, and the far plane
         * is only known from the draws' projection. */
        hVideo->shadowScene = 1;
        hVideo->shadowSun = 1;
        return;
    }
}

bool SDL3GPUREND_QueueShadowed(HVIDEO hVideo, SDL_GPUGraphicsPipeline* pipeline,
    SDL_GPUBuffer* vbo, size_t vboOffset, SDL_GPUBuffer* ibo, size_t iboOffset,
    SDL_GPUTexture* texture, SDL_GPUSampler* sampler, uint32_t indexCount, uint32_t firstIndex,
    const shader_data_model* model, int caster, const float* bound) {
    sdl3_transparent_draw* d = AppendDeferredDraw(&hVideo->opaque, &hVideo->opaqueCount, &hVideo->opaqueCap);
    if (d == NULL)
        return false;
    d->pipeline = pipeline;
    d->vbo = vbo;
    d->vboOffset = vboOffset;
    d->ibo = ibo;
    d->iboOffset = iboOffset;
    d->texture = texture;
    d->sampler = sampler;
    d->indexCount = indexCount;
    d->firstIndex = firstIndex;
    d->view_z = 0.f;
    d->seq = hVideo->opaqueCount - 1;
    d->caster = caster;
    if (bound)
        memcpy(d->bound, bound, sizeof(d->bound));
    else
        d->bound[3] = -1.f;
    d->model = *model;
    return true;
}

/* Binds a deferred draw's buffers and texture in the current pass (with the bind cache), pushes model
 * and draws it. Draws without a texture still need slot 0 bound after a pass restart. */
static void DrawDeferred(HVIDEO hVideo, const sdl3_transparent_draw* d, const shader_data_model* model) {
    SDL_GPUTexture* texture = d->texture;
    SDL_GPUSampler* sampler = d->sampler;
    if (d->vbo != hVideo->lastVbo || d->vboOffset != hVideo->lastVboOffset ||
        d->ibo != hVideo->lastIbo || d->iboOffset != hVideo->lastIboOffset) {
        SDL_GPUBufferBinding vb = { d->vbo, (Uint32)d->vboOffset };
        SDL_GPUBufferBinding ib = { d->ibo, (Uint32)d->iboOffset };
        SDL3_BindGPUVertexBuffers(hVideo->currentPass, 0, &vb, 1);
        SDL3_BindGPUIndexBuffer(hVideo->currentPass, &ib, SDL_GPU_INDEXELEMENTSIZE_16BIT);
        hVideo->lastVbo = d->vbo;
        hVideo->lastVboOffset = d->vboOffset;
        hVideo->lastIbo = d->ibo;
        hVideo->lastIboOffset = d->iboOffset;
    }
    if (texture == NULL && hVideo->lastTexture == NULL) {
        texture = hVideo->defaultTexture;
        sampler = hVideo->samplerLinear;
    }
    if (texture != NULL && (texture != hVideo->lastTexture || sampler != hVideo->lastSampler)) {
        SDL_GPUTextureSamplerBinding tsb = { texture, sampler };
        SDL3_BindGPUFragmentSamplers(hVideo->currentPass, SDL3GPUREND_FRAGMENT_SAMPLER_SLOT, &tsb, 1);
        hVideo->lastTexture = texture;
        hVideo->lastSampler = sampler;
    }
    SDL3GPUREND_PushModel(hVideo, model, sizeof(*model));
    SDL3_DrawGPUIndexedPrimitives(hVideo->currentPass, d->indexCount, 1, d->firstIndex, 0, 0);
}

/* Forgets the bind cache: SDL3 GPU resets all render state at every pass start. */
static void ResetBindCache(HVIDEO hVideo) {
    hVideo->lastPipeline = NULL;
    hVideo->lastVbo = NULL;
    hVideo->lastIbo = NULL;
    hVideo->lastVboOffset = 0;
    hVideo->lastIboOffset = 0;
    hVideo->lastTexture = NULL;
    hVideo->lastSampler = NULL;
}

/* Replays the recorded solid draws into the current pass, in game order. */
static void ReplayOpaque(HVIDEO hVideo, int n) {
    int i;
    for (i = 0; i < n; i++) {
        const sdl3_transparent_draw* d = &hVideo->opaque[i];
        if (d->pipeline != hVideo->lastPipeline) {
            SDL3_BindGPUGraphicsPipeline(hVideo->currentPass, d->pipeline);
            hVideo->lastPipeline = d->pipeline;
        }
        DrawDeferred(hVideo, d, &d->model);
    }
}

/* Draws the recorded solid draws (and the queued opaque cut-out blended ones, alpha >= 0.99) once more
 * with the given pipeline and shadow_mode, in a pass the caller has begun. caster_matrix, when set,
 * replaces each draw's shadow_matrix (the far shadow cascade, a fire face). fire_face >= 0 skips draws
 * whose bounds cannot show in that face of the fire light (C2FireCasterInFace). */
static void DrawDepthPass(HVIDEO hVideo, int n, SDL_GPUGraphicsPipeline* pipe, uint32_t mode, const br_matrix4* caster_matrix, int fire_face) {
    int i;
    ResetBindCache(hVideo);
    SDL3_BindGPUGraphicsPipeline(hVideo->currentPass, pipe);
    BindShadowSlot(hVideo, NULL); /* both slots to dummies: neither target may be sampled here */
    for (i = 0; i < n + hVideo->transparentCount; i++) {
        const sdl3_transparent_draw* d = i < n ? &hVideo->opaque[i] : &hVideo->transparent[i - n];
        shader_data_model model;
        if (i < n ? !d->caster : d->model.alpha < 0.99f)
            continue;
        if (fire_face >= 0 && !C2FireCasterInFace(fire_face, hVideo->fireLightPos, hVideo->fireLightRadius, d->bound, d->bound[3]))
            continue;
        model = d->model;
        model.shadow_mode = mode;
        if (caster_matrix)
            model.shadow_matrix = *caster_matrix; /* the far cascade's pass */
        DrawDeferred(hVideo, d, &model);
    }
}

void SDL3GPUREND_FlushShadowed(HVIDEO hVideo) {
    int i;
    int n = hVideo->opaqueCount;
    int sun_ok = 0;
    int ao_ok = 0;
    int fire_ok = 0;
    float m[16];
    float m_far[16];
    float ao_rect[4];

    if (!hVideo->shadowScene || hVideo->shadowRendered)
        return;
    /* First, so the pass restarts below cannot re-enter through FlushTransparent. */
    hVideo->shadowRendered = 1;
    hVideo->opaqueCount = 0;
    if (n > 0 && hVideo->currentPass && hVideo->commandBuffer) {
        /* Far plane from the perspective projection (BRender row vectors: z' = A z + B, w' = -z). */
        float A = hVideo->opaque[0].model.projection.m[2][2];
        float B = hVideo->opaque[0].model.projection.m[3][2];
        float far_z = A != -1.f ? B / (A + 1.f) : 0.f;
        if (hVideo->shadowSun) {
            static float logged_range = -1.f;
            float sun[3];
            float range = SDL3GPUREND_ShadowRange(far_z);
            const float* up = hVideo->shadowUp;
            if (!hVideo->shadowUpValid) {
                /* World up by vote: every track column is drawn with the same model-view (the world's),
                 * while each car or prop has its own, so the Y row shared by the most draws is world
                 * up. (The largest draw alone could be a tilted car, swinging the sun as it moved.) */
                int cand[8], votes[8], nc = 0, best = 0, k;
                for (i = 0; i < n; i++) {
                    const float* row = hVideo->opaque[i].model.model_view.m[1];
                    for (k = 0; k < nc; k++)
                        if (memcmp(hVideo->opaque[cand[k]].model.model_view.m[1], row, 3 * sizeof(float)) == 0)
                            break;
                    if (k < nc)
                        votes[k]++;
                    else if (nc < 8) {
                        cand[nc] = i;
                        votes[nc++] = 1;
                    }
                }
                for (k = 1; k < nc; k++)
                    if (votes[k] > votes[best])
                        best = k;
                up = hVideo->opaque[nc > 0 ? cand[best] : 0].model.model_view.m[1];
            }
            if (range != logged_range && range > 0.f) {
                logged_range = range;
                BrLogPrintf("SDL3GPU: sun shadow box %.2f view units (far plane %.2f)\n", range, far_z);
            }
            sun_ok = range > 0.f && C2ShadowSunDirection(hVideo->shadowDir, up, sun) &&
                     C2ShadowMatrix(sun, range, m) &&
                     C2ShadowMatrixAhead(sun, far_z * C2_SHADOW_FAR_RANGE_OF_FAR, C2_SHADOW_AHEAD, m_far);
        }
        fire_ok = hVideo->fireLight != 0;
        ao_ok = hVideo->aoTexture != NULL && hVideo->aoPipe != NULL &&
                C2AoRect(hVideo->sceneViewport.x, hVideo->sceneViewport.y, hVideo->sceneViewport.w, hVideo->sceneViewport.h,
                    hVideo->aoWidth, hVideo->aoHeight, ao_rect);
    }

    if (sun_ok) {
        memcpy(&hVideo->shadowMatrix, m, sizeof(m));
        memcpy(&hVideo->shadowMatrixFar, m_far, sizeof(m_far));
        hVideo->shadowFarValid = 1;
        for (i = 0; i < n; i++) {
            memcpy(&hVideo->opaque[i].model.shadow_matrix, m, sizeof(m));
            memcpy(&hVideo->opaque[i].model.shadow_matrix_far, m_far, sizeof(m_far));
        }
        for (i = 0; i < hVideo->transparentCount; i++) {
            memcpy(&hVideo->transparent[i].model.shadow_matrix, m, sizeof(m));
            memcpy(&hVideo->transparent[i].model.shadow_matrix_far, m_far, sizeof(m_far));
        }
    } else {
        /* No sun this scene: queued and later draws must not sample a stale map. */
        hVideo->shadowSun = 0;
        for (i = 0; i < hVideo->transparentCount; i++)
            hVideo->transparent[i].model.shadow_mode = SHADOW_MODE_OFF;
        for (i = 0; i < n; i++)
            hVideo->opaque[i].model.shadow_mode = SHADOW_MODE_OFF;
    }
    /* AO only on the replayed solid draws: the depth texture holds exactly them, and blended or later
     * draws (glass, water, sparks, HUD) would be shaded by what lies behind them. */
    if (ao_ok) {
        for (i = 0; i < n; i++) {
            sdl3_transparent_draw* d = &hVideo->opaque[i];
            if (!d->caster)
                continue; /* not in the AO depth texture */
            memcpy(d->model.ao_rect.v, ao_rect, sizeof(ao_rect));
            d->model.ao_radius = C2_AO_RADIUS;
            d->model.ao_strength = C2_AO_STRENGTH;
        }
    }
    for (i = 0; i < n + hVideo->transparentCount; i++) {
        sdl3_transparent_draw* d = i < n ? &hVideo->opaque[i] : &hVideo->transparent[i - n];
        d->model.fire_shadow = fire_ok ? (uint32_t)hVideo->fireLight : 0u;
    }
    if (!sun_ok && !ao_ok && !fire_ok) {
        if (n > 0 && hVideo->currentPass) {
            ResetBindCache(hVideo);
            ReplayOpaque(hVideo, n);
        }
        return;
    }

    SDL3_EndGPURenderPass(hVideo->currentPass);
    hVideo->currentPass = NULL;

    /* 1. Depth from the sun: cut-out blended draws (fences, trees) cast too; see-through ones do not. */
    if (sun_ok || fire_ok) {
        SDL_GPUDepthStencilTargetInfo depth = {0};
        depth.texture = hVideo->shadowTexture;
        depth.clear_depth = 1.0f;
        depth.load_op = SDL_GPU_LOADOP_CLEAR;
        depth.store_op = SDL_GPU_STOREOP_STORE;
        depth.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
        depth.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
        hVideo->currentPass = SDL3_BeginGPURenderPass(hVideo->commandBuffer, NULL, 0, &depth);
        if (hVideo->currentPass) {
            /* Each cascade into its half; the caster pass projects with shadow_matrix. */
            SDL_GPUViewport vp = {0.f, 0.f, (float)hVideo->shadowSize, (float)hVideo->shadowSize, 0.f, 1.f};
            int k;
            if (sun_ok) {
                SDL3_SetGPUViewport(hVideo->currentPass, &vp);
                DrawDepthPass(hVideo, n, hVideo->shadowPipe, SHADOW_MODE_CASTER, NULL, -1);
                vp.x = (float)hVideo->shadowSize;
                SDL3_SetGPUViewport(hVideo->currentPass, &vp);
                DrawDepthPass(hVideo, n, hVideo->shadowPipe, SHADOW_MODE_CASTER, &hVideo->shadowMatrixFar, -1);
            }
            /* The fire's six faces, each half the cascade size, 4 x 2 below the cascades. */
            for (k = 0; fire_ok && k < 6; k++) {
                br_matrix4 face;
                float cell = (float)(hVideo->shadowSize / 2);
                if (!C2FireFaceMatrix(k, hVideo->fireLightPos, C2_FIRE_SHADOW_NEAR, hVideo->fireLightRadius, face.m[0]))
                    break;
                vp.x = (float)(k % 4) * cell;
                vp.y = (float)hVideo->shadowSize + (float)(k / 4) * cell;
                vp.w = vp.h = cell;
                SDL3_SetGPUViewport(hVideo->currentPass, &vp);
                DrawDepthPass(hVideo, n, hVideo->shadowPipe, SHADOW_MODE_FIRE_CASTER, &face, k);
            }
            SDL3_EndGPURenderPass(hVideo->currentPass);
            hVideo->currentPass = NULL;
        }
    }

    /* 2. Linear camera depth for AO, at half size, cleared to "nothing in front" (far beyond any yon). */
    if (ao_ok) {
        SDL_GPUColorTargetInfo color = {0};
        SDL_GPUDepthStencilTargetInfo depth = {0};
        SDL_GPUViewport vp = hVideo->sceneViewport;
        SDL_Rect sc = hVideo->sceneScissor;
        color.texture = hVideo->aoTexture;
        color.clear_color.r = 1.0e6f;
        color.load_op = SDL_GPU_LOADOP_CLEAR;
        color.store_op = SDL_GPU_STOREOP_STORE;
        depth.texture = hVideo->aoDepth;
        depth.clear_depth = 1.0f;
        depth.load_op = SDL_GPU_LOADOP_CLEAR;
        depth.store_op = SDL_GPU_STOREOP_DONT_CARE;
        depth.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
        depth.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
        hVideo->currentPass = SDL3_BeginGPURenderPass(hVideo->commandBuffer, &color, 1, &depth);
        if (hVideo->currentPass) {
            vp.x *= 0.5f; vp.y *= 0.5f; vp.w *= 0.5f; vp.h *= 0.5f;
            sc.x /= 2; sc.y /= 2; sc.w = (sc.w + 1) / 2; sc.h = (sc.h + 1) / 2;
            SDL3_SetGPUViewport(hVideo->currentPass, &vp);
            SDL3_SetGPUScissor(hVideo->currentPass, &sc);
            DrawDepthPass(hVideo, n, hVideo->aoPipe, SHADOW_MODE_AO_DEPTH, NULL, -1);
            SDL3_EndGPURenderPass(hVideo->currentPass);
            hVideo->currentPass = NULL;
        }
    }

    /* 3. Back to the frame, keeping its colour and depth, and replay the solid draws in game order. */
    {
        SDL_GPUColorTargetInfo color = {0};
        SDL_GPUDepthStencilTargetInfo depth = {0};
        SetPassColourTarget(hVideo, &color);
        color.load_op = SDL_GPU_LOADOP_LOAD;
        depth.texture = hVideo->depthTexture;
        depth.load_op = SDL_GPU_LOADOP_LOAD;
        depth.store_op = SDL_GPU_STOREOP_STORE;
        depth.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
        depth.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
        hVideo->currentPass = SDL3_BeginGPURenderPass(hVideo->commandBuffer, &color, 1, &depth);
    }
    if (!hVideo->currentPass) {
        BR_FATAL("SDL3GPU: Failed to resume the render pass after the shadow map.");
        return;
    }
    ResetBindCache(hVideo);
    SDL3_SetGPUViewport(hVideo->currentPass, &hVideo->sceneViewport);
    SDL3_SetGPUScissor(hVideo->currentPass, &hVideo->sceneScissor);
    BindShadowSlot(hVideo, sun_ok || fire_ok ? hVideo->shadowTexture : NULL);
    BindAoSlot(hVideo, ao_ok ? hVideo->aoTexture : NULL);
    ReplayOpaque(hVideo, n);
}

void SDL3GPUREND_FlushPostOverlay(HVIDEO hVideo) {
    int i;
    int n = hVideo->postOverlayCount;

    hVideo->postOverlayCount = 0;
    if (n == 0 || !hVideo->currentPass || !hVideo->commandBuffer)
        return;
    SDL3_PushGPUVertexUniformData(hVideo->commandBuffer, SDL3GPUREND_SCENE_UNIFORM_SLOT,
        &hVideo->postOverlayScene, (Uint32)SHADER_SCENE_UNIFORM_BYTES);
    SDL3_PushGPUFragmentUniformData(hVideo->commandBuffer, SDL3GPUREND_SCENE_UNIFORM_SLOT,
        &hVideo->postOverlayScene, (Uint32)SHADER_SCENE_UNIFORM_BYTES);
    SDL3_SetGPUViewport(hVideo->currentPass, &hVideo->postOverlayViewport);
    SDL3_SetGPUScissor(hVideo->currentPass, &hVideo->postOverlayScissor);
    for (i = 0; i < n; i++) {
        const sdl3_transparent_draw* d = &hVideo->postOverlay[i];
        if (d->pipeline != hVideo->lastPipeline) {
            SDL3_BindGPUGraphicsPipeline(hVideo->currentPass, d->pipeline);
            hVideo->lastPipeline = d->pipeline;
        }
        if (d->vbo != hVideo->lastVbo || d->vboOffset != hVideo->lastVboOffset ||
            d->ibo != hVideo->lastIbo || d->iboOffset != hVideo->lastIboOffset) {
            SDL_GPUBufferBinding vb = { d->vbo, (Uint32)d->vboOffset };
            SDL_GPUBufferBinding ib = { d->ibo, (Uint32)d->iboOffset };
            SDL3_BindGPUVertexBuffers(hVideo->currentPass, 0, &vb, 1);
            SDL3_BindGPUIndexBuffer(hVideo->currentPass, &ib, SDL_GPU_INDEXELEMENTSIZE_16BIT);
            hVideo->lastVbo = d->vbo;
            hVideo->lastVboOffset = d->vboOffset;
            hVideo->lastIbo = d->ibo;
            hVideo->lastIboOffset = d->iboOffset;
        }
        if (d->texture != NULL && (d->texture != hVideo->lastTexture || d->sampler != hVideo->lastSampler)) {
            SDL_GPUTextureSamplerBinding tsb = { d->texture, d->sampler };
            SDL3_BindGPUFragmentSamplers(hVideo->currentPass, SDL3GPUREND_FRAGMENT_SAMPLER_SLOT, &tsb, 1);
            hVideo->lastTexture = d->texture;
            hVideo->lastSampler = d->sampler;
        }
        SDL3GPUREND_PushModel(hVideo, &d->model, sizeof(d->model));
        SDL3_DrawGPUIndexedPrimitives(hVideo->currentPass, d->indexCount, 1, d->firstIndex, 0, 0);
    }
}

void SDL3GPUREND_SetDrawAbove2D(int pOn) {
    if (g_sdl3gpurend_video != NULL)
        g_sdl3gpurend_video->postOverlayMode = pOn;
}

void SDL3GPUREND_UpdateScene(HVIDEO hVideo, void* data, size_t size) {
    if (size > sizeof(hVideo->sceneData)) size = sizeof(hVideo->sceneData);
    if (data) memcpy(&hVideo->sceneData, data, size);
}

void SDL3GPUREND_SceneBegin(HVIDEO hVideo) {
    /* Draws queued by the previous scene still need its uniforms, which are
     * only replaced by the push below (UpdateScene just copies on the CPU). */
    SDL3GPUREND_FlushTransparent(hVideo);
    SDL3GPUREND_EnsureRecording(hVideo);
    if (!hVideo->commandBuffer) return;
    SDL3_PushGPUVertexUniformData(hVideo->commandBuffer, SDL3GPUREND_SCENE_UNIFORM_SLOT,
        &hVideo->sceneData, (Uint32)SHADER_SCENE_UNIFORM_BYTES);
    SDL3_PushGPUFragmentUniformData(hVideo->commandBuffer, SDL3GPUREND_SCENE_UNIFORM_SLOT,
        &hVideo->sceneData, (Uint32)SHADER_SCENE_UNIFORM_BYTES);
}

void SDL3GPUREND_PushModel(HVIDEO hVideo, const void* data, size_t size) {
    if (!data || size == 0) return;
    if (size > sizeof(hVideo->modelData)) size = sizeof(hVideo->modelData);
    SDL3GPUREND_EnsureRecording(hVideo);
    if (!hVideo->commandBuffer) return;
    SDL3_PushGPUVertexUniformData(hVideo->commandBuffer, SDL3GPUREND_MODEL_UNIFORM_SLOT,
        data, (Uint32)size);
    SDL3_PushGPUFragmentUniformData(hVideo->commandBuffer, SDL3GPUREND_MODEL_UNIFORM_SLOT,
        data, (Uint32)size);
}

void SDL3GPUREND_EnsureRecording(HVIDEO hVideo) {
    if (hVideo->isRecording) return;

    FlushStagingUploads(hVideo);

    uint32_t f = hVideo->currentFrame;

    if (hVideo->frameFence[f]) { WaitFence(hVideo->device, hVideo->frameFence[f]); hVideo->frameFence[f] = NULL; }
    if (hVideo->ringUploadFence[f]) { WaitFence(hVideo->device, hVideo->ringUploadFence[f]); hVideo->ringUploadFence[f] = NULL; }
    if (hVideo->uploadFence[f]) { WaitFence(hVideo->device, hVideo->uploadFence[f]); hVideo->uploadFence[f] = NULL; }

    hVideo->eyeMainDrawn = 0;

    /* Re-map the transfer buffers for this frame slot. */
    if (hVideo->dynVboTransfer[f] && !hVideo->dynVboMapped[f])
        hVideo->dynVboMapped[f] = SDL3_MapGPUTransferBuffer(hVideo->device, hVideo->dynVboTransfer[f], false);
    if (hVideo->dynIboTransfer[f] && !hVideo->dynIboMapped[f])
        hVideo->dynIboMapped[f] = SDL3_MapGPUTransferBuffer(hVideo->device, hVideo->dynIboTransfer[f], false);
    if (hVideo->stagingTransfer[f] && !hVideo->stagingMapped[f])
        hVideo->stagingMapped[f] = SDL3_MapGPUTransferBuffer(hVideo->device, hVideo->stagingTransfer[f], false);

    hVideo->dynVboOffset[f] = 0;
    hVideo->dynIboOffset[f] = 0;
    hVideo->dynVboWritten[f] = 0;
    hVideo->dynIboWritten[f] = 0;
    hVideo->stagingOffset[f] = 0;

    hVideo->frameEpoch++;

    hVideo->clearAreaCount = 0;
    hVideo->pratcamAreaCount = 0;
    hVideo->bgSceneIndex = 0;
    hVideo->pendingMainPurge = 0;

    /* Resize detection. */
    {
        int w = hVideo->windowWidth, h = hVideo->windowHeight;
        SDL3GPUREND_GetWindowSize(hVideo, &w, &h);
        if (w > 0 && h > 0 && (w != hVideo->windowWidth || h != hVideo->windowHeight)) {
            SDL3GPUREND_VideoResize(hVideo);
            hVideo->mainViewportW = 0;
        }
    }

    hVideo->commandBuffer = SDL3_AcquireGPUCommandBuffer(hVideo->device);
    if (!hVideo->commandBuffer) {
        BR_FATAL("SDL3GPU: Failed to acquire command buffer.");
        return;
    }
    hVideo->isRecording = 1;
    hVideo->renderPassActive = 0;
    hVideo->currentPass = NULL;
}

void SDL3GPUREND_BeginRenderPass(HVIDEO hVideo) {
    if (hVideo->renderPassActive) return;
    SDL3GPUREND_EnsureRecording(hVideo);
    if (!hVideo->commandBuffer) return;

    SDL_GPUColorTargetInfo color = {0};
    SetPassColourTarget(hVideo, &color);
    color.clear_color = (SDL_FColor){0.0f, 0.0f, 0.0f, 1.0f};
    color.load_op = SDL_GPU_LOADOP_CLEAR;

    SDL_GPUDepthStencilTargetInfo depth = {0};
    depth.texture = hVideo->depthTexture;
    depth.clear_depth = 1.0f;
    depth.load_op = SDL_GPU_LOADOP_CLEAR;
    /* A shadowed scene restarts the pass mid-scene (SDL3GPUREND_FlushShadowed): keep its depth. */
    depth.store_op = (hVideo->shadowTexture || hVideo->aoTexture) ? SDL_GPU_STOREOP_STORE : SDL_GPU_STOREOP_DONT_CARE;
    depth.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
    depth.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;

    hVideo->currentPass = SDL3_BeginGPURenderPass(hVideo->commandBuffer, &color, 1, &depth);
    if (!hVideo->currentPass) {
        BR_FATAL("SDL3GPU: Failed to begin render pass.");
        return;
    }
    hVideo->renderPassActive = 1;

    /* SDL3 GPU resets all render state at every pass start. */
    hVideo->lastPipeline = NULL;
    hVideo->lastVbo = NULL;
    hVideo->lastIbo = NULL;
    hVideo->lastVboOffset = 0;
    hVideo->lastIboOffset = 0;
    hVideo->lastTexture = NULL;
    hVideo->lastSampler = NULL;
    BindShadowSlot(hVideo, hVideo->shadowTexture);
}

void SDL3GPUREND_EndRenderPass(HVIDEO hVideo) {
    if (!hVideo->renderPassActive || !hVideo->currentPass) return;
    /* Also covers ClearDepthAttachment: queued draws test against this depth. */
    SDL3GPUREND_FlushTransparent(hVideo);
    SDL3_EndGPURenderPass(hVideo->currentPass);
    hVideo->currentPass = NULL;
    hVideo->renderPassActive = 0;
}

void SDL3GPUREND_ClearDepthAttachment(HVIDEO hVideo) {
    if (!hVideo->renderPassActive || !hVideo->currentPass || !hVideo->commandBuffer)
        return;

    SDL3GPUREND_EndRenderPass(hVideo);

    SDL_GPUColorTargetInfo color = {0};
    SetPassColourTarget(hVideo, &color);
    color.load_op = SDL_GPU_LOADOP_LOAD; /* preserve the frame so far */

    SDL_GPUDepthStencilTargetInfo depth = {0};
    depth.texture = hVideo->depthTexture;
    depth.clear_depth = 1.0f;
    depth.load_op = SDL_GPU_LOADOP_CLEAR;
    /* A shadowed scene restarts the pass mid-scene (SDL3GPUREND_FlushShadowed): keep its depth. */
    depth.store_op = (hVideo->shadowTexture || hVideo->aoTexture) ? SDL_GPU_STOREOP_STORE : SDL_GPU_STOREOP_DONT_CARE;
    depth.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
    depth.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;

    hVideo->currentPass = SDL3_BeginGPURenderPass(hVideo->commandBuffer, &color, 1, &depth);
    if (!hVideo->currentPass) {
        BR_FATAL("SDL3GPU: Failed to begin render pass after depth clear.");
        return;
    }
    hVideo->renderPassActive = 1;

    /* SDL3 GPU resets all render state at every pass start. */
    hVideo->lastPipeline = NULL;
    hVideo->lastVbo = NULL;
    hVideo->lastIbo = NULL;
    hVideo->lastVboOffset = 0;
    hVideo->lastIboOffset = 0;
    hVideo->lastTexture = NULL;
    hVideo->lastSampler = NULL;
    BindShadowSlot(hVideo, hVideo->shadowTexture);
}

int SDL3GPUREND_Present(HVIDEO hVideo) {
    uint32_t f = hVideo->currentFrame;
    SDL_GPUDevice* device = hVideo->device;

    if (hVideo->renderPassActive)
        SDL3GPUREND_EndRenderPass(hVideo);

    FlushStagingUploads(hVideo);

    if (!hVideo->commandBuffer || !hVideo->isRecording) {
        hVideo->currentFrame = (f + 1) % MAX_FRAMES_IN_FLIGHT;
        return 0;
    }

    /* 1. Ring upload: unmap the transfer buffers and copy the written region
     * into the GPU ring buffers. Submitted before the main submit; the queue
     * is FIFO, so every draw in the main buffer sees this frame's ring data. */
    if (hVideo->dynVboMapped[f]) {
        SDL3_UnmapGPUTransferBuffer(device, hVideo->dynVboTransfer[f]);
        hVideo->dynVboMapped[f] = NULL;
    }
    if (hVideo->dynIboMapped[f]) {
        SDL3_UnmapGPUTransferBuffer(device, hVideo->dynIboTransfer[f]);
        hVideo->dynIboMapped[f] = NULL;
    }

    if (hVideo->dynVboWritten[f] > 0 || hVideo->dynIboWritten[f] > 0) {
        SDL_GPUCommandBuffer* upCmd = SDL3_AcquireGPUCommandBuffer(device);
        if (upCmd) {
            SDL_GPUCopyPass* copy = SDL3_BeginGPUCopyPass(upCmd);
            if (hVideo->dynVboWritten[f] > 0) {
                SDL_GPUTransferBufferLocation src = { hVideo->dynVboTransfer[f], 0 };
                SDL_GPUBufferRegion dst = { hVideo->dynVbo[f], 0, (Uint32)hVideo->dynVboWritten[f] };
                SDL3_UploadToGPUBuffer(copy, &src, &dst, false);
            }
            if (hVideo->dynIboWritten[f] > 0) {
                SDL_GPUTransferBufferLocation src = { hVideo->dynIboTransfer[f], 0 };
                SDL_GPUBufferRegion dst = { hVideo->dynIbo[f], 0, (Uint32)hVideo->dynIboWritten[f] };
                SDL3_UploadToGPUBuffer(copy, &src, &dst, false);
            }
            SDL3_EndGPUCopyPass(copy);
            hVideo->ringUploadFence[f] = SDL3_SubmitGPUCommandBufferAndAcquireFence(upCmd);
            if (!hVideo->ringUploadFence[f])
                BR_FATAL("SDL3GPU: Failed to submit ring upload.");
        }
    }

    /* Eye adaptation: step toward the boost the roof over the camera asks for (more roof, wider open). */
    if (g_sdl3gpurend_eye_adapt && hVideo->eyeMainDrawn) {
        Uint64 now = SDL3_GetTicks();
        float seconds = hVideo->eyeTicks != 0 ? (float)(now - hVideo->eyeTicks) / 1000.f : 0.f;

        if (seconds > 0.25f)
            seconds = 0.25f; /* a long pause (menu, load) must not jump the eye */
        hVideo->eyeBoost = C2EyeAdaptStep(hVideo->eyeBoost, C2EyeTargetBoost(g_sdl3gpurend_eye_cover), seconds);
        hVideo->eyeTicks = now;
    } else if (!hVideo->eyeMainDrawn) {
        hVideo->eyeBoost = 0.f; /* menus and other screens: the eye starts fresh in the next race */
        hVideo->eyeTicks = 0;
    }

    /* 2. Blit the offscreen frame into the swapchain and submit the main
     * command buffer. The offscreen target is sized by the get_window_size
     * callback and may be smaller than the swapchain (the SDL3 platform's
     * C2_RENDER_SCALE, capped to 600 lines on Android): the linear-filtered
     * blit stretches it over the whole swapchain image. */
    SDL_GPUTexture* swapchainTexture = NULL;
    Uint32 sw = 0, sh = 0;
    int acq = SDL3_AcquireGPUSwapchainTexture(hVideo->commandBuffer, hVideo->window, &swapchainTexture, &sw, &sh);
    if (acq) {
        if (swapchainTexture) {
            SDL_GPUBlitInfo blit = {0};
            blit.source.texture = hVideo->transferTexture;
            blit.source.w = hVideo->windowWidth;
            blit.source.h = hVideo->windowHeight;
            blit.destination.texture = swapchainTexture;
            blit.destination.w = sw;
            blit.destination.h = sh;
            blit.load_op = SDL_GPU_LOADOP_DONT_CARE;
            blit.filter = SDL_GPU_FILTER_LINEAR;
            /* BRender's projection is GL-style (NDC y-up); SDL3-GPU NDC
             * is y-down, so the rendered transfer texture is vertically
             * mirrored. Flip it at present time to match the screen. */
            blit.flip_mode = SDL_FLIP_VERTICAL;
            SDL3_BlitGPUTexture(hVideo->commandBuffer, &blit);
        }
    } else {
        BrLogPrintf("SDL3GPU: AcquireGPUSwapchainTexture failed: %s\n", SDL3_GetError());
    }

    if (g_sdl3gpurend_external_cb)
        g_sdl3gpurend_external_cb(hVideo->commandBuffer, g_sdl3gpurend_external_ud);

    hVideo->frameFence[f] = SDL3_SubmitGPUCommandBufferAndAcquireFence(hVideo->commandBuffer);
    if (!hVideo->frameFence[f])
        BR_FATAL("SDL3GPU: Failed to submit frame command buffer.");

    hVideo->commandBuffer = NULL;
    hVideo->isRecording = 0;
    hVideo->renderPassActive = 0;
    hVideo->currentPass = NULL;

    hVideo->currentFrame = (f + 1) % MAX_FRAMES_IN_FLIGHT;
    return 0;
}

/* Letterbox: centre pm_w x pm_h in win_w x win_h, returning the scaled,
 * centered rect and pm->window scale factors (rx, ry). Shared by sceneBegin
 * and the overlay; any output may be NULL (full window, scale 1 if no size). */
void SDL3GPUREND_LetterboxViewport(int win_w, int win_h, int pm_w, int pm_h,
    int* vp_x, int* vp_y, int* vp_w, int* vp_h, float* rx, float* ry) {
    int vp_width = win_w, vp_height = win_h;
    if (pm_w > 0 && pm_h > 0 && win_h > 0) {
        float aspect = (float)win_w / (float)win_h;
        float target = (float)pm_w / (float)pm_h;
        if (aspect > target) {
            vp_width = (int)((float)win_h * target + 0.5f);
        } else {
            vp_height = (int)((float)win_w / target + 0.5f);
        }
    }
    if (vp_x) *vp_x = (win_w - vp_width) / 2;
    if (vp_y) *vp_y = (win_h - vp_height) / 2;
    if (vp_w) *vp_w = vp_width;
    if (vp_h) *vp_h = vp_height;
    if (rx) *rx = (pm_w > 0 && vp_width > 0) ? (float)vp_width / (float)pm_w : 1.0f;
    if (ry) *ry = (pm_h > 0 && vp_height > 0) ? (float)vp_height / (float)pm_h : 1.0f;
}

void SDL3GPUREND_ViewportTransform(HVIDEO hVideo, int win_w, int win_h,
    int pm_w, int pm_h, int* x, int* y, float* rx, float* ry) {
    if (hVideo->get_viewport != NULL) {
        hVideo->get_viewport(x, y, rx, ry);
        return;
    }
    SDL3GPUREND_LetterboxViewport(win_w, win_h, pm_w, pm_h, x, y, NULL, NULL, rx, ry);
}

void SDL3GPUREND_OverlayDraw(HVIDEO hVideo) {
    if (!hVideo->renderPassActive || !hVideo->currentPass) return;
    if (!hVideo->overlayDirty) return;
    if (!hVideo->overlayTexture || !hVideo->overlayPipeline) return;

    SDL_GPURenderPass* pass = hVideo->currentPass;

    SDL_GPUViewport viewport = {0};
    viewport.max_depth = 1.0f;
    SDL_Rect scissor = {0, 0, hVideo->windowWidth, hVideo->windowHeight};
    {
        /* Same letterbox as the scene viewport: centre the 4:3 overlay in the
         * window, matching glrend. Overlay texture is game-screen sized. */
        int vp_x, vp_y, vp_width, vp_height;
        SDL3GPUREND_LetterboxViewport(hVideo->windowWidth, hVideo->windowHeight,
            hVideo->pm_width, hVideo->pm_height,
            &vp_x, &vp_y, &vp_width, &vp_height, NULL, NULL);
        viewport.x = (float)vp_x;
        viewport.y = (float)vp_y;
        viewport.w = (float)vp_width;
        viewport.h = (float)vp_height;
        scissor.x = vp_x;
        scissor.y = vp_y;
        scissor.w = vp_width;
        scissor.h = vp_height;
    }
    SDL3_SetGPUViewport(pass, &viewport);
    SDL3_SetGPUScissor(pass, &scissor);

    if (hVideo->lastPipeline != hVideo->overlayPipeline) {
        SDL3_BindGPUGraphicsPipeline(pass, hVideo->overlayPipeline);
        hVideo->lastPipeline = hVideo->overlayPipeline;
    }

    SDL_GPUBufferBinding vbo = { hVideo->overlayQuadVbo, 0 };
    if (hVideo->lastVbo != hVideo->overlayQuadVbo || hVideo->lastVboOffset != 0) {
        SDL3_BindGPUVertexBuffers(pass, 0, &vbo, 1);
        hVideo->lastVbo = hVideo->overlayQuadVbo;
        hVideo->lastVboOffset = 0;
    }

    SDL_GPUBufferBinding ibo = { hVideo->overlayQuadIbo, 0 };
    if (hVideo->lastIbo != hVideo->overlayQuadIbo || hVideo->lastIboOffset != 0) {
        SDL3_BindGPUIndexBuffer(pass, &ibo, SDL_GPU_INDEXELEMENTSIZE_16BIT);
        hVideo->lastIbo = hVideo->overlayQuadIbo;
        hVideo->lastIboOffset = 0;
    }

    if (hVideo->lastTexture != hVideo->overlayTexture || hVideo->lastSampler != hVideo->overlaySampler) {
        SDL_GPUTextureSamplerBinding tsb = { hVideo->overlayTexture, hVideo->overlaySampler };
        SDL3_BindGPUFragmentSamplers(pass, SDL3GPUREND_FRAGMENT_SAMPLER_SLOT, &tsb, 1);
        hVideo->lastTexture = hVideo->overlayTexture;
        hVideo->lastSampler = hVideo->overlaySampler;
    }

    SDL3_DrawGPUIndexedPrimitives(pass, SDL3GPUREND_OVERLAY_QUAD_INDICES, 1, 0, 0, 0);
    hVideo->overlayDirty = 0;
}

static br_uint_8 g_exp5[32];
static br_uint_8 g_exp6[64];

static void EnsureColourExpand(void) {
    int i;

    if (g_exp5[31] != 0)
        return;
    for (i = 0; i < 32; i++)
        g_exp5[i] = (br_uint_8)((i * 255) / 31);
    for (i = 0; i < 64; i++)
        g_exp6[i] = (br_uint_8)((i * 255) / 63);
}

typedef struct BgSolid {
    int valid;
    int x, y, w, h;
    br_uint_32 px;
} BgSolid;

static BgSolid g_bg_solid[SDL3GPUREND_BG_POOL];

static int RectIsSolid16(const br_uint_16* src, int row_w, int x, int y, int w, int h, br_uint_16* colour) {
    br_uint_16 c = src[y * row_w + x];
    int row;
    int col;

    for (row = 0; row < h; row++) {
        const br_uint_16* line = src + (y + row) * row_w + x;
        for (col = 0; col < w; col++) {
            if (line[col] != c)
                return 0;
        }
    }
    *colour = c;
    return 1;
}

void SDL3GPUREND_DrawSceneBackground(HVIDEO hVideo, int gx, int gy, int gw, int gh) {
    if (!hVideo->renderPassActive || !hVideo->currentPass) return;
    if (!hVideo->lockedPixels || gw <= 0 || gh <= 0) return;
    if (!hVideo->overlayPipeline || !hVideo->overlaySampler) return;
    if (hVideo->pm_width <= 0 || hVideo->pm_height <= 0) return;
    if (hVideo->windowWidth <= 0 || hVideo->windowHeight <= 0) return;

    int bpp = (hVideo->pm_type == BR_PMT_RGB_565 || hVideo->pm_type == BR_PMT_RGB_555) ? 2 : 4;

    int slot = hVideo->bgSceneIndex;
    hVideo->bgSceneIndex = (hVideo->bgSceneIndex + 1) % SDL3GPUREND_BG_POOL;

    SDL_GPUTexture* tex = hVideo->bgTexture[slot];
    if (!tex) {
        SDL_GPUTextureCreateInfo ti = {0};
        ti.type = SDL_GPU_TEXTURETYPE_2D;
        ti.format = SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM;
        ti.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
        ti.width = (Uint32)hVideo->pm_width;
        ti.height = (Uint32)hVideo->pm_height;
        ti.layer_count_or_depth = 1;
        ti.num_levels = 1;
        ti.sample_count = SDL_GPU_SAMPLECOUNT_1;
        hVideo->bgTexture[slot] = SDL3_CreateGPUTexture(hVideo->device, &ti);
        if (!hVideo->bgTexture[slot])
            return;
        tex = hVideo->bgTexture[slot];
    }

    /* Snapshot the scene rect's CPU pre-scene content as BGRA8888 (the magenta
     * sentinel becomes transparent so the blended quad does not tint it). This
     * runs at sceneBegin, before the 3D draws; the sceneEnd purge later wipes
     * the rect from lockedPixels so the composite will not re-draw it on top.
     * The race sky is one flat colour. Rebuilding and uploading that picture
     * every frame is what the small hitches were. */
    if (bpp == 2) {
        int row_w = hVideo->pm_row_bytes / 2;
        const br_uint_16* src = (const br_uint_16*)hVideo->lockedPixels;
        br_uint_16 solid;
        if (RectIsSolid16(src, row_w, gx, gy, gw, gh, &solid)) {
            int shift565 = hVideo->pm_type == BR_PMT_RGB_565;
            int rShift = shift565 ? 11 : 10;
            int gMask = shift565 ? 0x3F : 0x1F;
            const br_uint_8* gexp = shift565 ? g_exp6 : g_exp5;
            br_uint_32 px;
            BgSolid* cached;
            EnsureColourExpand();
            if (solid == BR_COLOUR_565(31, 0, 31))
                px = 0;
            else
                px = g_exp5[solid & 0x1F]
                    | (gexp[(solid >> 5) & gMask] << 8)
                    | (g_exp5[(solid >> rShift) & 0x1F] << 16)
                    | (0xFF << 24);
            cached = &g_bg_solid[slot];
            if (px == 0) {
                cached->valid = 0;
                return;
            }
            if (cached->valid && cached->px == px && cached->x == gx && cached->y == gy &&
                cached->w == gw && cached->h == gh) {
                /* Texture already holds this colour. Fall through to the quad. */
            } else {
                br_uint_32* bgra = BrScratchAllocate((size_t)gw * gh * 4);
                size_t i;
                size_t n;
                if (!bgra)
                    return;
                n = (size_t)gw * gh;
                for (i = 0; i < n; i++)
                    bgra[i] = px;
                if (SDL3GPUREND_UploadBufferToImage(hVideo, tex, (uint32_t)gw, (uint32_t)gh,
                        (uint32_t)gx, (uint32_t)gy, bgra, n * 4) != 0) {
                    BrScratchFree(bgra);
                    return;
                }
                BrScratchFree(bgra);
                cached->valid = 1;
                cached->px = px;
                cached->x = gx;
                cached->y = gy;
                cached->w = gw;
                cached->h = gh;
            }
            goto draw_bg_quad;
        }
    }

    {
    br_uint_32* bgra = BrScratchAllocate((size_t)gw * gh * 4);
    if (!bgra)
        return;
    g_bg_solid[slot].valid = 0;

    if (bpp == 2) {
        int shift565 = hVideo->pm_type == BR_PMT_RGB_565;
        int rShift = shift565 ? 11 : 10;
        int gShift = 5;
        int gMask = shift565 ? 0x3F : 0x1F;
        int row_w = hVideo->pm_row_bytes / 2;
        const br_uint_8* gexp = shift565 ? g_exp6 : g_exp5;
        const br_uint_16* src = (const br_uint_16*)hVideo->lockedPixels;
        EnsureColourExpand();
        for (int y = 0; y < gh; y++) {
            for (int x = 0; x < gw; x++) {
                br_uint_16 p = src[(gy + y) * row_w + (gx + x)];
                if (p == BR_COLOUR_565(31, 0, 31)) {
                    bgra[y * gw + x] = 0;
                } else {
                    bgra[y * gw + x] = g_exp5[p & 0x1F]
                        | (gexp[(p >> gShift) & gMask] << 8)
                        | (g_exp5[(p >> rShift) & 0x1F] << 16)
                        | (0xFF << 24);
                }
            }
        }
    } else {
        /* 4 bpp: raw copy; the magenta sentinel samples as rgb==(1,0,1) and is
         * discarded by overlay.frag. */
        int row_w = hVideo->pm_row_bytes / 4;
        const br_uint_32* src = (const br_uint_32*)hVideo->lockedPixels;
        for (int y = 0; y < gh; y++)
            memcpy(&bgra[y * gw], &src[(gy + y) * row_w + gx], (size_t)gw * 4);
    }

    if (SDL3GPUREND_UploadBufferToImage(hVideo, tex, (uint32_t)gw, (uint32_t)gh,
            (uint32_t)gx, (uint32_t)gy, bgra, (size_t)gw * gh * 4) != 0) {
        BrScratchFree(bgra);
        return;
    }
    BrScratchFree(bgra);
    }

draw_bg_quad:
    /* The quad fills the whole scene viewport with NDC +-1: the viewport set
     * in sceneBegin already confines it to the scene rect's on-screen area
     * (and the scissor clips to it), so this matches the full-screen overlay
     * quad. overlay.vert flips v (1.0 - v), so the viewport TOP vertex (NDC
     * +1) must carry uv.y = 1 - v1 (rect bottom row) and the BOTTOM vertex
     * (NDC -1) uv.y = 1 - v0 (rect top row) â€” the rect then lands upright at
     * its on-screen position after the present flip, exactly like the 3D of
     * the same scene and the full-screen overlay quad. */
    float u0 = (float)gx / (float)hVideo->pm_width;
    float u1 = (float)(gx + gw) / (float)hVideo->pm_width;
    float v0 = (float)gy / (float)hVideo->pm_height;
    float v1 = (float)(gy + gh) / (float)hVideo->pm_height;

    float quad[4][4] = {
        { -1.0f,  1.0f, u0, 1.0f - v1 },
        { -1.0f, -1.0f, u0, 1.0f - v0 },
        {  1.0f, -1.0f, u1, 1.0f - v0 },
        {  1.0f,  1.0f, u1, 1.0f - v1 },
    };

    /* Sub-allocate the 4 verts from the ring VBO (same pattern as small model
     * rebuilds); the ring upload at present makes them visible to this draw. */
    int f = hVideo->currentFrame;
    size_t size = sizeof(quad);
    size_t offset = hVideo->dynVboOffset[f];
    offset = (offset + 15) & ~(size_t)15;
    if (!hVideo->isRecording || hVideo->dynVboMapped[f] == NULL ||
        offset + size > hVideo->dynVboCapacity)
        return;
    memcpy((char*)hVideo->dynVboMapped[f] + offset, quad, size);
    hVideo->dynVboOffset[f] = offset + size;
    hVideo->dynVboWritten[f] = hVideo->dynVboOffset[f];

    SDL_GPURenderPass* pass = hVideo->currentPass;

    if (hVideo->lastPipeline != hVideo->overlayPipeline) {
        SDL3_BindGPUGraphicsPipeline(pass, hVideo->overlayPipeline);
        hVideo->lastPipeline = hVideo->overlayPipeline;
    }

    SDL_GPUBufferBinding vbo = { hVideo->dynVbo[f], offset };
    if (hVideo->lastVbo != hVideo->dynVbo[f] || hVideo->lastVboOffset != offset) {
        SDL3_BindGPUVertexBuffers(pass, 0, &vbo, 1);
        hVideo->lastVbo = hVideo->dynVbo[f];
        hVideo->lastVboOffset = offset;
    }

    SDL_GPUBufferBinding ibo = { hVideo->overlayQuadIbo, 0 };
    if (hVideo->lastIbo != hVideo->overlayQuadIbo || hVideo->lastIboOffset != 0) {
        SDL3_BindGPUIndexBuffer(pass, &ibo, SDL_GPU_INDEXELEMENTSIZE_16BIT);
        hVideo->lastIbo = hVideo->overlayQuadIbo;
        hVideo->lastIboOffset = 0;
    }

    if (hVideo->lastTexture != tex || hVideo->lastSampler != hVideo->overlaySampler) {
        SDL_GPUTextureSamplerBinding tsb = { tex, hVideo->overlaySampler };
        SDL3_BindGPUFragmentSamplers(pass, SDL3GPUREND_FRAGMENT_SAMPLER_SLOT, &tsb, 1);
        hVideo->lastTexture = tex;
        hVideo->lastSampler = hVideo->overlaySampler;
    }

    SDL3_DrawGPUIndexedPrimitives(pass, SDL3GPUREND_OVERLAY_QUAD_INDICES, 1, 0, 0, 0);
}

int SDL3GPUREND_UploadBufferToImage(HVIDEO hVideo, SDL_GPUTexture* texture,
    uint32_t width, uint32_t height, uint32_t dstX, uint32_t dstY,
    const void* hostData, size_t hostDataSize) {

    if (!hostData || hostDataSize == 0) return -1;
    return QueueStagingCopy(hVideo, hostData, hostDataSize, texture, NULL, width, height, dstX, dstY, 0);
}

int SDL3GPUREND_UploadBufferToImageLevel(HVIDEO hVideo, SDL_GPUTexture* texture,
    uint32_t width, uint32_t height, uint32_t mipLevel, const void* hostData, size_t hostDataSize) {

    if (!hostData || hostDataSize == 0) return -1;
    return QueueStagingCopy(hVideo, hostData, hostDataSize, texture, NULL, width, height, 0, 0, mipLevel);
}

/* Set by the platform before the device opens (C2_MIPMAPS); 0 = off. */
static int g_sdl3gpurend_mipmaps = 0;

void SDL3GPUREND_SetMipmaps(int on) {
    g_sdl3gpurend_mipmaps = on;
}

int SDL3GPUREND_MipmapsEnabled(void) {
    return g_sdl3gpurend_mipmaps;
}

void SDL3GPUREND_DeferFreeImage(HVIDEO hVideo, SDL_GPUTexture* texture, SDL_GPUSampler* sampler) {
    if (texture) SDL3_ReleaseGPUTexture(hVideo->device, texture);
    if (sampler) SDL3_ReleaseGPUSampler(hVideo->device, sampler);
}

HVIDEO SDL3GPUREND_LiveVideo(void) {
    return g_sdl3gpurend_video;
}

void SDL3GPUREND_DeferFreeBuffer(HVIDEO hVideo, SDL_GPUBuffer* buffer) {
    if (buffer)
        SDL3_ReleaseGPUBuffer(hVideo->device, buffer);
}

void SDL3GPUREND_GetDeviceInfo(SDL3GPUREND_DeviceInfo* info) {
    if (!info) return;
    memset(info, 0, sizeof(*info));
    if (!g_sdl3gpurend_video) return;
    info->gpu_device = g_sdl3gpurend_video->device;
    info->window = g_sdl3gpurend_video->window;
    info->swapchain_texture_format = (uint32_t)g_sdl3gpurend_video->swapchainTextureFormat;
}

int SDL3GPUREND_SetScreenSpriteAtlas(const void* bgra, int width, int height) {
    HVIDEO hVideo = g_sdl3gpurend_video;

    if (hVideo == NULL || hVideo->device == NULL || bgra == NULL || width <= 0 || height <= 0)
        return 0;
    if (hVideo->spriteAtlas != NULL && hVideo->spriteAtlasSource == bgra
        && hVideo->spriteAtlasW == width && hVideo->spriteAtlasH == height)
        return 1;
    if (hVideo->spriteAtlas == NULL || hVideo->spriteAtlasW != width || hVideo->spriteAtlasH != height) {
        SDL_GPUTextureCreateInfo ti = {0};
        if (hVideo->spriteAtlas != NULL) {
            SDL3_ReleaseGPUTexture(hVideo->device, hVideo->spriteAtlas);
            hVideo->spriteAtlas = NULL;
        }
        ti.type = SDL_GPU_TEXTURETYPE_2D;
        ti.format = SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM;
        ti.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
        ti.width = (Uint32)width;
        ti.height = (Uint32)height;
        ti.layer_count_or_depth = 1;
        ti.num_levels = 1;
        ti.sample_count = SDL_GPU_SAMPLECOUNT_1;
        hVideo->spriteAtlas = SDL3_CreateGPUTexture(hVideo->device, &ti);
        if (hVideo->spriteAtlas == NULL)
            return 0;
    }
    if (SDL3GPUREND_UploadBufferToImage(hVideo, hVideo->spriteAtlas, (uint32_t)width, (uint32_t)height,
            0, 0, bgra, (size_t)width * (size_t)height * 4u) != 0) {
        hVideo->spriteAtlasSource = NULL;
        return 0;
    }
    hVideo->spriteAtlasSource = bgra;
    hVideo->spriteAtlasW = width;
    hVideo->spriteAtlasH = height;
    return 1;
}

void SDL3GPUREND_QueueScreenSprite(float x0, float y0, float x1, float y1,
    float u0, float v0, float u1, float v1) {
    HVIDEO hVideo = g_sdl3gpurend_video;
    float* q;

    if (hVideo == NULL || hVideo->spriteCount >= SDL3GPUREND_MAX_SCREEN_SPRITES)
        return;
    q = hVideo->sprites[hVideo->spriteCount++];
    q[0] = x0; q[1] = y0; q[2] = x1; q[3] = y1;
    q[4] = u0; q[5] = v0; q[6] = u1; q[7] = v1;
}

void SDL3GPUREND_DrawScreenSprites(HVIDEO hVideo) {
    int i;
    int f;
    SDL_GPURenderPass* pass;
    SDL_GPUViewport viewport = {0};
    SDL_Rect scissor;

    if (hVideo->spriteCount == 0)
        return;
    if (!hVideo->renderPassActive || !hVideo->currentPass || hVideo->spriteAtlas == NULL
        || !hVideo->overlayPipeline || !hVideo->isRecording) {
        hVideo->spriteCount = 0;
        return;
    }
    pass = hVideo->currentPass;
    f = hVideo->currentFrame;

    /* The whole render target, not the 4:3 UI rect: these sit at the physical screen edges. */
    viewport.w = (float)hVideo->windowWidth;
    viewport.h = (float)hVideo->windowHeight;
    viewport.max_depth = 1.0f;
    scissor.x = 0;
    scissor.y = 0;
    scissor.w = hVideo->windowWidth;
    scissor.h = hVideo->windowHeight;
    SDL3_SetGPUViewport(pass, &viewport);
    SDL3_SetGPUScissor(pass, &scissor);

    if (hVideo->lastPipeline != hVideo->overlayPipeline) {
        SDL3_BindGPUGraphicsPipeline(pass, hVideo->overlayPipeline);
        hVideo->lastPipeline = hVideo->overlayPipeline;
    }
    {
        SDL_GPUBufferBinding ibo = { hVideo->overlayQuadIbo, 0 };
        if (hVideo->lastIbo != hVideo->overlayQuadIbo || hVideo->lastIboOffset != 0) {
            SDL3_BindGPUIndexBuffer(pass, &ibo, SDL_GPU_INDEXELEMENTSIZE_16BIT);
            hVideo->lastIbo = hVideo->overlayQuadIbo;
            hVideo->lastIboOffset = 0;
        }
    }
    if (hVideo->lastTexture != hVideo->spriteAtlas || hVideo->lastSampler != hVideo->overlaySampler) {
        SDL_GPUTextureSamplerBinding tsb = { hVideo->spriteAtlas, hVideo->overlaySampler };
        SDL3_BindGPUFragmentSamplers(pass, SDL3GPUREND_FRAGMENT_SAMPLER_SLOT, &tsb, 1);
        hVideo->lastTexture = hVideo->spriteAtlas;
        hVideo->lastSampler = hVideo->overlaySampler;
    }

    for (i = 0; i < hVideo->spriteCount; i++) {
        const float* q = hVideo->sprites[i];
        /* Screen y grows down; the present blit flips the target vertically, so screen row y lands
         * at NDC 2y - 1 (screen bottom = NDC +1). overlay.vert samples v' = 1 - v, so a vertex
         * showing atlas row t carries v = 1 - t. Vertex order matches the overlay quad IBO (see the
         * scene background quad in SDL3GPUREND_DrawSceneBackground). */
        float nx0 = q[0] * 2.0f - 1.0f;
        float nx1 = q[2] * 2.0f - 1.0f;
        float ny0 = q[1] * 2.0f - 1.0f; /* sprite top */
        float ny1 = q[3] * 2.0f - 1.0f; /* sprite bottom */
        float quad[4][4] = {
            { nx0, ny1, q[4], 1.0f - q[7] },
            { nx0, ny0, q[4], 1.0f - q[5] },
            { nx1, ny0, q[6], 1.0f - q[5] },
            { nx1, ny1, q[6], 1.0f - q[7] },
        };
        size_t size = sizeof(quad);
        size_t offset = (hVideo->dynVboOffset[f] + 15) & ~(size_t)15;
        SDL_GPUBufferBinding vbo;

        if (hVideo->dynVboMapped[f] == NULL || offset + size > hVideo->dynVboCapacity)
            break;
        memcpy((char*)hVideo->dynVboMapped[f] + offset, quad, size);
        hVideo->dynVboOffset[f] = offset + size;
        hVideo->dynVboWritten[f] = hVideo->dynVboOffset[f];
        vbo.buffer = hVideo->dynVbo[f];
        vbo.offset = (Uint32)offset;
        SDL3_BindGPUVertexBuffers(pass, 0, &vbo, 1);
        hVideo->lastVbo = hVideo->dynVbo[f];
        hVideo->lastVboOffset = offset;
        SDL3_DrawGPUIndexedPrimitives(pass, SDL3GPUREND_OVERLAY_QUAD_INDICES, 1, 0, 0, 0);
    }
    hVideo->spriteCount = 0;
}

void SDL3GPUREND_SetExternalRenderCallback(void (*cb)(void* cmd, void* ud), void* ud) {
    g_sdl3gpurend_external_cb = cb;
    g_sdl3gpurend_external_ud = ud;
}
