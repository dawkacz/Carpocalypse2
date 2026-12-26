/* Fire and car light tests (src/mods/lights), and how the lights attach to the game (src/overrides.h): which fires and
 * cars get a light, where it goes, what the switches do, and what Explode and MungeExplosions do with the mod in.
 * Runs without game data, a window or a renderer: the lights are checked as actors in the world. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "c2_fn.h"
#include "explosions.h"
#include "globvars.h"
#include "powerups.h"
#include "smash.h"
#include "spark.h"
#include "lights/lights.h"
#include "lights/fire_shadow_math.h"
#include "sun_shadows/shadow_math.h"

#include "test_harness.h"

#include <brender/brender.h>

#include <stdlib.h>
#include <string.h>

extern tExplosion_animation gPed_large_blood_cloud;
extern tExplosion_animation gPed_medium_blood_cloud;
extern tExplosion_animation gPed_explosion_small_blood_cloud;
extern tExplosion_animation gExplosion_pix_animation_groups;
extern tU32 gLast_tick_count;

/* Sets an environment variable; an empty value counts as not set. */
static void SetVariable(const char* pName, const char* pValue) {
#ifdef _WIN32
    _putenv_s(pName, pValue);
#else
    setenv(pName, pValue, 1);
#endif
}

/* The fire light pool goes to the fires nearest the camera, nearest first; burnt-out fires (strength 0)
 * get none, and fewer fires than lights fill only as many lights. */
static void test_select_fire_lights_nearest_first(void) {
    tFire_light_candidate fires[5];
    br_vector3 eye;
    int out[3];
    int picked;

    BrVector3Set(&eye, 0.f, 0.f, 0.f);
    BrVector3Set(&fires[0].pos, 9.f, 0.f, 0.f);
    fires[0].strength = 1.f;
    BrVector3Set(&fires[1].pos, 1.f, 0.f, 0.f);
    fires[1].strength = 0.f; /* nearest, but burnt out */
    BrVector3Set(&fires[2].pos, 0.f, 3.f, 0.f);
    fires[2].strength = 0.5f;
    BrVector3Set(&fires[3].pos, 0.f, 0.f, -2.f);
    fires[3].strength = 0.7f;
    BrVector3Set(&fires[4].pos, 5.f, 0.f, 0.f);
    fires[4].strength = 0.2f;

    picked = SelectFireLights(fires, 5, &eye, 3, out);
    ExpectInt("three lights used", picked, 3);
    ExpectInt("nearest live fire first", out[0], 3);
    ExpectInt("then the next", out[1], 2);
    ExpectInt("then the third", out[2], 4);

    picked = SelectFireLights(fires, 2, &eye, 3, out);
    ExpectInt("one live fire, one light", picked, 1);
    ExpectInt("it is the live one", out[0], 0);
}

/* Car lights sit on the car's lamp faces: lamp materials found by name, clustered at the very front and
 * rear (cars face -z); a car without lamps gets none. The headlight beam points forward, down. */
static void test_car_light_placement(void) {
    br_vector3 front, rear, pos;
    br_matrix34 m;

    ExpectInt("EALITR is a lamp", IsCarLightMaterialName("EALITR"), 1);
    ExpectInt("37backlit is a lamp", IsCarLightMaterialName("37backlit"), 1);
    ExpectInt("BGBRAKE is a lamp", IsCarLightMaterialName("BGBRAKE"), 1);
    ExpectInt("Jktailt is a lamp", IsCarLightMaterialName("Jktailt"), 1);
    ExpectInt("driver head is not", IsCarLightMaterialName("vladhead"), 0);
    ExpectInt("engine back is not", IsCarLightMaterialName("eengback"), 0);
    ExpectInt("no name", IsCarLightMaterialName(NULL), 0);

    {
        /* Car 4 long, mid z 0: two front lamps at z=-2, one rear at z=+2, a stray lamp face mid-car. */
        br_vector3 pts[4];

        BrVector3Set(&pts[0], -0.5f, 0.5f, -2.f);
        BrVector3Set(&pts[1], 0.5f, 0.5f, -1.9f);
        BrVector3Set(&pts[2], 0.f, 0.8f, 2.f);
        BrVector3Set(&pts[3], 0.f, 1.f, -0.3f);
        ExpectInt("front and rear lamps", CarLightSpotsFromPoints(pts, 4, 0.f, 4.f, &front, &rear), 3);
        ExpectNear("front lamps centred", front.v[0], 0.0, 1e-5);
        ExpectNear("front lamp height", front.v[1], 0.5, 1e-5);
        ExpectNear("stray lamp ignored", front.v[2], -1.95, 1e-5);
        ExpectNear("rear lamp z", rear.v[2], 2.0, 1e-5);
        ExpectInt("rear lamp only", CarLightSpotsFromPoints(&pts[2], 1, 0.f, 4.f, &front, &rear), 2);
        ExpectInt("no lamps at all", CarLightSpotsFromPoints(pts, 0, 0.f, 4.f, &front, &rear), 0);
    }

    BrVector3Set(&pos, 1.f, 0.5f, -2.f);
    CarHeadlightFrame(&pos, &m);
    ExpectNear("headlight at the lamp", m.m[3][2], -2.0, 1e-6);
    /* The spot shines down -z of the light: forward (-z) and a little down (-y). */
    ExpectInt("beam points forward", -m.m[2][2] < -0.98f, 1);
    ExpectInt("beam points down", -m.m[2][1] < -0.1f && -m.m[2][1] > -0.2f, 1);
}

