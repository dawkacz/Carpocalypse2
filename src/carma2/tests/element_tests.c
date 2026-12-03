#include "car.h"
#include "controls.h"
#include "crush.h"
#include "graphics.h"
#include "oil.h"
#include "opponent.h"
#include "smashing.h"
#include "sound.h"
#include "piping.h"
#include "globvars.h"
#include "globvrme.h"
#include "loading.h"
#include "pedestrn.h"
#include "joystick.h"
#include "win95net.h"
#include "network.h"
#include "globvrpb.h"
#include "carpocalypse2_macros.h"
#include "powerup.h"
#include "world.h"

#include <s3/s3.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern tS3_state gS3_state;
extern tS3_descriptor* C2_HOOK_FASTCALL S3GetDescriptorByID(int pSample_id);
extern int C2_HOOK_FASTCALL S3CheckWavHeader(tS3_wav_file* pWav_buffer, tS3_wav_chunk_info_header** pWav_format_info_header, void** pSamples, int* pSample_size);
extern const br_scalar gFloat_0058a46c;

extern void C2_HOOK_FASTCALL MakeAISimpleEditSectionHere(br_model* pModel, int pVert_index, int pFace_index, tDrone_path_node* pNode, br_vector3* pPos, br_material* pMaterial1, br_material* pMaterial2);
extern int C2_HOOK_FASTCALL FUN_0045a7f0(char* pFilename, void** pContext);
extern double C2_HOOK_CDECL OpponentFloatDifference(const float* pA, const float* pB);
extern double C2_HOOK_CDECL OpponentSqrt(double pA);
extern int gNumber_of_powerups;
extern int gAmbient_sound;
extern float gOppo_pursuit_cheat_distance;
extern float gOppo_pursuit_sight_distance;
extern float gOppo_pursuit_trail_distance;
extern float gOppo_pursuit_velocity_scale;
extern br_scalar gFloat_005896d4;
extern const br_scalar gFloat_00589800;

static int g_failed;

static void expect_int(const char* name, int got, int want) {
    if (got != want) {
        printf("FAIL %s: got %d, want %d\n", name, got, want);
        g_failed = 1;
    }
}

static void expect_near(const char* name, float got, float want) {
    float d;

    d = got - want;
    if (d < 0.f) {
        d = -d;
    }
    if (d > 0.0001f) {
        printf("FAIL %s: got %f, want %f\n", name, got, want);
        g_failed = 1;
    }
}

static br_actor* ActorNamed(const char* identifier) {
    br_actor* actor;

    actor = calloc(1, sizeof(*actor));
    actor->identifier = (char*)identifier;
    return actor;
}

static void test_collectible_index(void) {
    char pickup[16];
    char model[16];
    br_actor* placed;
    br_actor* child;
    br_actor* ordinary;

    gNumber_of_powerups = 90;
    pickup[0] = '&';
    pickup[1] = (char)0xa3;
    memcpy(pickup + 2, "680005.ACT", 11);
    placed = ActorNamed(pickup);
    expect_int("pickup 68", ActorCollectibleIndex(placed), 68);

    child = ActorNamed(NULL);
    child->parent = placed;
    expect_int("pickup on parent", ActorCollectibleIndex(child), 68);

    pickup[2] = '9';
    pickup[3] = '9';
    expect_int("index past the table", ActorCollectibleIndex(placed), -1);

    memcpy(model, "&68POWERUP1.ACT", 16);
    ordinary = ActorNamed(model);
    expect_int("model file is not a placed pickup", ActorCollectibleIndex(ordinary), -1);
    expect_int("null actor", ActorCollectibleIndex(NULL), -1);

    free(child);
    free(placed);
    free(ordinary);
}

static void test_skid(void) {
    tCar_spec* car;
    tPhysics_object* collision;
    tFace_ref* face;
    br_material material;
    br_pixelmap map;
    tFace_ref* faces[1];
    float scale;
    float want_x;
    float want_z;

    car = calloc(1, sizeof(*car));
    collision = calloc(1, sizeof(*collision));
    face = calloc(1, sizeof(*face));
    car->collision_info = collision;
    BrMatrix34Identity(&collision->transform_matrix);
    car->wpos[0].v[0] = 1.f;
    car->wpos[0].v[1] = 4.f;
    car->wpos[0].v[2] = 2.f;
    car->oldd[0] = 1.f;
    face->normal.v[1] = 1.f;
    faces[0] = NULL;
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("null face records nothing", car->new_skidding, 0);

    memset(&material, 0, sizeof(material));
    memset(&map, 0, sizeof(map));
    map.type = 0x12;
    material.colour_map = &map;
    face->material = &material;
    faces[0] = face;
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("alpha map is not a skid", car->new_skidding, 0);

    material.colour_map = NULL;
    material.identifier = "XXXXX|XXXXX";
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("smashable material is not a skid", car->new_skidding, 0);

    material.identifier = "ROAD";
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("grounded wheel sets skid bit 0", car->new_skidding, 1);
    scale = gFloat_005896d4;
    want_x = (1.f - gFloat_00589800) * scale;
    want_z = 2.f * scale;
    expect_near("skid x", car->special_start[0].v[0], want_x);
    expect_near("skid dropped onto the face", car->special_start[0].v[1], 0.f);
    expect_near("skid z", car->special_start[0].v[2], want_z);

    car->wpos[0].v[0] = 50.f;
    ConditionallyNoteSkid(car, faces, 0);
    expect_near("second note keeps the first point", car->special_start[0].v[0], want_x);

    free(face);
    free(collision);
    free(car);
}

static void test_pursue_start(void) {
    tOpponent_spec* opponent;
    tCar_spec* car;

    opponent = calloc(1, sizeof(*opponent));
    car = calloc(1, sizeof(*car));
    memcpy(car->driver_name, "Test", 5);
    opponent->car_spec = car;
    ProcessPursueAndTwat(opponent, ePOC_start);
    expect_int("chase starts undecided", opponent->pursue_car_data.state, ePCS_what_now);
    expect_int("direct line has one section", opponent->pursue_car_data.direct_line_nodes[0].number_of_sections, 1);
    expect_int("direct line section id", opponent->pursue_car_data.direct_line_nodes[0].sections[0], 10000);
    expect_near("direct line width", opponent->pursue_car_data.direct_line_section.width, 0.5f);
    free(car);
    free(opponent);
}

/* ---- Pursuit visibility / fallback decisions (ProcessPursueAndTwat, asm 0x004ab1e0) ----
 * The pursue objective used to skip the sight bookkeeping and the trail fallback entirely; these tests pin the
 * decisions the original makes. Times are in ms; 3000 is the sight memory, 900 the ray recheck interval. */

/* Invariant: a cheating opponent is classified by cheat range alone (in view or not); a normal opponent is
 * "seen" when in view, otherwise gets a ray check only once the recheck time has passed and the pursuee is
 * within sight range, otherwise nothing changes. */
static void test_pursue_visibility_classification(void) {
    float cheat = gOppo_pursuit_cheat_distance;
    float sight = gOppo_pursuit_sight_distance;

    expect_int("cheater in range casts a ray", ClassifyPursueeVisibility(1, 0, cheat - 1.f, 5000, 0), ePVC_cheat_ray);
    expect_int("cheater in range ignores in-view", ClassifyPursueeVisibility(1, 1, cheat - 1.f, 5000, 0), ePVC_cheat_ray);
    expect_int("cheater out of range has lost", ClassifyPursueeVisibility(1, 1, cheat + 1.f, 5000, 0), ePVC_lost);
    expect_int("in view is seen at any distance", ClassifyPursueeVisibility(0, 1, sight + 100.f, 5000, 9000), ePVC_seen);
    expect_int("due recheck in sight range casts a ray", ClassifyPursueeVisibility(0, 0, sight - 1.f, 5000, 4999), ePVC_sight_ray);
    expect_int("recheck not yet due", ClassifyPursueeVisibility(0, 0, sight - 1.f, 5000, 5000), ePVC_unchanged);
    expect_int("due recheck but beyond sight range", ClassifyPursueeVisibility(0, 0, sight + 1.f, 5000, 0), ePVC_unchanged);
}

/* Invariant: only a clear ray (or an in-view sighting) refreshes the last-seen time; a blocked ray from the
 * normal sight check leaves the old sighting and recheck time alone, while a blocked cheat ray clears the sighting. */
static void test_pursue_visibility_apply(void) {
    tPursue_car_data data;

    memset(&data, 0, sizeof(data));
    data.time_pursuee_last_visible = 1234;
    data.time_of_next_visibility_check = 77;
    ApplyPursueeVisibility(&data, ePVC_unchanged, 1, 5000);
    expect_int("unchanged keeps sighting", (int)data.time_pursuee_last_visible, 1234);
    expect_int("unchanged keeps recheck time", (int)data.time_of_next_visibility_check, 77);

    ApplyPursueeVisibility(&data, ePVC_lost, 1, 5000);
    expect_int("lost clears sighting", (int)data.time_pursuee_last_visible, 0);

    ApplyPursueeVisibility(&data, ePVC_cheat_ray, 1, 5000);
    expect_int("clear cheat ray refreshes sighting", (int)data.time_pursuee_last_visible, 5000);
    ApplyPursueeVisibility(&data, ePVC_cheat_ray, 0, 6000);
    expect_int("blocked cheat ray clears sighting", (int)data.time_pursuee_last_visible, 0);

    ApplyPursueeVisibility(&data, ePVC_seen, 0, 7000);
    expect_int("in view refreshes sighting", (int)data.time_pursuee_last_visible, 7000);
    expect_int("in view schedules the next ray", (int)data.time_of_next_visibility_check, 7900);

    ApplyPursueeVisibility(&data, ePVC_sight_ray, 0, 8000);
    expect_int("blocked sight ray keeps sighting", (int)data.time_pursuee_last_visible, 7000);
    expect_int("blocked sight ray keeps recheck time", (int)data.time_of_next_visibility_check, 7900);
    ApplyPursueeVisibility(&data, ePVC_sight_ray, 1, 8000);
    expect_int("clear sight ray refreshes sighting", (int)data.time_pursuee_last_visible, 8000);
    expect_int("clear sight ray schedules the next ray", (int)data.time_of_next_visibility_check, 8900);
}

/* Invariant: within 3000 ms of the last sighting the pursuer chases by line of sight (starting it if needed);
 * after that it follows the pursuee's trail, gives up if the trail has fewer than 2 nodes, and never restarts a
 * state it is already in. */
static void test_pursue_sight_action(void) {
    expect_int("seen recently, trail state: switch to sight", ChoosePursueSightAction(5000, 4000, ePCS_following_trail, 10), ePSA_start_line_of_sight);
    expect_int("seen recently, undecided: start sight", ChoosePursueSightAction(5000, 4000, ePCS_what_now, 0), ePSA_start_line_of_sight);
    expect_int("seen recently, already sight", ChoosePursueSightAction(5000, 4000, ePCS_following_line_of_sight, 10), ePSA_keep_state);
    expect_int("sight memory edge (3000 ms) has expired", ChoosePursueSightAction(7000, 4000, ePCS_following_line_of_sight, 10), ePSA_start_trail);
    expect_int("just inside sight memory", ChoosePursueSightAction(6999, 4000, ePCS_following_trail, 10), ePSA_start_line_of_sight);
    expect_int("lost, long trail: follow trail", ChoosePursueSightAction(9000, 4000, ePCS_following_line_of_sight, 2), ePSA_start_trail);
    expect_int("lost, already on trail", ChoosePursueSightAction(9000, 4000, ePCS_following_trail, 2), ePSA_keep_state);
    expect_int("lost, one-node trail: give up", ChoosePursueSightAction(9000, 4000, ePCS_following_line_of_sight, 1), ePSA_give_up);
    expect_int("lost, empty trail on trail state: give up", ChoosePursueSightAction(9000, 4000, ePCS_following_trail, 0), ePSA_give_up);
    expect_int("never seen: lost from time zero", ChoosePursueSightAction(3000, 0, ePCS_what_now, 5), ePSA_start_trail);
}

/* Invariant: the trail is only re-planned when it shifted; trail sections count down from the head, so a section
 * above the base (15000) is shifted by one and anything at or below it has to be found again. A section is usable
 * when found (not -1) and no further than the trail distance. */
static void test_pursue_trail_step(void) {
    expect_int("no shift: carry on", ChoosePursueTrailStep(0, 15010), ePTS_follow_as_is);
    expect_int("no shift, base section: carry on", ChoosePursueTrailStep(0, 15000), ePTS_follow_as_is);
    expect_int("shift above base: decrement", ChoosePursueTrailStep(1, 15001), ePTS_shift_section);
    expect_int("shift at base: look up again", ChoosePursueTrailStep(1, 15000), ePTS_refind_section);
    expect_int("shift below base: look up again", ChoosePursueTrailStep(3, 14999), ePTS_refind_section);

    expect_int("no section is unusable", PursueTrailSectionUsable(-1, 0.f), 0);
    expect_int("near section is usable", PursueTrailSectionUsable(15003, gOppo_pursuit_trail_distance - 1.f), 1);
    expect_int("section at the limit is usable", PursueTrailSectionUsable(15003, gOppo_pursuit_trail_distance), 1);
    expect_int("far section is unusable", PursueTrailSectionUsable(15003, gOppo_pursuit_trail_distance + 1.f), 0);
}

/* Invariant (end to end): a pursuer that has the pursuee in view while still undecided / on the trail is moved
 * onto line of sight by ProcessPursueAndTwat and records the sighting, instead of staying put. */
static void test_pursue_run_switches_to_line_of_sight(void) {
    static tOpponent_spec opponent;
    static tCar_spec car;
    static tCar_spec pursuee;
    static br_actor car_actor;
    static br_actor pursuee_actor;
    static tPhysics_object car_phys;
    static tPhysics_object pursuee_phys;
    tU32 saved_time;

    memset(&opponent, 0, sizeof(opponent));
    memset(&car, 0, sizeof(car));
    memset(&pursuee, 0, sizeof(pursuee));
    memset(&car_actor, 0, sizeof(car_actor));
    memset(&pursuee_actor, 0, sizeof(pursuee_actor));
    memset(&car_phys, 0, sizeof(car_phys));
    memset(&pursuee_phys, 0, sizeof(pursuee_phys));
    BrMatrix34Identity(&car_actor.t.t.mat);
    BrMatrix34Identity(&pursuee_actor.t.t.mat);
    car.car_master_actor = &car_actor;
    pursuee.car_master_actor = &pursuee_actor;
    car.collision_info = &car_phys;
    pursuee.collision_info = &pursuee_phys;
    opponent.car_spec = &car;
    opponent.field_0xb4 = 3;
    /* physics_me skips the respawn probe in ProcessFollowPath(ePOC_start), which needs a loaded track */
    opponent.physics_me = 1;
    opponent.player_in_view_now = 1;
    opponent.player_to_oppo_d = 10.f;

    saved_time = gTime_stamp_for_this_munging;
    gTime_stamp_for_this_munging = 100000;
    ProcessPursueAndTwat(&opponent, ePOC_start);
    opponent.pursue_car_data.pursuee = &pursuee;
    opponent.pursue_car_data.state = ePCS_following_trail;
    ProcessPursueAndTwat(&opponent, ePOC_run);
    expect_int("in-view pursuee puts the chase on line of sight", opponent.pursue_car_data.state, ePCS_following_line_of_sight);
    expect_int("sighting recorded", (int)opponent.pursue_car_data.time_pursuee_last_visible, 100000);
    expect_int("next ray scheduled", (int)opponent.pursue_car_data.time_of_next_visibility_check, 100900);
    gTime_stamp_for_this_munging = saved_time;
}

