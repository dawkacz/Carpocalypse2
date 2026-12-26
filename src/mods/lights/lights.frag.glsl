/* Fire and car lights, their part of the fragment shader (spliced in by gpu_effects.frag.glsl): the light of the scene's
 * point and spot lights, per pixel. fire_glow and fire_shadow are in gpu_model_data.glsl; gpu_fire_shadows.c draws the
 * shadow map of the nearest fire. */

/* Share of fire light `i` reaching this fragment, 0..1, from its shadow map: the six faces of
 * fire_shadow_math.h C2_FIRE_FACES, half the cascade size, 4 x 2 in the bottom half of shadow_map. The face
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

/* Light added by the scene's point lights (the game's fire light pool) to an unlit surface, with the
 * vertex shader's falloff (full inside iclq.y, linear to zero at iclq.w). Near a fire everything is
 * lit whichever way it faces (the flames surround it, and fire sprites face the camera); farther out
 * only faces turned toward it. */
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

/* The fragment's colour with these lights on it. Per pixel on lit surfaces too (most tracks are lit): track triangles are
 * far larger than a light's reach, so per-vertex point lighting missed them. The vertex shader skips these lights when
 * fire_glow is set (LIT_PER_PIXEL). texel: the colour of the surface without any light. */
vec3 fireLit(vec3 c, vec3 texel)
{
    if (fire_glow != 0u)
        c += texel * fireGlow() * 1.5; /* POINT_LIGHT_GAIN in lights.vert.glsl: colours top out at 255 */
    return c;
}
