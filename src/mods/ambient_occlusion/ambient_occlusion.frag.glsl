/* Ambient occlusion, its part of the fragment shader (spliced in by gpu_effects.frag.glsl): how buried the fragment is. The
 * linear camera depth of the scene's solid draws, ao_depth, is drawn by gpu_ambient_occlusion.c at half resolution;
 * ao_rect, ao_radius and ao_strength are in gpu_model_data.glsl. */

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
    vec3 n = trueFacing();
    if (n == vec3(0.0))
        return 1.0;
    vec3 t = normalize(abs(n.y) < 0.99 ? cross(n, vec3(0.0, 1.0, 0.0)) : cross(n, vec3(1.0, 0.0, 0.0)));
    vec3 b = cross(n, t);
    /* The depth texture has one value per texel. Across a texel a surface seen at a low angle changes depth
     * by more than the 2% margin that keeps it from occluding itself, and the more so the farther away it
     * is: without this, distant hillsides and lawns got dark horizontal stripes. As C2AoMargin (ao_math.h). */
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

/* The fragment's colour, darkened where it is buried. */
vec3 occluded(vec3 c)
{
    if (ao_strength > 0.0)
        c *= mix(1.0, ambientOcclusion(), ao_strength);
    return c;
}
