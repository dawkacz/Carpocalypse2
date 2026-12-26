/* Grading, its part of the vertex shader (spliced in by gpu_effects.vert.glsl). scene_grade is in gpu_model_data.glsl.
 *
 * The game's white sun plus its material ambient saturate most faces to flat full brightness. Ambient keeps AMBIENT_SCALE of
 * itself and the sun gets SUN_SCALE, so faces turned away from the sun read darker, and sunlit ones may lift their texture
 * up to LIT_MAX. */
#define AMBIENT_SCALE 0.85
#define SUN_SCALE 1.35
#define LIT_MAX 1.2

/* The light on a vertex. ambient: everything but the sun; surface: the colour that it falls on. */
vec3 gradedLight(vec3 ambient, vec3 sun, vec3 surface)
{
    if (scene_grade == 0.0)
        return clamp((ambient + sun) * surface, 0.0, 1.0);
    return clamp((ambient * AMBIENT_SCALE + sun * SUN_SCALE) * surface, 0.0, LIT_MAX);
}
#define LIT_COLOUR(ambient, sun, surface) gradedLight(ambient, sun, surface)