/* ---- Opponent respawn (RematerialiseOpponent, asm 0x004b3e90) ---- */

/* Invariant: the respawn heading, applied with BrMatrix34RotateY, points the car's z row back along the
 * direction it faced (quantised to the 16-bit angle, so within ~4e-4). */
static void test_respawn_heading(void) {
    static const float yaw[] = { 0.f, 0.7f, 1.5f, 2.6f, -0.4f, -2.2f };
    size_t i;

    for (i = 0; i < sizeof(yaw) / sizeof(yaw[0]); i++) {
        br_matrix34 facing;
        br_matrix34 rebuilt;
        br_angle heading;
        char name[48];
        double d;

        BrMatrix34Identity(&facing);
        facing.m[2][0] = (float)cos(yaw[i]);
        facing.m[2][2] = (float)sin(yaw[i]);
        heading = GetOpponentRespawnHeading(&facing);
        BrMatrix34RotateY(&rebuilt, heading);
        d = fabs((double)rebuilt.m[2][0] - facing.m[2][0]) + fabs((double)rebuilt.m[2][2] - facing.m[2][2]);
        sprintf(name, "respawn heading %d reproduces facing", (int)i);
        if (d > 0.002) {
            printf("FAIL %s: error %f\n", name, d);
            g_failed = 1;
        }
    }
}

/* Invariant: attempts 0-3 do not move the car; 4+ alternate behind/beside the car with growing steps and
 * alternating sign (odd attempts mirror even ones); 21 and 22 lift the car by 2 and 4; 23+ means give up. */
static void test_respawn_nudge_sequence(void) {
    br_vector3 facing;
    br_vector3 delta;
    br_vector3 degenerate;
    int a;
    float back = gOppo_pursuit_velocity_scale;

    BrVector3Set(&facing, 0.f, 0.f, 1.f);
    for (a = 0; a < 4; a++) {
        char name[40];

        sprintf(name, "attempt %d does not move", a);
        expect_int(name, GetOpponentRespawnNudge(a, &facing, &delta), 1);
        expect_near(name, delta.v[0], 0.f);
        expect_near(name, delta.v[1], 0.f);
        expect_near(name, delta.v[2], 0.f);
    }
    GetOpponentRespawnNudge(4, &facing, &delta);
    expect_near("attempt 4 backs up x", delta.v[0], 0.f);
    expect_near("attempt 4 backs up z", delta.v[2], -back);
    GetOpponentRespawnNudge(5, &facing, &delta);
    expect_near("attempt 5 moves forward", delta.v[2], back);
    GetOpponentRespawnNudge(8, &facing, &delta);
    expect_near("attempt 8 backs up twice as far", delta.v[2], -2.f * back);
    GetOpponentRespawnNudge(6, &facing, &delta);
    expect_near("attempt 6 sidesteps (-x for +z facing)", delta.v[0], -0.1f);
    expect_near("attempt 6 stays level", delta.v[1], 0.f);
    expect_near("attempt 6 does not go forward", delta.v[2], 0.f);
    GetOpponentRespawnNudge(7, &facing, &delta);
    expect_near("attempt 7 sidesteps the other way", delta.v[0], 0.1f);
    GetOpponentRespawnNudge(20, &facing, &delta);
    expect_near("attempt 20 backs up five steps", delta.v[2], -5.f * back);

    expect_int("attempt 21 lifts", GetOpponentRespawnNudge(21, &facing, &delta), 1);
    expect_near("attempt 21 lift", delta.v[1], 2.f);
    expect_near("attempt 21 no sideways move", delta.v[0], 0.f);
    expect_int("attempt 22 lifts", GetOpponentRespawnNudge(22, &facing, &delta), 1);
    expect_near("attempt 22 lift", delta.v[1], 4.f);
    expect_int("attempt 23 gives up", GetOpponentRespawnNudge(23, &facing, &delta), 0);
    expect_int("attempt 99 gives up", GetOpponentRespawnNudge(99, &facing, &delta), 0);

    BrVector3Set(&degenerate, 0.f, 0.f, 0.f);
    GetOpponentRespawnNudge(4, &degenerate, &delta);
    expect_near("zero facing falls back to +x", delta.v[0], back);
    expect_near("zero facing fallback is level", delta.v[2], 0.f);
}

/* Invariant: MassageOpponentPosition shifts the actor by the nudge along its own z row and reports 0 (leaving
 * the actor untouched) once the alternatives are exhausted. */
static void test_respawn_massage_position(void) {
    static br_actor actor;

    memset(&actor, 0, sizeof(actor));
    BrMatrix34Identity(&actor.t.t.mat);
    BrVector3Set(&actor.t.t.translate.t, 10.f, 20.f, 30.f);
    expect_int("attempt 0 keeps position", MassageOpponentPosition(&actor, 0), 1);
    expect_near("attempt 0 x", actor.t.t.translate.t.v[0], 10.f);
    expect_near("attempt 0 z", actor.t.t.translate.t.v[2], 30.f);
    expect_int("attempt 4 moves", MassageOpponentPosition(&actor, 4), 1);
    expect_near("attempt 4 backs up along z", actor.t.t.translate.t.v[2], 30.f - gOppo_pursuit_velocity_scale);
    expect_near("attempt 4 keeps y", actor.t.t.translate.t.v[1], 20.f);
    expect_int("attempt 21 lifts", MassageOpponentPosition(&actor, 21), 1);
    expect_near("attempt 21 raised y", actor.t.t.translate.t.v[1], 22.f);
    expect_int("attempt 23 is exhausted", MassageOpponentPosition(&actor, 23), 0);
    expect_near("exhausted attempt leaves y alone", actor.t.t.translate.t.v[1], 22.f);
}

/* ---- Powerup pickup icon (GotPowerupX, asm 0x004c6dc0) ---- */

/* Invariant: the pickup icon is reset to a fully opaque blended template (blend flag set, opacity 100 in the
 * material's token list, the live material's opacity at 255) and made visible-ready (render style NONE) before it
 * is handed to the head-up renderer, and an icon whose material was left half faded is restored. */
static void test_powerup_icon_material_reset(void) {
    static tPowerup powerup;
    static br_actor icon;
    static br_material material;
    static br_token_value live_prims[3];

    memset(&powerup, 0, sizeof(powerup));
    memset(&icon, 0, sizeof(icon));
    memset(&material, 0, sizeof(material));
    memset(live_prims, 0, sizeof(live_prims));
    live_prims[0].t = BRT_BLEND_B;
    live_prims[0].v.b = 0;
    live_prims[1].t = BRT_OPACITY_X;
    live_prims[1].v.x = BR_FIXED_INT(7);
    live_prims[2].t = BR_NULL_TOKEN;
    material.extra_prim = live_prims;
    icon.material = &material;
    icon.render_style = BR_RSTYLE_DEFAULT;
    powerup.icon_actor = &icon;
    powerup.material_prims[0].t = BRT_BLEND_B;
    powerup.material_prims[0].v.b = 0;
    powerup.material_prims[1].t = BRT_OPACITY_X;
    powerup.material_prims[1].v.x = BR_FIXED_INT(3);
    powerup.material_prims[2].t = BRT_OPACITY_X;

    ResetPowerupIconMaterial(&powerup);
    expect_int("template blend token", (int)powerup.material_prims[0].t, (int)BRT_BLEND_B);
    expect_int("template blend on", (int)powerup.material_prims[0].v.b, 1);
    expect_int("template opacity token", (int)powerup.material_prims[1].t, (int)BRT_OPACITY_X);
    expect_int("template opacity 100", (int)powerup.material_prims[1].v.x, (int)BR_FIXED_INT(100));
    expect_int("template is terminated", (int)powerup.material_prims[2].t, (int)BR_NULL_TOKEN);
    expect_int("live opacity fully restored", (int)live_prims[1].v.x, (int)BR_FIXED_INT(255));
    expect_int("icon is not drawn by the 3D pass", (int)icon.render_style, (int)BR_RSTYLE_NONE);
}

static void test_env_sound_off(void) {
    gAmbient_sound = 0;
    DoEnvSound(NULL, NULL, kSoundFx_Saturated, NULL, 0.f, NULL);
    gAmbient_sound = 1;
    DoEnvSound(NULL, NULL, kSoundFx_None, NULL, 0.f, NULL);
    gAmbient_sound = 0;
}

/* ---- Action-replay pipe chunk layout (x64 port) ----
 * Writers lay a chunk out as a uintptr_t owner followed by its data; readers cast the chunk to a tPipe_chunk_*
 * struct. These tests drive the real writers into a scratch session and read the result back through the
 * reader structs, with pointer values that do not fit in 32 bits on x64. */

extern int gPed_676914;
extern tU8* gMr_chunky;
extern tU32 gLocal_buffer_size;
extern const tReplay_callback gReplay_callbacks[70];
extern void C2_HOOK_FASTCALL FUN_004c75b0(uintptr_t pArg1, br_actor* pActor);
extern void C2_HOOK_FASTCALL FUN_004c7500(uintptr_t pOwner, void* pData, br_material* pArg3);
extern void C2_HOOK_FASTCALL AddBurningPedToSession(int pIndex, tPedestrian* pPed, br_vector3* pPositions);
extern int C2_HOOK_FASTCALL CalcShrapnelLength(tPipe_chunk* pChunk);

static tU8 g_pipe_space[0x4000];

/* A pointer value that loses its top half if anything on the way keeps it in 32 bits. */
static void* FakePointer(uintptr_t pTag) {
#if UINTPTR_MAX > 0xffffffffu
    return (void*)(uintptr_t)(0x0000123400000000ull | pTag);
#else
    return (void*)(uintptr_t)(0x10000000u | pTag);
#endif
}

/* Empties the scratch session; returns where the next subchunk (owner first) will be written. */
static tU8* BeginPipeSession(int pType) {
    memset(g_pipe_space, 0xcd, sizeof(g_pipe_space));
    gPipe_buffer_start = g_pipe_space;
    gPipe_callbacks = gReplay_callbacks;
    gPed_676914 = 0;
    gProgram_state.racing = 1;
    gLocal_buffer = g_pipe_space;
    ((tPipe_chunk*)gLocal_buffer)->type = pType;
    ((tPipe_chunk*)gLocal_buffer)->count = 0;
    gLocal_buffer_size = sizeof(tPipe_chunk);
    gMr_chunky = gLocal_buffer + sizeof(tPipe_chunk);
    return gMr_chunky;
}

/* Invariant: one subchunk was added, exactly as long as LengthOfChunk says (the replay walks by that length). */
static void ExpectOneChunk(const char* pName, tU8* pChunk, int pType) {
    char name[96];

    sprintf(name, "%s count", pName);
    expect_int(name, (int)((tPipe_chunk*)gLocal_buffer)->count, 1);
    sprintf(name, "%s length", pName);
    expect_int(name, (int)(gMr_chunky - pChunk), LengthOfChunk(pChunk, pType));
}

static void expect_ptr(const char* pName, const void* pGot, const void* pWant) {
    if (pGot != pWant) {
        printf("FAIL %s: got %p, want %p\n", pName, pGot, pWant);
        g_failed = 1;
    }
}

/* Invariant: on x86 every chunk length is the original table constant (CARMA2_HW 0x0065d0c8); the
 * pointer-holding chunks only grow on x64. */
static void test_replay_chunk_lengths(void) {
    static const tU32 x86_lengths[70] = {
        0x4, 0x14, 0x14, 0x0, 0x0, 0x44, 0x6, 0xc, 0x2, 0x0, 0x18, 0x0, 0x2, 0x40, 0x34, 0xa, 0x54, 0x14,
        0x14, 0x0, 0x10, 0x8, 0x34, 0x8, 0x0, 0xc, 0x4, 0x14, 0x18, 0x6, 0xd0, 0x78, 0x4, 0x8, 0x0, 0x4,
        0x10, 0xc, 0x0, 0x10, 0x50, 0xc, 0x64, 0x30, 0x4, 0x8, 0x18, 0x18, 0x30, 0x34, 0x2c, 0x8, 0x0, 0x0,
        0x2, 0x8, 0x2, 0x26c, 0xc, 0x2c, 0x2, 0x1e, 0x8, 0x4, 0x58, 0x4, 0x30, 0x30, 0x2, 0x2,
    };
    int i;
    char name[32];

    for (i = 0; i < 70; i++) {
        sprintf(name, "replay length %d", i);
        if (sizeof(void*) == 4) {
            expect_int(name, (int)gReplay_callbacks[i].length, (int)x86_lengths[i]);
        } else if (gReplay_callbacks[i].length < x86_lengths[i]) {
            expect_int(name, (int)gReplay_callbacks[i].length, (int)x86_lengths[i]);
        }
    }
    /* The ped incident chunk keeps two pointers after its first word (GetPipeCarStateAtTime). */
    expect_int("ped incident fits", gReplay_callbacks[1].length >= sizeof(tPipe_ped_incident), 1);
    expect_int("explosion fits", gReplay_callbacks[31].length == sizeof(tExplosion), 1);
}

