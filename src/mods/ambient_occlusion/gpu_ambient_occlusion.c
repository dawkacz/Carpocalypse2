/* Ambient occlusion in the SDL3 GPU renderer: see gpu_ambient_occlusion.h. */
#include "ambient_occlusion/gpu_ambient_occlusion.h"

#include "ambient_occlusion/ao_math.h"

#include <string.h>

static SDL_GPUTexture* gDistance;    /* R32F: how far the solid draws are from the camera */
static SDL_GPUTexture* gDepth;       /* the depth buffer for drawing that */
static SDL_GPUTexture* gNo_distance; /* 1x1 */
static SDL_GPUSampler* gSampler;
static SDL_GPUGraphicsPipeline* gPipeline;
static int gWidth;
static int gHeight;
static float gRect[4]; /* the scene's viewport in the texture (C2AoRect) */

int C2_HOOK_FASTCALL GpuAmbientOcclusion_Open(HVIDEO hVideo) {
    SDL_GPUSamplerCreateInfo si = {0};
    SDL_GPUTextureCreateInfo ti = {0};
    SDL_GPUColorTargetDescription target = {0};
    SDL_GPUGraphicsPipelineCreateInfo ci;

    si.min_filter = SDL_GPU_FILTER_NEAREST;
    si.mag_filter = SDL_GPU_FILTER_NEAREST;
    si.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
    si.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    gSampler = SDL3_CreateGPUSampler(hVideo->device, &si);

    ti.type = SDL_GPU_TEXTURETYPE_2D;
    ti.format = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
    ti.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
    ti.width = 1;
    ti.height = 1;
    ti.layer_count_or_depth = 1;
    ti.num_levels = 1;
    ti.sample_count = SDL_GPU_SAMPLECOUNT_1;
    gNo_distance = SDL3_CreateGPUTexture(hVideo->device, &ti);
    if (gSampler == NULL || gNo_distance == NULL) {
        return 0;
    }

    if (SDL3GPUREND_Options()->ambient_occlusion) {
        GpuEffects_DepthPipeline(hVideo, &ci);
        ci.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
        target.format = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
        ci.target_info.num_color_targets = 1;
        ci.target_info.color_target_descriptions = &target;
        gPipeline = SDL3_CreateGPUGraphicsPipeline(hVideo->device, &ci);
        if (gPipeline == NULL) {
            BrLogPrintf("SDL3GPU: ambient occlusion unavailable (%s)\n", SDL_GetError());
        } else {
            BrLogPrintf("SDL3GPU: ambient occlusion on\n");
        }
    }
    return 1;
}

void C2_HOOK_FASTCALL GpuAmbientOcclusion_Close(HVIDEO hVideo) {
    if (gPipeline != NULL) {
        SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, gPipeline);
        gPipeline = NULL;
    }
    if (gNo_distance != NULL) {
        SDL3_ReleaseGPUTexture(hVideo->device, gNo_distance);
        gNo_distance = NULL;
    }
    if (gSampler != NULL) {
        SDL3_ReleaseGPUSampler(hVideo->device, gSampler);
        gSampler = NULL;
    }
}

void C2_HOOK_FASTCALL GpuAmbientOcclusion_OpenTargets(HVIDEO hVideo) {
    SDL_GPUTextureCreateInfo ti = {0};

    if (!SDL3GPUREND_Options()->ambient_occlusion) {
        return;
    }
    gWidth = hVideo->windowWidth / 2 > 0 ? hVideo->windowWidth / 2 : 1;
    gHeight = hVideo->windowHeight / 2 > 0 ? hVideo->windowHeight / 2 : 1;
    ti.type = SDL_GPU_TEXTURETYPE_2D;
    ti.width = (Uint32)gWidth;
    ti.height = (Uint32)gHeight;
    ti.layer_count_or_depth = 1;
    ti.num_levels = 1;
    ti.sample_count = SDL_GPU_SAMPLECOUNT_1; /* also with multisampling: a shader cannot look into such a texture */
    ti.format = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
    ti.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    gDistance = SDL3_CreateGPUTexture(hVideo->device, &ti);
    ti.format = SDL_GPU_TEXTUREFORMAT_D16_UNORM;
    ti.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    gDepth = SDL3_CreateGPUTexture(hVideo->device, &ti);
    if (gDistance == NULL || gDepth == NULL) {
        BrLogPrintf("SDL3GPU: ambient occlusion unavailable (%s)\n", SDL_GetError());
        GpuAmbientOcclusion_CloseTargets(hVideo);
    }
}

