##ifdef SDL3GPU
#version 450
##endif
##ifdef GL_ES
#version 300 es
precision mediump float;
precision mediump int;
precision lowp usampler2D;
##endif
##ifdef GL_CORE
#version 140
#extension GL_ARB_explicit_attrib_location:require
##endif

#define MAX_LIGHTS                   40 /* SHADER_MAX_LIGHTS: same block layout as the vertex shader */
#define MAX_CLIP_PLANES              6
#define PORT_CONTRAST                0.15 /* main 3D view (scene_grade) contrast: curve exponent - 1 */

#define ENABLE_GAMMA_CORRECTION      0
#define ENABLE_SIMULATE_8BIT_COLOUR  0
#define ENABLE_SIMULATE_16BIT_COLOUR 0

#define UV_SOURCE_MODEL              0
#define UV_SOURCE_ENV_L              1
#define UV_SOURCE_ENV_I              2

struct br_light
{
    vec4 position;    /* (X, Y, Z, 1) */
    vec4 direction;   /* (X, Y, Z, 0), normalised */
    vec4 half_;       /* (X, Y, Z, 0), normalised */
    vec4 colour;      /* (R, G, B, 0), normalised */
    vec4 iclq;        /* (intensity, constant, linear, attenutation) */
    vec2 spot_angles; /* (cos inner, cos outer) of a spot cone; (0.0, 0.0) for a point light. */
};

##ifdef SDL3GPU
layout(std140, set = 3, binding = 1) uniform br_scene_state
##else
layout(std140) uniform br_scene_state
##endif
{
    vec4 eye_view; /* Eye position in view-space */

    /* Same prefix as the vertex shader. This stage reads the point lights for fire glow (SDL3 GPU). */
    vec4 clip_planes[MAX_CLIP_PLANES];
    uint num_clip_planes;

    float yon_z;
    uint num_lights;

    br_light lights[MAX_LIGHTS];
};
##ifdef SDL3GPU
layout(std140, set = 3, binding = 0) uniform br_model_state
##else
layout(std140) uniform br_model_state
##endif
{
    mat4 model_view;
    mat4 projection;
    mat4 projection_brender;
    mat4 mvp;
    mat4 normal_matrix;
    mat4 environment;
    mat4 map_transform;
    vec4 surface_colour;
    vec4 clear_colour;
    vec4 eye_m; /* Eye position in model-space */

    float ka; /* Ambient mod */
    float ks; /* Specular mod (doesn't seem to be used by Croc) */
    float kd; /* Diffuse mod */
    float power;
    uint lighting; /* Is this surface lit? */
    int uv_source;
    bool disable_colour_key;
    bool disable_texture;
    bool fog_enabled;
    float depth_bias; /* BrSetScreenZOffset in GL NDC z units per w, see modelrender.c */
    vec4 fog_colour;
    float fog_min;
    float fog_max;
    float alpha;
    uint prelit;
    mat4 shadow_matrix; /* view space -> shadow-map clip (SDL3 GPU sun shadows) */
    uint shadow_mode;   /* 0 off, 1 receive shadows, 2 shadow-map depth pass, 3 AO depth pass */
    vec4 ao_rect;       /* scene viewport inside the AO depth texture (u0, v0, du, dv) */
    float ao_radius;    /* AO sample radius, view units */
    float ao_strength;  /* AO darkening at full occlusion; 0 = none */
    uint fire_glow;     /* point and spot lights light this surface per pixel (fire and car lights) */
    float exposure_boost; /* eye adaptation: colour scaled by 1 + this; 0 = as drawn */
    float scene_grade;    /* main 3D view: less ambient, more sun, more contrast (PORT_*); 0 = as drawn */
    uint fire_shadow;     /* 1 + index of the light with a fire shadow map (bottom half of shadow_map); 0 = none */
    mat4 shadow_matrix_far; /* view space -> far shadow cascade clip (right half of shadow_map) */
};

##ifdef SDL3GPU
layout(location = 0) in vec4 position;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec4 normal;
layout(location = 3) in vec4 colour;
##else
in vec4 position;
in vec2 uv;
in vec4 normal;
in vec4 colour;
##endif

##ifdef SDL3GPU
layout(location = 4) in vec3 rawPosition;
layout(location = 5) in vec3 rawNormal;
##else
in vec3 rawPosition;
in vec3 rawNormal;
##endif

