/* Grading, its part of the fragment shader (spliced in by gpu_effects.frag.glsl). */
#define CONTRAST 0.15 /* the curve's exponent - 1 */

/* Contrast around mid grey: a power curve on each side of 0.5, so darks get deeper in proportion (shadow detail stays, a
 * linear stretch crushed dark walls to black) and lights brighter likewise. */
vec3 graded(vec3 colour_in)
{
    if (scene_grade == 0.0)
        return colour_in;
    vec3 c = clamp(colour_in, 0.0, 1.0);
    vec3 lo = 0.5 * pow(c * 2.0, vec3(1.0 + CONTRAST));
    vec3 hi = 1.0 - 0.5 * pow((1.0 - c) * 2.0, vec3(1.0 + CONTRAST));
    return mix(lo, hi, step(0.5, c));
}
