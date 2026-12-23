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

#define MAX_LIGHTS                      40 /* SHADER_MAX_LIGHTS: fits a 4096-byte uniform slot */
#define MAX_CLIP_PLANES                 6
#define SPECULARPOW_CUTOFF              0.6172
#define BR_SCALAR_EPSILON               1.192092896e-7f

#define DEBUG_DISABLE_LIGHTS            0
#define DEBUG_DISABLE_LIGHT_AMBIENT     0
#define DEBUG_DISABLE_LIGHT_DIRECTIONAL 0
#define DEBUG_DISABLE_LIGHT_POINT       0
#define DEBUG_DISABLE_LIGHT_POINTATTEN  0
#define DEBUG_DISABLE_LIGHT_SPOT        1
#define DEBUG_DISABLE_LIGHT_SPECULAR    0
#define ENABLE_PSX_SIMULATION           0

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
layout(std140, set = 1, binding = 1) uniform br_scene_state
##else
layout(std140) uniform br_scene_state
##endif
{
    vec4 eye_view; /* Eye position in view-space */

    /* Field order matters: SDL3 GPU clips each uniform slot at 4096 bytes.
     * MAX_LIGHTS is 40 so this array ends at byte 3968. */
    vec4 clip_planes[MAX_CLIP_PLANES];
    uint num_clip_planes;

    float yon_z;
    uint num_lights;

    br_light lights[MAX_LIGHTS];
};

##ifdef SDL3GPU
layout(std140, set = 1, binding = 0) uniform br_model_state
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
layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec2 aUV;
layout(location = 2) in vec3 aNormal;
layout(location = 3) in vec4 aColour;
##else
in vec3 aPosition;
in vec2 aUV;
in vec3 aNormal;
in vec4 aColour;
##endif

##ifdef SDL3GPU
layout(location = 0) out vec4 position;
layout(location = 1) out vec2 uv;
layout(location = 2) out vec4 normal;
layout(location = 3) out vec4 colour;
##else
out vec4 position;
out vec4 normal;
out vec2 uv;
out vec4 colour;
##endif

##ifdef SDL3GPU
layout(location = 4) out vec3 rawPosition;
layout(location = 5) out vec3 rawNormal;
##else
out vec3 rawPosition;
out vec3 rawNormal;
##endif

##ifdef SDL3GPU
layout(location = 6) out vec3 v_frag_pos;
layout(location = 7) out float v_view_z;
layout(location = 8) out vec3 v_shadow; /* shadow-map clip position (shadow_mode 1) */
layout(location = 9) out vec3 v_shadow_far; /* far-cascade clip position (shadow_mode 1) */
##else
out vec3 v_frag_pos;
out float v_view_z;
##endif

bool directLightExists;

#define SPECULAR_DOT()                    \
    {                                     \
        float rd = dot(dirn_norm, n) * 2.0; \
        vec4 r = n - rd;                  \
        r = r - dirn_norm;                \
                                          \
        _dot = dot(eye_view, r);          \
    }

#define SPECULAR_POWER(l) (_dot * (l)) / (power - (power * _dot) + _dot)

/* Brightness of the port's point and spot lights relative to their 0..255 colour (see below). */
#define PORT_LIGHT_GAIN 1.5
/* Main-view grading (scene_grade): the game's white sun plus its material ambient saturate most faces to
 * flat full brightness. Ambient keeps PORT_AMBIENT_SCALE of itself and the sun gets PORT_SUN_SCALE, so faces
 * turned away from the sun read darker and sunlit ones may lift their texture up to PORT_LIT_MAX. */
#define PORT_AMBIENT_SCALE 0.85
#define PORT_SUN_SCALE 1.35
#define PORT_LIT_MAX 1.2

float calculateAttenuation(in br_light alp, in float dist)
{
    if (dist > alp.iclq.w)
        return 0.0;

    float attn;

    if (dist > alp.iclq.y)
        attn = (dist - alp.iclq.y) * alp.iclq.z;
    else
        attn = 0.0;

    return 1.0 - attn;
}

float shadingFilter(in float i)
{
/* Software shading emulation */
#if ENABLE_PSX_SIMULATION
    i = floor(i * 255.0) / 255.0;
#endif
    return i;
}

vec3 lightingColourAmbient(in vec4 p, in vec4 n, in br_light alp)
{
    return ka * alp.iclq.x * alp.colour.xyz;
}