##ifdef SDL3GPU
layout(location = 6) in vec3 v_frag_pos;
layout(location = 7) in float v_view_z;
layout(location = 8) in vec3 v_shadow;
layout(location = 9) in vec3 v_shadow_far;
##else
in vec3 v_frag_pos;
in float v_view_z;
##endif

##ifdef SDL3GPU
layout(location = 0) out vec4 fragColour;
##else
out vec4 fragColour;
##endif

##ifdef SDL3GPU
layout(set = 2, binding = 0) uniform sampler2D main_texture;
/* Sun shadow map (depth compare sampler); a 1x1 dummy when shadows are off. */
layout(set = 2, binding = 1) uniform sampler2DShadow shadow_map;

/* One cascade's lit fraction: 3x3 PCF on the hardware 2x2 compare. s: that cascade's clip position;
 * half: 0 = near cascade (left half of the map), 1 = far cascade (right half). Taps stay inside the
 * cascade's half so the two never bleed into each other. */
float cascadeVisibility(vec3 s, float half_index, float bias)
{
    vec2 texel = 1.0 / vec2(textureSize(shadow_map, 0));
    vec2 st = clamp(vec2(s.x * 0.5 + 0.5, 0.5 - s.y * 0.5), vec2(3.0 * texel.x, texel.y), vec2(1.0 - 3.0 * texel.x, 1.0 - texel.y));
    st.x = (st.x + half_index) * 0.5;
    st.y *= 0.5; /* the cascades fill the top half; the fire light's faces the bottom */
    float lit = 0.0;
    for (int y = -1; y <= 1; ++y)
        for (int x = -1; x <= 1; ++x)
            lit += texture(shadow_map, vec3(st + vec2(float(x), float(y)) * texel, s.z - bias));
    return lit / 9.0;
}

/* Shadow lookups move this far off the surface, in shadow-map texels of their cascade. */
#define C2_SHADOW_NORMAL_OFFSET 1.5
/* A cascade's clip position for this fragment, pushed off the surface along its true facing (normal
 * offset) instead of a depth bias. A depth bias also skipped the occluder's own foot, so a box's shadow
 * began a hand's width away from its base and looked shifted; an offset along the normal keeps the
 * shadow touching anything that stands on the ground and still clears acne. n: unit view-space facing. */
vec3 shadowLookup(mat4 m, vec3 s, vec3 n)
{
    /* Row 0 of m is 1/half-width of the cascade; it spans half the map's width in texels. */
    float half_width = 1.0 / length(vec3(m[0][0], m[1][0], m[2][0]));
    float texel = 2.0 * half_width / (0.5 * float(textureSize(shadow_map, 0).x));
    return s + (m * vec4(n * (C2_SHADOW_NORMAL_OFFSET * texel), 0.0)).xyz;
}

/* Unit view-space facing of this fragment's triangle, turned toward the camera (as ambientOcclusion);
 * zero on a degenerate one. */
vec3 trueFacing()
{
    vec3 p = position.xyz;
    vec3 n = cross(dFdx(p), dFdy(p));
    if (dot(n, n) < 1e-12)
        return vec3(0.0);
    n = normalize(n);
    return dot(n, p) > 0.0 ? -n : n;
}

/* Fraction of sunlight reaching this fragment, 0 (shadowed) .. 1 (lit). The sharp near cascade
 * hands over to the coarse far one toward its edge; the far one fades out at its own edge.
 * s_near / s_far: the cascades' clip positions from shadowLookup. */
float sunVisibility(vec3 s_near, vec3 s_far)
{
    float near_edge = max(abs(s_near.x), abs(s_near.y));
    float far_edge = max(abs(s_far.x), abs(s_far.y));
    bool near_in = near_edge < 1.0 && s_near.z > 0.0 && s_near.z < 1.0;
    bool far_in = far_edge < 1.0 && s_far.z > 0.0 && s_far.z < 1.0;
    float far_lit = 1.0;
    if (far_in && (!near_in || near_edge > 0.8))
        far_lit = mix(cascadeVisibility(s_far, 1.0, 0.0002), 1.0, smoothstep(0.85, 1.0, far_edge));
    if (!near_in)
        return far_lit;
    return mix(cascadeVisibility(s_near, 0.0, 0.0002), far_lit, smoothstep(0.8, 1.0, near_edge));
}
/* Share of the near cascade's shadow cast by something close to the fragment, 0..1: the shadow test
 * again with a bias that skips occluders within about C2_CONTACT_DEPTH of it, subtracted from the
 * normal one. Picks out the ground right under and beside a car (and a wall's foot) for a darker
 * contact shadow. shortcut: depth is in near-cascade units (box depth 4 ranges, ~0.7 world units at
 * the default draw distance); scale by the range if contact shadows look off at other distances. */
