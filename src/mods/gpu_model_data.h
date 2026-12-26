#ifndef C2_MODS_GPU_MODEL_DATA_H
#define C2_MODS_GPU_MODEL_DATA_H

/* What the mods' shaders know about each draw: the C side of gpu_model_data.glsl, field by field, in the layout that both
 * agree on (std140). It goes into shader_data_model.mods. All zero is the original look.
 *
 * Needs shader_data.h of the renderer first (src/port/render/commonrend), for its types. */

/* What shadow_mode says about a draw. */
#define SHADOW_MODE_OFF 0u
#define SHADOW_MODE_RECEIVE 1u
#define SHADOW_MODE_CASTER 2u      /* draw depth from the sun */
#define SHADOW_MODE_AO_DEPTH 3u    /* draw linear camera depth, for ambient occlusion */
#define SHADOW_MODE_FIRE_CASTER 4u /* draw depth from a fire: perspective, with shadow_matrix */

#pragma pack(push, 16)
typedef struct shader_data_mods {
    /* View space -> clip of a depth map: the sun's near part (shadow_math.h), or in a depth pass the map being drawn. */
    alignas(16) br_matrix4 shadow_matrix;
    alignas(4) uint32_t shadow_mode;
    /* Ambient occlusion: where the scene's viewport sits in the depth texture (u0, v0, du, dv; C2AoRect), how far to look in
     * view units, and the darkening at full occlusion (0 = none on this draw). */
    alignas(16) br_vector4 ao_rect;
    alignas(4) float ao_radius;
    alignas(4) float ao_strength;
    /* Fire and car lights: nonzero lets the scene's point and spot lights light this surface per pixel, an unlit one too. */
    alignas(4) uint32_t fire_glow;
    /* Eye adaptation: the colour is scaled by 1 + exposure_boost. */
    alignas(4) float exposure_boost;
    /* Grading: nonzero trades some flat ambient light for sunlight and adds a little contrast. */
    alignas(4) float scene_grade;
    /* Fire shadows: 1 + the index of the scene light whose shadow map is in the bottom half of the shadow texture
     * (fire_shadow_math.h); 0 = none. */
    alignas(4) uint32_t fire_shadow;
    /* The sun's far part: view space -> its clip (right half of the shadow texture). */
    alignas(16) br_matrix4 shadow_matrix_far;
} shader_data_mods;
#pragma pack(pop)
BR_STATIC_ASSERT(sizeof(shader_data_mods) <= sizeof(((shader_data_model*)NULL)->mods), "SHADER_MOD_BYTES is too small");

/* The mods' part of a draw's data. */
static __inline shader_data_mods* ModsOfModel(shader_data_model* pModel) {
    return (shader_data_mods*)pModel->mods;
}

#endif