vec3 lightingColourDirect(in vec4 p, in vec4 n, in br_light alp)
{
    /* The light setup bakes an unattenuated intensity (16384) into the
     * direction length. The Lambert term needs the unit direction, or every
     * face that faces the light clamps to white. */
    vec3 ldir = alp.direction.xyz;
    float llen = length(ldir);
    if (llen > 0.0)
        ldir /= llen;
    float _dot = max(dot(n.xyz, ldir), 0.0) * kd;

    /* Shading filters like 'toon' */
    _dot = shadingFilter(_dot);

    /*
     * -- Kludge to emulate the broken D3D lighting from v1.0 and v1.1
     * vec3 outColour = vec3((alp.colour.x + alp.colour.y + alp.colour.z) / 3.0) * _dot;
     */
    vec3 outColour = alp.colour.xyz * _dot;

#if !DEBUG_DISABLE_LIGHT_SPECULAR
    if (ks <= 0.0) {
        _dot = dot(n, alp.half_);

        if (_dot > SPECULARPOW_CUTOFF)
            outColour += SPECULAR_POWER(ks * alp.iclq.x);
    }
#endif
    return outColour;
}

vec3 lightingColourPoint(in vec4 p, in vec4 n, in br_light alp)
{
    float _dot;
    vec4 dirn, dirn_norm;

    /* Work out vector between point and light source */
    dirn = alp.position - p;
    dirn_norm = normalize(dirn);

    float dist = length(dirn);

    _dot = max(dot(n, dirn_norm), 0.0) * kd;

    /* Shading filters like 'toon' */
    _dot = shadingFilter(_dot);

    vec3 outColour = _dot * (alp.iclq.x * alp.colour.xyz);

#if !DEBUG_DISABLE_LIGHT_SPECULAR
    if (ks != 0.0) {
        /* Specular */
        SPECULAR_DOT();

        /* Phong lighting approximation from Gems IV pg. 385 */
        if (_dot > SPECULARPOW_CUTOFF)
            outColour += SPECULAR_POWER(ks);
    }
#endif
    return (outColour);
}

vec3 lightingColourPointAtten(in vec4 p, in vec4 n, in br_light alp)
{
    float _dot;
    vec4 dirn, dirn_norm;

    /* Work out vector between point and light source */
    dirn = alp.position - p;
    dirn_norm = normalize(dirn);
    _dot = ((max(dot(n, dirn_norm), 0.0) * kd));

    /* Shading filters like 'toon' */
    _dot = shadingFilter(_dot);

    float dist = length(dirn);
    float atten = calculateAttenuation(alp, dist);

    vec3 outColour = _dot * alp.colour.xyz;

#if !DEBUG_DISABLE_LIGHT_SPECULAR
    if (ks != 0.0) {
        /* Specular */
        SPECULAR_DOT();

        /* Phong lighting approximation from Gems IV pg. 385 */
        if (_dot > SPECULARPOW_CUTOFF)
            outColour += SPECULAR_POWER(ks);
    }
#endif
    /* The game's own lights are all directional; point and spot lights are the port's (fire, car
     * lights, C2_FIRE_LIGHT / C2_CAR_LIGHTS), whose colour tops out at 255: PORT_LIGHT_GAIN lifts them. */
    return outColour * atten * PORT_LIGHT_GAIN;
}

/* Spot cone: 1 inside the inner cone, fading to 0 at the outer one. The beam runs along -direction
 * (BRender passes the light's +z axis; a spot shines down its -z). spot_angles holds the cosines. */
float spotCone(in vec4 p, in br_light alp)
{
    vec3 to_light = normalize(alp.position.xyz - p.xyz);
    float c = dot(to_light, normalize(alp.direction.xyz));
    return smoothstep(alp.spot_angles.y, alp.spot_angles.x, c);
}

vec3 lightingColourSpot(in vec4 p, in vec4 n, in br_light alp)
{
    return lightingColourPoint(p, n, alp) * spotCone(p, alp);
}

vec3 lightingColourSpotAtten(in vec4 p, in vec4 n, in br_light alp)
{
    return lightingColourPointAtten(p, n, alp) * spotCone(p, alp);
}