#define C2_CONTACT_DEPTH 0.02
float contactShadow(vec3 s)
{
    float edge = max(abs(s.x), abs(s.y));
    if (edge >= 1.0 || s.z <= 0.0 || s.z >= 1.0)
        return 0.0;
    float contact = cascadeVisibility(s, 0.0, C2_CONTACT_DEPTH) - cascadeVisibility(s, 0.0, 0.0002);
    return max(contact, 0.0) * (1.0 - smoothstep(0.8, 1.0, edge));
}
/* Linear camera depth (-view z) of the scene's solid draws, at half resolution (C2_SSAO); a 1x1
 * dummy when it is not sampled. */
layout(set = 2, binding = 2) uniform sampler2D ao_depth;

/* Ambient light reaching this fragment, 0 (fully occluded) .. 1: 16 samples in the normal-facing
 * hemisphere of radius ao_radius, each tested against the AO depth texture. Unblurred, so the
 * golden-angle spiral spins per pixel by interleaved gradient noise, whose even spread reads as
 * fine texture rather than grain. */
float ambientOcclusion()
{
    vec3 p = position.xyz;
    /* The triangle's true facing, turned toward the camera. Smoothed vertex normals can lean far off the
     * surface; flipping those by view direction swept a line across road triangles as the camera moved,
     * and on one side of it the hemisphere pointed into the road, which then buried itself in wedges. */
    vec3 n = cross(dFdx(p), dFdy(p));
    if (dot(n, n) < 1e-12)
        return 1.0;
    n = normalize(n);
    if (dot(n, p) > 0.0)
        n = -n;
    vec3 t = normalize(abs(n.y) < 0.99 ? cross(n, vec3(0.0, 1.0, 0.0)) : cross(n, vec3(1.0, 0.0, 0.0)));
    vec3 b = cross(n, t);
    /* The depth texture has one value per texel. Across a texel a surface seen at a low angle changes depth
     * by more than the 2% margin that keeps it from occluding itself, and the more so the farther away it
     * is: without this, distant hillsides and lawns got dark horizontal stripes. As C2AoMargin (shadowmath.h). */
    float facing = max(abs(dot(n, normalize(p))), 0.02);
    float texel = 2.0 * -p.z / (abs(projection[1][1]) * ao_rect.w * float(textureSize(ao_depth, 0).y));
    float margin = max(0.02 * ao_radius, texel * sqrt(1.0 - facing * facing) / facing);
    float spin = fract(52.9829189 * fract(dot(floor(gl_FragCoord.xy), vec2(0.06711056, 0.00583715)))) * 6.2831853;
    float occ = 0.0;
    for (int i = 0; i < 16; ++i) {
        float f = (float(i) + 0.5) / 16.0;
        float ang = spin + float(i) * 2.3999632;
        float r = sqrt(f);
        vec3 dir = t * (cos(ang) * r) + b * (sin(ang) * r) + n * sqrt(1.0 - f);
        vec3 s = p + dir * (ao_radius * mix(0.15, 1.0, f * f));
        vec4 c = projection * vec4(s, 1.0);
        if (c.w <= 1e-4)
            continue;
        vec2 ndc = c.xy / c.w;
        vec2 suv = ao_rect.xy + vec2(ndc.x * 0.5 + 0.5, 0.5 - ndc.y * 0.5) * ao_rect.zw;
        float scene = texture(ao_depth, suv).r;
        /* Occluded when the scene is in front of the sample point by less than the radius, and only by
         * geometry within the radius of this fragment in 3D (the occluder's view position is rebuilt from
         * its depth). Screen-space lineups otherwise darkened open road: a bridge's far edge at nearly the
         * road's depth, or the player's car, whose pixels the samples of ground well beside it land on, in
         * wedges that followed the camera. */
        float in_front = -s.z - scene;
        if (in_front > margin && in_front < 4.0 * ao_radius) {
            vec3 q = vec3(scene * (ndc.x + projection[2][0]) / projection[0][0],
                          scene * (ndc.y + projection[2][1]) / projection[1][1], -scene);
            occ += 1.0 - smoothstep(ao_radius, 4.0 * ao_radius, length(q - p));
        }
    }
    return 1.0 - occ / 16.0;
}
/* Light added by the scene's point lights (the game's fire light pool) to an unlit surface, with the
 * vertex shader's falloff (full inside iclq.y, linear to zero at iclq.w). Near a fire everything is
 * lit whichever way it faces (the flames surround it, and fire sprites face the camera); farther out
 * only faces turned toward it. */