/* Invariant: each writer's stored pointers read back whole through the reader struct. */
static void test_replay_chunk_round_trip(void) {
    br_actor actor;
    br_matrix34 mat;
    br_vector3 pos;
    br_vector3 positions[7];
    tU8* chunk;
    int i;

    memset(&actor, 0, sizeof(actor));
    actor.parent = FakePointer(0x10);
    BrMatrix34Identity(&mat);
    mat.m[3][0] = 1.5f;
    actor.t.t.mat = mat;
    BrVector3Set(&pos, 1.f, 2.f, 3.f);

    chunk = BeginPipeSession(0x19);
    FUN_004c75b0((uintptr_t)FakePointer(0x20), &actor);
    ExpectOneChunk("relink", chunk, 0x19);
    expect_ptr("relink actor", ((tPipe_chunk_relink*)chunk)->actor, &actor);
    expect_ptr("relink old parent", ((tPipe_chunk_relink*)chunk)->field_0x8, FakePointer(0x10));
    expect_ptr("relink new parent", ((tPipe_chunk_relink*)chunk)->field_0xc, FakePointer(0x20));

    chunk = BeginPipeSession(ePipe_chunk_flap_bits);
    AddFlapToPipingSession(FakePointer(0x30), 1234);
    ExpectOneChunk("flap", chunk, ePipe_chunk_flap_bits);
    expect_ptr("flap actor", ((tPipe_chunk_flap*)chunk)->field_0x4, FakePointer(0x30));
    expect_int("flap angle", ((tPipe_chunk_flap*)chunk)->field_0x8, 1234);

    chunk = BeginPipeSession(ePipe_chunk_unk_22);
    FUN_004c7500(7, &mat, FakePointer(0x40));
    ExpectOneChunk("skid", chunk, ePipe_chunk_unk_22);
    expect_int("skid num", (int)((tPipe_chunk_skid_adjust*)chunk)->skid_num, 7);
    expect_near("skid matrix", ((tPipe_chunk_skid_adjust*)chunk)->matrix.m[3][0], 1.5f);
    expect_ptr("skid material", ((tPipe_chunk_skid_adjust*)chunk)->material, FakePointer(0x40));

    chunk = BeginPipeSession(ePipe_chunk_shrapnel);
    AddShrapnelToPipingSession(0x8003, &pos, 77, FakePointer(0x50));
    ExpectOneChunk("shrapnel", chunk, ePipe_chunk_shrapnel);
    expect_ptr("shrapnel material", ((tPipe_chunk_shrapnel_replay*)chunk)->field_0x14, FakePointer(0x50));
    expect_int("shrapnel age", ((tPipe_chunk_shrapnel_replay*)chunk)->field_0x10, 77);
    chunk = BeginPipeSession(ePipe_chunk_shrapnel);
    AddShrapnelToPipingSession(3, &pos, 0, NULL);
    ExpectOneChunk("shrapnel short", chunk, ePipe_chunk_shrapnel);
    expect_near("shrapnel pos", ((br_vector3*)((tPipe_chunk_shrapnel_replay*)chunk)->field_0x4)->v[2], 3.f);

    chunk = BeginPipeSession(ePipe_chunk_repulse_ray);
    AddRepulseRayToPipingSession(2, FakePointer(0x60), FakePointer(0x70), 999);
    ExpectOneChunk("repulse", chunk, ePipe_chunk_repulse_ray);
    expect_ptr("repulse origin", ((tPipe_chunk_repulse_ray_replay*)chunk)->origin, FakePointer(0x60));
    expect_ptr("repulse victim", ((tPipe_chunk_repulse_ray_replay*)chunk)->victim, FakePointer(0x70));
    expect_int("repulse time", (int)((tPipe_chunk_repulse_ray_replay*)chunk)->time, 999);

    chunk = BeginPipeSession(ePipe_chunk_non_car);
    AddNonCarActorToPipingSession(5, &actor);
    ExpectOneChunk("non car", chunk, ePipe_chunk_non_car);
    expect_ptr("non car actor", ((tPipe_chunk_non_car_replay*)chunk)->field_0x4, &actor);
    expect_near("non car matrix", ((tPipe_chunk_non_car_replay*)chunk)->field_0x8.m[3][0], 1.5f);

    for (i = 0; i < 7; i++) {
        BrVector3Set(&positions[i], (float)i, 0.f, 0.f);
    }
    chunk = BeginPipeSession(ePipe_chunk_burning_ped);
    AddBurningPedToSession(1, FakePointer(0x80), positions);
    ExpectOneChunk("napalm", chunk, ePipe_chunk_burning_ped);
    expect_ptr("napalm ped", ((tPipe_chunk_napalm_bolt*)chunk)->field_0x4, FakePointer(0x80));
    expect_near("napalm last position", ((tPipe_chunk_napalm_bolt*)chunk)->field_0x8[6].v[0], 6.f);

    chunk = BeginPipeSession(0x10);
    FUN_004c71e0(4, &mat, 0x40000000u /* 2.0f */, 0, 11, 22, FakePointer(0x90), &pos, FakePointer(0xa0));
    ExpectOneChunk("oil", chunk, 0x10);
    expect_near("oil full size", ((tPipe_chunk_oil_spill*)chunk)->field_0x34, 2.f);
    expect_int("oil spill time", (int)((tPipe_chunk_oil_spill*)chunk)->field_0x3c, 11);
    expect_near("oil pos", ((tPipe_chunk_oil_spill*)chunk)->field_0x48.v[1], 2.f);
    expect_ptr("oil car", ((tPipe_chunk_oil_spill*)chunk)->field_0x44, FakePointer(0x90));
    expect_ptr("oil pixelmap", ((tPipe_chunk_oil_spill*)chunk)->field_0x54, FakePointer(0xa0));

    gPipe_buffer_start = NULL;
    gLocal_buffer = NULL;
    gMr_chunky = NULL;
    gProgram_state.racing = 0;
}

/* Invariant: a PipeSingle* writer (ARDoSingleVariedSession) stores the owner once, then the data, so the
 * reader struct sees the same values as for the ARAdd* writers. It used to store the owner twice, which
 * shifted every field (replayed ped status read a pointer byte as an actor-set index and crashed). */
static void test_replay_single_session(void) {
    static tU8 local_buffer[15000];
    static tU8 record[0x1000];
    tU8* chunk;

    memset(record, 0, sizeof(record));
    gLocal_buffer = local_buffer;
    gPipe_buffer_start = record;
    gPipe_record_ptr = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = record;
    gPipe_buffer_phys_end = record + sizeof(record);
    gPipe_callbacks = gReplay_callbacks;
    gPed_676914 = 0;
    gProgram_state.racing = 1;

    PipeSingleFlap(FakePointer(0x30), 1234);

    chunk = record + sizeof(tPipe_chunk);
    expect_int("single session type", ((tPipe_chunk*)record)->type, ePipe_chunk_flap_bits);
    expect_int("single session count", (int)((tPipe_chunk*)record)->count, 1);
    expect_ptr("single owner", (void*)((tPipe_chunk_flap*)chunk)->field_0x0, FakePointer(0x30));
    expect_ptr("single flap actor", ((tPipe_chunk_flap*)chunk)->field_0x4, FakePointer(0x30));
    expect_int("single flap angle", ((tPipe_chunk_flap*)chunk)->field_0x8, 1234);
    expect_int("single session length", (int)(gPipe_record_ptr - record),
        (int)(sizeof(tPipe_chunk) + LengthOfChunk(chunk, ePipe_chunk_flap_bits) + sizeof(tS16)));

    /* Invariant: the shrapnel shower recorder keeps the full spec, actor and smashed-part pointers (it took them as
     * undefined4, so on x64 the replay read a truncated spec and crashed in WorkerShrapnelShower). */
    memset(record, 0, sizeof(record));
    gPipe_record_ptr = record;
    gPipe_buffer_working_end = record;
    PipeSingleShrapnelShower(7, 100, 5, (uintptr_t)FakePointer(0x70), NULL, NULL, 0.f, NULL, NULL, FakePointer(0x40), NULL,
        FakePointer(0x50), NULL, NULL, NULL);
    expect_int("shower type", ((tPipe_chunk*)record)->type, 0x1e);
    expect_ptr("shower spec", ((tPipe_chunk_shrapnel_shower*)chunk)->field_0x84, FakePointer(0x40));
    expect_ptr("shower actor", ((tPipe_chunk_shrapnel_shower*)chunk)->field_0x50, FakePointer(0x50));
    expect_ptr("shower part", (void*)((tPipe_chunk_shrapnel_shower*)chunk)->field_0x4, FakePointer(0x70));
    expect_int("shower seed", (int)((tPipe_chunk_shrapnel_shower*)chunk)->field_0x44, 5);
    expect_int("shower time", (int)((tPipe_chunk_shrapnel_shower*)chunk)->field_0x48, 100);

    /* Invariant: the ped dismember recorder keeps the whole ped pointer as owner (it took an int, so on
     * x64 UndoPedDismember dereferenced a truncated ped and crashed). */
    {
        extern void C2_HOOK_FASTCALL FUN_004c8bf0(uintptr_t pId, tU8 pValue_1, char pValue_2, char pValue_3);
        tPipe_chunk_ped_dismember* d = (tPipe_chunk_ped_dismember*)chunk;

        memset(record, 0, sizeof(record));
        gPipe_record_ptr = record;
        gPipe_buffer_working_end = record;
        FUN_004c8bf0((uintptr_t)FakePointer(0x60), 7, 3, -2);
        expect_int("dismember type", ((tPipe_chunk*)record)->type, 44);
        expect_ptr("dismember ped", (void*)d->field_0x0, FakePointer(0x60));
        expect_int("dismember bone", d->field_0x4, 7);
        expect_int("dismember prev", d->field_0x6, 3);
        expect_int("dismember field_0x7", d->field_0x7, -2);
    }

    gPipe_buffer_start = NULL;
    gPipe_record_ptr = NULL;
    gPipe_buffer_working_end = NULL;
    gPipe_buffer_phys_end = NULL;
    gLocal_buffer = NULL;
    gMr_chunky = NULL;
    gProgram_state.racing = 0;
}

/* Invariant: FindNextChunk walks the recorded sessions from the play pointer, skipping non-matching
 * sessions by their recorded length (header + chunks + owner words + 2-byte trailer), and returns the
 * chunk (owner word first) of the first session of the requested type whose owner matches, or NULL once
 * it reaches the record pointer. */
static void test_find_next_chunk(void) {
    extern tPipe_chunk_data* C2_HOOK_FASTCALL FindNextChunk(tPipe_chunk_type pType, uintptr_t pOwner);
    static tU8 local_buffer[15000];
    static tU8 record[0x1000];
    tPipe_chunk_data* found;
    tU8* chunk;

    memset(record, 0, sizeof(record));
    gLocal_buffer = local_buffer;
    gPipe_buffer_start = record;
    gPipe_record_ptr = record;
    gPipe_play_ptr = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = record;
    gPipe_buffer_phys_end = record + sizeof(record);
    gPipe_callbacks = gReplay_callbacks;
    gPed_676914 = 0;
    gProgram_state.racing = 1;

    expect_ptr("empty buffer", FindNextChunk(ePipe_chunk_flap_bits, 0x30), NULL);

    PipeSingleFlap(FakePointer(0x30), 11);
    PipeSingleFlap(FakePointer(0x40), 22);
    PipeSingleFlap(FakePointer(0x50), 33);

    found = FindNextChunk(ePipe_chunk_flap_bits, 0x30);
    expect_ptr("first session", found, record + sizeof(tPipe_chunk));
    found = FindNextChunk(ePipe_chunk_flap_bits, 0x40);
    expect_int("second session found", found != NULL, 1);
    if (found != NULL) {
        expect_int("second flap angle", ((tPipe_chunk_flap*)found)->field_0x8, 22);
        expect_ptr("second owner", (void*)((tPipe_chunk_flap*)found)->field_0x0, FakePointer(0x40));
    }
    found = FindNextChunk(ePipe_chunk_flap_bits, 0x50);
    expect_int("third session found", found != NULL, 1);
    if (found != NULL) {
        expect_int("third flap angle", ((tPipe_chunk_flap*)found)->field_0x8, 33);
    }
    expect_ptr("unknown owner", FindNextChunk(ePipe_chunk_flap_bits, 0x60), NULL);
    expect_ptr("other type", FindNextChunk(ePipe_chunk_car, 0x30), NULL);

    chunk = gPipe_record_ptr;
    gPipe_play_ptr = chunk;
    expect_ptr("play == record", FindNextChunk(ePipe_chunk_flap_bits, 0x30), NULL);

    gPipe_buffer_start = NULL;
    gPipe_record_ptr = NULL;
    gPipe_play_ptr = NULL;
    gPipe_buffer_working_end = NULL;
    gPipe_buffer_phys_end = NULL;
    gLocal_buffer = NULL;
    gMr_chunky = NULL;
    gProgram_state.racing = 0;
}

/* Invariant: replaying a car chunk sets the car's pos to the recorded translation plus the rotated centre of
 * mass offset (world scale / 6.9), x to x, y to y, z to z. It used to add garbage, which shook the replay
 * cameras aimed at the car. */
static void test_replay_apply_car_pos(void) {
    extern void C2_HOOK_FASTCALL ApplyCar(tPipe_chunk** pChunk);
    static br_actor actor;
    static tPhysics_object info;
    struct {
        uintptr_t owner;
        tPipe_car_chunk car;
    } rec;
    tPipe_chunk* chunk = (tPipe_chunk*)&rec;
    tCar_spec* car = &gProgram_state.current_car;
    br_actor* saved_actor = car->car_master_actor;
    tPhysics_object* saved_info = car->collision_info;

    memset(&rec, 0, sizeof(rec));
    rec.owner = 0; /* 0 = the player's car */
    BrMatrix34Identity(&rec.car.mat);
    rec.car.mat.m[3][0] = 10.f;
    rec.car.mat.m[3][1] = 20.f;
    rec.car.mat.m[3][2] = 30.f;
    car->car_master_actor = &actor;
    car->collision_info = &info;
    BrVector3Set(&car->centre_of_mass_world_scale, 0.69f, 1.38f, 2.07f);

    ApplyCar(&chunk);

    expect_near("apply car pos x", car->pos.v[0], 10.1f);
    expect_near("apply car pos y", car->pos.v[1], 20.2f);
    expect_near("apply car pos z", car->pos.v[2], 30.3f);

    car->car_master_actor = saved_actor;
    car->collision_info = saved_info;
}

/* Invariant: CheckCar (the replay camera's car-position scan) reports the recorded translation plus the
 * rotated centre-of-mass offset, not plus the car's current world position. */
static void test_replay_check_car_pos(void) {
    extern br_vector3 gCar_pos;
    extern br_scalar gMax_distance;
    extern br_vector3 gReference_pos;
    static tU8 play_marker[2];
    struct {
        uintptr_t owner;
        tPipe_car_chunk car;
    } rec;
    tCar_spec* car = &gProgram_state.current_car;
    tU8* saved_play = gPipe_play_ptr;
    tU8* saved_record = gPipe_record_ptr;

    memset(&rec, 0, sizeof(rec));
    BrMatrix34Identity(&rec.car.mat);
    rec.car.mat.m[3][0] = 10.f;
    rec.car.mat.m[3][1] = 20.f;
    rec.car.mat.m[3][2] = 30.f;
    BrVector3Set(&car->pos, 500.f, 600.f, 700.f);
    BrVector3Set(&car->centre_of_mass_world_scale, 0.69f, 1.38f, 2.07f);
    gCar_ptr = car;
    gPipe_play_ptr = &play_marker[0];   /* play != record: ARReplayForwards() is true */
    gPipe_record_ptr = &play_marker[1];
    gReplay_rate = 1.f;
    gOldest_time = 0;
    gMax_distance = 1e9f;
    BrVector3Set(&gReference_pos, 0.f, 0.f, 0.f);

    CheckCar((tPipe_chunk*)&rec, 1, 100);

    expect_near("check car pos x", gCar_pos.v[0], 10.1f);
    expect_near("check car pos y", gCar_pos.v[1], 20.2f);
    expect_near("check car pos z", gCar_pos.v[2], 30.3f);

    gPipe_play_ptr = saved_play;
    gPipe_record_ptr = saved_record;
    gReplay_rate = 0.f;
    gCar_ptr = NULL;
}

/* The 64-bit port replaced raw x86 byte offsets with named fields (KangerooJump, BendCar, TotallySpamTheModel,
 * QueueNonCarCuboidActivation, network physics packing, ...). Invariant: on x86 each named field sits exactly at
 * the offset the old code used, so build32 behaviour is unchanged; on x64 the fields simply move. */
