#include "smashing.h"

#include "brucetrk.h"
#include "car.h"
#include "crush.h"

#include "displays.h"
#include "errors.h"

#include "explosions.h"

#include "finteray.h"

#include "globvars.h"
#include "globvrpb.h"
#include "graphics.h"
#include "loading.h"
#include "oil.h"
#include "pedestrn.h"
#include "physics.h"
#include "piping.h"
#include "platform.h"
#include "powerups.h"

#include "racemem.h"

#include "replay.h"
#include "sound.h"

#include "structur.h"

#include "utility.h"
#include "world.h"

#include <brender/brender.h>

#include "c2_string.h"

#include "carpocalypse2_macros.h"
#include <math.h>

#include <string.h>

extern const br_scalar gFloat_0058aec0;
extern int gCount_shrapnel_shower_calls;
extern int gUnknown_006b9c60[100];
extern const double gDouble_0058af28;
extern const br_scalar gFloat_0058af30;
extern const br_scalar gFloat_0058af34;
extern const tU32 gSplit_triangle_vertex_orders[6][3];

// GLOBAL: CARMA2_HW 0x0058aec4
const br_scalar gFloat_0058aec4 = 2.384185791015625e-7f;

// GLOBAL: CARMA2_HW 0x0058aec8
const double gDouble_0058aec8 = 1.0;

// GLOBAL: CARMA2_HW 0x0058af38
const br_scalar gFloat_0058af38 = 0.3333333432674408f;

// GLOBAL: CARMA2_HW 0x0058aed8
const double gDouble_0058aed8 = 0.9;

extern const br_scalar gFloat_0058aec0;

// GLOBAL: CARMA2_HW 0x0058af5c
const br_scalar gFLOAT_0058af5c = 0.001f;

// GLOBAL: CARMA2_HW 0x0058af60
const double gDOUBLE_0058af60 = 4.9;

// GLOBAL: CARMA2_HW 0x0058af68
const double gDOUBLE_0058af68 = -0.14492753623188406;

// GLOBAL: CARMA2_HW 0x0058af70
const double gDOUBLE_0058af70 = 9.8;

// GLOBAL: CARMA2_HW 0x0058af78
const double gDOUBLE_0058af78 = 0.0001;

// GLOBAL: CARMA2_HW 0x0058af80
const double gDOUBLE_0058af80 = 10430.378350470453;

// GLOBAL: CARMA2_HW 0x006b78e0
tSmash_vertex gSmash_glass_fragments[200];

// GLOBAL: CARMA2_HW 0x006abee8
br_vector3 gZero_vector__smash;

// GLOBAL: CARMA2_HW 0x0058af40
const double gDOUBLE_0058af40 = 6.9;


// GLOBAL: CARMA2_HW 0x0065fed0
const char* gInitial_smashable_position_type_names[3] = {
    "sphereclumped",
    "boxclumped",
    "actorbased",
};


// GLOBAL: CARMA2_HW 0x0065fee0
const char* gInitial_position_sphere_where[2] = {
    "impact",
    "model",
};

// GLOBAL: CARMA2_HW 0x0065ff08
const tU32 gSplit_triangle_vertex_orders[6][3] = {
    { 0, 1, 2 },
    { 0, 2, 1 },
    { 1, 0, 2 },
    { 1, 2, 0 },
    { 2, 0, 1 },
    { 2, 1, 0 },
};

// GLOBAL: CARMA2_HW 0x0068c898
tSmashable_race_target gSmashable_race_targets[300];

// GLOBAL: CARMA2_HW 0x0074abe0
int gCount_smashable_race_targets;

// GLOBAL: CARMA2_HW 0x006a828c
int gCount_queued_smashes;

// GLOBAL: CARMA2_HW 0x006a82a4
tU32 gLast_munge_smash_edge_triggers;

// GLOBAL: CARMA2_HW 0x006a4430
tPowerup_queue_item gPowerup_queue[50];

// GLOBAL: CARMA2_HW 0x006a4698
tQueued_smash gQueued_smashes[20];

// GLOBAL: CARMA2_HW 0x006b78a0
br_matrix34 gMatrix34_006b78a0;

// GLOBAL: CARMA2_HW 0x006a4688
br_vector3 gVector3_006a4688;

// GLOBAL: CARMA2_HW 0x006a3334
int gINT_006a3334;

// InitGlassFragments