/* Pedestrian blood clouds go through Explode like fire, but only real explosions light the scene. */
static void test_blood_explosions_cast_no_light(void) {
    ExpectInt("large blood", IsBloodExplosion(&gPed_large_blood_cloud), 1);
    ExpectInt("medium blood", IsBloodExplosion(&gPed_medium_blood_cloud), 1);
    ExpectInt("small blood", IsBloodExplosion(&gPed_explosion_small_blood_cloud), 1);
    ExpectInt("car explosion lights", IsBloodExplosion(&gExplosion_pix_animation_groups), 0);
}

/* The slot's light kind: blood clouds none, the powerup pickup burst cold, anything else fire. */
static void test_explosion_light_kind(void) {
    ExpectInt("blood casts none", ExplosionLightKind(&gPed_medium_blood_cloud), C2_EXPLOSION_LIGHT_NONE);
    ExpectInt("pickup burst is cold", ExplosionLightKind(
        &gPowerup_pickup_smashable.mode_data.shrapnel.connotations.special_effects.explosion_animation), C2_EXPLOSION_LIGHT_COLD);
    ExpectInt("car explosion is fire", ExplosionLightKind(&gExplosion_pix_animation_groups), C2_EXPLOSION_LIGHT_FIRE);
}

/* The switches as the GPU renderer reads them when it opens. Invariant: both lights are on unless their own variable
 * says 0, and C2_CLASSIC=1 turns off what has no variable of its own set. */
static void test_switches(void) {
    static const struct {
        const char *what, *classic, *fire, *car;
        int fire_on, car_on;
    } cases[] = {
        { "nothing set", "", "", "", 1, 1 },
        { "no fire lights", "", "0", "", 0, 1 },
        { "no car lights", "", "1", "0", 1, 0 },
        { "classic", "1", "", "", 0, 0 },
        { "classic, with car lights", "1", "", "1", 0, 1 },
        { "not classic", "0", "", "", 1, 1 },
    };
    size_t i;

    for (i = 0; i < CARPOCALYPSE2_ASIZE(cases); i++) {
        SetVariable("C2_CLASSIC", cases[i].classic);
        SetVariable("C2_FIRE_LIGHT", cases[i].fire);
        SetVariable("C2_CAR_LIGHTS", cases[i].car);
        gFire_lights_on = gCar_lights_on = -1;
        Lights_RendererOpens();
        ExpectInt(cases[i].what, gFire_lights_on, cases[i].fire_on);
        ExpectInt(cases[i].what, gCar_lights_on, cases[i].car_on);
    }
    gFire_lights_on = gCar_lights_on = 0;
}