static void test_x86_offsets_of_named_fields(void) {
#if defined(_M_IX86)
    static const struct { const char* name; size_t got; size_t want; } checks[] = {
        { "tPhysics_object.v", offsetof(tPhysics_object, v), 0x68 },
        { "tPhysics_object.omega", offsetof(tPhysics_object, omega), 0x74 },
        { "tPhysics_object.transform_matrix", offsetof(tPhysics_object, transform_matrix), 0x8c },
        { "tPhysics_object.bb1", offsetof(tPhysics_object, bb1), 0x24 },
        { "tPhysics_object.disable_move_rotate", offsetof(tPhysics_object, disable_move_rotate), 0xec },
        { "tPhysics_object.uid", offsetof(tPhysics_object, uid), 0x190 },
        { "tPhysics_object.field_0x274", offsetof(tPhysics_object, field_0x274), 0x274 },
        { "tPhysics_object.field_0x484", offsetof(tPhysics_object, field_0x484), 0x484 },
        { "tCar_spec.car_ID", offsetof(tCar_spec, car_ID), 0x80 },
        { "tCar_spec.driver_name", offsetof(tCar_spec, driver_name), 0xec },
        { "tCar_spec.invulnerable_no_damage", offsetof(tCar_spec, invulnerable_no_damage), 0x1b8 },
        { "tCar_spec.invulnerable_no_wastage", offsetof(tCar_spec, invulnerable_no_wastage), 0x1bc },
        { "tCar_spec.active", offsetof(tCar_spec, active), 0x1d0 },
        { "tCar_spec.use_shell_model", offsetof(tCar_spec, use_shell_model), 0xe24 },
        { "tCar_spec.repair_time", offsetof(tCar_spec, repair_time), 0x18a4 },
        { "tCar_spec.softness_factor", offsetof(tCar_spec, softness_factor), 0x18d0 },
        { "tCar_crush_spec.bendability_factor", offsetof(tCar_crush_spec, bendability_factor), 0x148 },
        { "tCar_crush_spec.bend_z_min", offsetof(tCar_crush_spec, bend_z_min), 0x14c },
        { "tCar_crush_spec.bend_z_max", offsetof(tCar_crush_spec, bend_z_max), 0x150 },
        { "tCar_crush_spec.field_0x154", offsetof(tCar_crush_spec, field_0x154), 0x154 },
        { "tCar_crush_spec.snappability_factor", offsetof(tCar_crush_spec, snappability_factor), 0x4bc },
        { "tCar_crush_spec.actor", offsetof(tCar_crush_spec, actor), 0x4cc },
        { "tTrackSoundGenerator.fx", offsetof(tTrackSoundGenerator, fx), 0x4 },
        { "tTrackSoundGenerator.fx2_noncar", offsetof(tTrackSoundGenerator, fx2_noncar), 0x4c },
        { "br_actor.t.t.mat", offsetof(br_actor, t.t.mat), 0x2c },
        { "br_actor.t.t.translate.t", offsetof(br_actor, t.t.translate.t), 0x50 },
        { "br_actor.type_data", offsetof(br_actor, type_data), 0x5c },
        { "br_actor.user", offsetof(br_actor, user), 0x60 },
        { "tCar_spec.count_detail_levels", offsetof(tCar_spec, count_detail_levels), 0xe14 },
        { "tUser_crush_data.crush_data", offsetof(tUser_crush_data, crush_data), 0x8 },
        { "tCrushNetworkTransformContext.crush_data", offsetof(tCrushNetworkTransformContext, crush_data), 0x60 },
        { "tCrushNetworkTransformContext.car", offsetof(tCrushNetworkTransformContext, car), 0x64 },
        { "tCar_crush_shape_info.count_points", offsetof(tCar_crush_shape_info, count_points), 0xc },
        { "tCar_crush_shape_info.field_0x18", offsetof(tCar_crush_shape_info, field_0x18), 0x18 },
        { "sizeof tCar_crush_reordered_shape_info", sizeof(tCar_crush_reordered_shape_info), 0x38 },
    };
    size_t i;

    for (i = 0; i < sizeof(checks) / sizeof(checks[0]); i++) {
        if (checks[i].got != checks[i].want) {
            printf("FAIL x86 offset %s: 0x%x, expected 0x%x\n", checks[i].name, (unsigned)checks[i].got, (unsigned)checks[i].want);
            g_failed = 1;
        }
    }
#endif
}

/* An opponent whose projected route is empty (no path section near the car) must not be driven along section
 * 20000: the lookups would read a NULL pursuee's trail. ProcessFollowPath reports end of path instead. */
static void test_follow_path_with_empty_route(void) {
    static tOpponent_spec opponent;
    static tCar_spec car;
    static br_actor actor;
    tFollow_path_result res;

    memset(&opponent, 0, sizeof(opponent));
    memset(&car, 0, sizeof(car));
    memset(&actor, 0, sizeof(actor));
    car.car_master_actor = &actor;
    opponent.car_spec = &car;
    opponent.nnext_sections = 0;
    opponent.follow_path_data.section_no = 20000;
    res = ProcessFollowPath(&opponent, ePOC_run, 0, 0, 0);
    if (res != eFPR_end_of_path) {
        printf("FAIL follow path with empty route: %d, expected end of path\n", (int)res);
        g_failed = 1;
    }
}

/* MakeAISimpleEditSectionHere: one drone-path section becomes a vertical
 * quad from the node to pPos: 4 vertices (y + 0.15 +/- 0.1) and 2 faces with
 * the given materials.  Ported from asm 0x004020e0. */
static void test_ai_edit_section_quad(void) {
    static br_vertex vertices[8];
    static br_face faces[4];
    static br_model model;
    static tDrone_path_node node;
    static br_material mat1;
    static br_material mat2;
    br_vector3 pos;

    memset(vertices, 0, sizeof(vertices));
    memset(faces, 0, sizeof(faces));
    memset(&model, 0, sizeof(model));
    memset(&node, 0, sizeof(node));
    model.vertices = vertices;
    model.faces = faces;
    BrVector3Set(&node.position, 1.f, 2.f, 3.f);
    BrVector3Set(&pos, 4.f, 5.f, 6.f);
    MakeAISimpleEditSectionHere(&model, 4, 2, &node, &pos, &mat1, &mat2);

    expect_near("ai quad v0 x", vertices[4].p.v[0], 1.f);
    expect_near("ai quad v0 y", vertices[4].p.v[1], 2.25f);
    expect_near("ai quad v0 z", vertices[4].p.v[2], 3.f);
    expect_near("ai quad v1 x", vertices[5].p.v[0], 4.f);
    expect_near("ai quad v1 y", vertices[5].p.v[1], 5.25f);
    expect_near("ai quad v2 y", vertices[6].p.v[1], 2.05f);
    expect_near("ai quad v3 y", vertices[7].p.v[1], 5.05f);
    expect_near("ai quad v3 z", vertices[7].p.v[2], 6.f);
    expect_int("ai quad face0 v0", faces[2].vertices[0], 5);
    expect_int("ai quad face0 v1", faces[2].vertices[1], 7);
    expect_int("ai quad face0 v2", faces[2].vertices[2], 6);
    expect_int("ai quad face0 smoothing", faces[2].smoothing, 0xffff);
    expect_int("ai quad face0 material", faces[2].material == &mat1, 1);
    expect_int("ai quad face1 v0", faces[3].vertices[0], 4);
    expect_int("ai quad face1 v1", faces[3].vertices[1], 5);
    expect_int("ai quad face1 v2", faces[3].vertices[2], 6);
    expect_int("ai quad face1 material", faces[3].material == &mat2, 1);
    expect_int("ai quad leaves other faces", faces[0].vertices[0] | faces[1].vertices[0], 0);
}

/* BuildDronePathNodeMesh: the three materials are real br_material pointers (the prototype used tU32, which
 * truncated them above 4 GiB on x64).  Each face pair gets its own material, and the cube's 8 vertices sit at
 * pPosition with y raised by 0.15 and each axis offset by +/-0.1 according to the corner bit table. */
static void test_build_drone_path_node_mesh(void) {
    static const tU8 corner_bits[8] = { 0, 2, 3, 1, 4, 6, 7, 5 };
    static br_vertex vertices[16];
    static br_face faces[24];
    static br_model model;
    br_vector3 pos;
    br_material* mat1;
    br_material* mat2;
    br_material* mat3;
    int i;
    int axis;

    memset(vertices, 0, sizeof(vertices));
    memset(faces, 0, sizeof(faces));
    memset(&model, 0, sizeof(model));
    model.vertices = vertices;
    model.faces = faces;
    BrVector3Set(&pos, 10.f, 20.f, 30.f);
    mat1 = (br_material*)FakePointer(0x1000);
    mat2 = (br_material*)FakePointer(0x2000);
    mat3 = (br_material*)FakePointer(0x3000);
    BuildDronePathNodeMesh(&model, 8, 12, &pos, mat1, mat2, mat3);

    for (i = 0; i < 8; i++) {
        for (axis = 0; axis < 3; axis++) {
            float base;

            base = (axis == 1) ? 20.15f : pos.v[axis];
            expect_near("drone mesh vertex", vertices[8 + i].p.v[axis], base + (((corner_bits[i] >> axis) & 1) ? -0.1f : 0.1f));
            expect_near("drone mesh leaves other vertices", vertices[i].p.v[axis], 0.f);
        }
    }
    expect_int("drone mesh face 0 material", faces[12].material == mat1, 1);
    expect_int("drone mesh face 1 material", faces[13].material == mat1, 1);
    expect_int("drone mesh face 2 material", faces[14].material == mat2, 1);
    expect_int("drone mesh face 3 material", faces[15].material == mat2, 1);
    expect_int("drone mesh face 4 material", faces[16].material == mat3, 1);
    expect_int("drone mesh face 5 material", faces[17].material == mat3, 1);
    expect_int("drone mesh face 6 material", faces[18].material == mat1, 1);
    expect_int("drone mesh face 7 material", faces[19].material == mat1, 1);
    expect_int("drone mesh face 8 material", faces[20].material == mat2, 1);
    expect_int("drone mesh face 9 material", faces[21].material == mat2, 1);
    expect_int("drone mesh face 10 material", faces[22].material == mat3, 1);
    expect_int("drone mesh face 11 material", faces[23].material == mat3, 1);
    expect_int("drone mesh face 0 vertices", faces[12].vertices[0] * 10000 + faces[12].vertices[1] * 100 + faces[12].vertices[2], 11 * 10000 + 10 * 100 + 9);
    expect_int("drone mesh face 6 vertices", faces[18].vertices[0] * 10000 + faces[18].vertices[1] * 100 + faces[18].vertices[2], 12 * 10000 + 13 * 100 + 15);
    expect_int("drone mesh face 11 smoothing", faces[23].smoothing, 0xffff);
    expect_int("drone mesh leaves other faces", faces[0].material == NULL && faces[11].material == NULL, 1);
}

/* tDrone_path_node holds no pointers, so its layout is the same on x86 and x64: InitialiseEditModelsEtc indexes
 * the node array by element (stride 0x134) and reads sections[n].node1 / count_sections instead of raw offsets. */
static void test_drone_path_node_layout(void) {
    expect_int("sizeof tDrone_path_node", (int)sizeof(tDrone_path_node), 0x134);
    expect_int("sizeof tDrone_path_node_section", (int)sizeof(tDrone_path_node_section), 0x24);
    expect_int("tDrone_path_node.sections", (int)offsetof(tDrone_path_node, sections), 0xc);
    expect_int("tDrone_path_node_section.node1", (int)offsetof(tDrone_path_node_section, node1), 0);
    expect_int("tDrone_path_node.count_sections", (int)offsetof(tDrone_path_node, count_sections), 0x12c);
    expect_int("tDrone_path_node.field_0x12e", (int)offsetof(tDrone_path_node, field_0x12e), 0x12e);
}

/* SetInitialCopPositions pass 1 (ResetCopForRaceStart) and pass 2 (PlaceCopAtStartPoint) work on named
 * tOpponent_spec / tCar_spec fields, so cops[i].car_spec stays an intact full-width pointer on x64 (the old raw
 * tU32 walk truncated it) and the stride is sizeof-based.  Invariants: start point / vector are copied per cop,
 * opponents[i].nastiness (not cops[i]) receives the nastiness formula, and only the masked flag bits change
 * (last_cheating_value / pursuing_player_before_freeze survive). */
static void test_cop_init_named_fields(void) {
    static tRace_list_spec race_spec;
    tOpponent_spec* cop;
    tCar_spec* cars[2];
    tCar_spec* cars_before[2];
    br_actor actors[2];
    tOpponent* old_gOpponents;
    tOpponent* oppos;
    int old_viewable;
    int i;
    float want_nastiness;

    oppos = calloc(0x63, sizeof(*oppos));
    old_gOpponents = gOpponents;
    gOpponents = oppos;
    old_viewable = gNum_viewable_cars;
    gNum_viewable_cars = 0;
    gProgram_state.racing = 1;
    gProgram_state.skill_level = 2;
    gCurrent_race.race_spec = &race_spec;
    race_spec.opponent_nastiness_level = 3.f;
    gOpponent_nastyness_frigger = 1.5f;
    gTime_stamp_for_this_munging = 1000;
    gProgram_state.AI_vehicles.number_of_cops = 2;
    memset(actors, 0, sizeof(actors));
    for (i = 0; i < 2; i++) {
        cars[i] = calloc(1, sizeof(tCar_spec));
        cars[i]->car_master_actor = &actors[i];
        cars[i]->last_person_to_hit_us = (tCar_spec*)FakePointer(0x10 + i);
        cars[i]->last_person_we_hit = (tCar_spec*)FakePointer(0x20 + i);
        cars[i]->last_collision_time = 77;
        cars[i]->acc_force = 5.f;
        cars_before[i] = cars[i];
        cop = &gProgram_state.AI_vehicles.cops[i];
        memset(cop, 0, sizeof(*cop));
        cop->car_spec = cars[i];
        cop->index = 5;
        cop->nastiness = 99.f;
        cop->finished_for_this_race = 1;
        cop->murder_reported = 1;
        cop->last_cheating_value = 1;
        cop->pursuing_player_before_freeze = 1;
        cop->stun_time_ends = 55;
        BrVector3Set(&gProgram_state.AI_vehicles.cop_start_points[i], 1.f + i, 2.f + i, 3.f + i);
        BrVector3Set(&gProgram_state.AI_vehicles.cop_start_vectors[i], 0.f, 0.f, 1.f);
        memset(&gProgram_state.AI_vehicles.opponents[i], 0, sizeof(gProgram_state.AI_vehicles.opponents[i]));
        gProgram_state.AI_vehicles.opponents[i].nastiness = -1.f;
    }
    want_nastiness = (float)(((3.f - 2.f * -0.5) - -2.25) * (1.0 / 3.0) * 1.5f);

    for (i = 0; i < 2; i++) {
        ResetCopForRaceStart(i);
    }
    for (i = 0; i < 2; i++) {
        cop = &gProgram_state.AI_vehicles.cops[i];
        expect_int("cop car_spec pointer intact", cop->car_spec == cars_before[i], 1);
        expect_int("cop car id", cars[i]->car_ID, 0x300 + i);
        expect_int("cop index", cop->index, 0x62);
        expect_int("cop time_last_processed", (int)cop->time_last_processed, 1000);
        expect_int("cop time_this_objective_started", (int)cop->time_this_objective_started, 1000);
        expect_int("cop last_moved_ok", (int)cop->last_moved_ok, 1000);
        expect_int("cop last_in_view", (int)cop->last_in_view, 0);
        expect_int("cop next_out_of_world_check", (int)cop->next_out_of_world_check, 1500);
        expect_int("cop visibility check window", cop->next_player_visibility_check >= 6000 && cop->next_player_visibility_check <= 6900, 1);
        expect_int("cop stun_time_ends is now + 0x0fffffff", (int)cop->stun_time_ends, 1000 + 0x0fffffff);
        expect_int("cop new_objective_required", cop->new_objective_required, 1);
        expect_int("cop physics_me", cop->physics_me, 1);
        expect_int("cop finished_for_this_race cleared", cop->finished_for_this_race, 0);
        expect_int("cop murder_reported cleared", cop->murder_reported, 0);
        expect_int("cop last_cheating_value preserved", cop->last_cheating_value, 1);
        expect_int("cop pursuing_player_before_freeze preserved", cop->pursuing_player_before_freeze, 1);
        expect_int("cop players_section reset", cop->players_section_when_last_calced_full_path, -1);
        expect_int("cop nnext_sections", cop->nnext_sections, 0);
        expect_int("cop current_objective", (int)cop->current_objective, (int)eOOT_none);
        expect_near("cop start_pos x", cop->start_pos.v[0], 1.f + i);
        expect_near("cop start_pos z", cop->start_pos.v[2], 3.f + i);
        expect_near("cop start_direction z", cop->start_direction.v[2], 1.f);
        expect_near("cop nastiness lands on opponents[i]", gProgram_state.AI_vehicles.opponents[i].nastiness, want_nastiness);
        expect_near("cops[i].nastiness untouched", cop->nastiness, 99.f);
        expect_int("cop car last_person_to_hit_us cleared", cars[i]->last_person_to_hit_us == NULL, 1);
        expect_int("cop car last_person_we_hit cleared", cars[i]->last_person_we_hit == NULL, 1);
        expect_int("cop car last_collision_time", (int)cars[i]->last_collision_time, 0);
        expect_int("cop car grudge_raised_recently", cars[i]->grudge_raised_recently, 1);
        expect_near("cop car acc_force", cars[i]->acc_force, 0.f);
        expect_int("cop in viewable car list", gViewable_car_list[i] == cars[i], 1);
    }
    expect_int("viewable car count", gNum_viewable_cars, 2);
    expect_int("grudge against player", oppos[0x62].psyche.grudge_against_player, 10);

    for (i = 0; i < 2; i++) {
        PlaceCopAtStartPoint(i);
        cop = &gProgram_state.AI_vehicles.cops[i];
        expect_near("placed cop x", actors[i].t.t.translate.t.v[0], 1.f + i);
        expect_near("placed cop y", actors[i].t.t.translate.t.v[1], 2.f + i);
        expect_near("placed cop z", actors[i].t.t.translate.t.v[2], 3.f + i);
        expect_int("placed cop physics_me cleared", cop->physics_me, 0);
        expect_int("placed cop keeps new_objective_required", cop->new_objective_required, 1);
        expect_int("placed cop keeps last_cheating_value", cop->last_cheating_value, 1);
        expect_int("placed cop car_spec pointer intact", cop->car_spec == cars_before[i], 1);
    }

    for (i = 0; i < 2; i++) {
        free(cars[i]);
    }
    free(oppos);
    gOpponents = old_gOpponents;
    gNum_viewable_cars = old_viewable;
}

