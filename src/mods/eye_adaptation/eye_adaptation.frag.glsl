/* Eye adaptation, its part of the fragment shader (spliced in by gpu_effects.frag.glsl). exposure_boost is in
 * gpu_model_data.glsl. */

/* Dark views opened up; bright parts saturate, as they do for an adapted eye. */
vec3 exposed(vec3 c)
{
    return c * (1.0 + exposure_boost);
}