/* Explode gives every sprite its light, over whatever an earlier explosion left in the slot. */
static void test_explode_marks_sprites(void) {
    tExplosion_animation_group group;
    tExplosion_animation_frame frame;
    br_actor actor;
    br_bounds3 bounds;

    memset(&group, 0, sizeof(group));
    memset(&frame, 0, sizeof(frame));
    memset(&actor, 0, sizeof(actor));
    memset(&bounds, 0, sizeof(bounds));
    group.min_count = group.max_count = 1;
    group.count_frames = 1;
    group.frames = &frame;

    ResetExplosions();
    gExplosions[0].field_0xb = gExplosions[1].field_0xb = 0x5a;
    gPed_medium_blood_cloud.count_groups = 1;
    gPed_medium_blood_cloud.groups = &group;
    gExplosion_pix_animation_groups = gPed_medium_blood_cloud;
    gExplosions[0].start = 0;
    Explode(&gPed_medium_blood_cloud, &actor, &bounds, NULL);
    gExplosions[0].start = 1; /* taken, also when the clock still reads 0 */
    Explode(&gExplosion_pix_animation_groups, &actor, &bounds, NULL);
    ExpectInt("blood cloud", gExplosions[0].field_0xb, C2_EXPLOSION_LIGHT_NONE);
    ExpectInt("car explosion", gExplosions[1].field_0xb, C2_EXPLOSION_LIGHT_FIRE);

    memset(&gPed_medium_blood_cloud, 0, sizeof(gPed_medium_blood_cloud));
    memset(&gExplosion_pix_animation_groups, 0, sizeof(gExplosion_pix_animation_groups));
    ResetExplosions();
}

/* Number of lights in the world; the last one goes to pLight. */
static int CountLights(br_actor** pLight) {
    br_actor* a;
    int count = 0;

    for (a = gNon_track_actor->children; a != NULL; a = a->next) {
        if (a->type == BR_ACTOR_LIGHT) {
            *pLight = a;
            count++;
        }
    }
    return count;
}

/* The game's MungeExplosions brings the lights along each frame: a burning car gets a warm point light at its flames,
 * which is gone once the fire is out or the lights are off. The original function alone never makes one. */
static void test_lights_follow_the_fires(void) {
    br_actor* flame = BrActorAllocate(BR_ACTOR_NONE, NULL);
    br_actor* light = NULL;

    gNon_track_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    ResetExplosions();
    memset(gSmoke_column, 0, sizeof(gSmoke_column));
    gSmoke_column[3].flame_actor = flame;
    BrMatrix34Translate(&flame->t.t.mat, 4.f, 5.f, 6.f);
    BrActorAdd(gNon_track_actor, flame);

    gFire_lights_on = 0;
    MungeExplosions();
    ExpectInt("lights off", CountLights(&light), 0);

    gFire_lights_on = 1;
    MungeExplosions__original();
    ExpectInt("the original has no lights", CountLights(&light), 0);
    MungeExplosions();
    if (ExpectInt("one fire, one light", CountLights(&light), 1)) {
        const br_light* data = light->type_data;

        ExpectInt("point light", data->type, BR_LIGHT_POINT);
        ExpectTrue("warm", BR_RED(data->colour) > BR_GRN(data->colour) && BR_GRN(data->colour) > BR_BLU(data->colour));
        ExpectNear("at the flames: x", light->t.t.mat.m[3][0], 4.f, 1e-6);
        ExpectNear("at the flames: y", light->t.t.mat.m[3][1], 5.f, 1e-6);
        ExpectNear("at the flames: z", light->t.t.mat.m[3][2], 6.f, 1e-6);
    }

    BrActorRemove(flame);
    MungeExplosions();
    ExpectInt("fire out, light gone", CountLights(&light), 0);

    BrActorAdd(gNon_track_actor, flame);
    MungeExplosions();
    ExpectInt("burning again", CountLights(&light), 1);
    gFire_lights_on = 0;
    MungeExplosions();
    ExpectInt("switched off", CountLights(&light), 0);
    gSmoke_column[3].flame_actor = NULL;
}

/* The wrapped MungeExplosions still does the original's work: an explosion past its last frame is marked finished, which
 * frees its slot. A finished one gives no light. */
static void test_the_original_still_runs(void) {
    br_actor* light = NULL;

    gNon_track_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    ResetExplosions();
    memset(gSmoke_column, 0, sizeof(gSmoke_column));
    gLast_tick_count = 1000; /* the clock, in ms */
    gExplosions[7].start = 100;
    gExplosions[7].period = 40;
    gExplosions[7].count_frames = 3;
    gExplosions[7].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    gFire_lights_on = 1;
    MungeExplosions();
    ExpectInt("finished", gExplosions[7].finished, 1);
    ExpectInt("no light", CountLights(&light), 0);
    gFire_lights_on = 0;
    ResetExplosions();
}