#if defined(_M_IX86)
/* x86 offsets that the old raw cop-field walk in SetInitialCopPositions relied on (word offsets * 4 from
 * &cops[i].stun_time_ends): the named fields must still land on the same bytes. */
static void test_x86_cop_field_offsets(void) {
    expect_int("sizeof tOpponent_spec", (int)sizeof(tOpponent_spec), 0x1a4);
    expect_int("tOpponent_spec.car_spec", (int)offsetof(tOpponent_spec, car_spec), 0x8);
    expect_int("tOpponent_spec.nastiness", (int)offsetof(tOpponent_spec, nastiness), 0xc);
    expect_int("tOpponent_spec.start_pos", (int)offsetof(tOpponent_spec, start_pos), 0x1c);
    expect_int("tOpponent_spec.stun_time_ends", (int)offsetof(tOpponent_spec, stun_time_ends), 0x5c);
    expect_int("tOpponent_spec.players_section", (int)offsetof(tOpponent_spec, players_section_when_last_calced_full_path), 0x78);
    expect_int("tOpponent_spec.nnext_sections", (int)offsetof(tOpponent_spec, nnext_sections), 0x7c);
}
#endif

/* FUN_0045a7f0 (F4 actor-list callback): the context is two real pointers
 * (the original packed them into int[2], which truncates on x64).  Matching
 * .ACT files are added sorted, shown "Capitalised"; POWERUP/CPOINT/TRACKX
 * files and non-matching names are skipped. */
static void test_actor_list_callback(void) {
    static tHeadup_text_buffer buffer;
    char filter[] = ".ACT";
    char name1[] = "zebra.act";
    char name2[] = "Eagle.ACT";
    char name3[] = "powerup.act";
    char name4[] = "readme.txt";
    void* context[2];
    tHeadup_text* text;

    memset(&buffer, 0, sizeof(buffer));
    context[0] = &buffer;
    context[1] = filter;
    expect_int("actor list returns 0", FUN_0045a7f0(name1, context), 0);
    FUN_0045a7f0(name2, context);
    FUN_0045a7f0(name3, context);
    FUN_0045a7f0(name4, context);
    expect_int("actor list count", buffer.count, 2);
    text = buffer.texts;
    expect_int("actor list sorted first", text != NULL && strcmp(text->text, "Eagle.act") == 0, 1);
    expect_int("actor list sorted second", text != NULL && text->next != NULL && strcmp(text->next->text, "Zebra.act") == 0, 1);
    while (buffer.texts != NULL) {
        text = buffer.texts;
        buffer.texts = text->next;
        free(text);
    }
}

extern void C2_HOOK_FAKE_THISCALL FUN_004d6c10(tPed_character_instance* pCharacter, br_matrix34* pArg2, char* pX, char* pY, char* pZ);
extern tPedForms_vtable gPed_forms_vtable;
extern tPed_morph gPed_morphs[20];
extern tPed_personality* gPed_personalities[50];
extern tPed_remap* gPed_remaps[10];

/* Invariant: the pedestrian pointer walks compare real pointers (they cast to int, which truncates on x64), so
 * ClearOutMorphs clears every morph, and the personality / remap lookups find entries and return the same pointer. */
static void test_ped_table_walks(void) {
    static tPed_personality personality;
    static tPed_remap remap;
    int i;

    for (i = 0; i < (int)(sizeof(gPed_morphs) / sizeof(gPed_morphs[0])); i++) {
        gPed_morphs[i].field_0x4 = 1.f;
    }
    ClearOutMorphs();
    for (i = 0; i < (int)(sizeof(gPed_morphs) / sizeof(gPed_morphs[0])); i++) {
        expect_near("morph cleared", gPed_morphs[i].field_0x4, 0.f);
    }

    strcpy(personality.name, "WALKER");
    gPed_personalities[49] = &personality;
    expect_ptr("personality found in the last slot", FindOrOpenPersonality("WALKER"), &personality);
    gPed_personalities[49] = NULL;

    strcpy(remap.name, "REMAPPED");
    gPed_remaps[9] = &remap;
    expect_ptr("remap found in the last slot", FindOrOpenRemap("REMAPPED"), &remap);
    gPed_remaps[9] = NULL;
}

/* Invariant: the ped form vtable carries correctly typed callbacks (dispose_form / dispose_personality used
 * undefined4*), AddPedToDistanceList only lists peds with a cache and no napalm bolt, and a dead ped's bone
 * angles are jittered by at most +-30 while the matrix argument (a pointer, not undefined4) is never read. */
static void test_ped_callbacks(void) {
    void (C2_HOOK_FASTCALL* dispose_form)(tPed_form*) = gPed_forms_vtable.dispose_form;
    void (C2_HOOK_FASTCALL* dispose_personality)(tPed_personality*) = gPed_forms_vtable.dispose_personality;
    int (C2_HOOK_FASTCALL* active_halted)(tPed_character_instance*, tPhysics_object*, const tFace_ref*) = CBActiveHaltedInternal;
    static tPedestrian ped;
    static tPed_cache_006944c0 cache;
    static tPed_character_instance character;
    static struct {
        int count;
        struct {
            float distance;
            tPedestrian* ped;
        } entries[4];
    } list;
    char x = 10;
    char y = 20;
    char z = 30;
    int i;
    int changed;

    expect_int("dispose_form callback", dispose_form == CBDisposeForm, 1);
    expect_int("dispose_personality callback", dispose_personality == CBDisposePersonality, 1);
    expect_int("active halted takes a face ref", active_halted != NULL, 1);

    ped.field_0x0c = NULL;
    list.count = 0;
    expect_int("ped without a cache is skipped", AddPedToDistanceList(&ped, NULL, 1.f, 0, (tPedestrian_distances*)&list), 0);
    expect_int("skipped ped is not listed", list.count, 0);
    ped.field_0x0c = &cache;
    cache.field_0x98 = 0;
    expect_int("ped with a cache is listed", AddPedToDistanceList(&ped, NULL, 2.5f, 0, (tPedestrian_distances*)&list), 1);
    expect_int("listed ped count", list.count, 1);
    expect_ptr("listed ped", list.entries[0].ped, &ped);
    expect_near("listed distance", list.entries[0].distance, 2.5f);
    cache.field_0x98 = -1;
    expect_int("ped hit by napalm is reported but not listed", AddPedToDistanceList(&ped, NULL, 1.f, 0, (tPedestrian_distances*)&list) != 0, 1);
    expect_int("napalm ped not listed again", list.count, 1);

    character.ped = &ped;
    ped.hit_points = 10;
    gPeds_already_munged = 0;
    FUN_004d6c10(&character, FakePointer(0x40), &x, &y, &z);
    expect_int("living ped keeps its bone angles", x == 10 && y == 20 && z == 30, 1);

    ped.hit_points = 0;
    ped.action = ePed_action_dead;
    changed = 0;
    for (i = 0; i < 50; i++) {
        x = 10;
        y = 20;
        z = 30;
        FUN_004d6c10(&character, FakePointer(0x40), &x, &y, &z);
        if (x != 10 || y != 20 || z != 30) {
            changed = 1;
        }
        expect_int("dead ped x jitter in range", x >= 10 - 30 && x <= 10 + 30, 1);
        expect_int("dead ped y jitter in range", y >= 20 - 30 && y <= 20 + 30, 1);
        expect_int("dead ped z jitter in range", z >= 30 - 30 && z <= 30 + 30, 1);
    }
    expect_int("dead ped bone angles are munged", changed, 1);
    gPeds_already_munged = 1;
    x = 10;
    y = 20;
    z = 30;
    FUN_004d6c10(&character, FakePointer(0x40), &x, &y, &z);
    expect_int("already munged ped is left alone", x == 10 && y == 20 && z == 30, 1);
    gPeds_already_munged = 0;
}

/* Invariant: SetCharacterBoneModelAR swaps the bone actor to bones[bone].models[pose].models[set] (the move
 * completion handler used to hand SetCharacterBoneModel a br_model* as the bone index) and records the full
 * old br_model* pointer in the replay stream; a negative bone index swaps every bone. */
static void test_character_bone_model_ar(void) {
    static tU8 local_buffer[15000];
    static tU8 record[0x1000];
    static br_actor actors[3];
    static br_actor* actor_ptrs[3];
    static br_model models[3][4][2];
    static tPed_personality_bone bones[3];
    static tPed_form_actor_set actor_set;
    static tPed_form form;
    static tPed_personality personality;
    static tPed_character_instance character;
    static tPedestrian ped;
    tPipe_chunk_ped_model_change* chunk;
    int b;
    int p;

    for (b = 0; b < 3; b++) {
        actor_ptrs[b] = &actors[b];
        actors[b].model = &models[b][0][0];
        for (p = 0; p < 4; p++) {
            bones[b].models[p].models[0] = &models[b][p][0];
            bones[b].models[p].models[1] = &models[b][p][1];
        }
    }
    actor_set.actors = actor_ptrs;
    form.count_bones = 3;
    form.actor_sets = &actor_set;
    personality.form = &form;
    personality.bones = bones;
    character.personality = &personality;
    character.field_0x4 = 0;
    character.field_0xa = 0;
    character.ped = &ped;

    memset(record, 0, sizeof(record));
    gLocal_buffer = local_buffer;
    gPipe_buffer_start = record;
    gPipe_record_ptr = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = record;
    gPipe_buffer_phys_end = record + sizeof(record);
    gPipe_callbacks = gReplay_callbacks;
    gPed_676914 = 0;
    gProgram_state.racing = 1;

    SetCharacterBoneModelAR(&character, 1, 2, 0);
    expect_ptr("bone 1 swapped to pose 2", actors[1].model, &models[1][2][0]);
    expect_ptr("bone 0 untouched", actors[0].model, &models[0][0][0]);
    expect_ptr("bone 2 untouched", actors[2].model, &models[2][0][0]);
    expect_int("model change recorded", ((tPipe_chunk*)record)->type, ePipe_chunk_single_ped_model_change);
    chunk = (tPipe_chunk_ped_model_change*)(record + sizeof(tPipe_chunk));
    expect_ptr("model change owner", (void*)chunk->field_0x0, &ped);
    expect_ptr("model change keeps the full model pointer", chunk->field_0xc, &models[1][0][0]);

    SetCharacterBoneModelAR(&character, -1, 3, 0);
    for (b = 0; b < 3; b++) {
        expect_ptr("all bones swapped to pose 3", actors[b].model, &models[b][3][0]);
    }

    character.field_0x4 = -1;
    SetCharacterBoneModelAR(&character, 1, 0, 0);
    expect_ptr("no swap while the character has no actors", actors[1].model, &models[1][3][0]);

    gPipe_buffer_start = NULL;
    gPipe_record_ptr = NULL;
    gPipe_buffer_working_end = NULL;
    gPipe_buffer_phys_end = NULL;
    gLocal_buffer = NULL;
    gProgram_state.racing = 0;
}

/* Invariant: cycling visits every attached gamepad once and wraps to 0; a disabled joystick (-1)
 * or an empty device list is never switched on or changed by cycling. */
static void test_cycle_joystick_index(void) {
    int i;
    int index;

    expect_int("joystick next 0 of 3", GetNextJoystickIndex(0, 3), 1);
    expect_int("joystick next 1 of 3", GetNextJoystickIndex(1, 3), 2);
    expect_int("joystick wrap 2 of 3", GetNextJoystickIndex(2, 3), 0);
    expect_int("joystick single pad wraps to itself", GetNextJoystickIndex(0, 1), 0);
    expect_int("joystick disabled stays disabled", GetNextJoystickIndex(-1, 3), -1);
    expect_int("joystick no devices keeps index", GetNextJoystickIndex(0, 0), 0);
    expect_int("joystick no devices, disabled", GetNextJoystickIndex(-1, 0), -1);
    expect_int("joystick unplugged pad restarts at 0", GetNextJoystickIndex(4, 2), 0);
    /* the original tables hold 16 devices: slot 15 always wraps */
    expect_int("joystick slot 14 of 20", GetNextJoystickIndex(14, 20), 15);
    expect_int("joystick slot 15 of 20 wraps", GetNextJoystickIndex(15, 20), 0);

    index = 0;
    for (i = 0; i < 5; i++) {
        index = GetNextJoystickIndex(index, 5);
    }
    expect_int("joystick full cycle of 5 returns to start", index, 0);
}

/* Invariant: the packed ID is the big-endian composition of the four address bytes (the
 * GameID/PlayerID layout) and the local player ID is non-zero, deterministic and separates
 * instances by port and by salt when no local address is known. */
static void test_net_player_id(void) {
    static const tU8 node[6] = { 0x00, 0xa0, 0x24, 0x0f, 0x9f, 0xac };
    static const tU8 zero[4] = { 0, 0, 0, 0 };
    tU32 packed;
    tPlayer_ID a;
    tPlayer_ID b;

    packed = PDNetPackAddressBytes(&node[2]);
    expect_int("net pack node bytes 2..5", (int)packed, 0x240f9fac);
    expect_int("net pack zero", (int)PDNetPackAddressBytes(zero), 0);

    a = PDNetMakeLocalPlayerID(packed, 4000, 0x1234);
    expect_int("net id deterministic", (int)PDNetMakeLocalPlayerID(packed, 4000, 0x1234), (int)a);
    expect_int("net id ignores salt when address known", (int)PDNetMakeLocalPlayerID(packed, 4000, 0x9999), (int)a);
    b = PDNetMakeLocalPlayerID(packed, 4001, 0x1234);
    expect_int("net id differs by port", a != b, 1);
    a = PDNetMakeLocalPlayerID(0, 4000, 0x1234);
    b = PDNetMakeLocalPlayerID(0, 4000, 0x5678);
    expect_int("net id differs by salt without address", a != b, 1);
    expect_int("net id never zero", PDNetMakeLocalPlayerID(0, 0, 0) != 0, 1);
    expect_int("net id xor-to-zero guard", PDNetMakeLocalPlayerID(0x9e3779b1u, 1, 0), 1);
}