void C2_HOOK_FASTCALL GpuAmbientOcclusion_CloseTargets(HVIDEO hVideo) {
    if (gDistance != NULL) {
        SDL3_ReleaseGPUTexture(hVideo->device, gDistance);
        gDistance = NULL;
    }
    if (gDepth != NULL) {
        SDL3_ReleaseGPUTexture(hVideo->device, gDepth);
        gDepth = NULL;
    }
}

int C2_HOOK_FASTCALL GpuAmbientOcclusion_HasTargets(void) {
    return gDistance != NULL;
}

int C2_HOOK_FASTCALL GpuAmbientOcclusion_IsOn(void) {
    return gDistance != NULL && gPipeline != NULL;
}

void C2_HOOK_FASTCALL GpuAmbientOcclusion_Bind(HVIDEO hVideo, int pTexture) {
    SDL_GPUTextureSamplerBinding binding;

    if (hVideo->currentPass == NULL || gSampler == NULL) {
        return;
    }
    binding.texture = pTexture && gDistance != NULL ? gDistance : gNo_distance;
    binding.sampler = gSampler;
    SDL3_BindGPUFragmentSamplers(hVideo->currentPass, SDL3GPUREND_FRAGMENT_SAMPLER_SLOT + 2, &binding, 1);
}

int C2_HOOK_FASTCALL GpuAmbientOcclusion_Aim(HVIDEO hVideo) {
    const SDL_GPUViewport* viewport = &hVideo->sceneViewport;

    return GpuAmbientOcclusion_IsOn() && C2AoRect(viewport->x, viewport->y, viewport->w, viewport->h, gWidth, gHeight, gRect);
}

void C2_HOOK_FASTCALL GpuAmbientOcclusion_ModelData(shader_data_mods* pMods) {
    memcpy(pMods->ao_rect.v, gRect, sizeof(gRect));
    pMods->ao_radius = C2_AO_RADIUS;
    pMods->ao_strength = C2_AO_STRENGTH;
}

void C2_HOOK_FASTCALL GpuAmbientOcclusion_DrawDepth(HVIDEO hVideo) {
    SDL_GPUColorTargetInfo distance = {0};
    SDL_GPUDepthStencilTargetInfo depth;
    SDL_GPUViewport viewport = hVideo->sceneViewport;
    SDL_Rect scissor = hVideo->sceneScissor;

    distance.texture = gDistance;
    distance.clear_color.r = 1.0e6f; /* nothing in front: far beyond any far plane */
    distance.load_op = SDL_GPU_LOADOP_CLEAR;
    distance.store_op = SDL_GPU_STOREOP_STORE;
    GpuEffects_ClearedDepth(&depth, gDepth, 0);
    hVideo->currentPass = SDL3_BeginGPURenderPass(hVideo->commandBuffer, &distance, 1, &depth);
    if (hVideo->currentPass == NULL) {
        return;
    }
    viewport.x *= 0.5f;
    viewport.y *= 0.5f;
    viewport.w *= 0.5f;
    viewport.h *= 0.5f;
    scissor.x /= 2;
    scissor.y /= 2;
    scissor.w = (scissor.w + 1) / 2;
    scissor.h = (scissor.h + 1) / 2;
    SDL3_SetGPUViewport(hVideo->currentPass, &viewport);
    SDL3_SetGPUScissor(hVideo->currentPass, &scissor);
    GpuEffects_DrawDepth(hVideo, gPipeline, SHADOW_MODE_AO_DEPTH, NULL, NULL, 0);
    SDL3GPUREND_PausePass(hVideo);
}
