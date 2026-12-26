    /* What the mods' shaders know about each draw, the end of the uniform block br_model_state in brender.vert.glsl and
     * brender.frag.glsl (src/port/render/commonrend). shader_data_mods in gpu_model_data.h is the same in C, field by field.
     * All zero is the original look. */
    mat4 shadow_matrix;     /* view space -> clip of the depth map that this draw goes into or looks into (sun, near part) */
    uint shadow_mode;       /* SHADOW_MODE_* in gpu_model_data.h: 0 off, 1 receive sun shadows, 2 to 4 depth passes */
    vec4 ao_rect;           /* the scene's viewport inside the ambient occlusion's depth texture (u0, v0, du, dv) */
    float ao_radius;        /* how far ambient occlusion looks, in view units */
    float ao_strength;      /* darkening at full occlusion; 0 = none */
    uint fire_glow;         /* point and spot lights light this surface per pixel (fire and car lights) */
    float exposure_boost;   /* eye adaptation: the colour is scaled by 1 + this */
    float scene_grade;      /* nonzero: less ambient light, more sun, more contrast (grading) */
    uint fire_shadow;       /* 1 + index of the light with a fire shadow map (bottom half of shadow_map); 0 = none */
    mat4 shadow_matrix_far; /* view space -> clip of the sun's far part (right half of shadow_map) */