/* ---- network.c: wire sizes, guaranteed-message building and score sorting (WS-P3-E) ----
 * These routines are C2_NAKED: the game runs the C body, while the original asm only exists for the
 * matching build. The expectations below were read out of the original asm (the jump table at
 * 0x49f580 for NetGetContentsSize, the compare chains for the score sorts and for AddToGuaranteeList),
 * not out of the C. See also the C-vs-asm bench (test_asm_net_leaves, x86 only, needs asm_net_replay.c). */

extern int C2_HOOK_CDECL SortNetScoresAscending(const void* pFirst, const void* pSecond);
extern int C2_HOOK_CDECL SortNetScoresDescending(const void* pFirst, const void* pSecond);
extern int gMessage_header_size;

typedef enum {
    NCS_CONST,       /* size is a constant */
    NCS_OPTION,      /* size is pOption */
    NCS_OPTION_PLUS, /* size is pOption + value */
    NCS_BY_OPTION,   /* type 0x1a: 0x18 / 0x24 / 0x3c for option 0 / 1 / 2 */
} tNcsKind;

/* Message type -> contents size, decoded from the original's jump table (CARMA2_HW 0x0049f580,
 * regenerable with the decoder in .agents/skills/carpocalypse2-port-verification). Types above 0x33 and
 * the holes (0x04, 0x0b, 0x30) take the default of 4. The result is then rounded up to even. */
static const struct {
    tNcsKind kind;
    int value;
} gNet_contents_size_table[0x34] = {
    /* 0x00 */ { NCS_CONST, 2 },
    /* 0x01 */ { NCS_CONST, 0x7c },
    /* 0x02 */ { NCS_CONST, 0xd8 },
    /* 0x03 */ { NCS_CONST, 0xe4 },
    /* 0x04 */ { NCS_CONST, 4 },
    /* 0x05 */ { NCS_OPTION_PLUS, 4 },
    /* 0x06 */ { NCS_CONST, 2 },
    /* 0x07 */ { NCS_CONST, 0xf8 },
    /* 0x08 */ { NCS_CONST, 2 },
    /* 0x09 */ { NCS_CONST, 2 },
    /* 0x0a */ { NCS_CONST, 8 },
    /* 0x0b */ { NCS_CONST, 4 },
    /* 0x0c */ { NCS_CONST, 0xf6 },
    /* 0x0d */ { NCS_CONST, 0x82 },
    /* 0x0e */ { NCS_CONST, 2 },
    /* 0x0f */ { NCS_CONST, 0x10 },
    /* 0x10 */ { NCS_OPTION, 0 },
    /* 0x11 */ { NCS_OPTION, 0 },
    /* 0x12 */ { NCS_CONST, 8 },
    /* 0x13 */ { NCS_CONST, 8 },
    /* 0x14 */ { NCS_CONST, 8 },
    /* 0x15 */ { NCS_CONST, 8 },
    /* 0x16 */ { NCS_CONST, 0x14 },
    /* 0x17 */ { NCS_CONST, 0xc },
    /* 0x18 */ { NCS_CONST, 0x38 },
    /* 0x19 */ { NCS_CONST, 0xc },
    /* 0x1a */ { NCS_BY_OPTION, 0 },
    /* 0x1b */ { NCS_CONST, 0x18 },
    /* 0x1c */ { NCS_CONST, 0x40 },
    /* 0x1d */ { NCS_CONST, 0x68 },
    /* 0x1e */ { NCS_CONST, 0x94 },
    /* 0x1f */ { NCS_CONST, 0x14 },
    /* 0x20 */ { NCS_CONST, 0x30 },
    /* 0x21 */ { NCS_CONST, 0x38 },
    /* 0x22 */ { NCS_CONST, 0x64 },
    /* 0x23 */ { NCS_CONST, 0xc },
    /* 0x24 */ { NCS_CONST, 0x30 },
    /* 0x25 */ { NCS_CONST, 0x30 },
    /* 0x26 */ { NCS_CONST, 0x10 },
    /* 0x27 */ { NCS_OPTION, 0 },
    /* 0x28 */ { NCS_CONST, 0x3c },
    /* 0x29 */ { NCS_OPTION, 0 },
    /* 0x2a */ { NCS_OPTION, 0 },
    /* 0x2b */ { NCS_CONST, 0xc },
    /* 0x2c */ { NCS_CONST, 8 },
    /* 0x2d */ { NCS_CONST, 0x14 },
    /* 0x2e */ { NCS_OPTION_PLUS, 0xc },
    /* 0x2f */ { NCS_CONST, 8 },
    /* 0x30 */ { NCS_CONST, 4 },
    /* 0x31 */ { NCS_OPTION, 0 },
    /* 0x32 */ { NCS_CONST, 0x20 },
    /* 0x33 */ { NCS_CONST, 0x1c },
};

/* Invariant: NetGetContentsSize matches the original's jump table for every message type and for
 * option values that exercise the "+ option" and odd-size rounding paths. The gameplay message
 * (type 0x1b) used to fall through to 4 bytes although SendGameplay* write 0x18 bytes of contents. */
static void test_net_get_contents_size_matches_jump_table(void) {
    static const int options[] = { 0, 1, 2, 6, 0x21 };
    int type;
    size_t o;
    char name[64];

    for (type = 0; type < 0x34; type++) {
        for (o = 0; o < sizeof(options) / sizeof(options[0]); o++) {
            int option = options[o];
            int want;

            switch (gNet_contents_size_table[type].kind) {
            case NCS_OPTION:
                want = option;
                break;
            case NCS_OPTION_PLUS:
                want = option + gNet_contents_size_table[type].value;
                break;
            case NCS_BY_OPTION:
                if (option > 2) {
                    continue; /* the original reads an uninitialised stack byte here */
                }
                want = option == 0 ? 0x18 : (option == 1 ? 0x24 : 0x3c);
                break;
            default:
                want = gNet_contents_size_table[type].value;
                break;
            }
            want += want & 1;
            snprintf(name, sizeof(name), "NetGetContentsSize(0x%02x, %d)", type, option);
            expect_int(name, NetGetContentsSize((tU8)type, option), want);
        }
    }
    expect_int("NetGetContentsSize(0x34) default", NetGetContentsSize(0x34, 0), 4);
    expect_int("NetGetContentsSize(0xff) default", NetGetContentsSize(0xff, 99), 4);
}

/* Hands the message allocator small private pools (the game builds them in NetInitialise). */
static void SetUpNetMessagePools(void) {
    int i;

    gMessage_header_size = 0;
    gMin_messages = calloc(MIN_MESSAGES_CAPACITY, sizeof(tMin_message));
    gMid_messages = calloc(MID_MESSAGES_CAPACITY, sizeof(tMid_message));
    gMax_messages = calloc(MAX_MESSAGES_CAPACITY, sizeof(tMax_message));
    for (i = 0; i < MIN_MESSAGES_CAPACITY; i++) {
        ((tNet_message*)gMin_messages[i].buffer)->contents.raw.header.type = eNetMsg_none;
    }
    for (i = 0; i < MID_MESSAGES_CAPACITY; i++) {
        ((tNet_message*)gMid_messages[i].buffer)->contents.raw.header.type = eNetMsg_none;
    }
    for (i = 0; i < MAX_MESSAGES_CAPACITY; i++) {
        ((tNet_message*)gMax_messages[i].buffer)->contents.raw.header.type = eNetMsg_none;
    }
}

static void TearDownNetMessagePools(void) {
    free(gMin_messages);
    free(gMid_messages);
    free(gMax_messages);
    gMin_messages = NULL;
    gMid_messages = NULL;
    gMax_messages = NULL;
}

/* Invariant: a guaranteed message is "contents, then a type-5 trailer": the allocation covers the
 * header (0x18), the contents and the 4-byte trailer, the header carries the 0xff guarantee marker, and
 * the trailer sits straight after the contents. The five ints SendGameplay stores at message + 0x1c
 * .. 0x2f must fit inside the allocation (type 0x1b used to be sized 4, a heap overflow). */
static void test_net_build_guaranteed_message(void) {
    static const struct {
        tU8 type;
        int option;
        int contents;
    } cases[] = { { 0x1b, 0, 0x18 }, { 0x0c, 0, 0xf6 }, { 0x16, 0, 0x14 }, { 0x10, 40, 40 }, { 0x1a, 2, 0x3c } };
    size_t c;
    char name[64];

    SetUpNetMessagePools();
    for (c = 0; c < sizeof(cases) / sizeof(cases[0]); c++) {
        tNet_message* m = NetBuildGuaranteedMessage(cases[c].type, cases[c].option);
        tU8* contents;
        int total;

        snprintf(name, sizeof(name), "build type 0x%02x", cases[c].type);
        expect_int(name, m != NULL, 1);
        if (m == NULL) {
            continue;
        }
        contents = (tU8*)&m->contents;
        total = 0x18 + cases[c].contents + 4;
        expect_int("guarantee marker", m->header.field_0x14, 0xff);
        expect_int("total size", m->header.field_0x16, total);
        expect_int("contents size byte", contents[0], cases[c].contents);
        expect_int("contents type byte", contents[1], cases[c].type);
        expect_int("trailer size byte", contents[cases[c].contents], 4);
        expect_int("trailer type byte", contents[cases[c].contents + 1], 5);
    }

    /* The gameplay chunk's last int ends at message + 0x30, inside the 0x34 byte allocation. */
    {
        tNet_message* m = NetBuildGuaranteedMessage(0x1b, 0);

        expect_int("gameplay message holds its five ints", m != NULL && m->header.field_0x16 >= 0x30, 1);
        if (m != NULL) {
            expect_int("gameplay total size", m->header.field_0x16, 0x34);
        }
    }
    TearDownNetMessagePools();
}

/* Invariant: both sorts put players still in the game before those who left, and break score ties by
 * last_score_index (the first player to reach the score wins). Left players order by out_of_game.
 * Ascending sorts by score up, descending by score down. */
static void test_net_sort_net_scores(void) {
    struct {
        int player_index;
        int score;
        int out_of_game;
    } e[6];
    int i;
    int saved_index[12];

    for (i = 0; i < 12; i++) {
        saved_index[i] = gNet_players[i].last_score_index;
        gNet_players[i].last_score_index = 100 - i;
    }
    /* [0] in game, score 5 ; [1] in game, score 9 ; [2] in game, score 5 (same as [0]) ;
     * [3] left at 10 ; [4] left at 20 ; [5] in game, score -3 */
    e[0].player_index = 0; e[0].score = 5;  e[0].out_of_game = 0;
    e[1].player_index = 1; e[1].score = 9;  e[1].out_of_game = 0;
    e[2].player_index = 2; e[2].score = 5;  e[2].out_of_game = 0;
    e[3].player_index = 3; e[3].score = 50; e[3].out_of_game = 10;
    e[4].player_index = 4; e[4].score = 60; e[4].out_of_game = 20;
    e[5].player_index = 5; e[5].score = -3; e[5].out_of_game = 0;

    expect_int("asc: lower score first", SortNetScoresAscending(&e[5], &e[0]) < 0, 1);
    expect_int("asc: higher score last", SortNetScoresAscending(&e[1], &e[0]) > 0, 1);
    expect_int("desc: higher score first", SortNetScoresDescending(&e[1], &e[0]) < 0, 1);
    expect_int("desc: lower score last", SortNetScoresDescending(&e[5], &e[0]) > 0, 1);
    expect_int("asc: score 5 tie by last_score_index (0 has the larger index)", SortNetScoresAscending(&e[0], &e[2]),
        gNet_players[0].last_score_index - gNet_players[2].last_score_index);
    expect_int("desc: same tie rule", SortNetScoresDescending(&e[0], &e[2]),
        gNet_players[0].last_score_index - gNet_players[2].last_score_index);
    expect_int("asc: in game before left", SortNetScoresAscending(&e[1], &e[3]), -2147483647);
    expect_int("asc: left after in game", SortNetScoresAscending(&e[3], &e[1]), 0x7fffffff);
    expect_int("desc: in game before left", SortNetScoresDescending(&e[1], &e[3]), -2147483647);
    expect_int("desc: left after in game", SortNetScoresDescending(&e[3], &e[1]), 0x7fffffff);
    expect_int("both left: earlier departure first", SortNetScoresAscending(&e[3], &e[4]), -10);
    expect_int("both left: same for descending", SortNetScoresDescending(&e[4], &e[3]), 10);

    qsort(e, 6, sizeof(e[0]), SortNetScoresDescending);
    expect_int("desc order [0] best", e[0].player_index, 1);
    expect_int("desc order [3] lowest in game", e[3].player_index, 5);
    expect_int("desc order [4] first to leave", e[4].player_index, 3);
    expect_int("desc order [5] last to leave", e[5].player_index, 4);
    qsort(e, 6, sizeof(e[0]), SortNetScoresAscending);
    expect_int("asc order [0] lowest", e[0].player_index, 5);
    expect_int("asc order [3] best in game", e[3].player_index, 1);
    expect_int("asc order [4] first to leave", e[4].player_index, 3);

    for (i = 0; i < 12; i++) {
        gNet_players[i].last_score_index = saved_index[i];
    }
}

/* Invariant: AddToGuaranteeList stamps the guarantee number after the message contents, numbers
 * entries from 1 (0 is skipped when the counter wraps), copies the 14-byte transport address, and when the
 * list is full it recycles the oldest 10 entries plus any run of entries sharing the tenth's message,
 * shifting the rest down. The recycled messages are marked free (type 0xff). */
