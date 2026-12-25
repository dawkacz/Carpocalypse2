/* Sun shadows, their part of the fragment shader (spliced in by gpu_effects.frag.glsl): how much sun reaches the fragment. The
 * depth map as seen from the sun is drawn by gpu_sun_shadows.c; shadow_mode, shadow_matrix and shadow_matrix_far are in
 * gpu_model_data.glsl. */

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

/* The fragment's colour with the shadows on it. */
vec3 sunShaded(vec3 c)
{
    if (shadow_mode != 1u)
        return c;
    // Blocked sunlight keeps ~60% of the colour: the original track art already bakes in its ambient,
    // and open areas must stay bright and vivid.
    vec3 facing = trueFacing();
    vec3 s_near = shadowLookup(shadow_matrix, v_shadow, facing);
    c *= mix(0.6, 1.0, sunVisibility(s_near, shadowLookup(shadow_matrix_far, v_shadow_far, facing)));
    // Close occluders (a car over the road) darken further, to about a third of the colour.
    c *= 1.0 - 0.45 * contactShadow(s_near);
    return c;
}
