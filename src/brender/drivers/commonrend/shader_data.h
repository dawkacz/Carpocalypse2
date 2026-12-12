#ifndef SHADER_DATA_H_
#define SHADER_DATA_H_

/*
 * std140 payloads for the shared GLSL uniform blocks (drivers/commonrend).
 *
 * These structs must be byte-identical between the glrend and sdl3gpurend
 * backends — the shaders are shared, so the CPU payload has to match their
 * std140 layout on every backend. Keep the field order in lockstep with the
 * corresponding uniform block in the GLSL.
 */

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>

#define BR_STATIC_ASSERT(cond, msg) _Static_assert((cond), msg)

/* SDL3 GPU keeps only the first 4096 bytes of a uniform slot. A light is 96
 * bytes and the scene prefix is 128, so 40 lights fit (3968 bytes) and the
 * renderer's full BR_MAX_LIGHTS (48) does not. */
#define SHADER_MAX_LIGHTS 40

#pragma pack(push, 16)

/* std140-compatible light structure */
typedef struct shader_data_light {
    /* (X, Y, Z, T), if T == 0, direct, otherwise point/spot */
    alignas(16) br_vector4 position;
    /* (X, Y, Z, 0), normalised */
    alignas(16) br_vector4 direction;
    /* (X, Y, Z, 0), normalised */
    alignas(16) br_vector4 half;
    /* (R, G, B, 0) */
    alignas(16) br_vector4 colour;
    /* (intensity, constant, linear, attenutation) */
    alignas(16) br_vector4 iclq;
    /* (cos inner, cos outer) of a spot light's cone; (0.0, 0.0) for a point light. */
    alignas(16) br_vector2 spot_angles;

    /* Pad out the structure to maintain alignment. */
    alignas(4) float _pad0, _pad1;
} shader_data_light;
BR_STATIC_ASSERT(sizeof(shader_data_light) % 16 == 0, "shader_data_light is not aligned");

/* NOTE on field order: matches the shared GLSL block (drivers/commonrend).
 * Lights stay last. The shader only reads the first SHADER_MAX_LIGHTS of them,
 * which is what fits in SDL3 GPU's 4096-byte uniform window. */
typedef struct shader_data_scene {
    alignas(16) br_vector4 eye_view;
    alignas(16) br_vector4 clip_planes[BR_MAX_CLIP_PLANES];
    alignas(4) uint32_t num_clip_planes;
    alignas(4) float yon_z;
    alignas(4) uint32_t num_lights;
    alignas(16) shader_data_light lights[BR_MAX_LIGHTS];

} shader_data_scene;
#define SHADER_SCENE_UNIFORM_BYTES (offsetof(shader_data_scene, lights) + sizeof(shader_data_light) * SHADER_MAX_LIGHTS)
BR_STATIC_ASSERT(SHADER_SCENE_UNIFORM_BYTES <= 4096, "scene lights must fit SDL3 GPU's 4096-byte uniform slot");
/* The native Cg scene block ends before the unused GLSL lights array.
 * Keep both allocation and every upload bounded to the same block size. */
#ifdef __vita__
#define GL_SCENE_UNIFORM_BYTES offsetof(shader_data_scene, lights)
#else
#define GL_SCENE_UNIFORM_BYTES sizeof(shader_data_scene)
#endif
BR_STATIC_ASSERT(sizeof(((shader_data_scene*)NULL)->lights) == sizeof(shader_data_light) * BR_MAX_LIGHTS,
    "std::array<shader_data_light> fucked up");

typedef struct shader_data_model {
    alignas(16) br_matrix4 model_view;
    alignas(16) br_matrix4 projection;
    alignas(16) br_matrix4 projection_brender;
    alignas(16) br_matrix4 mvp;
    alignas(16) br_matrix4 normal_matrix;
    alignas(16) br_matrix4 environment_matrix;
    alignas(16) br_matrix4 map_transform;
    alignas(16) br_vector4 surface_colour;
    alignas(16) br_vector4 clear_colour;
    alignas(16) br_vector4 eye_m;
    alignas(4) float ka;
    alignas(4) float ks;
    alignas(4) float kd;
    alignas(4) float power;
    alignas(4) uint32_t lighting;
    alignas(4) uint32_t uv_source;
    alignas(4) uint32_t disable_colour_key;
    alignas(4) uint32_t disable_texture;
    alignas(4) uint32_t fog_enabled;
    alignas(4) float depth_bias; /* port (Vita Cg shaders): clip-space z offset per unit of w, see modelrender.c */
    alignas(16) br_vector4 fog_colour;
    alignas(4) float fog_min;
    alignas(4) float fog_max;
    alignas(4) float alpha;
    alignas(4) uint32_t prelit;
    /* Sun shadows (SDL3 GPU, C2_SHADOWS): view space -> shadow-map clip (commonrend/shadowmath.h). */
    alignas(16) br_matrix4 shadow_matrix;
    /* SHADOW_MODE_*: 0 off, 1 darken where the sun is blocked, 2 draw depth from the sun,
     * 3 write linear camera depth for ambient occlusion. */
    alignas(4) uint32_t shadow_mode;
    /* Ambient occlusion (SDL3 GPU, C2_SSAO): where the scene viewport sits in the AO depth texture
     * (u0, v0, du, dv; C2AoRect), the sample radius in view units, and the darkening at full
     * occlusion (0 = no AO on this draw). */
    alignas(16) br_vector4 ao_rect;
    alignas(4) float ao_radius;
    alignas(4) float ao_strength;
    /* Fire lighting (C2_FIRE_LIGHT): nonzero lets the scene's point lights (the game's fire light pool)
     * light this unlit surface too; set on the main 3D view's depth-tested draws. */
    alignas(4) uint32_t fire_glow;
    /* Eye adaptation (C2_EYE_ADAPT): the colour is scaled by 1 + exposure_boost; 0 leaves it as drawn. */
    alignas(4) float exposure_boost;
    /* Port grading of the main 3D view (SDL3 GPU): nonzero trades some flat ambient light for sunlight and
     * adds a little contrast (brender.vert / brender.frag PORT_*); 0 leaves the draw as the game made it. */
    alignas(4) float scene_grade;
    /* Fire shadows (SDL3 GPU, C2_SHADOWS): 1 + the index of the scene light that has a shadow map in the
     * bottom half of the shadow texture (commonrend/shadowmath.h C2FireFaceMatrix); 0 = none. */
    alignas(4) uint32_t fire_shadow;
    /* Far sun-shadow cascade: view space -> its shadow-map clip (right half of the map). */
    alignas(16) br_matrix4 shadow_matrix_far;

} shader_data_model;

#define SHADOW_MODE_OFF 0u
#define SHADOW_MODE_RECEIVE 1u
#define SHADOW_MODE_CASTER 2u
#define SHADOW_MODE_AO_DEPTH 3u
#define SHADOW_MODE_FIRE_CASTER 4u /* draw depth from a fire light: perspective, with shadow_matrix */

#pragma pack(pop)

#ifdef __cplusplus
};
#endif

#endif /* SHADER_DATA_H_ */