static void test_net_add_to_guarantee_list(void) {
    static const tU8 address[14] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 };
    tNet_message* a;
    tNet_message* many[40];
    tGuaranteed_message saved[200];
    int saved_next = gNext_guarantee;
    tU16 saved_number = gGuarantee_number;
    int i;

    memcpy(saved, gGuarantee_list, sizeof(saved));
    SetUpNetMessagePools();

    gNext_guarantee = 0;
    gGuarantee_number = 0xffff;
    a = NetBuildGuaranteedMessage(0x0c, 0);
    AddToGuaranteeList(a, (void*)address, 77, NULL);
    expect_int("entry added", gNext_guarantee, 1);
    expect_ptr("entry message", gGuarantee_list[0].message, a);
    expect_int("entry number stored after contents",
        *(tU16*)((tU8*)&a->contents + ((tU8*)&a->contents)[0] + 2), 0xffff);
    expect_int("entry number field", gGuarantee_list[0].field_0x2c, 0xffff);
    expect_int("counter wraps past 0 to 1", gGuarantee_number, 1);
    expect_int("entry resend period", (int)gGuarantee_list[0].resend_period, 100);
    expect_int("entry resend time is send + 100", (int)(gGuarantee_list[0].next_resend_time - gGuarantee_list[0].send_time), 100);
    expect_int("entry has address", gGuarantee_list[0].field_0x30, 1);
    expect_int("entry address copied", memcmp(gGuarantee_list[0].pd_address, address, 14), 0);
    expect_int("entry local id", (int)gGuarantee_list[0].local_id, 77);
    expect_int("entry not yet received", (int)gGuarantee_list[0].recieved, 0);

    AddToGuaranteeList(NetBuildGuaranteedMessage(0x0c, 0), NULL, 5, NULL);
    expect_int("second entry added", gNext_guarantee, 2);
    expect_int("second entry has no address", gGuarantee_list[1].field_0x30, 0);
    expect_int("second entry number", gGuarantee_list[1].field_0x2c, 1);

    /* Full list, all messages distinct: the oldest 10 are recycled. */
    for (i = 0; i < 40; i++) {
        many[i] = NetBuildGuaranteedMessage(0x0c, 0);
    }
    memset(gGuarantee_list, 0, sizeof(gGuarantee_list));
    for (i = 0; i < 200; i++) {
        gGuarantee_list[i].message = many[i % 40];
        gGuarantee_list[i].field_0x2c = (undefined2)(1000 + i);
    }
    /* Make every entry's message distinct from its neighbours (i % 40 differs for adjacent i). */
    gNext_guarantee = 200;
    {
        tNet_message* last = NetBuildGuaranteedMessage(0x0c, 0);

        AddToGuaranteeList(last, NULL, 9, NULL);
        expect_int("full list: 10 recycled, 1 added", gNext_guarantee, 191);
        for (i = 0; i < 10; i++) {
            expect_int("full list: recycled message is marked free", ((tU8*)&many[i]->contents)[1], eNetMsg_none);
        }
        expect_int("full list: survivor message untouched", ((tU8*)&many[10]->contents)[1], 0x0c);
        expect_int("full list: entry 10 moved to front", gGuarantee_list[0].field_0x2c, 1010);
        expect_ptr("full list: new entry last", gGuarantee_list[190].message, last);
    }
    {
        /* Entries 9..13 share one message: all of them go (the run is consumed up to its last element). */
        tNet_message* shared = many[0];
        tNet_message* tenth;

        memset(gGuarantee_list, 0, sizeof(gGuarantee_list));
        for (i = 0; i < 200; i++) {
            gGuarantee_list[i].message = many[1 + (i % 39)];
            gGuarantee_list[i].field_0x2c = (undefined2)(2000 + i);
        }
        for (i = 9; i <= 13; i++) {
            gGuarantee_list[i].message = shared;
        }
        gNext_guarantee = 200;
        tenth = NetBuildGuaranteedMessage(0x0c, 0);
        AddToGuaranteeList(tenth, NULL, 9, NULL);
        expect_int("shared-message run recycled with the oldest ten", gNext_guarantee, 200 - 14 + 1);
        expect_int("shared-message run: next survivor moved to front", gGuarantee_list[0].field_0x2c, 2014);
    }
    {
        /* Every entry shares a message: the whole list goes, and the scan must not read past entry 199. */
        tNet_message* only = NetBuildGuaranteedMessage(0x0c, 0);
        tNet_message* fresh;

        for (i = 0; i < 200; i++) {
            gGuarantee_list[i].message = only;
        }
        gNext_guarantee = 200;
        fresh = NetBuildGuaranteedMessage(0x0c, 0);
        AddToGuaranteeList(fresh, NULL, 9, NULL);
        expect_int("all-shared list is emptied then refilled", gNext_guarantee, 1);
        expect_ptr("all-shared list new entry", gGuarantee_list[0].message, fresh);
    }

    memcpy(gGuarantee_list, saved, sizeof(saved));
    gNext_guarantee = saved_next;
    gGuarantee_number = saved_number;
    TearDownNetMessagePools();
}

#if defined(_M_IX86) && defined(C2_HAVE_ASM_NET_LEAVES)
/* ---- C-vs-asm bench for the network leaves (asm_net_leaves.c from regen_asm_net_leaves.sh) ----
 * NOT RUN in CI: needs an x86 MSVC build and the original CARMA2_HW.EXE to generate asm_net_leaves.c. The portable
 * companion tests above run everywhere. */
extern int ASM_RelocateJumpTables(void);
extern int CALL_ASM_NetGetContentsSize(int pType, int pOption);
extern int CALL_ASM_SortNetScoresAscending(int pUnused1, int pUnused2, const void* pFirst, const void* pSecond);
extern int CALL_ASM_SortNetScoresDescending(int pUnused1, int pUnused2, const void* pFirst, const void* pSecond);
extern int C2_HOOK_CDECL SortNetScoresAscending(const void* pFirst, const void* pSecond);
extern int C2_HOOK_CDECL SortNetScoresDescending(const void* pFirst, const void* pSecond);

/* Invariant: the C NetGetContentsSize returns exactly the original's size for every message type and
 * option, and both score comparators return the original's value (not just its sign) for random
 * in-game / left-the-game mixes. */
static void test_asm_net_leaves(void) {
    static const int options[] = { 0, 1, 2, 3, 4, 5, 9, 100 };
    typedef struct {
        int player_index;
        int score;
        int out_of_game;
    } tEntry;
    int type;
    int o;
    int i;
    int saved_index[12];

    expect_int("jump tables relocated", ASM_RelocateJumpTables(), 0);

    for (type = 0; type <= 0x33; type++) {
        for (o = 0; o < (int)(sizeof(options) / sizeof(options[0])); o++) {
            int option = options[o];
            char name[48];

            /* option arms of 0x1a only define 0..2 (the original aborts otherwise) */
            if (type == 0x1a && option > 2) {
                continue;
            }
            snprintf(name, sizeof(name), "NetGetContentsSize(0x%x, %d)", type, option);
            expect_int(name, NetGetContentsSize((tU8)type, option), CALL_ASM_NetGetContentsSize(type, option));
        }
    }

    for (i = 0; i < 12; i++) {
        saved_index[i] = gNet_players[i].last_score_index;
        gNet_players[i].last_score_index = (i * 7) % 5;
    }
    srand(99);
    for (i = 0; i < 20000; i++) {
        tEntry a;
        tEntry b;

        a.player_index = rand() % 12;
        b.player_index = rand() % 12;
        a.score = rand() % 7 - 3;
        b.score = rand() % 7 - 3;
        a.out_of_game = (rand() % 3 == 0) ? rand() % 5 + 1 : 0;
        b.out_of_game = (rand() % 3 == 0) ? rand() % 5 + 1 : 0;
        expect_int("SortNetScoresAscending", SortNetScoresAscending(&a, &b), CALL_ASM_SortNetScoresAscending(0, 0, &a, &b));
        expect_int("SortNetScoresDescending", SortNetScoresDescending(&a, &b), CALL_ASM_SortNetScoresDescending(0, 0, &a, &b));
    }
    for (i = 0; i < 12; i++) {
        gNet_players[i].last_score_index = saved_index[i];
    }
}
#endif

/* ---- Opponent portable arithmetic (OpponentFloatDifference / OpponentSqrt, ex-x87 helpers) ---- */

/* Returns the IEEE-754 bit pattern of a double. */
static uint64_t double_bits(double pValue) {
    uint64_t bits;

    memcpy(&bits, &pValue, sizeof(bits));
    return bits;
}

/* Invariant: the float difference is computed in double, so the operands widen exactly and the
 * single subtract is rounded once to 53 bits (not to float). Infinities and NaNs follow IEEE-754
 * (the NaN payload and sign are deliberately not checked: they differ between x87, SSE and ARM). */
static void test_opponent_float_difference(void) {
    float a;
    float b;
    double r;

    a = 5.5f;
    b = 2.25f;
    expect_int("float difference exact", double_bits(OpponentFloatDifference(&a, &b)) == double_bits(3.25), 1);
    expect_int("float difference sign", double_bits(OpponentFloatDifference(&b, &a)) == double_bits(-3.25), 1);

    /* The difference of two floats that is not representable as a float must keep double precision. */
    a = 1.f;
    b = 1.1920929e-7f / 4.f;
    r = OpponentFloatDifference(&a, &b);
    expect_int("float difference not rounded to float", double_bits(r) == double_bits(1.0 - (double)b), 1);
    expect_int("float difference differs from float result", r != (double)(a - b), 1);

    /* 2^-60 is below half an ulp of 1.0 in double (2^-54): round to nearest gives exactly 1. */
    b = 8.67361738e-19f;
    expect_int("float difference rounds once to nearest", double_bits(OpponentFloatDifference(&a, &b)) == double_bits(1.0), 1);

    a = 3.4028235e38f;
    b = -3.4028235e38f;
    r = OpponentFloatDifference(&a, &b);
    expect_int("float difference widens before subtracting", double_bits(r) == double_bits(2.0 * 3.4028234663852886e38), 1);

    a = 0.f;
    b = 0.f;
    expect_int("float difference 0 - 0 is +0", double_bits(OpponentFloatDifference(&a, &b)) == double_bits(0.0), 1);
    a = -0.f;
    expect_int("float difference -0 - 0 is -0", double_bits(OpponentFloatDifference(&a, &b)) == double_bits(-0.0), 1);

    a = INFINITY;
    b = 1.f;
    expect_int("float difference inf - 1 is inf", isinf(OpponentFloatDifference(&a, &b)) && OpponentFloatDifference(&a, &b) > 0, 1);
    b = INFINITY;
    expect_int("float difference inf - inf is NaN", isnan(OpponentFloatDifference(&a, &b)), 1);
    a = NAN;
    b = 1.f;
    expect_int("float difference propagates NaN", isnan(OpponentFloatDifference(&a, &b)), 1);
}

/* Invariant: sqrt is correctly rounded (fsqrt under PC53); special values follow IEEE-754. */
static void test_opponent_sqrt(void) {
    expect_int("sqrt(4) exact", double_bits(OpponentSqrt(4.0)) == double_bits(2.0), 1);
    expect_int("sqrt(0) is +0", double_bits(OpponentSqrt(0.0)) == double_bits(0.0), 1);
    expect_int("sqrt(-0) is -0", double_bits(OpponentSqrt(-0.0)) == double_bits(-0.0), 1);
    expect_int("sqrt(2) correctly rounded", double_bits(OpponentSqrt(2.0)) == UINT64_C(0x3ff6a09e667f3bcd), 1);
    expect_int("sqrt of smallest denormal", double_bits(OpponentSqrt(4.9406564584124654e-324)) == double_bits(2.2227587494850775e-162), 1);
    expect_int("sqrt(inf) is inf", isinf(OpponentSqrt(INFINITY)) && OpponentSqrt(INFINITY) > 0, 1);
    expect_int("sqrt(-1) is NaN", isnan(OpponentSqrt(-1.0)), 1);
    expect_int("sqrt(NaN) is NaN", isnan(OpponentSqrt((double)NAN)), 1);
}

/* ---- WS-P3-F Batch 1: world / oil / graphics / controls / sound / S3 leaves ---- */

/* Invariant: ResetOilSpills clears all 32 oil spill slots' render_style, car,
 * car_actor, and stop_time. */
static void test_oil_spills_reset_and_point_in_spill(void) {
    br_actor actors[32];
    tCar_spec dummy_car;
    br_vector3 pt;
    int i;

    memset(actors, 0, sizeof(actors));
    memset(&dummy_car, 0, sizeof(dummy_car));
    for (i = 0; i < 32; i++) {
        actors[i].render_style = BR_RSTYLE_FACES;
        gOily_spills[i].actor = &actors[i];
        gOily_spills[i].car = &dummy_car;
        gOily_spills[i].car_actor = &actors[i];
        gOily_spills[i].stop_time = 12345u;
    }

    ResetOilSpills();
    for (i = 0; i < 32; i++) {
        expect_int("oil actor render_style reset", actors[i].render_style, BR_RSTYLE_NONE);
        expect_int("oil car reset", gOily_spills[i].car == NULL, 1);
        expect_int("oil car_actor reset", gOily_spills[i].car_actor == NULL, 1);
        expect_int("oil stop_time reset", (int)gOily_spills[i].stop_time, 0);
    }

    /* PointInSpill: scales pPoint by gFloat_0058a46c and compares against actor->t.t.mat.m[3]. */
    actors[0].t.t.mat.m[3][0] = 2.0f;
    actors[0].t.t.mat.m[3][1] = 1.0f;
    actors[0].t.t.mat.m[3][2] = 3.0f;
    gOily_spills[0].current_size = 1.0f; /* range_squared = 1.0 * 0.8 = 0.8 */

    BrVector3Set(&pt, 2.0f / gFloat_0058a46c, 1.0f / gFloat_0058a46c, 3.0f / gFloat_0058a46c);
    expect_int("point at oil center", PointInSpill(&pt, 0), 1);

    BrVector3Set(&pt, (2.0f + 0.5f) / gFloat_0058a46c, (1.0f + 0.05f) / gFloat_0058a46c, (3.0f - 0.5f) / gFloat_0058a46c);
    expect_int("point inside oil radius & height", PointInSpill(&pt, 0), 1);

    BrVector3Set(&pt, (2.0f + 0.95f) / gFloat_0058a46c, 1.0f / gFloat_0058a46c, 3.0f / gFloat_0058a46c);
    expect_int("point outside oil X", PointInSpill(&pt, 0), 0);

    BrVector3Set(&pt, 2.0f / gFloat_0058a46c, 1.0f / gFloat_0058a46c, (3.0f - 0.95f) / gFloat_0058a46c);
    expect_int("point outside oil Z", PointInSpill(&pt, 0), 0);

    BrVector3Set(&pt, 2.0f / gFloat_0058a46c, (1.0f + 0.15f) / gFloat_0058a46c, 3.0f / gFloat_0058a46c);
    expect_int("point outside oil Y (>= 0.1)", PointInSpill(&pt, 0), 0);
}

/* Invariant: DistanceFromPlane computes |dot(pPos, n) + d| / |n|^2, and
 * CalcMapCheckpoint applies gCurrent_race.map_transformation to checkpoint pos. */
static void test_graphics_plane_and_map_checkpoint(void) {
    br_vector3 pos;
    tRace_info saved_race;

    BrVector3Set(&pos, 3.f, 4.f, 5.f);
    expect_near("DistanceFromPlane axis plane", DistanceFromPlane(&pos, 0.f, 0.f, 1.f, 0.f, -10.f), 6.f);
    /* (1*3 + 2*4 + 2*5 - 3) / (1+4+4) = 18 / 9 = 2 */
    expect_near("DistanceFromPlane general plane", DistanceFromPlane(&pos, 0.f, 1.f, 2.f, 2.f, -3.f), 2.f);
    /* Negative side is returned as non-negative magnitude. */
    expect_near("DistanceFromPlane negative side abs", DistanceFromPlane(&pos, 0.f, 1.f, 2.f, 2.f, -39.f), 2.f);

    saved_race = gCurrent_race;
    memset(&gCurrent_race, 0, sizeof(gCurrent_race));
    BrMatrix34Identity(&gCurrent_race.map_transformation);
    gCurrent_race.map_transformation.m[0][0] = 2.f;
    gCurrent_race.map_transformation.m[1][1] = 0.5f;
    gCurrent_race.map_transformation.m[3][0] = 100.f;
    gCurrent_race.map_transformation.m[3][1] = 50.f;
    BrVector3Set(&gCurrent_race.checkpoints[2].pos, 10.f, 20.f, 5.f);
    CalcMapCheckpoint(NULL, 2, 0, 0);
    expect_near("CalcMapCheckpoint x", gCurrent_race.checkpoints[2].map_position.v[0], 120.f);
    expect_near("CalcMapCheckpoint y", gCurrent_race.checkpoints[2].map_position.v[1], 60.f);
    gCurrent_race = saved_race;
}

/* Invariant: LollipopizeActor rotates subject_actor around the selected world
 * axis to face ref_to_world's translation via BrMatrix34Pre, preserving a
 * unit determinant right-handed basis. */