/* Fire shadow faces: each maps a point along its own axis to the face centre with w = the distance
 * along it, right/up offsets to +x/+y over w, and depth 0 at the near plane and 1 at the far one,
 * as fireVisibility in lights.frag.glsl reproduces. */
static void test_fire_face_matrix(void) {
    const float light[3] = { 1.f, -2.f, 3.f };
    const float near_z = C2_FIRE_SHADOW_NEAR, far_z = 5.f;
    float m[16];
    int k;

    ExpectInt("bad face rejected", C2FireFaceMatrix(6, light, near_z, far_z, m), 0);
    ExpectInt("far must pass near", C2FireFaceMatrix(0, light, near_z, near_z, m), 0);
    for (k = 0; k < 6; k++) {
        const float(*b)[3] = C2_FIRE_FACES[k];
        float p[3], clip[3], w;
        int c;

        ExpectInt("face builds", C2FireFaceMatrix(k, light, near_z, far_z, m), 1);
        /* 2 along the face axis, 0.5 to its right. */
        for (c = 0; c < 3; c++)
            p[c] = light[c] + 2.f * b[2][c] + 0.5f * b[0][c];
        C2ShadowApply(m, p, clip);
        w = m[3] * p[0] + m[7] * p[1] + m[11] * p[2] + m[15];
        ExpectNear("w is the distance along the face", w, 2.f, 1e-5f);
        ExpectNear("right offset over w", clip[0] / w, 0.25f, 1e-5f);
        ExpectNear("no up offset", clip[1] / w, 0.f, 1e-5f);
        ExpectNear("depth matches the shader", clip[2] / w, far_z / (far_z - near_z) * (1.f - near_z / 2.f), 1e-5f);
        for (c = 0; c < 3; c++)
            p[c] = light[c] + near_z * b[2][c] + 0.1f * b[1][c];
        C2ShadowApply(m, p, clip);
        ExpectNear("depth 0 at the near plane", clip[2], 0.f, 1e-5f);
        ExpectNear("up offset is +y", clip[1], 0.1f, 1e-5f);
    }
}

/* Fire caster culling: a sphere counts for a face only inside the light's reach and the face's
 * 90-degree view (with its radius as slack); unknown bounds always count. */
static void test_fire_caster_in_face(void) {
    const float light[3] = { 0.f, 0.f, 0.f };
    const float ahead_x[3] = { 3.f, 0.5f, 0.f };
    const float behind_x[3] = { -3.f, 0.f, 0.f };
    const float side[3] = { 1.f, 3.f, 0.f };
    const float far_away[3] = { 20.f, 0.f, 0.f };

    ExpectInt("in front of +x face", C2FireCasterInFace(0, light, 5.f, ahead_x, 0.2f), 1);
    ExpectInt("behind +x face", C2FireCasterInFace(0, light, 5.f, behind_x, 0.2f), 0);
    ExpectInt("behind but shown in -x face", C2FireCasterInFace(1, light, 5.f, behind_x, 0.2f), 1);
    ExpectInt("outside the +x side plane", C2FireCasterInFace(0, light, 5.f, side, 0.2f), 0);
    ExpectInt("a big sphere reaches over the side plane", C2FireCasterInFace(0, light, 5.f, side, 2.f), 1);
    ExpectInt("beyond the reach", C2FireCasterInFace(0, light, 5.f, far_away, 1.f), 0);
    ExpectInt("unknown bounds drawn", C2FireCasterInFace(0, light, 5.f, far_away, -1.f), 1);
}

static const tC2_test g_tests[] = {
    C2_TEST(select_fire_lights_nearest_first),
    C2_TEST(car_light_placement),
    C2_TEST(blood_explosions_cast_no_light),
    C2_TEST(explosion_light_kind),
    C2_TEST(switches),
    C2_TEST(explode_marks_sprites),
    C2_TEST(lights_follow_the_fires),
    C2_TEST(the_original_still_runs),
    C2_TEST(fire_face_matrix),
    C2_TEST(fire_caster_in_face),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("lights", g_tests, argc, argv, NULL);
}