/* Share of fire light `i` reaching this fragment, 0..1, from its shadow map: the six faces of
 * shadowmath.h C2_FIRE_FACES, half the cascade size, 4 x 2 in the bottom half of shadow_map. The face
 * choice and projection repeat C2FireFaceMatrix (near C2_FIRE_SHADOW_NEAR, far the light's reach). */
float fireVisibility(uint i)
{
    if (fire_shadow != i + 1u)
        return 1.0;
    vec3 d = position.xyz - lights[i].position.xyz;
    vec3 a = abs(d);
    int face;
    vec3 r, u, f;
    if (a.x >= a.y && a.x >= a.z) {
        face = d.x > 0.0 ? 0 : 1;
        f = vec3(sign(d.x), 0.0, 0.0); r = vec3(0.0, 0.0, -f.x); u = vec3(0.0, 1.0, 0.0);
    } else if (a.y >= a.z) {
        face = d.y > 0.0 ? 2 : 3;
        f = vec3(0.0, sign(d.y), 0.0); r = vec3(1.0, 0.0, 0.0); u = vec3(0.0, 0.0, -f.y);
    } else {
        face = d.z > 0.0 ? 4 : 5;
        f = vec3(0.0, 0.0, sign(d.z)); r = vec3(f.z, 0.0, 0.0); u = vec3(0.0, 1.0, 0.0);
    }
    float near_z = 0.35; /* C2_FIRE_SHADOW_NEAR */
    float far_z = lights[i].iclq.w;
    float w = dot(d, f);
    if (w <= near_z || w >= far_z)
        return 1.0;
    vec2 cell_texel = 4.0 / vec2(textureSize(shadow_map, 0)); /* one texel in a face's 0..1 */
    vec2 uv = clamp(vec2(dot(d, r) / w * 0.5 + 0.5, 0.5 - dot(d, u) / w * 0.5), 1.5 * cell_texel, 1.0 - 1.5 * cell_texel);
    vec2 st = (vec2(float(face % 4), float(face / 4)) + uv) * 0.25 + vec2(0.0, 0.5);
    /* Compare a little nearer the light: a share of the distance, so the bias follows the depth's
     * perspective precision and surfaces do not shadow themselves. */
    float wc = max(w - 0.04 - 0.03 * w, near_z);
    float z = far_z / (far_z - near_z) * (1.0 - near_z / wc);
    vec2 texel = 1.0 / vec2(textureSize(shadow_map, 0));
    float lit = 0.0;
    for (int y = -1; y <= 1; ++y)
        for (int x = -1; x <= 1; ++x)
            lit += texture(shadow_map, vec3(st + vec2(float(x), float(y)) * texel, z));
    return lit / 9.0;
}
vec3 fireGlow()
{
    vec3 glow = vec3(0.0);
    vec3 n = normal.xyz;
    bool has_normal = dot(n, n) > 1e-6;
    if (has_normal) {
        n = normalize(n);
        if (dot(n, position.xyz) > 0.0)
            n = -n;
    }
    for (uint i = 0u; i < num_lights; ++i) {
        if (lights[i].colour.w != 0.0 || lights[i].position.w == 0.0 || lights[i].iclq.w <= 0.0)
            continue;
        vec3 d = lights[i].position.xyz - position.xyz;
        float dist = length(d);
        if (dist >= lights[i].iclq.w)
            continue;
        float att = dist > lights[i].iclq.y ? 1.0 - (dist - lights[i].iclq.y) * lights[i].iclq.z : 1.0;
        float facing = has_normal ? max(dot(n, d / max(dist, 1e-4)), 0.0) : 1.0;
        facing = mix(1.0, facing, smoothstep(0.0, 0.5 * lights[i].iclq.w, dist));
        float cone = 1.0;
        if (lights[i].spot_angles != vec2(0.0)) /* headlights: inside the cone only (spotCone in brender.vert) */
            cone = smoothstep(lights[i].spot_angles.y, lights[i].spot_angles.x, dot(d / max(dist, 1e-4), normalize(lights[i].direction.xyz)));
        att = max(att, 0.0);
        glow += lights[i].colour.rgb * att * att * facing * cone * fireVisibility(i); /* squared: hot core, soft tail */
    }
    return glow;
}
##else
uniform sampler2D main_texture;
##endif