static void test_lollipopize_actor(void) {
    br_actor* saved_non_track;
    br_actor non_track;
    br_actor subject;
    br_matrix34 ref_to_world;

    saved_non_track = gNon_track_actor;
    memset(&non_track, 0, sizeof(non_track));
    memset(&subject, 0, sizeof(subject));
    BrMatrix34Identity(&non_track.t.t.mat);
    non_track.t.type = BR_TRANSFORM_MATRIX34;
    subject.parent = &non_track;
    subject.t.type = BR_TRANSFORM_MATRIX34;
    BrMatrix34Identity(&subject.t.t.mat);
    BrVector3Set((br_vector3*)subject.t.t.mat.m[3], 0.f, 0.f, 0.f);
    gNon_track_actor = &non_track;

    BrMatrix34Identity(&ref_to_world);
    BrVector3Set((br_vector3*)ref_to_world.m[3], 10.f, 0.f, 0.f);
    LollipopizeActor(&subject, &ref_to_world, eLollipop_y_match);
    /* Y column stays (0,1,0); Z faces +X (1,0,0); X = cross(Y, Z) or cross(ref, Y). */
    expect_near("lollipop Y col x", subject.t.t.mat.m[0][1], 0.f);
    expect_near("lollipop Y col y", subject.t.t.mat.m[1][1], 1.f);
    expect_near("lollipop Y col z", subject.t.t.mat.m[2][1], 0.f);
    expect_near("lollipop Z col length",
        subject.t.t.mat.m[0][2] * subject.t.t.mat.m[0][2]
        + subject.t.t.mat.m[1][2] * subject.t.t.mat.m[1][2]
        + subject.t.t.mat.m[2][2] * subject.t.t.mat.m[2][2], 1.f);

    BrMatrix34Identity(&subject.t.t.mat);
    BrVector3Set((br_vector3*)ref_to_world.m[3], 0.f, 5.f, 5.f);
    LollipopizeActor(&subject, &ref_to_world, eLollipop_x_match);
    expect_near("lollipop X col x", subject.t.t.mat.m[0][0], 1.f);
    expect_near("lollipop X col y", subject.t.t.mat.m[1][0], 0.f);
    expect_near("lollipop X col z", subject.t.t.mat.m[2][0], 0.f);

    BrMatrix34Identity(&subject.t.t.mat);
    BrVector3Set((br_vector3*)ref_to_world.m[3], 3.f, 4.f, 0.f);
    LollipopizeActor(&subject, &ref_to_world, eLollipop_z_match);
    expect_near("lollipop Z col x", subject.t.t.mat.m[0][2], 0.f);
    expect_near("lollipop Z col y", subject.t.t.mat.m[1][2], 0.f);
    expect_near("lollipop Z col z", subject.t.t.mat.m[2][2], 1.f);

    gNon_track_actor = saved_non_track;
}

/* Invariant: FindNearestPed is a no-op when gPed_count == 0, picks the closest
 * pedestrian within 1e7 squared units, and writes sentinel 0x4b189680 when all
 * pedestrians are >= 1e7 squared units away. */
static void test_find_nearest_ped(void) {
    tPedestrian peds[3];
    tPedestrian* saved_array = gPedestrian_array;
    int saved_count = gPed_count;
    int saved_sel = gSelected_ped;
    int saved_near = gPed_nearness;
    br_vector3 saved_car_pos = gProgram_state.current_car.pos;

    memset(peds, 0, sizeof(peds));
    BrVector3Set(&gProgram_state.current_car.pos, 10.f, 0.f, 0.f);

    gPedestrian_array = peds;
    gPed_count = 0;
    gSelected_ped = 77;
    gPed_nearness = 0;
    FindNearestPed();
    expect_int("empty ped list leaves gSelected_ped", gSelected_ped, 77);
    expect_int("empty ped list leaves gPed_nearness", gPed_nearness, 0);

    BrVector3Set(&peds[0].pos, 20.f, 0.f, 0.f);  /* dist^2 = 100 */
    BrVector3Set(&peds[1].pos, 12.f, 1.f, 2.f);  /* dist^2 = 9 */
    BrVector3Set(&peds[2].pos, 15.f, 0.f, 0.f);  /* dist^2 = 25 */
    gPed_count = 3;
    FindNearestPed();
    expect_int("nearest ped index", gSelected_ped, 1);
    expect_int("ped nearness set", gPed_nearness, 1);

    BrVector3Set(&peds[0].pos, 10000.f, 0.f, 0.f); /* dist^2 > 1e7 */
    gPed_count = 1;
    FindNearestPed();
    expect_int("far ped fallback sentinel", gSelected_ped, 0x4b189680);
    expect_int("far ped nearness set", gPed_nearness, 1);

    gPedestrian_array = saved_array;
    gPed_count = saved_count;
    gSelected_ped = saved_sel;
    gPed_nearness = saved_near;
    gProgram_state.current_car.pos = saved_car_pos;
}

/* Invariant: FoundSoundSource parses 2-digit track generator indices from
 * actor->model->identifier, selects fx2_noncar when type==noncar && id[3]=='!',
 * and caps collection at 20 (0x14) entries. */
static void test_found_sound_source(void) {
    tTrackSoundGenerator generators[16];
    tEnvironment_sound_generator_info entries[22];
    tEnvironment_sound_generator_vector vec;
    tTrackSoundGenerator* saved_gens = gProgram_state.track_sound_generators;
    br_actor actor;
    br_model model;

    memset(generators, 0, sizeof(generators));
    memset(entries, 0, sizeof(entries));
    memset(&actor, 0, sizeof(actor));
    memset(&model, 0, sizeof(model));

    generators[12].type = kSoundGeneratorType_noncar;
    generators[12].fx.sound_alternatives[0] = 111;
    generators[12].fx2_noncar.sound_alternatives[0] = 222;
    generators[3].type = kSoundGeneratorType_actor;
    generators[3].fx.sound_alternatives[0] = 333;
    generators[3].fx2_noncar.sound_alternatives[0] = 444;

    gProgram_state.track_sound_generators = generators;
    vec.count = 0;
    vec.sources = entries;

    model.identifier = "&12SRC";
    actor.model = &model;
    actor.identifier = "SND_A";
    BrVector3Set(&actor.t.t.translate.t, 1.f, 2.f, 3.f);
    FoundSoundSource(&actor, &vec);
    expect_int("count incremented to 1", vec.count, 1);
    expect_int("noncar normal chooses fx", entries[0].soundfx.sound_alternatives[0], 111);
    expect_near("copied actor pos x", entries[0].pos.v[0], 1.f);

    actor.identifier = "SND!A";
    FoundSoundSource(&actor, &vec);
    expect_int("noncar '!' chooses fx2_noncar", entries[1].soundfx.sound_alternatives[0], 222);

    model.identifier = "&03SRC";
    actor.identifier = "SND!A";
    FoundSoundSource(&actor, &vec);
    expect_int("non-noncar '!' still chooses fx", entries[2].soundfx.sound_alternatives[0], 333);

    vec.count = 0x14;
    FoundSoundSource(&actor, &vec);
    expect_int("cap at 0x14 entries", vec.count, 0x14);

    gProgram_state.track_sound_generators = saved_gens;
}

/* Invariant: S3GetDescriptorByID walks descriptors and follows low_memory_alternative,
 * and S3CheckWavHeader validates RIFF/WAVE headers, skips non-fmt/data chunks, and
 * rejects truncated fmt or missing data chunks. */
static void test_s3_descriptor_and_wav_header(void) {
    tS3_state saved_state = gS3_state;
    tS3_descriptor d1;
    tS3_descriptor d2;
    tS3_descriptor d3;
    struct {
        tS3_riff_chunk_header riff_header;
        char wave_magic[4];
        tS3_riff_chunk_header fmt_hdr;
        tS3_wav_chunk_info_header fmt_body;
        tS3_riff_chunk_header junk_hdr;
        br_uint_8 junk_data[4];
        tS3_riff_chunk_header data_hdr;
        br_uint_8 samples[8];
    } wav;
    tS3_wav_chunk_info_header* out_fmt = NULL;
    void* out_samples = NULL;
    int out_size = 0;

    memset(&d1, 0, sizeof(d1));
    memset(&d2, 0, sizeof(d2));
    memset(&d3, 0, sizeof(d3));
    d1.sample_id = 10;
    d1.low_memory_alternative = -1;
    d1.next = &d2;
    d2.sample_id = 20;
    d2.low_memory_alternative = 30;
    d2.next = &d3;
    d3.sample_id = 30;
    d3.low_memory_alternative = -1;
    gS3_state.descriptors = &d1;

    expect_int("find direct descriptor", S3GetDescriptorByID(10) == &d1, 1);
    expect_int("follow low_memory_alternative", S3GetDescriptorByID(20) == &d3, 1);
    expect_int("missing descriptor returns NULL", S3GetDescriptorByID(999) == NULL, 1);

    memset(&wav, 0, sizeof(wav));
    memcpy(wav.riff_header.magic, "RIFF", 4);
    wav.riff_header.chunk_size = (br_uint_32)(sizeof(wav) - sizeof(tS3_riff_chunk_header));
    memcpy(wav.wave_magic, "WAVE", 4);
    memcpy(wav.fmt_hdr.magic, "fmt ", 4);
    wav.fmt_hdr.chunk_size = sizeof(tS3_wav_chunk_info_header);
    wav.fmt_body.type_format = 1;
    wav.fmt_body.number_of_channels = 2;
    wav.fmt_body.sample_rate = 22050;
    wav.fmt_body.bits_per_sample = 16;
    memcpy(wav.junk_hdr.magic, "JUNK", 4);
    wav.junk_hdr.chunk_size = sizeof(wav.junk_data);
    memcpy(wav.data_hdr.magic, "data", 4);
    wav.data_hdr.chunk_size = sizeof(wav.samples);

    expect_int("valid WAV header succeeds",
        S3CheckWavHeader((tS3_wav_file*)&wav, &out_fmt, &out_samples, &out_size), 1);
    expect_int("WAV fmt pointer", out_fmt == &wav.fmt_body, 1);
    expect_int("WAV samples pointer", out_samples == wav.samples, 1);
    expect_int("WAV sample size", out_size, (int)sizeof(wav.samples));

    /* Truncated fmt chunk fails. */
    wav.fmt_hdr.chunk_size = 8;
    expect_int("truncated fmt chunk fails",
        S3CheckWavHeader((tS3_wav_file*)&wav, &out_fmt, &out_samples, &out_size), 0);
    wav.fmt_hdr.chunk_size = sizeof(tS3_wav_chunk_info_header);

    /* Bad WAVE magic fails and clears outputs. */
    memcpy(wav.wave_magic, "NOPE", 4);
    expect_int("bad WAVE magic fails",
        S3CheckWavHeader((tS3_wav_file*)&wav, &out_fmt, &out_samples, &out_size), 0);
    expect_int("failed check clears fmt", out_fmt == NULL, 1);
    expect_int("failed check clears samples", out_samples == NULL, 1);
    expect_int("failed check clears size", out_size, 0);

    gS3_state = saved_state;
}

#if defined(_M_IX86) && defined(C2_HAVE_ASM_WAVE4_F_ELEM)
/* Differential bench for WS-P3-F Batch 1 common/S3 leaves (asm_wave4_f_elem.c).
 * NOT RUN in non-x86 / no-EXE builds; regenerate with sh src/carma2/tests/regen_asm_wave4_f.sh. */
void CALL_ASM_ResetOilSpills(void);
int CALL_ASM_PointInSpill(br_vector3* pPoint, int pIndex);
br_scalar CALL_ASM_DistanceFromPlane(br_vector3* pPos, br_scalar arg2, br_scalar pA, br_scalar pB, br_scalar pC, br_scalar pD);
void CALL_ASM_CalcMapCheckpoint(br_pixelmap* pMap, int pCheckpoint, tU32 pTime, int pTarget);
void CALL_ASM_LollipopizeActor(br_actor* pSubject_actor, br_matrix34* ref_to_world, tLollipop_mode pWhich_axis);
void CALL_ASM_FindNearestPed(void);
intptr_t CALL_ASM_FoundSoundSource(br_actor* pActor, void* pContext);
tS3_descriptor* CALL_ASM_S3GetDescriptorByID(int pSample_id);
int CALL_ASM_S3CheckWavHeader(tS3_wav_file* pWav_buffer, tS3_wav_chunk_info_header** pWav_format_info_header, void** pSamples, int* pSample_size);

static void test_asm_wave4_f_elem(void) {
    br_vector3 pos;
    br_actor oil_actors[32];
    tCar_spec dummy_car;
    int i;

    memset(oil_actors, 0, sizeof(oil_actors));
    memset(&dummy_car, 0, sizeof(dummy_car));
    for (i = 0; i < 32; i++) {
        oil_actors[i].render_style = BR_RSTYLE_FACES;
        gOily_spills[i].actor = &oil_actors[i];
        gOily_spills[i].car = &dummy_car;
        gOily_spills[i].car_actor = &oil_actors[i];
        gOily_spills[i].stop_time = 99u;
    }
    CALL_ASM_ResetOilSpills();
    for (i = 0; i < 32; i++) {
        expect_int("asm ResetOilSpills render_style", oil_actors[i].render_style, BR_RSTYLE_NONE);
        expect_int("asm ResetOilSpills stop_time", (int)gOily_spills[i].stop_time, 0);
    }

    oil_actors[0].t.t.mat.m[3][0] = 1.f;
    oil_actors[0].t.t.mat.m[3][1] = 2.f;
    oil_actors[0].t.t.mat.m[3][2] = 3.f;
    gOily_spills[0].current_size = 2.f;
    BrVector3Set(&pos, 1.f / gFloat_0058a46c, 2.f / gFloat_0058a46c, 3.f / gFloat_0058a46c);
    expect_int("asm PointInSpill match", CALL_ASM_PointInSpill(&pos, 0), PointInSpill(&pos, 0));
    expect_near("asm DistanceFromPlane match",
        CALL_ASM_DistanceFromPlane(&pos, 0.f, 1.f, 2.f, 2.f, -5.f),
        DistanceFromPlane(&pos, 0.f, 1.f, 2.f, 2.f, -5.f));
}
#endif

int main(void) {
    test_opponent_float_difference();
    test_opponent_sqrt();
    test_collectible_index();
    test_skid();
    test_pursue_start();
    test_pursue_visibility_classification();
    test_pursue_visibility_apply();
    test_pursue_sight_action();
    test_pursue_trail_step();
    test_pursue_run_switches_to_line_of_sight();
    test_respawn_heading();
    test_respawn_nudge_sequence();
    test_respawn_massage_position();
    test_powerup_icon_material_reset();
    test_env_sound_off();
    test_replay_chunk_lengths();
    test_replay_chunk_round_trip();
    test_replay_single_session();
    test_replay_apply_car_pos();
    test_replay_check_car_pos();
    test_x86_offsets_of_named_fields();
    test_follow_path_with_empty_route();
    test_ai_edit_section_quad();
    test_build_drone_path_node_mesh();
    test_drone_path_node_layout();
    test_cop_init_named_fields();
#if defined(_M_IX86)
    test_x86_cop_field_offsets();
#endif
    test_actor_list_callback();
    test_ped_table_walks();
    test_ped_callbacks();
    test_character_bone_model_ar();
    test_cycle_joystick_index();
    test_net_player_id();
    test_find_next_chunk();
    test_net_get_contents_size_matches_jump_table();
    test_net_build_guaranteed_message();
    test_net_sort_net_scores();
    test_net_add_to_guarantee_list();
    test_oil_spills_reset_and_point_in_spill();
    test_graphics_plane_and_map_checkpoint();
    test_lollipopize_actor();
    test_find_nearest_ped();
    test_found_sound_source();
    test_s3_descriptor_and_wav_header();
#if defined(_M_IX86) && defined(C2_HAVE_ASM_NET_LEAVES)
    test_asm_net_leaves();
#endif
#if defined(_M_IX86) && defined(C2_HAVE_ASM_WAVE4_F_ELEM)
    test_asm_wave4_f_elem();
#endif
    if (g_failed) {
        printf("element tests failed\n");
        return 1;
    }
    printf("element tests passed\n");
    return 0;
}