// InitDecals

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL AccumulateRuntimeVariable(int pAddress, int pAmount);
extern void C2_HOOK_FASTCALL ActuallyRepairSmash(tCar_spec* pCar_spec, tCar_crush_smashable_part* pSmashable, int pLevel);
extern void C2_HOOK_FASTCALL ActuallySmashCarPart(tCar_spec* pCar_spec, tCar_crush_smashable_part* pSmashable, int pLevel);
extern void C2_HOOK_FASTCALL AwardTime(tU32 pTime);
extern void C2_HOOK_FASTCALL AwardTime5(tU32 pTime);
extern br_uint_16 C2_HOOK_CDECL BrActorToActorMatrix34();
extern void C2_HOOK_CDECL BrMatrix34ApplyV();
extern void C2_HOOK_CDECL BrMatrix34Identity();
extern void C2_HOOK_CDECL BrMatrix34Post();
extern void C2_HOOK_CDECL BrMatrix34PostRotate();
extern intptr_t C2_HOOK_FASTCALL DRActorEnumRecurse(br_actor* pActor, br_actor_enum_cbfn* callback, void* arg);
extern void C2_HOOK_FASTCALL DRModelUpdateAndKevificateMaterials(br_model* pModel, br_uint_16 pFlags);
extern int C2_HOOK_FASTCALL DRS3StartSound3D(tS3_outlet* pOutlet, int pSound_id, const br_vector3* pInitial_position, const br_vector3* pInitial_velocity, int pRepeats, int pVolume, int pPitch, int pSpeed);
extern void C2_HOOK_FASTCALL DoFancyHeadup(int pIndex);
extern void C2_HOOK_FASTCALL DoFragMovement(tSmash_vertex* pFragment, tU32  pTime, float pDelta_time);
extern void C2_HOOK_FASTCALL EarnCredits(int pAmount);
extern void C2_HOOK_FASTCALL EarnCredits100(int pAmount);
extern void C2_HOOK_FASTCALL Explode(tExplosion_animation* pExplosion_animation, br_actor* pActor, br_bounds3* pBounds, br_vector3* pPos);
extern float C2_HOOK_STDCALL FRandomBetween(float pA, float pB);
extern float C2_HOOK_STDCALL FRandomPosNeg(float pN);
extern void C2_HOOK_FASTCALL FUN_004d9d00(tPhysics_object* pObject, int pMode);
extern intptr_t C2_HOOK_CDECL FUN_004edb20();
extern const char* C2_HOOK_FASTCALL GetMiscString(int pIndex);
extern int C2_HOOK_FASTCALL GetRuntimeVariable(int pAddress);
extern tU32 C2_HOOK_FASTCALL GetTotalTime(void);
extern int C2_HOOK_FASTCALL GotPowerup(tCar_spec* pCar, int pIndex);
extern int C2_HOOK_FASTCALL IRandomBetween(int pA, int pB);
extern void C2_HOOK_FASTCALL MayQueuePowerupRespawn(int pPowerup_index, br_actor* actor);
extern int C2_HOOK_FASTCALL NewTextHeadupSlot2(int pSlot_index, int pFlash_rate, int pLifetime, int pFont_index, const char* pText, int pQueue_it);
extern int C2_HOOK_FASTCALL PointOutOfSight(const br_vector3* pPoint, undefined4 pArg2, br_scalar pMax_distance);
extern void QueueOilSpill2();
extern void C2_HOOK_FASTCALL RaceCompleted(tRace_over_reason pReason);
extern int C2_HOOK_FASTCALL ToggleRuntimeVariable(int pAddress);
extern void C2_HOOK_FASTCALL WorkerShrapnelShower(uintptr_t pOwner, int* pShrapnel_spec, tU32 pSeed, br_vector3* pArg4, br_vector3* pArg5, br_vector3* pArg6, br_actor* pArg7, int pTime, undefined4 pArg9, br_matrix34* pTransform, void* pFragment_owner, br_vector3* pPosition, float pDistance, br_vector3* pArg14, undefined4 pArg15);
extern void C2_HOOK_FASTCALL XZToColumnXZ(tU8* pColumn_x, tU8* pColumn_z, br_scalar pX, br_scalar pZ, tTrack_spec* pTrack_spec);
extern void __cdecl _ftol();
extern int gCount_track_smashable_environment_specs;
extern tRace_info gCurrent_race;
extern tDecal gDecals[50];
extern float gGravity_multiplier;
extern tU32 gINT_00705b70;
extern int gMutant_tail_state;
extern tNet_mode gNet_mode;
extern tNet_game_player_info gNet_players[12];
extern int gNumber_of_net_players;
extern tU32 gPHIL_last_physics_tick;
extern int gPed_676914;
extern tSmashable_item_spec gPowerup_respawn_smashable;
extern tProgram_state gProgram_state;
extern tRepair_animation gRepair_animations[25];
extern int gSize_powerup_queue;
extern tSmash_explosion gSmash_explosions[20];
extern tSmashable_item_spec* gTrack_smashable_environment_specs;
extern br_actor* gUniverse_actor;
extern tS3_outlet* gXXX_outlet;
extern float gYon_squared;
extern br_vector3 gZero_v__car;
#endif
extern int gNumber_of_powerups;
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34ApplyP();
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int gPowerup_respawn_sound_ids[16];
extern void C2_HOOK_FASTCALL ApplyInitialMovement(undefined4* pArg1, br_vector3* pArg2, br_vector3* pArg3, br_vector3* pArg4, float pArg5, br_vector3* pArg6, br_vector3* pArg7, br_vector3* pArg8);
extern float C2_HOOK_FASTCALL BashObject(tPhysics_object* pObject, br_actor* pActor, float pArg3, br_vector3 *pArg4, br_vector3* pArg5, br_vector3* pArg6, int pArg7, int pArg8);
extern void C2_HOOK_CDECL BrMaterialUpdate();
extern void C2_HOOK_CDECL BrMatrix23Identity();
extern void C2_HOOK_CDECL BrModelUpdate();
extern void C2_HOOK_FASTCALL DisableFunkotronic(int pIndex);
extern tNon_car_spec* C2_HOOK_FASTCALL DoPullActorFromWorld(br_actor* actor);
extern int C2_HOOK_FASTCALL FindFacesInBox(tBounds* bnds, tFace_ref* face_list, int max_face, tWorld_callbacks* pWorld_callbacks);
extern tSmash_vertex* C2_HOOK_FASTCALL FindShrapnelFragment(br_model* pModel, tU32 pField_0x18, int pPriority);
extern void C2_HOOK_FASTCALL MakeLiftGoUp(tNon_car_spec* pNon_car);
extern void C2_HOOK_FASTCALL MungeCarMaterials(tCar_spec* pCar, int pInternal_cam);
extern int C2_HOOK_FASTCALL PercentageChance(int pC);
extern void C2_HOOK_FASTCALL PipeSingleSmashTextureChange(tCar_spec* pCar_spec, br_material* pMaterial, br_pixelmap* pTexture);
extern float C2_HOOK_FASTCALL SmashEnvironment(tPhysics_object* pObject, undefined4* pArg2, float pArg3, br_vector3* pArg4, br_vector3* pArg5, br_vector3* pArg6, int pArg7, int pArg8);
extern void __cdecl _chkstk();
extern tActionReplayCameraMode gAction_replay_camera_mode;
extern char gDOUBLE_0058aef8[];
extern char gFLOAT_0058af20[];
extern char gSmashable_triggers_by_identifier[];
extern br_actor* gTrack_actor;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern br_material* gPowerup_respawn_field_0x50;
extern float C2_HOOK_FASTCALL ARGetReplayRate(void);
extern br_actor* C2_HOOK_CDECL BrActorRemove();
extern void C2_HOOK_CDECL BrResFree();
extern char* C2_HOOK_CDECL BrResStrDup();
extern void C2_NORETURN C2_HOOK_FASTCALL PDFatalError(const char* pThe_str);
extern void C2_HOOK_FASTCALL PipeSingleBloodSpurt(uintptr_t pId, undefined4 pArg2, undefined4 pArg3, br_vector3* pArg4, br_vector3* pArg5, br_vector3* pArg6);
extern void C2_HOOK_FASTCALL PipeSingleGibShower(uintptr_t pId, undefined4 pArg2, undefined4 pArg3, undefined4 pArg4, undefined4 pArg5, br_vector3* pArg6, br_vector3* pArg7, br_vector3* pArg8);
extern void C2_HOOK_FASTCALL PipeSingleShrapnelShower(uintptr_t pId, undefined4 pArg2, undefined4 pArg3, uintptr_t pArg4, br_vector3* pArg5, br_vector3* pArg6, float pArg7, br_vector3* pArg8, br_vector3* pArg9, int* pArg10, br_bounds3* pArg11, br_actor* pArg12, br_matrix34* pArg13, br_vector3* pArg14, void* pArg15);
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gDouble_0058af00[];
extern char gDouble_0058af08[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchDouble_0058af00[];
extern char gMatchDouble_0058af08[];
#endif
// FUNCTION: CARMA2_HW 0x004ee550
void C2_HOOK_FASTCALL ReadSmashableInitialPosition(FILE* pFile, tSmashable_initial_position_spec*  pInitial_pos) {
    /* Initial position type */
    pInitial_pos->type = GetALineAndInterpretCommand(pFile, gInitial_smashable_position_type_names, CARPOCALYPSE2_ASIZE(gInitial_smashable_position_type_names));

    switch (pInitial_pos->type) {
        case kInitialSmashablePosition_SphereClumped:
            /* Sphere radius */
            pInitial_pos->position.sphere.radius = GetAScalar(pFile);
            /* Sphere centre */
            pInitial_pos->position.sphere.where = GetALineAndInterpretCommand(pFile, gInitial_position_sphere_where, CARPOCALYPSE2_ASIZE(gInitial_position_sphere_where));
            break;
        case kInitialSmashablePosition_BoxClumped:
            GetThreeFloats(pFile, &pInitial_pos->position.box.v[0], &pInitial_pos->position.box.v[1], &pInitial_pos->position.box.v[2]);
            break;
        default:
            break;
    }
}

// FUNCTION: CARMA2_HW 0x004ee500
void C2_HOOK_FASTCALL ReadSmashableInitialSpeed(FILE* pFile, tSmashable_initial_speed_spec* pInitial_speed) {

    C2_HOOK_BUG_ON(sizeof(tSmashable_initial_speed_spec) != 28);

    /* Min,max speed towards car */
    GetPairOfFloats(pFile, &pInitial_speed->min_speed, &pInitial_speed->max_speed);
    /* Impactee velocity factor */
    pInitial_speed->impactee_velocity_factor = GetAScalar(pFile);
    /* Random velocity (max) */
    pInitial_speed->random_velocity_max = GetAScalar(pFile);
    /* Random up velocity (max) */
    pInitial_speed->random_up_velocity_max = GetAScalar(pFile);
    /* Random normal velocity (max) */
    pInitial_speed->random_normal_velocity_max = GetAScalar(pFile);
    /* Random spin rate (max) */
    pInitial_speed->random_spin_rate_max = GetAScalar(pFile) * 0.1f;
}

// FUNCTION: CARMA2_HW 0x004ee5a0
void C2_HOOK_FASTCALL ReadMinMaxTimeInMilliseconds(FILE* pFile, int* pTimes) {
    float f1;
    float f2;

    /* Min time, Max time */
    GetPairOfFloats(pFile, &f1, &f2);
    pTimes[0] = (int)(1000.0 * f1);
    pTimes[1] = (int)(1000.0 * f2);
}

// FUNCTION: CARMA2_HW 0x004977e0
void C2_HOOK_FASTCALL InitSmashTargets(void) {
    gCount_smashable_race_targets = 0;
}

// FUNCTION: CARMA2_HW 0x004977f0
void C2_HOOK_FASTCALL AddSmashableRaceTarget(br_model* pModel, br_actor* pActor, int pUnknown) {
    C2_HOOK_BUG_ON(sizeof(tSmashable_race_target) != 12);
    if (gCount_smashable_race_targets < (int)CARPOCALYPSE2_ASIZE(gSmashable_race_targets)) {
        gSmashable_race_targets[gCount_smashable_race_targets].model = pModel;
        gSmashable_race_targets[gCount_smashable_race_targets].actor = pActor;
        gSmashable_race_targets[gCount_smashable_race_targets].field_0x8 = pUnknown;
        gCount_smashable_race_targets++;
    }
}

void C2_HOOK_FASTCALL SplondificatalizeIdentifier(br_material* pMaterial, char** ppIdentifier, int pIndex) {
    int len;
    char original_suffix[64];
    char new_identifier[64];
    char* suffix_ptr;

    strcpy(new_identifier, *ppIdentifier);
    len = strlen(new_identifier);
    if (len < 4) {
        sprintf(new_identifier, "Smash material %s has a name that is less than 4 characters long", *ppIdentifier);
        PDFatalError(new_identifier);
    }
    suffix_ptr = new_identifier + len - 4;
    strcpy(original_suffix, suffix_ptr);
    sprintf(suffix_ptr, "        ");
    sprintf(&new_identifier[5], "%cx", '|');
    new_identifier[6] = (char)(pIndex + 1);
    strcat(new_identifier, original_suffix);
    if (strlen(*ppIdentifier) < 12) {
        BrResFree(*ppIdentifier);
        *ppIdentifier = BrResStrDup(pMaterial, new_identifier);
    } else {
        strcpy(*ppIdentifier, new_identifier);
    }
}

#ifdef C2_USE_ASM
#include "asm/game/smashing/004f0bc0_MungeSmashMaterialNames.c"
#else
// FUNCTION: CARMA2_C 0x004f0bc0
void C2_HOOK_FASTCALL MungeSmashMaterialNames(void) {
    int i;
    tSmashable_item_spec* item_spec;

    C2_HOOK_BUG_ON(sizeof(tSmashable_item_spec) != 0x2e0);

    item_spec = gTrack_smashable_environment_specs;
    for (i = 0; i < gCount_track_smashable_environment_specs; i++, item_spec++) {
        if (item_spec->trigger_type == kSmashableTrigger_Material) {
            SplondificatalizeIdentifier(
                item_spec->trigger_object.material,
                &item_spec->trigger_object.material->identifier,
                i);
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/smashing/004eff30_FUN_004eff30.c"
#else
// FUNCTION: CARMA2_C 0x004eff30
void C2_HOOK_FASTCALL FUN_004eff30(tSmash_vertex* pFragment, tU32 pTime, float pDelta_time) {
    float dt;
    float gravity_dt;
    float omega;
    br_actor* actor;
    br_vector3 axis;
    br_vector3 pos;

    dt = pDelta_time * gFLOAT_0058af5c;
    if (dt != gFloat_0058aec0 && !pFragment->field_0x34) {
        gravity_dt = gGravity_multiplier * dt;
        pFragment->actor->t.t.translate.t.v[0] -= pFragment->v.v[0] * dt * (float)gDOUBLE_0058af68;
        pFragment->actor->t.t.translate.t.v[1] -= (pFragment->v.v[1] * dt - gravity_dt * dt * (float)gDOUBLE_0058af60) * (float)gDOUBLE_0058af68;
        pFragment->actor->t.t.translate.t.v[2] -= pFragment->v.v[2] * dt * (float)gDOUBLE_0058af68;
        pFragment->v.v[1] -= dt * gGravity_multiplier * (float)gDOUBLE_0058af70;
        omega = BrVector3Length(&pFragment->omega);
        BrVector3InvScale(&axis, &pFragment->omega, omega);
        if (gDOUBLE_0058af78 <= fabs(dt * omega)) {
            actor = pFragment->actor;
            pos.v[0] = actor->t.t.translate.t.v[0];
            pos.v[1] = actor->t.t.translate.t.v[1];
            pos.v[2] = actor->t.t.translate.t.v[2];
            actor->t.t.translate.t.v[0] = 0.f;
            actor->t.t.translate.t.v[1] = 0.f;
            actor->t.t.translate.t.v[2] = 0.f;
            BrMatrix34PostRotate(&actor->t.t.mat, (br_angle)(long)(omega * dt * gDOUBLE_0058af80), &axis);
            actor->t.t.translate.t.v[0] = pos.v[0];
            actor->t.t.translate.t.v[1] = pos.v[1];
            actor->t.t.translate.t.v[2] = pos.v[2];
        }
    }
    if (pTime < pFragment->field_0x10) {
        pFragment->actor->render_style = BR_RSTYLE_FACES;
    } else {
        pFragment->actor->render_style = BR_RSTYLE_NONE;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/smashing/004f00ca_DoFragMovement.c"
#else
// FUNCTION: CARMA2_C 0x004f00ca
void C2_HOOK_FASTCALL DoFragMovement(tSmash_vertex* pFragment, tU32  pTime, float pDelta_time) {
    if (pTime < pFragment->field_0x10) {
        pFragment->actor->render_style = BR_RSTYLE_FACES;
    } else {
        pFragment->actor->render_style = BR_RSTYLE_NONE;
    }
}
#endif

void C2_HOOK_FASTCALL KillFragment(tSmash_vertex* pFragment) {

    BrActorRemove(pFragment->actor);
    pFragment->end_time = 0;
}

#ifdef C2_USE_ASM
#include "asm/game/smashing/004f0150_MungeGlassFragments2.c"
#else
// FUNCTION: CARMA2_C 0x004f0150
void C2_HOOK_FASTCALL MungeGlassFragments2(int pEnd_race) {
    // GLOBAL: CARMA2_HW 0x006a7fc0
    static tU32 prev_glass_munge;
    tU32 the_time;
    float f_prev_glass_munge;
    tSmash_vertex* fragment;
    tU32 field_0x18;
    int i;
    int j;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gSmash_glass_fragments) != 200);
    C2_HOOK_BUG_ON(sizeof(tSmash_vertex) != 0x38);

    the_time = GetTotalTime();
    if (prev_glass_munge != 0) {
        f_prev_glass_munge = (float)the_time - prev_glass_munge;
        for (i = 0; i < CARPOCALYPSE2_ASIZE(gSmash_glass_fragments); i++) {
            fragment = &gSmash_glass_fragments[i];
            if (fragment->end_time != 0) {
                if (!pEnd_race && (the_time < fragment->end_time || (gAction_replay_mode && ARGetReplayRate() <= 0.f)) && the_time >= fragment->field_0xc) {
                    FUN_004eff30(fragment, the_time, f_prev_glass_munge);
                    if (fragment->field_0x34) {
                        fragment->field_0x34 = 0;
                    }
                    fragment->time_last_move = the_time;
                } else {
                    field_0x18 = fragment->field_0x18;

                    if (the_time >= fragment->end_time) {
                        if (!(field_0x18 & 0x80000000)) {
                            PipeSingleShrapnelShower(field_0x18, fragment->time_last_move, 0, 0, NULL, NULL, 0.f, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
                        } else if (field_0x18 & 0x40000000) {
                            PipeSingleGibShower(field_0x18, fragment->time_last_move, 0, 0, 0, NULL, NULL, NULL);
                        } else {
                            PipeSingleBloodSpurt(field_0x18, fragment->time_last_move, 0, NULL, NULL, NULL);
                        }
                    }
                    for (j = 0; j < CARPOCALYPSE2_ASIZE(gSmash_glass_fragments); j++) {
                        if (gSmash_glass_fragments[j].end_time != 0 &&
                                gSmash_glass_fragments[j].field_0x18 == field_0x18) {
                            KillFragment(&gSmash_glass_fragments[j]);
                        }
                    }
                }
            }
        }
    }
    prev_glass_munge = the_time;
}
#endif

void C2_HOOK_FASTCALL MungeAnimationRepairs(void) {
    tU32 the_time;
    tRepair_animation* animation;
    int i;

    the_time = GetTotalTime();
    for (i = 0; i < CARPOCALYPSE2_ASIZE(gRepair_animations); i++) {
        animation = &gRepair_animations[i];
        if (animation->field_0x0 != NULL && the_time - animation->field_0x4 >= 150) {
            tCar_crush_smashable_part* smashable = (tCar_crush_smashable_part*)animation->field_0x0;
            if (smashable->field_0x4c != 0) {
                ActuallyRepairSmash(animation->field_0x8, smashable, smashable->field_0x4c - 1);
                animation->field_0x4 += 150;
            }
            if (smashable->field_0x4c == 0) {
                animation->field_0x0 = NULL;
            }
        }
    }
}

#ifdef C2_USE_ASM
#include "asm/game/smashing/004f00f0_MungeGlassFragments.c"
#else
// FUNCTION: CARMA2_C 0x004f00f0
void C2_HOOK_FASTCALL MungeGlassFragments(void) {
#ifdef CARPOCALYPSE2_MATCHING
    tU32 the_time;
    tRepair_animation* animation;
    int i;

    MungeGlassFragments2(0);
    the_time = GetTotalTime();
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gRepair_animations); i++) {
        animation = &gRepair_animations[i];
        if (animation->field_0x0 != NULL && the_time - animation->field_0x4 >= 150) {
            tCar_crush_smashable_part* smashable = (tCar_crush_smashable_part*)animation->field_0x0;
            if (smashable->field_0x4c != 0) {
                ActuallyRepairSmash(animation->field_0x8, smashable, smashable->field_0x4c - 1);
                animation->field_0x4 += 150;
            }
            if (smashable->field_0x4c == 0) {
                animation->field_0x0 = NULL;
            }
        }
    }
#else
    MungeGlassFragments2(0);
    MungeAnimationRepairs();
#endif
}
#endif

void C2_HOOK_FASTCALL FlushPowerupQueue(void) {
    int i;
    C2_HOOK_BUG_ON(sizeof(tPowerup_queue_item) != 0xc);

    for (i = 0; i < gSize_powerup_queue; i++) {
        GotPowerup(gPowerup_queue[i].car, gPowerup_queue[i].powerup_index);
        MayQueuePowerupRespawn(gPowerup_queue[i].powerup_index, gPowerup_queue[i].actor);
    }
    gSize_powerup_queue = 0;
}

#ifdef C2_USE_ASM
#include "asm/game/smashing/004ed860_QueueNonCarCuboidActivation.c"
#else
// FUNCTION: CARMA2_C 0x004ed860
void C2_HOOK_FASTCALL QueueNonCarCuboidActivation(br_actor* pActor, tNon_car_cuboid_activations* pActivations, void* pContext) {
    tU32 time;
    br_matrix34* matrix;
    int i;
    tNon_car_cuboid_activation* activation;
    tSmash_actor_search_context search;
    br_bounds3 bounds;
    tU32 min_column_x;
    tU32 max_column_x;
    tU32 min_column_z;
    tU32 max_column_z;
    int slot;

    C2_HOOK_BUG_ON(sizeof(tNon_car_cuboid_activation) != 0x40);
    C2_HOOK_BUG_ON(sizeof(tDelayed_non_car) != 0xc0);

    time = GetTotalTime();
    if (pActor == NULL || pActor->identifier == NULL || pActor->identifier[0] != '&') {
        /* pContext is the tPhysics_object that hit the cuboid; x86 +0x8c is its transform_matrix (shifted on x64) */
        matrix = &((tPhysics_object*)pContext)->transform_matrix;
    } else {
        matrix = &pActor->t.t.mat; /* x86 actor+0x2c */
    }
    activation = pActivations->activations;
    for (i = 0; i < pActivations->count_activations; i++, activation++) {
        int column_x;
        int column_z;
        tDelayed_non_car delayed;

        search.count = 0;
        if (activation->field_0x4 == 1) {
            bounds = activation->bounds;
        } else {
            int axis;

            BrMatrix34ApplyP(&bounds.min, &activation->bounds.min, matrix);
            BrMatrix34ApplyP(&bounds.max, &activation->bounds.max, matrix);
            for (axis = 0; axis < 3; axis++) {
                if (bounds.min.v[axis] > bounds.max.v[axis]) {
                    br_scalar value = bounds.min.v[axis];
                    bounds.min.v[axis] = bounds.max.v[axis];
                    bounds.max.v[axis] = value;
                }
            }
        }
        search.bounds = &bounds;
        search.field_0x4 = activation->field_0x8;
        XZToColumnXZ((tU8*)&min_column_x, (tU8*)&min_column_z, bounds.min.v[0], bounds.min.v[2], &gProgram_state.track_spec);
        XZToColumnXZ((tU8*)&max_column_x, (tU8*)&max_column_z, bounds.max.v[0], bounds.max.v[2], &gProgram_state.track_spec);
        column_x = (int)(min_column_x & 0xff);
        if (column_x <= (int)(max_column_x & 0xff)) {
            int column_offset;

            column_offset = column_x * sizeof(tTrack_square);
            do {
                column_z = (int)(min_column_z & 0xff);
                if (column_z <= (int)(max_column_z & 0xff)) {
                    do {
                        tTrack_square* square = (tTrack_square*)((tU8*)gProgram_state.track_spec.columns[column_z] + column_offset);
                        br_actor* column_actor = square->actor_0x0;

                        if (column_actor != NULL && DRActorEnumRecurse(column_actor, FUN_004edb20, &search) != 0) {
                            break;
                        }
                        column_z++;
                    } while (column_z <= (int)(max_column_z & 0xff));
                }
                column_x++;
                column_offset += sizeof(tTrack_square);
            } while (column_x <= (int)(max_column_x & 0xff));
        }
        delayed.field_0x0 = ((tPhysics_object*)pContext)->v;
        /* Row 3 of a br_matrix34 is the translation (x86 byte offset 0x24); index it as a typed row instead of
         * walking raw bytes so the copy cannot depend on struct layout. */
        delayed.field_0xc.v[0] = matrix->m[3][0];
        delayed.field_0xc.v[1] = matrix->m[3][1];
        delayed.field_0xc.v[2] = matrix->m[3][2];
        /* Points at the activation's field_0x24 (x86 byte offset 0x24); tNon_car_cuboid_activation holds no
         * pointers, so the offset is identical on 32- and 64-bit. */
        delayed.field_0x18 = (undefined4*)&activation->field_0x24;
        delayed.count_actions = search.count;
        for (column_x = 0; column_x < delayed.count_actions; column_x++) {
            delayed.actor_time_actions[column_x].actor = search.actors[column_x];
            delayed.actor_time_actions[column_x].time = time + IRandomBetween((tU16)activation->field_0x0, (tU16)activation->field_0x2);
        }
        /* Find the first free delayed-effect slot. tSmash_explosion contains pointers, so its size differs between
         * 32- and 64-bit and must not be walked with hard-coded strides. */
        for (slot = 0; slot < (int)CARPOCALYPSE2_ASIZE(gSmash_explosions); slot++) {
            if (gSmash_explosions[slot].active == 0) {
                break;
            }
        }
        if (slot < (int)CARPOCALYPSE2_ASIZE(gSmash_explosions)) {
            tSmash_explosion* queued;

            queued = &gSmash_explosions[slot];
            queued->type = 0;
            /* `active` is only ever tested against zero. The original stored the 32-bit pContext pointer here;
             * truncating that to int on x64 could yield 0 and leave the slot looking free, so store a flag. */
            queued->active = 1;
            queued->what.non_car = delayed;
        }
    }
}
#endif

/* br_actor_enum_cbfn callback: collects the '&'-prefixed actors whose position lies inside the search bounds.
 * pActor: actor visited by DRActorEnumRecurse. pArg: tSmash_actor_search_context* (void* to match br_actor_enum_cbfn).
 * Returns 0 to keep enumerating, or -1 to stop once the context is full (20 actors). */
// FUNCTION: CARMA2_HW 0x004edb20
intptr_t C2_HOOK_CDECL FUN_004edb20(br_actor* pActor, void* pArg) {
    tSmash_actor_search_context* pContext = (tSmash_actor_search_context*)pArg;
    char* identifier;
    char first_digit;
    br_vector3* position;

    C2_HOOK_BUG_ON(sizeof(*pContext) != 0x58);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmash_actor_search_context, actors, 0x8);

    identifier = pActor->identifier;
    if (identifier != NULL && identifier[0] == '&') {
        position = &pActor->t.t.translate.t;
        if (position->v[0] < pContext->bounds->min.v[0]) {
            return 0;
        }
        if (position->v[1] < pContext->bounds->min.v[1]) {
            return 0;
        }
        if (position->v[2] < pContext->bounds->min.v[2]) {
            return 0;
        }
        if (position->v[0] > pContext->bounds->max.v[0]) {
            return 0;
        }
        if (position->v[1] > pContext->bounds->max.v[1]) {
            return 0;
        }
        if (position->v[2] > pContext->bounds->max.v[2]) {
            return 0;
        }
        first_digit = identifier[1];
        if (first_digit < '0' || first_digit > '9') {
            return 0;
        }
        if (pContext->field_0x4 < 0 || pContext->field_0x4 == identifier[2] - 0x210 + first_digit * 10) {
            if (pContext->count >= 20) {
                return -1;
            }
            pContext->actors[pContext->count] = pActor;
            pContext->count++;
        }
    }
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/smashing/004edbe0_FUN_004edbe0.c"
#else
// FUNCTION: CARMA2_C 0x004edbe0
void C2_HOOK_FASTCALL FUN_004edbe0(tSmashable_item_spec* param_1, tPhysics_object* param_2, tShrapnel_side_effects* param_3, const br_vector3* param_4, float param_5) {
  tU32 now;
  int side_idx;
  int face_idx;
  int face_count;
  tBounds local_bounds;
  tFace_ref face_list[400];
  br_vector3 dir;
  br_vector3 face_center;
  br_vector3 vel;
  tSmash_side_effect* side_effect;

  (void)param_1;
  (void)param_4;
  now = GetTotalTime();
  dir.v[0] = 0.0f;
  dir.v[1] = 0.0f;
  dir.v[2] = 0.0f;
  side_effect = param_3->side_effects;
  for (side_idx = 0; side_idx < param_3->count_side_effects; side_idx++, side_effect++) {
    if (side_effect->field_0x4 == 1) {
      local_bounds.original_bounds = side_effect->bounds;
    } else {
      int k;
      BrMatrix34ApplyP(&local_bounds.original_bounds.min, &side_effect->bounds.min, &param_2->transform_matrix);
      BrMatrix34ApplyP(&local_bounds.original_bounds.max, &side_effect->bounds.max, &param_2->transform_matrix);
      for (k = 0; k < 3; k++) {
        if (local_bounds.original_bounds.max.v[k] < local_bounds.original_bounds.min.v[k]) {
          float tmp = local_bounds.original_bounds.min.v[k];
          local_bounds.original_bounds.min.v[k] = local_bounds.original_bounds.max.v[k];
          local_bounds.original_bounds.max.v[k] = tmp;
        }
      }
    }
    local_bounds.mat = &gTrack_actor->t.t.mat;
    face_count = FindFacesInBox(&local_bounds, face_list, 400, NULL);
    if (side_effect->field_0x44 == 0 && param_5 != 0.0f) {
      dir.v[0] = param_2->v.v[0] / param_5;
      dir.v[1] = param_2->v.v[1] / param_5;
      dir.v[2] = param_2->v.v[2] / param_5;
    }
    for (face_idx = 0; face_idx < face_count; face_idx++) {
      tFace_ref* face = &face_list[face_idx];
      int smash_type = -1;
      tSmashable_item_spec* spec = NULL;

      if (face->material != NULL && face->material->identifier != NULL) {
        const tU8* id = (const tU8*)face->material->identifier;
        if (strlen((const char*)id) == 11 && id[5] == '|') {
          int mode = side_effect->field_0x28;
          if (mode == 0 || mode == 1 || (mode == 4 && strcmp((const char*)id, side_effect->field_0x8) == 0)) {
            face_center.v[0] = (face->v[0].v[0] + face->v[1].v[0] + face->v[2].v[0]) * (float)gFloat_0058af38;
            face_center.v[1] = (face->v[0].v[1] + face->v[1].v[1] + face->v[2].v[1]) * (float)gFloat_0058af38;
            face_center.v[2] = (face->v[0].v[2] + face->v[1].v[2] + face->v[2].v[2]) * (float)gFloat_0058af38;
            smash_type = 0;
            spec = &gTrack_smashable_environment_specs[id[6] - 1];
          } else {
            continue;
          }
        }
      }

      if (spec == NULL) {
        if (face->a == NULL) {
          /* continue to smash_type check (which is -1) */
        } else {
          const tU8* id = (const tU8*)face->a->identifier;
          int matched_noncar = 0;
          if (id != NULL) {
            if ((strlen((const char*)id) == 11 && id[5] == '|') || id[1] == 0xa3) {
              matched_noncar = 1;
            } else if (id[0] == '&' && gUnknown_006b9c60[(int)(char)id[2] + (char)id[1] * 10] != 0) {
              matched_noncar = 1;
            }
          }
          if (matched_noncar) {
            int mode = side_effect->field_0x28;
            int ok = 0;
            if (id[0] == '&' && (char)id[1] > '/' && (char)id[1] < ':') {
              if (id[3] == '!' || mode == 0 || mode == 3 ||
                  (mode == 6 && id[1] == (tU8)side_effect->field_0x8[1] && id[2] == (tU8)side_effect->field_0x8[2])) {
                ok = 1;
              }
            } else if (mode == 0 || mode == 2 || (mode == 5 && strcmp((const char*)id, side_effect->field_0x8) == 0)) {
              ok = 1;
            }
            if (!ok) {
              continue;
            }
            face_center.v[0] = face->a->t.t.mat.m[3][0];
            face_center.v[1] = face->a->t.t.mat.m[3][1];
            face_center.v[2] = face->a->t.t.mat.m[3][2];
            smash_type = 1;
            spec = &gTrack_smashable_environment_specs[id[6] - 1];
          }
        }
      }

      if (smash_type != -1 && spec != NULL) {
        int exp_idx;
        for (exp_idx = 0; exp_idx < (int)CARPOCALYPSE2_ASIZE(gSmash_explosions); exp_idx++) {
          tSmash_explosion* exp = &gSmash_explosions[exp_idx];
          if (exp->active != 0 && exp->type == 1) {
            if ((smash_type == 1 && exp->what.smash.face.a == face->a) ||
                (smash_type == 0 && exp->what.smash.face.a == face->a &&
                 exp->what.smash.face.g == face->g && exp->what.smash.face.f == face->f)) {
              spec = NULL;
              break;
            }
          }
        }
        if (spec != NULL && face->a != param_2->actor) {
          float speed;
          if (side_effect->field_0x44 == 1 || side_effect->field_0x44 == 2) {
            float dx = (side_effect->field_0x44 == 1)
                ? (param_2->transform_matrix.m[3][0] - face_center.v[0])
                : (face_center.v[0] - param_2->transform_matrix.m[3][0]);
            float dy = (side_effect->field_0x44 == 1)
                ? (param_2->transform_matrix.m[3][1] - face_center.v[1])
                : (face_center.v[1] - param_2->transform_matrix.m[3][1]);
            float dz = (side_effect->field_0x44 == 1)
                ? (param_2->transform_matrix.m[3][2] - face_center.v[2])
                : (face_center.v[2] - param_2->transform_matrix.m[3][2]);
            double dist = sqrt((double)(dx * dx + dy * dy + dz * dz));
            if (dist <= gFloat_0058aec4) {
              dir.v[0] = 1.0f;
              dir.v[1] = 0.0f;
              dir.v[2] = 0.0f;
            } else {
              float inv = (float)(gDouble_0058aec8 / dist);
              dir.v[0] = inv * dx;
              dir.v[1] = inv * dy;
              dir.v[2] = inv * dz;
            }
          }
          if (side_effect->field_0x48 < gFloat_0058aec0) {
            speed = -(param_5 * side_effect->field_0x48);
          } else {
            speed = side_effect->field_0x48;
          }
          vel.v[0] = speed * dir.v[0];
          vel.v[1] = speed * dir.v[1];
          vel.v[2] = speed * dir.v[2];
          for (exp_idx = 0; exp_idx < (int)CARPOCALYPSE2_ASIZE(gSmash_explosions); exp_idx++) {
            tSmash_explosion* exp = &gSmash_explosions[exp_idx];
            if (exp->active == 0) {
              exp->type = 1;
              exp->active = 1;
              exp->what.smash.field_0x0 = param_2->v;
              exp->what.smash.field_0xc = face_center;
              exp->what.smash.field_0x18 = now + IRandomBetween(side_effect->field_0x0, side_effect->field_0x2);
              exp->what.smash.field_0x1c = vel;
              exp->what.smash.face = *face;
              exp->what.smash.field_0x88 = smash_type;
              exp->what.smash.field_0x8c = speed; /* the original stores the shrapnel speed here, not the spec */
              exp->what.smash.field_0x90 = param_2;
              break;
            }
          }
        }
      }
    }
  }
  return;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/smashing/004f1030_FUN_004f1030.c"
#else
// FUNCTION: CARMA2_C 0x004f1030
void C2_HOOK_FASTCALL FUN_004f1030(tPhysics_object* pObject, int pMode, br_actor* pActor) {
    tU8* info;
    int type;

    info = (tU8*)pObject->owner;
    if (pMode == 0xe) {
        if (pObject != NULL && info != NULL && pObject->flags_0x238 == 1) {
            /* driver sits at 0xc in the 32-bit car. On 64-bit that slot is the top of the pointer. */
            type = ((tCar_spec*)info)->driver;
            if ((type == 0 || (type != 2 && type != 3)) && gSize_powerup_queue < 0x32 && type > 5) {
                gPowerup_queue[gSize_powerup_queue].actor = pActor;
                gPowerup_queue[gSize_powerup_queue].car = (tCar_spec*)info;
                gPowerup_queue[gSize_powerup_queue].powerup_index = 0xe;
                gSize_powerup_queue = gSize_powerup_queue + 1;
                return;
            }
        }
        FUN_004d9d00(pObject, 0xe);
        return;
    }
    if (pObject != NULL && info != NULL && pObject->flags_0x238 == 1) {
        type = ((tCar_spec*)info)->driver;
        if ((type == 0 || (type != 2 && type != 3)) && gSize_powerup_queue < 0x32 && type == 8) {
            goto enqueue;
        }
    }
    if (pObject->flags_0x238 == 0x20) {
        if (gMutant_tail_state == 2 || GetTotalTime() - gINT_00705b70 < 0x1d4c) {
            goto enqueue;
        }
    }
    return;
enqueue:
    gPowerup_queue[gSize_powerup_queue].actor = pActor;
    gPowerup_queue[gSize_powerup_queue].car = &gProgram_state.current_car;
    gPowerup_queue[gSize_powerup_queue].powerup_index = pMode;
    gSize_powerup_queue = gSize_powerup_queue + 1;
}
#endif

static int CollectibleIndexOf(const br_actor* pActor) {
    const unsigned char* id;
    int index;

    if (pActor == NULL || pActor->identifier == NULL) {
        return -1;
    }
    id = (const unsigned char*)pActor->identifier;
    /* Placed collectibles are "&£NN....". The two digits are the powerup index. */
    if (id[1] != 0xa3 || id[2] < '0' || id[2] > '9' || id[3] < '0' || id[3] > '9') {
        return -1;
    }
    index = (id[2] - '0') * 10 + (id[3] - '0');
    if (index >= gNumber_of_powerups) {
        return -1;
    }
    return index;
}

int C2_HOOK_FASTCALL ActorCollectibleIndex(br_actor* pActor) {
    int index;

    for (; pActor != NULL; pActor = pActor->parent) {
        index = CollectibleIndexOf(pActor);
        if (index >= 0) {
            return index;
        }
    }
    return -1;
}

void C2_HOOK_FASTCALL TouchCollectibleActor(tPhysics_object* pObject, br_actor* pActor) {
    br_actor* actor;
    int index;
    br_vector3 pos;

    index = -1;
    for (actor = pActor; actor != NULL; actor = actor->parent) {
        index = CollectibleIndexOf(actor);
        if (index >= 0) {
            break;
        }
    }
    if (actor == NULL || actor->render_style == BR_RSTYLE_NONE) {
        return;
    }
    FUN_004f1030(pObject, index, actor);
    if (index == 0xe && actor->model != NULL) {
        BrVector3Copy(&pos, &actor->t.t.translate.t);
        Explode(&gExplosion_pix_animation_groups, actor, &actor->model->bounds, NULL);
        DRS3StartSound3D(gXXX_outlet, 0x1518, &pos, &gZero_v__car, 1, 255, 0x10000, 0x10000);
    } else {
        tConnotations* connotations;

        /* Track file stores the pickup burst on this smashable. Remove-mode never plays it. */
        connotations = &gPowerup_pickup_smashable.mode_data.shrapnel.connotations;
        BrVector3Copy(&pos, &actor->t.t.translate.t);
        if (connotations->count_sounds > 0) {
            DRS3StartSound3D(gXXX_outlet,
                connotations->sounds[IRandomBetween(0, connotations->count_sounds - 1)],
                &pos, &gZero_v__car, 1, 255, IRandomBetween(0xe000, 0x12000), 0x10000);
        }
        if (actor->model != NULL && connotations->special_effects.explosion_animation.count_groups != 0) {
            Explode(&connotations->special_effects.explosion_animation, actor, &actor->model->bounds, NULL);
        }
        if (connotations->special_effects.slick.material != NULL) {
            DoSpillage(&connotations->special_effects.slick, actor);
        }
    }
    /* Same test SmashEnvironment uses for "already taken". Respawn puts FACES back. */
    actor->render_style = BR_RSTYLE_NONE;
}

#ifdef C2_USE_ASM
#include "asm/game/smashing/004ed490_SmashItIntoVerySmallPiecesIndeed.c"
#else
// FUNCTION: CARMA2_C 0x004ed490
void C2_HOOK_FASTCALL SmashItIntoVerySmallPiecesIndeed(tPhysics_object* pObject, tSmashable_item_spec* pSpec, uintptr_t pArg3, tConnotations* pConnotations, tU32 pSeed, const br_vector3* pArg6, const br_vector3* pPoint, const br_vector3* pSound_position, br_actor* pActor, tU32 pTime, undefined4 pArg11, br_matrix34* pTransform, br_bounds3* pBounds, br_vector3* pPosition, float pDistance, const br_vector3* pArg16, int pFlag) {
    int i;
    tCar_spec* owner;
    tSide_effects* side_effects;
    tSpecial_effects_spec* special_effects;
    tSmash_run_time_variable_change* variable_change;
    br_actor* actor;
    int value;

    if (pConnotations->count_sounds != 0) {
        DRS3StartSound3D(gXXX_outlet,
            pConnotations->sounds[IRandomBetween(0, pConnotations->count_sounds - 1)],
            pSound_position, &gZero_v__car, 1, 255, IRandomBetween(0xe000, 0x12000), 0x10000);
    }
    if (pFlag == 0) {
        side_effects = &pConnotations->side_effects;
        if (side_effects->activations.count_activations != 0) {
            QueueNonCarCuboidActivation(pActor, &side_effects->activations, pObject);
        }
        if (side_effects->side_effects.count_side_effects != 0) {
            FUN_004edbe0(pSpec, pObject, &side_effects->side_effects, pArg16, pDistance);
        }
        if (side_effects->room_turn_on_code != 0
                && pObject != NULL
                && pObject->owner != NULL
                && pObject->flags_0x238 == 1
                && ((tCar_spec*)pObject->owner)->driver == eDriver_local_human) {
            if (BR_SQR3((pObject->actor->t.t.translate.t.v[0] - pPoint->v[0]), (pObject->actor->t.t.translate.t.v[1] - pPoint->v[1]), (pObject->actor->t.t.translate.t.v[2] - pPoint->v[2])) < gDouble_0058af28) {
                FUN_004f1030(pObject, side_effects->room_turn_on_code, NULL);
            }
        }
    }
    for (i = 0; i < pConnotations->count_shrapnel; i++) {
        WorkerShrapnelShower(pArg3, (int*)&pConnotations->shrapnel[i], pSeed, (br_vector3*)pArg6, (br_vector3*)pPoint, (br_vector3*)pSound_position, pActor, (int)pTime, pArg11, pTransform, pBounds, pPosition, pDistance, pObject != NULL ? (br_vector3*)&pObject->transform_matrix.m[3] : NULL, pFlag);
    }
    if (pFlag == 0) {
        owner = (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 == 1) ? (tCar_spec*)pObject->owner : NULL;
        if ((owner != NULL
                    && (pConnotations->award.frequency == kRepeatability_Repeated
                        || (pConnotations->award.frequency == kRepeatability_SingleShot && pConnotations->award_given == 0))
                    && owner->driver == eDriver_local_human)
                || pConnotations->award.frequency == kRepeatability_DoItRegardless) {
            pConnotations->award_given = 1;
            if (pConnotations->award.field_0x4 > gFloat_0058aec0) {
                EarnCredits((int)pConnotations->award.field_0x4);
            } else {
                float credits = -(pDistance * pConnotations->award.field_0x4);
                if (credits >= gFloat_0058af30) {
                    credits = gFloat_0058af30;
                }
                EarnCredits100((int)credits);
            }
            if (pConnotations->award.field_0x8 > gFloat_0058aec0) {
                AwardTime((int)pConnotations->award.field_0x8);
            } else {
                float time = -(pDistance * pConnotations->award.field_0x8);
                if (time >= gFloat_0058af34) {
                    time = gFloat_0058af34;
                }
                AwardTime5((int)time);
            }
            if (pConnotations->award.field_0xc != 0) {
                NewTextHeadupSlot2(4, 0, 3000, -4, GetMiscString(pConnotations->award.field_0xc), 0);
            }
            if (pConnotations->award.field_0x10 != 0) {
                DoFancyHeadup(pConnotations->award.field_0x10);
            }
        }
    }
    special_effects = &pConnotations->special_effects;
    pDistance = gYon_squared;
    if (gAction_replay_mode != 0 || !PointOutOfSight(&pActor->t.t.translate.t, 0, pDistance)) {
        actor = pActor;
        if (special_effects->explosion_animation.count_groups != 0) {
            Explode(&special_effects->explosion_animation, actor, pBounds, NULL);
        }
    } else {
        actor = pActor;
    }
    if (special_effects->slick.material != NULL) {
        DoSpillage((tSlick_spec*)&special_effects->slick, actor);
    }
    variable_change = pConnotations->variable_changes.runtime_changes;
    for (i = 0; i < pConnotations->variable_changes.count; i++, variable_change++) {
        value = variable_change->field_0x0;
        if (value != 9999) {
            AccumulateRuntimeVariable((tU16)variable_change->field_0x2, value);
        } else {
            ToggleRuntimeVariable((tU16)variable_change->field_0x2);
        }
    }
    if (gCurrent_race.race_spec->race_type >= kRaceType_Smash
            && GetRuntimeVariable(gCurrent_race.race_spec->options.smash.var_smash_number) >= gCurrent_race.race_spec->options.smash.var_smash_target) {
        RaceCompleted(eRace_over_3);
    }
}
#endif

extern const double gDouble_0058aeb8;

// GLOBAL: CARMA2_HW 0x0058af18
const double gDouble_0058af18 = 0.09587379924285257;

#ifdef C2_USE_ASM
#include "asm/game/smashing/004ecfb0_FlushSmashQueue.c"
#else
// FUNCTION: CARMA2_C 0x004ecfb0
void C2_HOOK_FASTCALL FlushSmashQueue(int pFlush_powerups) {
    int i;
    int j;
    int k;
    tQueued_smash* queued_smash;
    tCar_crush_smashable_part* smashable;
    br_actor* actor;
    br_matrix34 actor_to_world;
    tConnotations* connotations;
    tU32 time;
    tU32 seed;
    int level;
    int target_level;
    int count_shrapnel_calls;
    char* identifier;
    br_model* model;
    int outer_count;

    C2_HOOK_BUG_ON(sizeof(tQueued_smash) != 0x88);

    for (i = 0; i < gCount_queued_smashes; i++) {
        queued_smash = &gQueued_smashes[i];
        actor = queued_smash->actor;
        if (actor->model != NULL) {
            if (queued_smash->field_0x40 != 0) {
                gMatrix34_006b78a0 = queued_smash->field_0x4c;
                gVector3_006a4688 = queued_smash->field_0x7c;
                gINT_006a3334 = 1;
            } else {
                gINT_006a3334 = 0;
            }
            smashable = (tCar_crush_smashable_part*)queued_smash->smashable;
            target_level = queued_smash->field_0x38;
            time = GetTotalTime();
            level = smashable->field_0x4c;
            if (level < smashable->count_smashable_levels - 1) {
                if (target_level >= smashable->count_smashable_levels) {
                    target_level = smashable->count_smashable_levels - 1;
                }
                seed = (tU32)(uintptr_t)smashable ^ time;
                BrActorToActorMatrix34(&actor_to_world, actor, gUniverse_actor);
                ActuallySmashCarPart(queued_smash->car, smashable, target_level);
                count_shrapnel_calls = gCount_shrapnel_shower_calls;
                connotations = (tConnotations*)&smashable->levels[target_level].count_sounds;
                for (k = level + 1; k <= target_level; k++) {
                    if ((smashable->levels[k].flags & 1) == 0 || target_level - level == 1) {
                        SmashItIntoVerySmallPiecesIndeed(queued_smash->field_0x4,
                            queued_smash->field_0x48,
                            (uintptr_t)smashable, connotations, seed,
                            &queued_smash->field_0x14,
                            &queued_smash->field_0x2c, &queued_smash->field_0x2c, actor, time,
                            count_shrapnel_calls, &actor_to_world, NULL, NULL,
                            (float)sqrt(BR_SQR(queued_smash->field_0x20.v[1])
                                + BR_SQR(queued_smash->field_0x20.v[2])
                                + BR_SQR(queued_smash->field_0x20.v[0])),
                            &queued_smash->field_0x20, queued_smash->field_0x3c); /* pArg16 is a vector pointer: an undefined4 cast truncated it on x64 */
                    }
                }
                if (smashable->funk_material != NULL) {
                    identifier = smashable->funk_material->identifier;
                    if (identifier != NULL) {
                        switch (smashable->levels[smashable->field_0x4c].collision_type) {
                        case kTextureLevelCollisionChange_Solid:
                            *identifier = 'X';
                            break;
                        case kTextureLevelCollisionChange_PassThrough:
                            *identifier = '>';
                            break;
                        case kTextureLevelCollisionChange_Edges:
                            *identifier = '?';
                            break;
                        }
#ifndef CARPOCALYPSE2_MATCHING
                        if (getenv("C2_OBJLOG") != NULL) {
                            dr_dprintf("SMASHLOG actor=%p model=%p material=%p car=%p from=%d to=%d count=%d collision=%d name=%.48s", actor,
                                actor->model, smashable->funk_material, queued_smash->car, level, smashable->field_0x4c,
                                smashable->count_smashable_levels, smashable->levels[smashable->field_0x4c].collision_type, identifier);
                        }
#endif
                    }
                }
            }
        }
    }
    outer_count = gCount_queued_smashes;
    for (i = 0; i < outer_count; i++) {
        if (gQueued_smashes[i].field_0x44 != 0) {
            model = gQueued_smashes[i].actor->model;
            DRModelUpdateAndKevificateMaterials(model, BR_MODU_ALL);
            outer_count = gCount_queued_smashes;
            for (j = i + 1; j < gCount_queued_smashes; j++) {
                if (model == gQueued_smashes[j].actor->model) {
                    gQueued_smashes[i].field_0x44 = 0;
                }
            }
        }
    }
    if (!pFlush_powerups) {
        FlushPowerupQueue();
    }
    gCount_queued_smashes = 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/smashing/004ed2b0_ActuallySmashCarPart.c"
#else
// FUNCTION: CARMA2_C 0x004ed2b0
void C2_HOOK_FASTCALL ActuallySmashCarPart(tCar_spec* pCar_spec, tCar_crush_smashable_part* pSmashable, int pLevel) {
    br_pixelmap* texture;
    br_pixelmap** pixelmaps;
    int i;
    unsigned int flags;
    float fVar1;
    tU32 uVar5;

    texture = NULL;
    if (pCar_spec != NULL) {
        for (i = 0; i < CARPOCALYPSE2_ASIZE(gRepair_animations); i++) {
            if (gRepair_animations[i].field_0x0 == pSmashable) {
                gRepair_animations[i].field_0x0 = NULL;
                break;
            }
        }
    }
    i = pSmashable->levels[pLevel].count_pixelmaps;
    if (i != 0) {
        i = IRandomBetween(0, i - 1);
        texture = pSmashable->levels[pLevel].pixelmaps[i];
    }
    PipeSingleSmashTextureChange(pCar_spec, pSmashable->funk_material, texture);
    pSmashable->funk_material->user = texture;
    if (pCar_spec == NULL || pCar_spec->field_0x1960 == NULL) {
        pSmashable->funk_material->colour_map = texture;
    }
    pSmashable->field_0x4c = pLevel;
    flags = pSmashable->levels[pLevel].flags;
    if (pCar_spec == NULL || (flags & 0x1c) != 0) {
        if ((flags & 4) != 0 && PercentageChance(0x32)) {
            pSmashable->funk_material->map_transform.m[0][0] *= 0.8f;
        }
        if ((flags & 8) != 0 && PercentageChance(0x32)) {
            pSmashable->funk_material->map_transform.m[1][1] *= 0.8f;
        }
        if ((flags & 0x10) != 0) {
            i = IRandomBetween(0, 3);
            if (i == 0) {
                goto random_scale;
            }
            i--;
            if (i == 0) {
                goto random_rotate_1;
            }
            i--;
            if (i != 0) {
                goto no_transform;
            }
            fVar1 = pSmashable->funk_material->map_transform.m[0][0];
            pSmashable->funk_material->map_transform.m[0][0] = -pSmashable->funk_material->map_transform.m[0][1];
            pSmashable->funk_material->map_transform.m[0][1] = -fVar1;
            fVar1 = pSmashable->funk_material->map_transform.m[1][0];
            *(tU32*)&pSmashable->funk_material->map_transform.m[1][0] = *(tU32*)&pSmashable->funk_material->map_transform.m[0][1];
            goto set_m11;
random_rotate_1:
            uVar5 = *(tU32*)&pSmashable->funk_material->map_transform.m[0][0];
            *(tU32*)&pSmashable->funk_material->map_transform.m[0][0] = *(tU32*)&pSmashable->funk_material->map_transform.m[0][1];
            *(tU32*)&pSmashable->funk_material->map_transform.m[0][1] = uVar5;
            fVar1 = pSmashable->funk_material->map_transform.m[1][0];
            pSmashable->funk_material->map_transform.m[1][0] = -pSmashable->funk_material->map_transform.m[0][1];
            fVar1 = -fVar1;
            goto set_m11;
random_scale:
            pSmashable->funk_material->map_transform.m[0][0] *= 0.8f;
            fVar1 = pSmashable->funk_material->map_transform.m[1][1] * 0.8f;
set_m11:
            pSmashable->funk_material->map_transform.m[1][1] = fVar1;
        }
no_transform:
        ;
    } else {
        BrMatrix23Identity(&pSmashable->funk_material->map_transform);
    }
    BrMaterialUpdate(pSmashable->funk_material, BR_MATU_ALL);
    if (pCar_spec == &gProgram_state.current_car && gAction_replay_camera_mode == 8) {
        MungeCarMaterials(pCar_spec, 1);
    }
    if (pSmashable->funk >= 0) {
        DisableFunkotronic(pSmashable->funk);
    }
}
#endif

void C2_HOOK_FASTCALL DoDelayedNonCar(tU32 pTime, tDelayed_non_car* pDelayed_non_car) {
    int i;
    int number_started;
    tDelayed_non_car_actor_item* read_action;
    tDelayed_non_car_actor_item* write_action;

    read_action = pDelayed_non_car->actor_time_actions;
    write_action = read_action;
    number_started = 0;

    for (i = 0; i < pDelayed_non_car->count_actions; read_action++, i++) {
        if (pTime < read_action->time) {
            *write_action++ = *read_action;
        } else if (read_action->actor->type_data == NULL) {
            tNon_car_spec *non_car;

            non_car = DoPullActorFromWorld(read_action->actor);
            if (non_car != NULL) {
                if (non_car->flags & 0x10000) {
                    MakeLiftGoUp(non_car);
                } else {
                    br_vector3 speed;
                    br_vector3 omega;

#ifdef CARPOCALYPSE2_FIX_BUGS
                    BrVector3Set(&speed, 0.f, 0.f, 0.f);
                    BrVector3Set(&omega, 0.f, 0.f, 0.f);
#endif

                    ApplyInitialMovement(pDelayed_non_car->field_0x18, &pDelayed_non_car->field_0x0, &speed, &omega, 1.f, &gZero_vector__smash,
                             &pDelayed_non_car->field_0xc, &read_action->actor->t.t.translate.t);
                    BrVector3InvScale(&non_car->collision_info->v, &speed, WORLD_SCALE);
                    BrVector3Scale(&non_car->collision_info->omega, &omega, .0958738f);
                }
                non_car->collision_info->disable_move_rotate = 0;
            }
            number_started += 1;
        }
    }
    pDelayed_non_car->count_actions -= number_started;
}

void C2_HOOK_FASTCALL DoDelayedSmash(tDelayed_smash* pDelayed_smash) {

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tDelayed_smash, field_0xc, 0xc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tDelayed_smash, field_0x1c, 0x1c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tDelayed_smash, face, 0x38);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tDelayed_smash, field_0x8c, 0x8c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tDelayed_smash, field_0x90, 0x90);

    if (pDelayed_smash->field_0x88 == 1) {
        if (pDelayed_smash->face.a->identifier[0] == '&' && (pDelayed_smash->face.a->identifier[1] >= '0' && pDelayed_smash->face.a->identifier[1] <= '9')) {
            DoPullActorFromWorld(pDelayed_smash->face.a);
            pDelayed_smash->face.a->identifier[3] = '!';
            BashObject(
                pDelayed_smash->field_0x90, pDelayed_smash->face.a,
                pDelayed_smash->field_0x8c, &pDelayed_smash->field_0xc,
                &pDelayed_smash->field_0x0, &pDelayed_smash->field_0x1c,
                1, 0);
            return;
        }
    }
    /* crush.h still declares SmashEnvironment's face argument as undefined4*; it is a tFace_ref*. */
    SmashEnvironment(
        pDelayed_smash->field_0x90, (undefined4*)&pDelayed_smash->face,
        pDelayed_smash->field_0x8c, &pDelayed_smash->field_0xc,
        &pDelayed_smash->field_0x0, &pDelayed_smash->field_0x1c,
        1, 0);
}

// GLOBAL: CARMA2_HW 0x0058af28
const double gDouble_0058af28 = 2.0;

// GLOBAL: CARMA2_HW 0x0058af30
const br_scalar gFloat_0058af30 = 20000.0f;

// GLOBAL: CARMA2_HW 0x0058af34
const br_scalar gFloat_0058af34 = 60.0f;

#ifdef C2_USE_ASM
#include "asm/game/smashing/004ecc80_MungeDelayedSideEffects.c"
#else
// FUNCTION: CARMA2_C 0x004ecc80
void C2_HOOK_FASTCALL MungeDelayedSideEffects(void) {
    int i;
    tU32 the_time;

#ifndef CARPOCALYPSE2_MATCHING
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmash_explosion, what.non_car, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmash_explosion, what.non_car.count_actions, 0x24);
#endif

    the_time = PDGetTotalTime();
    for (i = 0; i < CARPOCALYPSE2_ASIZE(gSmash_explosions); i++) {
        tSmash_explosion* delayed_effect = &gSmash_explosions[i];

        if (delayed_effect->active) {
            switch (delayed_effect->type) {
            case 0:
                DoDelayedNonCar(the_time, &delayed_effect->what.non_car);
                if (delayed_effect->what.non_car.count_actions == 0) {
                    delayed_effect->active = 0;
                }
                break;
            case 1:
                if (the_time >= delayed_effect->what.smash.field_0x18) {
                    DoDelayedSmash(&delayed_effect->what.smash);
                    delayed_effect->active = 0;
                }
                break;
            }
        }

    }
}
#endif

// GLOBAL: CARMA2_HW 0x006a7cf8
int gPowerup_respawn_sound_count;

// GLOBAL: CARMA2_HW 0x006a7cfc
int gPowerup_respawn_sound_ids[16];

// GLOBAL: CARMA2_HW 0x006a7f1c
tExplosion_animation gPowerup_respawn_explosion;

// GLOBAL: CARMA2_HW 0x006a7f24
int gPowerup_respawn_spill_time_offset;

// GLOBAL: CARMA2_HW 0x006a7f28
br_scalar gPowerup_respawn_full_size_min;

// GLOBAL: CARMA2_HW 0x006a7f2c
br_scalar gPowerup_respawn_full_size_max;

// GLOBAL: CARMA2_HW 0x006a7f30
br_scalar gPowerup_respawn_grow_size_min;

// GLOBAL: CARMA2_HW 0x006a7f34
br_scalar gPowerup_respawn_grow_size_max;

// GLOBAL: CARMA2_HW 0x006a7f38
br_scalar gPowerup_respawn_size;

// GLOBAL: CARMA2_HW 0x006a7f3c
br_scalar gPowerup_respawn_field_0x48;

// GLOBAL: CARMA2_HW 0x006a7f40
br_scalar gPowerup_respawn_field_0x4c;

// GLOBAL: CARMA2_HW 0x006a7f44
br_scalar gPowerup_respawn_field_0x40;

// GLOBAL: CARMA2_HW 0x006a7f48
br_scalar gPowerup_respawn_field_0x44;

// GLOBAL: CARMA2_HW 0x006a7f4c
br_material* gPowerup_respawn_material;

// GLOBAL: CARMA2_HW 0x006a7f50
br_material* gPowerup_respawn_field_0x50;

#ifdef C2_USE_ASM
#include "asm/game/smashing/004ecea0_DoPowerupRespawnSmash.c"
#else
// FUNCTION: CARMA2_C 0x004ecea0
void C2_HOOK_FASTCALL DoPowerupRespawnSmash(br_actor *pActor) {
    br_bounds3* pBounds;

    if (gPowerup_respawn_sound_count != 0) {
        DRS3StartSound3D(gXXX_outlet, gPowerup_respawn_sound_ids[IRandomBetween(0, gPowerup_respawn_sound_count - 1)],
            &pActor->t.t.translate.t, &gZero_v__car, /* x86 actor+0x50 */
            1, 0xff, IRandomBetween(0xe000, 0x12000), 0x10000);
    }
    pBounds = &pActor->model->bounds;
    if (gPed_676914 == 0) {
        if (PointOutOfSight(&pActor->t.t.translate.t, *(undefined4*)&gYon_squared, gYon_squared) != 0) {
            goto check_spill;
        }
    }
    if (*(int*)&gPowerup_respawn_explosion != 0) {
        Explode(&gPowerup_respawn_explosion, pActor, pBounds, NULL);
    }
check_spill:
    if (gPowerup_respawn_material != NULL) {
        QueueOilSpill2(NULL, pActor, pActor->model,
            gPowerup_respawn_spill_time_offset,
            gPowerup_respawn_full_size_min,
            gPowerup_respawn_full_size_max,
            gPowerup_respawn_grow_size_min,
            gPowerup_respawn_grow_size_max,
            gPowerup_respawn_size,
            gPowerup_respawn_field_0x48,
            gPowerup_respawn_field_0x4c,
            gPowerup_respawn_field_0x40,
            gPowerup_respawn_field_0x44,
            gPowerup_respawn_material,
            gPowerup_respawn_field_0x50);
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/smashing/004f64d0_MungeSmashEdgeTriggers.c"
#else
// FUNCTION: CARMA2_C 0x004f64d0
void C2_HOOK_FASTCALL MungeSmashEdgeTriggers(tU32 pTime) {
    if (gLast_munge_smash_edge_triggers != gPHIL_last_physics_tick) {
        tSmashable_item_spec* item;
        int i;

        item = gTrack_smashable_environment_specs;
        for (i = 0; i < gCount_track_smashable_environment_specs; i++, item++) {
            if (item->field_0x10 != 0 && item->field_0x10 != pTime) {
                item->field_0x10 = 0;
            }
        }
    }
    gLast_munge_smash_edge_triggers = gPHIL_last_physics_tick;
}
#endif

// FUNCTION: CARMA2_HW 0x004ecfa0
void C2_HOOK_FASTCALL InitSmashQueue(void) {
    gCount_queued_smashes = 0;
}

void C2_HOOK_FASTCALL MungeInternalCarGlass(tCar_spec* pCar_spec) {

    if (pCar_spec == &gProgram_state.current_car && gAction_replay_camera_mode == kActionReplayCameraMode_Internal) {
        MungeCarMaterials(pCar_spec, 1);
    }
}

// FUNCTION: CARMA2_HW 0x004ef840
void C2_HOOK_FASTCALL ActuallyRepairSmash(tCar_spec* pCar_spec, tCar_crush_smashable_part* pSmashable, int pLevel) {
    br_pixelmap* texture;


    pSmashable->field_0x4c = pLevel;
    texture = pSmashable->levels[pLevel].pixelmaps[IRandomBetween(0, pSmashable->levels[pLevel].count_pixelmaps - 1)];
    PipeSingleSmashTextureChange(pCar_spec, pSmashable->funk_material, texture);
    pSmashable->funk_material->user = texture;
    if (pCar_spec->field_0x1960 == NULL) {
        pSmashable->funk_material->colour_map = texture;
    }
    BrMaterialUpdate(pSmashable->funk_material, BR_MATU_COLOURMAP);
    MungeInternalCarGlass(pCar_spec);
    if (pLevel == 0 && pSmashable->funk >= 0) {
        EnableFunkotronic(pSmashable->funk);
    }
    if (pCar_spec != NULL && pCar_spec->driver == eDriver_local_human && gProgram_state.racing) {
        DRS3StartSound(gXXX_outlet, eSoundId_SmashRepair);
    }
}

// FUNCTION: CARMA2_HW 0x004ef9c0
void C2_HOOK_FASTCALL TotallyRepairSmash(tCar_spec *pCar_Spec, tCar_crush_buffer_entry *pSmash_data) {
    tCar_crush_smashable_part* smashable = pSmash_data->smashables;
    int i;

    for (i = 0; i < pSmash_data->count_smashables; i++, smashable++) {
        if (smashable->field_0x4c != 0) {
            ActuallyRepairSmash(pCar_Spec, smashable, 0);
        }
    }
}

#ifdef C2_USE_ASM
#include "asm/game/smashing/004eb180_ApplyInitialMovement.c"
#else
// FUNCTION: CARMA2_C 0x004eb180
void C2_HOOK_FASTCALL ApplyInitialMovement(undefined4* pArg1, br_vector3* pArg2, br_vector3* pArg3, br_vector3* pArg4, float pArg5, br_vector3* pArg6, br_vector3* pArg7, br_vector3* pArg8) {
    float* f = (float*)pArg1;
    br_vector3 unit;
    float w = pArg5;
    float len;
    int i;

    pArg3->v[0] = f[2] * pArg2->v[0];
    pArg3->v[1] = f[2] * pArg2->v[1];
    pArg3->v[2] = f[2] * pArg2->v[2];

    if (pArg7 != NULL && pArg8 != NULL) {
        if (!f[0] && !f[4]) {
            w = (float)sqrt((pArg7->v[0] - pArg8->v[0]) * (pArg7->v[0] - pArg8->v[0]) + (pArg7->v[1] - pArg8->v[1]) * (pArg7->v[1] - pArg8->v[1]) + (pArg7->v[2] - pArg8->v[2]) * (pArg7->v[2] - pArg8->v[2]));
            unit.v[0] = FRandomBetween(f[0], f[4]) / f[4] * unit.v[0];
            unit.v[1] = FRandomBetween(f[0], f[4]) / f[4] * unit.v[1];
            unit.v[2] = FRandomBetween(f[0], f[4]) / f[4] * unit.v[2];
            pArg3->v[0] += unit.v[0];
            pArg3->v[1] += unit.v[1];
            pArg3->v[2] += unit.v[2];
        }
    }

    for (i = 0; i < 3; i++) {
        pArg3->v[i] = (FRandomPosNeg(f[0xc]) + pArg3->v[i]) * w;
        pArg4->v[i] = FRandomBetween(0.0f, 1.0f);
    }

    pArg3->v[1] += FRandomBetween(0.0f, f[0x10]);

    len = (float)sqrt(pArg6->v[0] * pArg6->v[0] + pArg6->v[1] * pArg6->v[1] + pArg6->v[2] * pArg6->v[2]);
    if (len > 2.3841858e-07f) {
        float inv = (float)(1.0 / (double)len);
        unit.v[0] = pArg6->v[0] * inv;
        unit.v[1] = pArg6->v[1] * inv;
        unit.v[2] = pArg6->v[2] * inv;
    } else {
        unit.v[0] = 1.0f;
        unit.v[1] = 0.0f;
        unit.v[2] = 0.0f;
    }
    unit.v[0] = FRandomBetween(0.0f, f[0x14]) * unit.v[0];
    unit.v[1] = FRandomBetween(0.0f, f[0x14]) * unit.v[1];
    unit.v[2] = FRandomBetween(0.0f, f[0x14]) * unit.v[2];
    pArg3->v[0] += unit.v[0];
    pArg3->v[1] += unit.v[1];
    pArg3->v[2] += unit.v[2];

    len = (float)sqrt(pArg4->v[0] * pArg4->v[0] + pArg4->v[1] * pArg4->v[1] + pArg4->v[2] * pArg4->v[2]);
    if (len > 2.3841858e-07f) {
        float inv = (float)(1.0 / (double)len);
        pArg4->v[0] = pArg4->v[0] * inv;
        pArg4->v[1] = pArg4->v[1] * inv;
        pArg4->v[2] = pArg4->v[2] * inv;
    } else {
        pArg4->v[0] = 1.0f;
        pArg4->v[1] = 0.0f;
        pArg4->v[2] = 0.0f;
    }

    pArg4->v[0] *= FRandomPosNeg(w * f[0x18]);
    pArg4->v[1] *= FRandomPosNeg(w * f[0x18]);
    pArg4->v[2] *= FRandomPosNeg(w * f[0x18]);
}
#endif

#ifndef CARPOCALYPSE2_MATCHING
static void LogGlassFragmentSource(br_actor* actor, int faces, int vertices, const tU16* indices) {
    br_model* model;
    int i, minimum = 65535, maximum = 0;
    if (getenv("C2_OBJLOG") == NULL) return;
    model = actor->model;
    for (i = 0; i < vertices && i < 200; i++) {
        if (indices[i] < minimum) minimum = indices[i];
        if (indices[i] > maximum) maximum = indices[i];
    }
    dr_dprintf("GLASSFRAG actor=%p user=%p model=%p faces=%d vertices=%d indices=%p range=%d..%d",
        actor, actor->user, model, faces, vertices, indices, minimum, maximum);
    dr_dprintf("GLASSFRAG model_name=%.48s actor_name=%.48s",
        model->identifier != NULL ? model->identifier : "<NULL>",
        actor->identifier != NULL ? actor->identifier : "<NULL>");
    dr_dprintf("GLASSFRAG model_nv=%u nf=%u flags=%04x source=%p prepared=%p stored=%p",
        model->nvertices, model->nfaces, model->flags, model->vertices, model->prepared, model->stored);
    for (i = 0; i < vertices && i < 200; i++) {
        dr_dprintf("GLASSFRAG index[%d]=%u%s", i, indices[i], indices[i] >= model->nvertices ? " OUTSIDE_MODEL" : "");
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/smashing/004ec370_CreateSmashedGlassFragments.c"
#else
// FUNCTION: CARMA2_C 0x004ec370
void C2_HOOK_FASTCALL CreateSmashedGlassFragments(tU32 pSeed, br_vector3* pDirection,
        br_actor* pSource_actor, tU32 pTime, int pFace_count, const tU16* pSource_faces,
        int pVertex_count, const tU16* pSource_vertices, br_material* pOwner, tU32 pFlags,
        float pLongest_edge_squared, tSmashable_initial_speed_spec* pInitial_speed,
        const int* pLifetime_range, tU32 pFragment_owner, br_matrix34* pSource_transform) {
    float vertex_data[2000];
    tU16 face_data[4000];
    int saved_random_seed;
    int face_count;
    int vertex_count;
    int face_index;
    int i;

    if (pFace_count == 0 || pSource_faces == NULL || pVertex_count == 0 || pSource_vertices == NULL) {
        return;
    }

#ifndef CARPOCALYPSE2_MATCHING
    LogGlassFragmentSource(pSource_actor, pFace_count, pVertex_count, pSource_vertices);
#endif
    saved_random_seed = rand();
    srand(pSeed);

    for (i = 0; i < 2000; i++) {
        vertex_data[i] = 0.f;
    }
    for (i = 0; i < pVertex_count; i++) {
        const float* source_vertex;
        int component;

        source_vertex = (const float*)&pSource_actor->model->vertices[pSource_vertices[i]];
        for (component = 0; component < 10; component++) {
            vertex_data[i * 10 + component] = source_vertex[component];
        }
    }

    for (i = 0; i < 4000; i++) {
        face_data[i] = 0;
    }
    for (i = 0; i < pFace_count; i++) {
        face_data[i * 20 + 0] = pSource_faces[i * 3 + 0];
        face_data[i * 20 + 1] = pSource_faces[i * 3 + 1];
        face_data[i * 20 + 2] = pSource_faces[i * 3 + 2];
        /* The original's scratch face record keeps the material dword here. Nothing reads it back (each fragment
         * takes pOwner directly, below), so the 32-bit store does not truncate anything that is used on x64. */
        *(tU32*)&face_data[i * 20 + 4] = (tU32)(uintptr_t)pOwner;
        face_data[i * 20 + 8] = 0;
    }

    face_count = pFace_count;
    vertex_count = pVertex_count;
    for (face_index = 0; face_index < face_count; face_index++) {
        int subdivision;

        for (subdivision = 0; subdivision < 4; subdivision++) {
            tU16* face;
            float* v0;
            float* v1;
            float* v2;
            float edge_02_squared;
            float edge_01_squared;
            float edge_12_squared;
            const tU32* order;
            int order_index;
            int first_midpoint;
            int second_midpoint;
            int component;

            if (face_count > 198 || vertex_count > 198) {
                break;
            }

            face = &face_data[face_index * 20];
            v0 = &vertex_data[face[0] * 10];
            v1 = &vertex_data[face[1] * 10];
            v2 = &vertex_data[face[2] * 10];

            edge_02_squared = (v0[0] - v2[0]) * (v0[0] - v2[0])
                    + (v0[2] - v2[2]) * (v0[2] - v2[2])
                    + (v0[1] - v2[1]) * (v0[1] - v2[1]);
            edge_01_squared = (v0[0] - v1[0]) * (v0[0] - v1[0])
                    + (v0[2] - v1[2]) * (v0[2] - v1[2])
                    + (v0[1] - v1[1]) * (v0[1] - v1[1]);
            edge_12_squared = (v1[0] - v2[0]) * (v1[0] - v2[0])
                    + (v1[2] - v2[2]) * (v1[2] - v2[2])
                    + (v1[1] - v2[1]) * (v1[1] - v2[1]);

            if (edge_01_squared < pLongest_edge_squared
                    && edge_02_squared < pLongest_edge_squared
                    && edge_12_squared < pLongest_edge_squared
                    && PercentageChance(0) == 0) {
                break;
            }

            if (edge_02_squared <= edge_01_squared || edge_12_squared <= edge_01_squared) {
                if (edge_02_squared <= edge_12_squared || edge_01_squared <= edge_12_squared) {
                    order_index = 2 + IRandomBetween(0, 1);
                } else {
                    order_index = IRandomBetween(0, 1);
                }
            } else {
                order_index = 4 + IRandomBetween(0, 1);
            }
            order = gSplit_triangle_vertex_orders[order_index];

            first_midpoint = vertex_count;
            second_midpoint = vertex_count + 1;
            {
                float fraction;
                float* point;

                fraction = FRandomBetween(0.2f, 0.8f);
                point = &vertex_data[first_midpoint * 10];
                for (component = 0; component < 5; component++) {
                point[component] = (vertex_data[face[order[1]] * 10 + component]
                        - vertex_data[face[order[0]] * 10 + component]) * fraction
                        + vertex_data[face[order[0]] * 10 + component];
                }
            }
            {
                float fraction;
                float* point;

                fraction = FRandomBetween(0.2f, 0.8f);
                point = &vertex_data[second_midpoint * 10];
                for (component = 0; component < 5; component++) {
                point[component] = (vertex_data[face[order[2]] * 10 + component]
                        - vertex_data[face[order[0]] * 10 + component]) * fraction
                        + vertex_data[face[order[0]] * 10 + component];
                }
            }

            face_data[face_count * 20 + 0] = face[order[1]];
            face_data[face_count * 20 + 1] = (tU16)first_midpoint;
            face_data[face_count * 20 + 2] = (tU16)second_midpoint;
            *(tU32*)&face_data[face_count * 20 + 4] = (tU32)(uintptr_t)pOwner;
            face_data[face_count * 20 + 8] = 0;

            face_data[(face_count + 1) * 20 + 0] = face[order[1]];
            face_data[(face_count + 1) * 20 + 1] = face[order[2]];
            face_data[(face_count + 1) * 20 + 2] = (tU16)second_midpoint;
            *(tU32*)&face_data[(face_count + 1) * 20 + 4] = (tU32)(uintptr_t)pOwner;
            face_data[(face_count + 1) * 20 + 8] = 0;

            face[order[1]] = (tU16)first_midpoint;
            face[order[2]] = (tU16)second_midpoint;
            vertex_count += 2;
            face_count += 2;
        }
    }

    {
        br_vector3 centre;
        int vertex_index;

        centre.v[0] = 0.f;
        centre.v[1] = 0.f;
        centre.v[2] = 0.f;
        for (vertex_index = 0; vertex_index < vertex_count; vertex_index++) {
            br_vector3 transformed;

            BrMatrix34ApplyP(&transformed, (br_vector3*)&vertex_data[vertex_index * 10], pSource_transform);
            vertex_data[vertex_index * 10 + 0] = transformed.v[0];
            vertex_data[vertex_index * 10 + 1] = transformed.v[1];
            vertex_data[vertex_index * 10 + 2] = transformed.v[2];
            if ((pFlags & 1) != 0) {
                centre.v[0] += transformed.v[0];
                centre.v[1] += transformed.v[1];
                centre.v[2] += transformed.v[2];
            }
        }
        centre.v[0] /= vertex_count;
        centre.v[1] /= vertex_count;
        centre.v[2] /= vertex_count;

        for (face_index = 0; face_index < face_count; face_index++) {
            tSmash_vertex* fragment;
            br_model* model;
            br_vector3 fragment_centre;
            float vertex_count_float;
            float speed_scale;
            double model_extent;
            int vertex;

            fragment = FindShrapnelFragment(NULL, pFragment_owner, 3);
            if (fragment == NULL) {
                break;
            }
            model = fragment->actor->model;
            for (vertex = 0; vertex < 3; vertex++) {
                tU16 index;
                float* source;

                index = face_data[face_index * 20 + vertex];
                source = &vertex_data[index * 10];
                model->vertices[vertex].p.v[0] = source[0];
                model->vertices[vertex].p.v[1] = source[1];
                model->vertices[vertex].p.v[2] = source[2];
                model->vertices[vertex].map.v[0] = source[3];
                model->vertices[vertex].map.v[1] = source[4];
            }
            model->faces[0].material = pOwner;

            vertex_count_float = (float)model->nvertices;
            fragment_centre.v[0] = (model->vertices[0].p.v[0] + model->vertices[1].p.v[0] + model->vertices[2].p.v[0]) / vertex_count_float;
            fragment_centre.v[1] = (model->vertices[0].p.v[1] + model->vertices[1].p.v[1] + model->vertices[2].p.v[1]) / vertex_count_float;
            fragment_centre.v[2] = (model->vertices[0].p.v[2] + model->vertices[1].p.v[2] + model->vertices[2].p.v[2]) / vertex_count_float;
            for (vertex = 0; vertex < 3; vertex++) {
                model->vertices[vertex].p.v[0] -= fragment_centre.v[0];
                model->vertices[vertex].p.v[1] -= fragment_centre.v[1];
                model->vertices[vertex].p.v[2] -= fragment_centre.v[2];
            }

            BrMatrix34Identity(&fragment->actor->t.t.mat);
            for (vertex = 0; vertex < 3; vertex++) {
                float spread;

                spread = (pFlags & 1) != 0 ? 0.04f : 0.015f;
                fragment->actor->t.t.translate.t.v[vertex] = FRandomPosNeg(spread)
                        + ((pFlags & 1) != 0 ? centre.v[vertex] : fragment_centre.v[vertex]);
            }
            BrModelUpdate(model, 0x15);

            model_extent = (double)model->bounds.max.v[0] - model->bounds.min.v[0]
                    + model->bounds.max.v[1] - model->bounds.min.v[1]
                    + model->bounds.max.v[2] - model->bounds.min.v[2];
            if (model_extent < 0.1) {
                speed_scale = (float)((0.2 - model_extent) * 5.0);
            } else {
                speed_scale = 0.5f;
            }
            ApplyInitialMovement((undefined4*)pInitial_speed, pDirection, &fragment->v, &fragment->omega,
                    speed_scale, (br_vector3*)&model->prepared->groups[0].faces[0].eqn, NULL, NULL);
            fragment->field_0xc = pTime;
            fragment->time_last_move = pTime;
            fragment->end_time = pTime + pLifetime_range[1];
            fragment->field_0x10 = pTime + IRandomBetween(pLifetime_range[0], pLifetime_range[1]);
        }
    }

    srand(saved_random_seed);
}
#endif

// FUNCTION: CARMA2_HW 0x004eb070
tSmash_vertex* C2_HOOK_FASTCALL FindShrapnelFragment(br_model* pModel, tU32 pId, int pPriority) {
    int i;
    int lowest_priority;
    tSmash_vertex* fragment;
    tSmash_vertex* lowest_priority_fragment;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gSmash_glass_fragments) != 200);

    lowest_priority = 10000;
    for (i = 0, fragment = gSmash_glass_fragments; i < (int)CARPOCALYPSE2_ASIZE(gSmash_glass_fragments); i++, fragment++) {
        if (fragment->end_time == 0) {
            i = -1;
            break;
        }
        if (fragment->priority < lowest_priority) {
            lowest_priority = fragment->priority;
            lowest_priority_fragment = fragment;
        }
    }
    if (i >= 0) {
        if (lowest_priority < pPriority) {
            fragment = lowest_priority_fragment;
        } else {
            return NULL;
        }
    }
    if (pModel != NULL) {
        fragment->actor->model = pModel;
    } else {
        fragment->actor->model = fragment->model;
    }
    if (fragment->actor->parent == NULL) {
        BrActorAdd(gNon_track_actor, fragment->actor);
    }
    fragment->priority = (tU8)pPriority;
    fragment->field_0x18 = pId;
    fragment->field_0xc = GetTotalTime();
    fragment->field_0x34 = 1;
    return fragment;
}

#pragma inline_depth(0)
#ifdef C2_USE_ASM
#include "asm/game/smashing/004eb6a0_FUN_004eb6a0.c"
#else
// FUNCTION: CARMA2_C 0x004eb6a0
void C2_HOOK_FASTCALL FUN_004eb6a0(br_matrix34* pMat) {
    float len;
    float inv;
    float x0;
    float y0;
    float z0;

    pMat->m[3][0] = 0;
    pMat->m[3][1] = 0;
    pMat->m[3][2] = 0;
    pMat->m[1][0] = FRandomPosNeg(1.0f);
    pMat->m[1][1] = FRandomPosNeg(1.0f);
    pMat->m[1][2] = FRandomPosNeg(1.0f);
    pMat->m[2][0] = FRandomPosNeg(1.0f);
    pMat->m[2][1] = FRandomPosNeg(1.0f);
    z0 = FRandomPosNeg(1.0f);
    len = sqrtf(pMat->m[2][0] * pMat->m[2][0] + pMat->m[2][1] * pMat->m[2][1] + z0 * z0);
    pMat->m[2][2] = z0;
    if (len > 2.3841858e-7f) {
        inv = 1.0 / len;
        pMat->m[2][0] = pMat->m[2][0] * inv;
        pMat->m[2][1] = pMat->m[2][1] * inv;
        pMat->m[2][2] = z0 * inv;
    } else {
        pMat->m[2][0] = 1.0f;
        pMat->m[2][1] = 0;
        pMat->m[2][2] = 0;
    }
    x0 = pMat->m[1][1] * pMat->m[2][2] - pMat->m[2][1] * pMat->m[1][2];
    y0 = pMat->m[1][2] * pMat->m[2][0] - pMat->m[1][0] * pMat->m[2][2];
    z0 = pMat->m[1][0] * pMat->m[2][1] - pMat->m[2][0] * pMat->m[1][1];
    pMat->m[0][0] = x0;
    pMat->m[0][1] = y0;
    pMat->m[0][2] = z0;
    len = sqrtf(x0 * x0 + y0 * y0 + z0 * z0);
    if (len > 2.3841858e-7f) {
        inv = 1.0 / len;
        pMat->m[0][0] = x0 * inv;
        pMat->m[0][1] = y0 * inv;
        pMat->m[0][2] = z0 * inv;
    } else {
        pMat->m[0][0] = 1.0f;
        pMat->m[0][1] = 0;
        pMat->m[0][2] = 0;
    }
    x0 = pMat->m[2][1] * pMat->m[0][2] - pMat->m[2][2] * pMat->m[0][1];
    y0 = pMat->m[2][2] * pMat->m[0][0] - pMat->m[2][0] * pMat->m[0][2];
    z0 = pMat->m[2][0] * pMat->m[0][1] - pMat->m[2][1] * pMat->m[0][0];
    pMat->m[1][0] = x0;
    pMat->m[1][1] = y0;
    pMat->m[1][2] = z0;
    len = x0 * x0 + y0 * y0 + z0 * z0;
    if (len < 0.9) {
        BrMatrix34Identity(pMat);
    }
}
#endif
#pragma inline_depth()

#ifdef C2_USE_ASM
#include "asm/game/smashing/004eb4a0_PositionFragment.c"
#else
// FUNCTION: CARMA2_C 0x004eb4a0
float C2_HOOK_FASTCALL PositionFragment(br_actor* pActor, tSmashable_initial_position_spec* pInitial_position, br_actor* pSource_actor, br_vector3* pPosition4, br_vector3* pPosition5, br_actor* pRotation_actor, float* pRandom_ranges, br_matrix34* pPost_matrix) {
    int i;
    float local_1c = 1.f;
    float local_18;
    float local_14;
    float local_10;
    br_vector3 local_c;
    br_vector3 transformed_vector;

    local_1c = 1.f;

    switch (pInitial_position->type) {
        case kInitialSmashablePosition_SphereClumped:
            FUN_004eb6a0(&pActor->t.t.mat);
            if (pInitial_position->position.sphere.where != 0) {
                pPosition5 = pPosition4;
            }
            pActor->t.t.translate.t = *pPosition5;
            local_c.v[0] = FRandomPosNeg(1.f);
            local_c.v[1] = FRandomPosNeg(1.f);
            local_c.v[2] = FRandomPosNeg(1.f);
            local_18 = FRandomBetween(0.f, pInitial_position->position.sphere.radius);
            local_1c = local_18 / pInitial_position->position.sphere.radius;
            local_14 = (float)sqrt((double)(local_c.v[2] * local_c.v[2] + local_c.v[1] * local_c.v[1] + local_c.v[0] * local_c.v[0]));
            local_10 = local_18 / local_14;
            pActor->t.t.translate.t.v[0] = local_10 * local_c.v[0] + pPosition5->v[0];
            pActor->t.t.translate.t.v[1] = local_10 * local_c.v[1] + pPosition5->v[1];
            pActor->t.t.translate.t.v[2] = local_10 * local_c.v[2] + pPosition5->v[2];
            break;

        case kInitialSmashablePosition_BoxClumped:
            FUN_004eb6a0(&pActor->t.t.mat);
            for (i = 0; i < 3; i++) {
                if (pRandom_ranges != NULL) {
                    local_c.v[i] = pInitial_position->position.box.v[i]
                        * FRandomBetween(pRandom_ranges[i], pRandom_ranges[i + 3]);
                } else {
                    local_c.v[i] = pInitial_position->position.box.v[i] * gFloat_0058aec0;
                }
            }
            BrMatrix34ApplyV(&transformed_vector, &local_c, &pRotation_actor->t.t.mat);
            pActor->t.t.translate.t.v[0] = transformed_vector.v[0] + pPosition4->v[0];
            pActor->t.t.translate.t.v[1] = transformed_vector.v[1] + pPosition4->v[1];
            pActor->t.t.translate.t.v[2] = transformed_vector.v[2] + pPosition4->v[2];
            break;

        case kInitialSmashablePosition_ActorBased:
            if (pPost_matrix != NULL) {
                pActor->t.t.mat = pSource_actor->t.t.mat;
                BrMatrix34Post(&pActor->t.t.mat, pPost_matrix);
            } else {
                pActor->t.t.mat = pSource_actor->t.t.mat;
                BrMatrix34Post(&pActor->t.t.mat, &pRotation_actor->t.t.mat);
            }
            break;
    }
    return local_1c;
}
#endif

// FUNCTION: CARMA2_HW 0x004eb120
void C2_HOOK_FASTCALL InitFragmentSpeed(tSmash_vertex* pFragment, tSmashable_initial_speed_spec* pSpeed, br_vector3* pArg3, float pArg4, int* pArg5, int pArg6, br_vector3* pArg7, int pArg8, int pArg9) {
    ApplyInitialMovement((undefined4*)pSpeed, pArg3, &pFragment->v, &pFragment->omega, pArg4, pArg7, (br_vector3*)(uintptr_t)pArg8, (br_vector3*)(uintptr_t)pArg9);
    pFragment->field_0xc = pArg6;
    pFragment->time_last_move = pArg6;
    pFragment->end_time = pArg6 + pArg5[1];
    pFragment->field_0x10 = IRandomBetween(pArg5[0], pArg5[1]) + pArg6;
}

// FUNCTION: CARMA2_HW 0x004f0380
void C2_HOOK_FAKE_THISCALL FUN_004f0380(tU32 pCurrent_time, uintptr_t pArg2, int* pArg3, tU32 pArg4, uintptr_t pArg5, uintptr_t pArg6, uintptr_t pArg7, uintptr_t pArg8, tU32 pStart_time, tU32 pOwner, uintptr_t pArg11, uintptr_t pArg12, undefined* pArg13, float pArg14, uintptr_t pArg15) {
    int i;
    tSmash_vertex* fragment;
    float time_since;

    WorkerShrapnelShower(pArg2, pArg3, pArg4, (br_vector3*)(uintptr_t)pArg5, (br_vector3*)(uintptr_t)pArg6, (br_vector3*)(uintptr_t)pArg7, (br_actor*)(uintptr_t)pArg8, pStart_time, pOwner, (br_matrix34*)(uintptr_t)pArg11, (void*)(uintptr_t)pArg12, (br_vector3*)pArg13, pArg14, (br_vector3*)(uintptr_t)pArg15, 0);
    time_since = (float)(pCurrent_time - pStart_time);
    fragment = gSmash_glass_fragments;
    i = CARPOCALYPSE2_ASIZE(gSmash_glass_fragments);
    do {
        if (fragment->end_time != 0 && fragment->field_0x18 == pOwner) {
            fragment->field_0x34 = 0;
            FUN_004eff30(fragment, GetTotalTime(), time_since);
            fragment->field_0x34 = 1;
        }
        fragment++;
        i--;
    } while (i != 0);
}

#ifdef C2_USE_ASM
#include "asm/game/smashing/00497860_FUN_00497860.c"
#else
// FUNCTION: CARMA2_C 0x00497860
void C2_HOOK_FASTCALL FUN_00497860(tNet_message* pMessage, void* pSender_address) {
    int number_of_players;
    int i;
    tPlayer_ID sender_id;
    tPlayer_ID message_id;
    tNet_game_player_info* player;

    if (gNet_mode != eNet_mode_none) {
        number_of_players = gNumber_of_net_players;
        i = 0;
        sender_id = *(tPlayer_ID*)((tU8*)pSender_address + 8);
        if (number_of_players <= 0) {
            return;
        }
        for (; i < number_of_players; i++) {
            if (gNet_players[i].ID == sender_id) {
                goto found_player;
            }
        }
        return;

found_player:
        player = &gNet_players[i];
        message_id = pMessage->header.field_0x4;
        *(volatile tPlayer_ID*)&player->field_0xd0 = message_id;
        if (player->ID == message_id) {
            player->car->collision_info->field_0x49c += 0x28;
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004ef830
void C2_HOOK_FASTCALL ActuallyRepairSmashThunk(tCar_spec* pCar_spec, tCar_crush_smashable_part* pSmashable, int pUnused, int pLevel) {
    ActuallyRepairSmash(pCar_spec, pSmashable, pLevel);
}