vec3 adjustBrightness(in vec3 colour, in float brightness)
{
    return colour + brightness;
}

/* use values between -1 and 1 */
vec3 adjustContrast(in vec3 colour, in float contrast)
{
    return 0.5 + (1.0 + contrast) * (colour - 0.5);
}

/* use values between -1 and 1 */
vec3 adjustExposure(in vec3 colour, in float exposure)
{
    // return (1.0 + exposure) * colour;
    return vec3(1.0) - exp(-colour * exposure);
}

vec3 adjustSaturation(in vec3 colour, in float saturation)
{
    /* https://www.w3.org/TR/WCAG21/#dfn-relative-luminance */
    const vec3 luminosityFactor = vec3(0.2126, 0.7152, 0.0722);
    vec3 grayscale = vec3(dot(colour, luminosityFactor));

    return mix(grayscale, colour, 1.0 + saturation);
}


vec2 SurfaceMapEnvironment(in vec3 eye, in vec3 normal, in mat4 model_to_environment) {
    vec3 r;
    vec4 wr;
    float d, cu, cv;

    /*
     * Generate reflected vector
     */
    r = reflect(eye, normalize(normal));

    /*
     * Rotate vector into the environment frame.
     * This should be the identity matrix if no environment is set.
     */
    wr = model_to_environment * vec4(r, 0.0);
    vec3 wr2 = normalize(wr.xyz);

    /*
     * Convert vector to environment coordinates
     */
    cu = 0.5 + atan(wr2.x, -wr2.z) * 0.159154943091895; /* 1/(2*PI) */
    cv = 0.5 + -wr2.y * 0.5;

    return vec2(cu, cv);
}

vec2 SurfaceMap(in vec3 position, in vec3 normal, in vec2 uv)
{
    if(uv_source == UV_SOURCE_ENV_L) {
        /*
         * Generate U,V for environment assuming local eye.
         *
         * softrend/mapping.c - SurfaceMapEnvironmentLocal()
         */
        vec3 eye = normalize(eye_m.xyz - position);
        uv = SurfaceMapEnvironment(eye, normal, environment);
    } else if(uv_source == UV_SOURCE_ENV_I) {
        /*
         * Generate U,V for environment assuming infinite eye.
         *
         * softrend/mapping.c - SurfaceMapEnvironmentInfinite()
         */
        vec3 eye = normalize(eye_m.xyz);
        uv = SurfaceMapEnvironment(eye, normal, environment);
    } else {
        /* nop */
    }

    /* Apply the map transformation. */
    return (map_transform * vec4(uv, 1.0, 0.0)).xy;
}


void processClipPlanes() {
    for(uint i = 0u; i < num_clip_planes; i++) {
        // calculate signed plane-vertex distance
        float d = dot(clip_planes[i], projection_brender * model_view * vec4(rawPosition.xyz, 1));
        if (d < 0.0) {
            discard;
        }
    }
}

void doDistanceFog() {
    if (fog_enabled) {
        // Compute linear depth from view-space Z (passed as varying from vertex shader).
        // In view space, visible objects have z < 0, so negate to get positive depth.
        float linear_depth = -v_view_z;
        float range = fog_max - fog_min;

        // Linear fog between fog_min and fog_max, matching the original D3D
        // driver: fog = (z - fog_min) / (fog_max - fog_min), clamped to 0..1.
        // The game sets fog_min/fog_max to real world distances
        // (DepthCueingShiftToDistance), e.g. 13.9 .. 35.0.
        if (range > 0.0) {
            float fogging_factor = clamp((linear_depth - fog_min) / range, 0.0, 1.0);
            fragColour.rgb = mix(fragColour.rgb, fog_colour.rgb, fogging_factor);
        }
    }
}