vec4 fragmain()
{
    /* port: as in BRender 1.x, lighting a textured face modulates the texture's intensity;
     * the material colour only applies to untextured faces */
    vec4 base_colour = disable_texture ? surface_colour : vec4(1.0, 1.0, 1.0, surface_colour.a);

    if (lighting == 0u) {
        return base_colour;
    }
    if (num_lights == 0u) {
        /* C2 shadows disable direct lights and darken the ground with ka. */
        return vec4(clamp(base_colour.rgb * ka, 0.0, 1.0), base_colour.a);
    }

#if DEBUG_DISABLE_LIGHTS
    return surface_colour;
#else

    vec3 _colour = base_colour.xyz;

    vec3 lightColour = vec3(ka); /* port: BRender 1.x ambient term (material ka) */
    vec3 directLightColour = vec3(0.0);
    directLightExists = false;

    for (uint i = 0u; i < num_lights; ++i) {
#if !DEBUG_DISABLE_LIGHT_AMBIENT
        if(lights[i].colour.w != 0.0) {
            lightColour += lightingColourAmbient(position, normal, lights[i]);
            continue;
        }
#endif
        if (lights[i].position.w == 0.0) {
#if !DEBUG_DISABLE_LIGHT_DIRECTIONAL
            directLightExists = true;
            directLightColour += lightingColourDirect(position, normal, lights[i]);
#endif
        } else if (fire_glow == 0u) { /* else lit per pixel by fireGlow (brender.frag) */
            if (lights[i].spot_angles == vec2(0.0, 0.0)) {
                if (lights[i].iclq.zw == vec2(0)) {
#if !DEBUG_DISABLE_LIGHT_POINT
                    lightColour += lightingColourPoint(position, normal, lights[i]);
#endif
                } else {
#if !DEBUG_DISABLE_LIGHT_POINTATTEN
                    lightColour += lightingColourPointAtten(position, normal, lights[i]);
#endif
                }
            } else {
#if !DEBUG_DISABLE_LIGHT_SPOT
                if (lights[i].iclq.zw == vec2(0))
                    lightColour += lightingColourSpot(position, normal, lights[i]);
                else
                    lightColour += lightingColourSpotAtten(position, normal, lights[i]);
#endif
            }
        }
    }

    if (scene_grade != 0.0) /* everything but the sun scales as ambient */
        lightColour = lightColour * PORT_AMBIENT_SCALE + directLightColour * PORT_SUN_SCALE;
    else
        lightColour += directLightColour;
    lightColour *= _colour;

    lightColour = clamp(lightColour, 0.0, scene_grade != 0.0 ? PORT_LIT_MAX : 1.0);
    return vec4(lightColour, surface_colour.a);
#endif
}

#if ENABLE_PSX_SIMULATION
vec4 PSXify_pos(in vec4 vertex, in vec2 resolution)
{
    vec4 snappedPos = vertex;
    snappedPos.xyz = vertex.xyz / vertex.w;
    snappedPos.xy = floor(resolution.xy * snappedPos.xy) / resolution;
    snappedPos.xyz *= vertex.w;
    return snappedPos;
}
#endif

void main()
{
    v_frag_pos = vec3((projection_brender * model_view) * vec4(aPosition, 1.0));
    vec4 pos = vec4(aPosition, 1.0);

    position = model_view * pos;
    v_view_z = position.z;
    /* port: some C2 models (road, sky) have zero normals; normalize(0) is NaN */
    vec3 nrm = mat3(normal_matrix) * aNormal;
    normal = vec4(dot(nrm, nrm) > 1e-12 ? normalize(nrm) : vec3(0.0), 0);
    uv = aUV;

    if (prelit == 1u) {
        colour = vec4(aColour.rgb, 1);
    } else if (lighting == 1u) {
        colour = fragmain();
    } else {
        colour = vec4(1.0);
    }

    rawPosition = aPosition;
    rawNormal   = aNormal;

    if (!directLightExists && num_lights > 0u && lighting == 1u && prelit == 0u) {
        colour += vec4(clear_colour.rgb, 0.0);
    }

#if ENABLE_PSX_SIMULATION
    pos = PSXify_pos(mvp * pos, vec2(200.0, 150.0));
#else
    pos = projection * model_view * pos;
#endif

##ifdef SDL3GPU
    // Screen Z offset (skid marks, shadows): pull coplanar decals off the road.
    pos.z += depth_bias * pos.w;
    // SDL3 GPU NDC has Z in [0, 1] (near=0) like D3D/Vulkan, but BRender's
    // projection is GL-style (NDC z [-1,1]). Replicate the GL depthRange remap:
    pos.z = (pos.z + pos.w) * 0.5;

    v_shadow = (shadow_matrix * position).xyz;
    v_shadow_far = (shadow_matrix_far * position).xyz;
    if (shadow_mode == 2u) {
        // Shadow-map pass: the same geometry seen along the sun (orthographic, z already 0..1). Casters
        // nearer the sun than the box (tall buildings, a high deck over the camera) are flattened onto
        // its sun side instead of clipped away: they still block the sun for everything in the box.
        pos = vec4(v_shadow.xy, max(v_shadow.z, 0.0), 1.0);
    } else if (shadow_mode == 4u) {
        // Fire shadow face: perspective from the light (shadowmath.h C2FireFaceMatrix), depth 0..1.
        pos = shadow_matrix * position;
    }
##endif

    gl_Position = pos;
}
