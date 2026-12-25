/* What the mods add to brender.frag.glsl (src/port/render/commonrend), which has this file in its place for them. Here is what
 * several of them share, and their order; each mod's own part is next to its code. */
layout(location = 8) in vec3 v_shadow;
layout(location = 9) in vec3 v_shadow_far;

/* The depth maps of the sun and of the nearest fire (depth compare sampler); a 1x1 dummy when there are none. */
layout(set = 2, binding = 1) uniform sampler2DShadow shadow_map;
/* Linear camera depth (-view z) of the scene's solid draws, at half resolution; a 1x1 dummy when it is not sampled. */
layout(set = 2, binding = 2) uniform sampler2D ao_depth;

/* Unit view-space facing of this fragment's triangle, turned toward the camera; zero on a degenerate one. */
vec3 trueFacing()
{
    vec3 p = position.xyz;
    vec3 n = cross(dFdx(p), dFdy(p));
    if (dot(n, n) < 1e-12)
        return vec3(0.0);
    n = normalize(n);
    return dot(n, p) > 0.0 ? -n : n;
}

##include "sun_shadows/sun_shadows.frag.glsl"
##include "ambient_occlusion/ambient_occlusion.frag.glsl"
##include "lights/lights.frag.glsl"
##include "eye_adaptation/eye_adaptation.frag.glsl"
##include "grading/grading.frag.glsl"

/* Depth passes (sun and fire shadows, ambient occlusion): whether this is one. Then the fragment is finished here. */
bool depthPass()
{
    if (shadow_mode != 2u && shadow_mode != 3u)
        return false;
    // Keyed (cut-out) texels are holes.
    if (!disable_texture) {
        vec4 t = texture(main_texture, uv);
        if ((!disable_colour_key && t.rgb == vec3(0)) || t.a < 0.5)
            discard;
    }
    fragColour = vec4(-position.z, 0.0, 0.0, 1.0);
    return true;
}
#define DEPTH_PASS() depthPass()

/* The fragment's colour with everything that the mods do to it. The fire comes after the darkening by shadows and ambient
 * occlusion, so it lights its own shaded corner. */
vec3 effects(vec3 c, vec3 texel)
{
    c = sunShaded(c);
    c = occluded(c);
    c = fireLit(c, texel);
    c = exposed(c);
    return graded(c);
}
#define SHADED_COLOUR(c, texel) effects(c, texel)