void main() {
    vec4 textureColour;

##ifdef SDL3GPU
    if (shadow_mode == 2u || shadow_mode == 3u) {
        // Depth passes (sun shadow map, AO camera depth): keyed (cut-out) texels are holes.
        if (!disable_texture) {
            vec4 t = texture(main_texture, uv);
            if ((!disable_colour_key && t.rgb == vec3(0)) || t.a < 0.5)
                discard;
        }
        fragColour = vec4(-position.z, 0.0, 0.0, 1.0);
        return;
    }
##endif
    processClipPlanes();

    vec2 mappedUV = SurfaceMap(rawPosition, rawNormal, uv);

    if (disable_texture) {
        textureColour = surface_colour;
    } else {
        textureColour = texture(main_texture, mappedUV);
        // full black pixel is transparent
        if(!disable_colour_key && textureColour.rgb == vec3(0)) {
            discard;
        }
        // port: alpha textures (ARGB4444): fully transparent texels write nothing
        if(textureColour.a < 0.004) {
            discard;
        }
    }

    if (lighting == 1u || prelit == 1u) {
        fragColour.rgb = colour.rgb * textureColour.rgb;
    } else {
        fragColour.rgb = textureColour.rgb;
    }
##ifdef SDL3GPU
    if (shadow_mode == 1u) {
        // Blocked sunlight keeps ~60% of the colour: the original track art already bakes in its ambient,
        // and open areas must stay bright and vivid.
        vec3 facing = trueFacing();
        vec3 s_near = shadowLookup(shadow_matrix, v_shadow, facing);
        fragColour.rgb *= mix(0.6, 1.0, sunVisibility(s_near, shadowLookup(shadow_matrix_far, v_shadow_far, facing)));
        // Close occluders (a car over the road) darken further, to about a third of the colour.
        fragColour.rgb *= 1.0 - 0.45 * contactShadow(s_near);
    }
    if (ao_strength > 0.0) {
        fragColour.rgb *= mix(1.0, ambientOcclusion(), ao_strength);
    }
    /* After the shadow and AO darkening, so a fire lights its own shaded corner. Per pixel on lit
     * surfaces too (most tracks are lit): track triangles are far larger than a light's reach, so
     * per-vertex point lighting missed them; the vertex shader skips these lights when fire_glow is set. */
    if (fire_glow != 0u) {
        fragColour.rgb += textureColour.rgb * fireGlow() * 1.5; /* PORT_LIGHT_GAIN in brender.vert: colours top out at 255 */
    }
    /* Eye adaptation: dark views opened up; bright parts saturate, as they do for an adapted eye. */
    fragColour.rgb *= 1.0 + exposure_boost;
    /* Main-view contrast around mid grey (PORT_CONTRAST): a power curve on each side of 0.5, so darks get
     * deeper in proportion (shadow detail stays, a linear stretch crushed dark walls to black) and lights
     * brighter likewise. */
    if (scene_grade != 0.0) {
        vec3 c = clamp(fragColour.rgb, 0.0, 1.0);
        vec3 lo = 0.5 * pow(c * 2.0, vec3(1.0 + PORT_CONTRAST));
        vec3 hi = 1.0 - 0.5 * pow((1.0 - c) * 2.0, vec3(1.0 + PORT_CONTRAST));
        fragColour.rgb = mix(lo, hi, step(0.5, c));
    }
##endif

    /* Perform gamma correction */
#if ENABLE_GAMMA_CORRECTION
    fragColour.rgb = pow(fragColour.rgb, vec3(1.0 / 1.2));
    // fragColour = adjustContrast(fragColour, 0.1);
    // fragColour = adjustExposure(fragColour, 2.0);
#endif

#if ENABLE_SIMULATE_8BIT_COLOUR
    fragColour = floor(fragColour.rgb * vec3(15.0)) / vec3(15.0);
#endif
#if ENABLE_SIMULATE_16BIT_COLOUR
    float r = floor(fragColour.r * 31.0) / 31.0;
    float g = floor(fragColour.g * 63.0) / 63.0;
    float b = floor(fragColour.b * 31.0) / 31.0;
    fragColour = vec3(r, g, b);
#endif

    // Apply alpha transparency
    fragColour.a = alpha * (disable_texture ? 1.0 : textureColour.a); /* port: texture alpha */

    // Apply lighting
    /* port: ka is applied as the ambient term in the vertex shader */

    doDistanceFog();
}
