/* What the mods add to brender.vert.glsl (src/port/render/commonrend), which has this file in its place for them. Here is what
 * several of them share; each mod's own part is next to its code. */
layout(location = 8) out vec3 v_shadow;     /* clip position in the sun's near depth map */
layout(location = 9) out vec3 v_shadow_far; /* and in the far one */

##include "lights/lights.vert.glsl"
##include "grading/grading.vert.glsl"

/* Where the vertex goes: pos, as on the screen, or its place in the depth map that is being drawn. */
vec4 depthMapPosition(vec4 pos)
{
    v_shadow = (shadow_matrix * position).xyz;
    v_shadow_far = (shadow_matrix_far * position).xyz;
    if (shadow_mode == 2u) {
        // Shadow-map pass: the same geometry seen along the sun (orthographic, z already 0..1). Casters
        // nearer the sun than the box (tall buildings, a high deck over the camera) are flattened onto
        // its sun side instead of clipped away: they still block the sun for everything in the box.
        return vec4(v_shadow.xy, max(v_shadow.z, 0.0), 1.0);
    } else if (shadow_mode == 4u) {
        // Fire shadow face: perspective from the light (fire_shadow_math.h C2FireFaceMatrix), depth 0..1.
        return shadow_matrix * position;
    }
    return pos;
}
#define MOVED_POSITION(pos) depthMapPosition(pos)
