#include "c2_hooks.h"
#include "carpocalypse2_types.h"
#include "camera.h"
#include "world.h"
#include "opponent.h"

#include "replay.h"

#include "globvars.h"
#include "pedestrn.h"
#include "utility.h"
#include "drone.h"

#include "brucetrk.h"

#include "car.h"

#include "graphics.h"

#include "globvrpb.h"

#include "network.h"

#include "piping.h"

#include "smashing.h"

extern tNapalm_bolt gNapalm_bolts[5];
extern float gConst_replay_rate_zero;
extern br_scalar gFLOAT_00589a5c;
extern const double gDOUBLE_00589a60;
extern int gMax_count_non_cars;
extern const br_scalar gFloat_0058aec0;
extern const br_scalar gFloat_0058aec4;
extern const double gDouble_0058aec8;
extern const br_vector3 gVector3_00661678;

// GLOBAL: CARMA2_HW 0x006a829c
int gCount_shrapnel_shower_calls;

// GLOBAL: CARMA2_HW 0x0058aee0
const br_scalar gFloat_0058aee0 = 10.0f;

// GLOBAL: CARMA2_HW 0x0058aeb8
const double gDouble_0058aeb8 = 0.14492753623188406;

// GLOBAL: CARMA2_HW 0x0058aee8
const double gDouble_0058aee8 = 0.001;

// GLOBAL: CARMA2_HW 0x0058aef0
const double gDouble_0058aef0 = 6.283185307179586;
extern void C2_HOOK_FASTCALL FUN_004f8b50(const br_vector3* pPosition, const br_vector3* pVelocity, const br_vector3* pDirection, br_scalar pStrength, int pMaterialCount, br_material** pMaterials);
extern void C2_HOOK_FASTCALL FUN_004c8940(uintptr_t pOwner);

#include "powerups.h"
#include "spark.h"

#include "compress.h"

#include "crush.h"

// Replay pipe worker helpers (no orig PDB symbols; the Apply/Undo wrappers in
// replay_callbacks.c forward onto them). Kept in their own TU so MSVC does not
// inline the stub bodies into the wrappers, letting the wrappers emit a tail
// call/jmp to this external symbol.

/* Replay worker for a powerup respawn: makes the powerup actor render again (render_style is at +0x20 on x86;
 * 4 == BR_RSTYLE_FACES). pUnused is the chunk's second word and is ignored. */
void C2_HOOK_FASTCALL WorkerPowerupRespawn(br_actor* pActor, int pUnused) {
    (void)pUnused;
    pActor->render_style = BR_RSTYLE_FACES;
}

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34Copy();
extern undefined4 C2_HOOK_FASTCALL CharacterNoLongerRenderable(tPed_character_instance* pCharacter);
extern br_scalar C2_HOOK_FASTCALL DRU16ToScalar(tU16 pValue, float pMin, float pMax);
extern void C2_HOOK_FASTCALL DoDroneFunkyGroovyThings(tDrone_spec *pDrone);
extern void C2_HOOK_FASTCALL ExpandVector3(br_vector3* pDest, const tCompressed_vector3 *pSrc, float pMin, float pMax);
extern undefined4 C2_HOOK_FASTCALL MakeCharacterRenderable2(tPed_character_instance* pCharacter, int pIndex);
extern void C2_HOOK_FASTCALL PointActorAlongThisBloodyVector(br_actor* pThe_actor, br_vector3* pThe_vector);
extern void C2_HOOK_FASTCALL RecalculateOrientationOfRoot(tPed_character_instance* pPed);
extern void C2_HOOK_FASTCALL SetCharacterBonePositions(tPed_character_instance* pPed, undefined4 pArg2, undefined4 pArg3);
extern void C2_HOOK_FASTCALL SetCharacterDirection(tPed_character_instance* pPed, const br_vector3* pDir, const br_vector3* pUp);
extern void C2_HOOK_FASTCALL SetCharacterPosition(tPed_character_instance* pCharacter, br_vector3* pPos, int pArg3);
extern br_uint_8 bl;
extern int gBOOL_00744804;
extern tDrone_path_node* gDrone_path_nodes;
extern tDrone_spec* gDrone_specs;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL ApplyInitialMovement(undefined4* pArg1, br_vector3* pArg2, br_vector3* pArg3, br_vector3* pArg4, float pArg5, br_vector3* pArg6, br_vector3* pArg7, br_vector3* pArg8);
extern br_actor* C2_HOOK_CDECL BrActorAdd();
extern void C2_HOOK_CDECL BrActorFree();
extern br_actor* C2_HOOK_CDECL BrActorRemove();
extern void C2_HOOK_CDECL BrMatrix34Mul();
extern void C2_HOOK_CDECL BrMatrix34Scale();
extern br_actor* C2_HOOK_FASTCALL CloneActor(br_actor* pActor);
extern void C2_HOOK_FASTCALL CreateSmashedGlassFragments(tU32 pSeed, br_vector3* pDirection, br_actor* pSource_actor, tU32 pTime, int pFace_count, const tU16* pSource_faces, int pVertex_count, const tU16* pSource_vertices, br_material* pOwner, tU32 pFlags, float pLongest_edge_squared, tSmashable_initial_speed_spec* pInitial_speed, const int* pLifetime_range, tU32 pFragment_owner, br_matrix34* pSource_transform);
extern void C2_HOOK_FASTCALL CreateSmokeColumn2(int pType, br_actor* pActor, tCar_spec* pCar, tPhysics_object* pObject, int pColour, int pVertex, tU32 pLifetime);
extern tNon_car_spec* C2_HOOK_FASTCALL DoPullActorFromWorld(br_actor* actor);
extern tSmash_vertex* C2_HOOK_FASTCALL FindShrapnelFragment(br_model* pModel, tU32 pField_0x18, int pPriority);
extern int C2_HOOK_FASTCALL IRandomBetween(int pA, int pB);
extern tNet_message* C2_HOOK_FASTCALL NetBuildGuaranteedMessage(tU8 pNet_message_type, int pOption);
extern int C2_HOOK_FASTCALL NetGuaranteedSendMessageToAllPlayers(tNet_game_details* pDetails, tNet_message* pMessage, void* pNotifyFail);
extern int C2_HOOK_FASTCALL PercentageChance(int pC);
extern void C2_HOOK_FASTCALL PipeSingleShrapnelShower(uintptr_t pId, undefined4 pArg2, undefined4 pArg3, uintptr_t pArg4, br_vector3* pArg5, br_vector3* pArg6, float pArg7, br_vector3* pArg8, br_vector3* pArg9, int* pArg10, br_bounds3* pArg11, br_actor* pArg12, br_matrix34* pArg13, br_vector3* pArg14, void* pArg15);
extern int C2_HOOK_FASTCALL PointOutOfSight(const br_vector3* pPoint, undefined4 pArg2, br_scalar pMax_distance);
extern float C2_HOOK_FASTCALL PositionFragment(br_actor* pActor, tSmashable_initial_position_spec* pInitial_position, br_actor* pSource_actor, br_vector3* pPosition4, br_vector3* pPosition5, br_actor* pRotation_actor, float* pRandom_ranges, br_matrix34* pPost_matrix);
extern tNet_game_details* gCurrent_net_game;
extern br_actor* gDont_render_actor;
extern int gINT_006a3334;
extern int gINT_006a8294;
extern br_matrix34 gMatrix34_006b78a0;
extern tNet_mode gNet_mode;
extern int gPed_676914;
extern br_vector3 gVector3_006a4688;
extern float gYon_squared;
extern br_vector3 gZero_vector__smash;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gString_00660084[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchString_00660084[];
#endif
#ifdef C2_USE_ASM
#include "asm/game/replay_workers/004ca830_WorkerPedPos.c"
#else
// FUNCTION: CARMA2_C 0x004ca830
void C2_HOOK_FASTCALL WorkerPedPos(tPedestrian* pPed, br_vector3* pVec) {

    if (gBOOL_00744804 != 0) {
        return;
    }
    if (pVec->v[0] == gConst_replay_rate_zero
            && pVec->v[1] == gConst_replay_rate_zero
            && pVec->v[2] == gConst_replay_rate_zero) {
        pPed->flags |= 0x80;
        return;
    }
    SetCharacterPosition(pPed->character, pVec, -1);
    if ((pPed->flags & 0x80) != 0) {
        pPed->flags &= ~0x80;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004ca7d0
void C2_HOOK_FASTCALL WorkerPedPhysics(int pPedestrian_id, br_matrix34* pMatrix) {
    tPedestrian* ped;

    ped = &gPedestrian_array[pPedestrian_id & 0xffff];
    BrMatrix34Copy(GetCharacterMatrixPtr(ped->character), pMatrix);
    ped->pos.v[0] = pMatrix->m[3][0];
    ped->pos.v[1] = pMatrix->m[3][1];
    ped->pos.v[2] = pMatrix->m[3][2];
    RecalculateOrientationOfRoot(ped->character);
    SetCharacterBonePositions(ped->character, 3, 0);
}

// FUNCTION: CARMA2_HW 0x004529d0
void C2_HOOK_FASTCALL WorkerDroneCornerPos(int pDrone_index, tU16 pSpeed, tU16 pControl_a, tU16 pControl_b, const tU16* pTransform) {
    tDrone_spec* drone;

    drone = &gDrone_specs[pDrone_index];
    drone->field_0xe4 = DRU16ToScalar(pSpeed, -500.f, 500.f);
    drone->field_0xe0 = DRU16ToScalar(pControl_a, 0.f, 1.f);
    drone->field_0xe8 = DRU16ToScalar(pControl_b, 0.f, 100.f);

    drone->actor->t.t.mat.m[0][0] = DRU16ToScalar(pTransform[0], -1.f, 1.f);
    drone->actor->t.t.mat.m[0][1] = DRU16ToScalar(pTransform[1], -1.f, 1.f);
    drone->actor->t.t.mat.m[0][2] = DRU16ToScalar(pTransform[2], -1.f, 1.f);
    drone->actor->t.t.mat.m[1][0] = DRU16ToScalar(pTransform[3], -1.f, 1.f);
    drone->actor->t.t.mat.m[1][1] = DRU16ToScalar(pTransform[4], -1.f, 1.f);
    drone->actor->t.t.mat.m[1][2] = DRU16ToScalar(pTransform[5], -1.f, 1.f);
    drone->actor->t.t.mat.m[2][0] = DRU16ToScalar(pTransform[6], -1.f, 1.f);
    drone->actor->t.t.mat.m[2][1] = DRU16ToScalar(pTransform[7], -1.f, 1.f);
    drone->actor->t.t.mat.m[2][2] = DRU16ToScalar(pTransform[8], -1.f, 1.f);
    drone->actor->t.t.mat.m[3][0] = DRU16ToScalar(pTransform[9], -1000.f, 1000.f);
    drone->actor->t.t.mat.m[3][1] = DRU16ToScalar(pTransform[10], -1000.f, 1000.f);
    drone->actor->t.t.mat.m[3][2] = DRU16ToScalar(pTransform[11], -1000.f, 1000.f);
    DoDroneFunkyGroovyThings(drone);
}

// FUNCTION: CARMA2_HW 0x004f6060
void C2_HOOK_FASTCALL WorkerSmashTextureChange(br_material* pMaterial, tCar_spec* pCar, br_pixelmap* pOther_colour_map, br_pixelmap* pColour_map) {
    if (pCar != NULL && pCar->field_0x1960 != NULL) {
        pMaterial->user = pColour_map;
    } else {
        pMaterial->colour_map = pColour_map;
    }
    BrMaterialUpdate(pMaterial, BR_MATU_COLOURMAP);
    if (pCar == &gProgram_state.current_car && gAction_replay_camera_mode == 8) {
        MungeCarMaterials(pCar, 1);
    }
}

#ifdef C2_USE_ASM
#include "asm/game/replay_workers/004ca900_WorkerPedDismember.c"
#else
// FUNCTION: CARMA2_C 0x004ca900
/* field_0x0 is the chunk owner, the tPedestrian* (pointer-sized). */
void C2_HOOK_FASTCALL WorkerPedDismember(uintptr_t field_0x0, int field_0x4, int field_0x7) {
    tPedestrian* ped;
    tPed_character_instance* character;
    br_actor* actor;

    ped = (tPedestrian*)field_0x0;
    ped->character->field_0xc |= gPow2_array[field_0x4];
    ped->character->field_0x6 = field_0x7;
    MakeCharacterPhysicsForBone(ped->character, field_0x4, 1, 0);
    character = ped->character;
    actor = character->personality->form->actor_sets[(tS8)character->field_0x4].actors[field_0x4];
    if (actor->parent == NULL && (field_0x4 == 0 || (gPow2_array[field_0x4] & character->field_0xc) != 0)) {
        BrActorAdd(gNon_track_actor, actor);
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004ca980
void C2_HOOK_FASTCALL WorkerPedDismemberUndo(tPedestrian* pPed, int pBone, tS8 pField_0x6) {
    tPed_character_instance* character;
    tPed_form_actor_set* actor_set;
    br_actor* actor;

    actor_set = &pPed->character->personality->form->actor_sets[(tS8)pPed->character->field_0x4];
    pPed->character->field_0xc &= ~gPow2_array[pBone];
    pPed->character->field_0x10 &= ~gPow2_array[pBone];
    pPed->character->field_0x6 = pField_0x6;
    character = pPed->character;
    SetCharacterBonePositions(character, 3, 0);
    actor = actor_set->actors[pBone];
    if (actor->parent != NULL) {
        BrActorRemove(actor);
    }
}

// FUNCTION: CARMA2_HW 0x004ca8d0
void C2_HOOK_FASTCALL WorkerPedModelChange(tPedestrian* pPed, int pBone, int pModel, int pSet) {
    if (pBone < 0) {
        SetCharacterAllBonesModel(pPed->character, pModel, pSet);
    } else {
        SetCharacterBoneModel(pPed->character, pBone, pModel, pSet);
    }
}

// FUNCTION: CARMA2_HW 0x004ca8a0
/* pPed is the chunk owner and pModel the stored model pointer; both were ints, which truncated them on x64. */
void C2_HOOK_FASTCALL WorkerPedModelChangeUndo(tPedestrian* pPed, int field_0x4, br_model* pModel, int field_0xa) {
    tPedestrian* ped = pPed;

    if (field_0x4 < 0) {
        SetCharacterAllBonesModel(ped->character, -1, field_0xa);
    } else {
        FUN_0040b500(ped->character, field_0x4, pModel, field_0xa);
    }
}

#ifdef C2_USE_ASM
#include "asm/game/replay_workers/00452880_WorkerDroneStraightPos.c"
#else
// FUNCTION: CARMA2_C 0x00452880
void C2_HOOK_FASTCALL WorkerDroneStraightPos(int pDrone_index, tDrone_path_node_section* pSection, tU16 pSpeed, tU16 pProgress) {
    tDrone_spec* drone;
    br_vector3 direction;

    drone = &gDrone_specs[pDrone_index];
    drone->field_0xe4 = DRU16ToScalar(pSpeed, -500.f, 500.f);
    drone->field_0xe0 = 0.f;

    direction.v[0] = (pSection->field_0x1c - DRU16ToScalar(pProgress, 0.f, 255.f)) * pSection->field_0x10.v[0];
    direction.v[1] = (pSection->field_0x1c - DRU16ToScalar(pProgress, 0.f, 255.f)) * pSection->field_0x10.v[1];
    direction.v[2] = (pSection->field_0x1c - DRU16ToScalar(pProgress, 0.f, 255.f)) * pSection->field_0x10.v[2];
    direction.v[0] = -direction.v[0];
    direction.v[1] = -direction.v[1];
    direction.v[2] = -direction.v[2];
    drone->actor->t.t.translate.t.v[0] = gDrone_path_nodes[pSection->node1].position.v[0] + direction.v[0];
    drone->actor->t.t.translate.t.v[1] = gDrone_path_nodes[pSection->node1].position.v[1] + direction.v[1];
    drone->actor->t.t.translate.t.v[2] = gDrone_path_nodes[pSection->node1].position.v[2] + direction.v[2];

    direction.v[0] = pSection->field_0x10.v[0];
    direction.v[1] = pSection->field_0x10.v[1];
    direction.v[2] = pSection->field_0x10.v[2];
    if (drone->form->flags & 0x10) {
        direction.v[1] = 0.f;
    }
    PointActorAlongThisBloodyVector(drone->actor, &direction);
    DoDroneFunkyGroovyThings(drone);
}
#endif

// FUNCTION: CARMA2_HW 0x004da960
void C2_HOOK_FASTCALL WorkerRepulseRay(int pIndex, br_vector3* pOrigin, br_vector3* pVictim, tU32 pTime) {
    gRepulse_links[pIndex].pos_origin = pOrigin;
    gRepulse_links[pIndex].pos_victim = pVictim;
    gRepulse_links[pIndex].time = pTime;
}

#ifdef C2_USE_ASM
#include "asm/game/replay_workers/0043bd70_WorkerCrush.c"
#else
// FUNCTION: CARMA2_C 0x0043bd70
void C2_HOOK_FASTCALL WorkerCrush(br_model* pModel, void* pField_0x8, void* pField_0xe) {
    br_vector3 offset;
    br_vector3 scaled_offset;
    tU16* pWeights;
    float scale;
    int i;
    int vertex_offset;
    ExpandVector3(&offset, (const tCompressed_vector3*)pField_0x8, -1.f, 1.f);
    pWeights = (tU16*)pField_0xe;
    i = 0;
    if (pModel->nvertices > 0) {
        vertex_offset = 0;
        do {
            if (*pWeights != 0) {
                scale = DRU16ToScalar(*pWeights, 0.f, 10.f);
                scaled_offset.v[0] = scale * offset.v[0];
                scaled_offset.v[1] = scale * offset.v[1];
                scaled_offset.v[2] = scale * offset.v[2];
                *(float*)((tU8*)pModel->vertices + vertex_offset) = scaled_offset.v[0] + *(float*)((tU8*)pModel->vertices + vertex_offset);
                *(float*)((tU8*)pModel->vertices + vertex_offset + 4) = scaled_offset.v[1] + *(float*)((tU8*)pModel->vertices + vertex_offset + 4);
                *(float*)((tU8*)pModel->vertices + vertex_offset + 8) = scaled_offset.v[2] + *(float*)((tU8*)pModel->vertices + vertex_offset + 8);
            }
            i++;
            pWeights++;
            vertex_offset += sizeof(br_vertex);
        } while (i < pModel->nvertices);
    }
    if ((pModel->flags & BR_MODF_CUSTOM) != 0 && pModel->user != NULL) {
        *(int*)pModel->user = 1;
        return;
    }
    pModel->custom = JitModelUpdate;
    pModel->flags |= BR_MODF_CUSTOM;
}
#endif

// FUNCTION: CARMA2_HW 0x004f86f0
void C2_HOOK_FASTCALL WorkerShrapnel(int pShrapnel_num, br_vector3* pPos, tU16 pAge, br_material* pMaterial) {
    int i;

    i = pShrapnel_num & 0x7fff;
    if ((gShrapnel_flags & (1 << i)) == 0) {
        BrActorAdd(gNon_track_actor, gShrapnel[i].actor);
    }
    gShrapnel_flags |= 1 << i;
    gShrapnel[i].actor->t.t.translate.t.v[0] = pPos->v[0];
    gShrapnel[i].actor->t.t.translate.t.v[1] = pPos->v[1];
    gShrapnel[i].actor->t.t.translate.t.v[2] = pPos->v[2];
    if ((pShrapnel_num & 0x8000) != 0) {
        gShrapnel[i].age = pAge;
        gShrapnel[i].actor->material = pMaterial;
    }
}

// FUNCTION: CARMA2_HW 0x004ca500
void C2_HOOK_FASTCALL WorkerPedMove(tPedestrian* pPed, int pMove_id, int pSpeed_bits, int pField_0x8, int pField_0x14, int pFrame, br_vector3* pField_0x24, int pAction, br_vector3* pField_0x38) {
    int current_move_id;

    if (!gBOOL_00744804) {
        if (pMove_id != -1) {
            current_move_id = pPed->character->personality->form->moves[pPed->character->field_0x7].id;
            BrMatrix34Copy(&pPed->character->field_0x8c, (br_matrix34*)pField_0x38);
            SetCharacterMove(pPed->character, pMove_id, *(float*)&pSpeed_bits, pField_0x14, pField_0x8, GetTotalTime());
            if (!(pPed->character->field_0x14 & 4)) {
                SetCharacterPosition(pPed->character, pField_0x24, -1);
            }
            if (current_move_id != pMove_id) {
                pPed->character->field_0x1c = (tU16)pFrame;
                SetCharacterBonePositions(pPed->character, 0, 0);
            }
        }
        if (pAction != -1) {
            pPed->action = (tPed_action)pAction;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ca5a0
void C2_HOOK_FASTCALL WorkerPedMoveUndo(tPedestrian* pPed, int pMove_id, float field_0x10, int zero, int zero2, int field_0xa, br_vector3* pField_0x18, int field_0x30, br_vector3* pField_0x38) {
    int old_move_id;

    if (gBOOL_00744804 != 0) {
        return;
    }
    if (pMove_id != -1) {
        old_move_id = pPed->character->personality->form->moves[pPed->character->field_0x7].id;
        BrMatrix34Copy(&pPed->character->field_0x8c, (br_matrix34*)pField_0x38);
        SetCharacterMove(pPed->character, pMove_id, field_0x10, zero2, zero, GetTotalTime());
        if ((pPed->character->field_0x14 & 4) == 0) {
            SetCharacterPosition(pPed->character, pField_0x18, -1);
        }
        if (old_move_id != pMove_id) {
            pPed->character->field_0x1c = field_0xa;
            SetCharacterBonePositions(pPed->character, 0, 0);
            pPed->character->field_0x24 = GetTotalTime();
        }
    }
    if (field_0x30 != -1) {
        pPed->action = field_0x30;
    }
}

#ifdef C2_USE_ASM
#include "asm/game/replay_workers/004ca680_WorkerPedStatus.c"
#else
// FUNCTION: CARMA2_C 0x004ca680
/* field_0x0 is the chunk owner, the tPedestrian* (pointer-sized). */
void C2_HOOK_FASTCALL WorkerPedStatus(uintptr_t field_0x0, tU8 field_0x4, tU8 field_0x5, tU8 field_0x6, tU8 field_0x7, tU8 field_0x9, tU8 field_0xb, br_vector3* p0xc, br_vector3* p0x18, br_vector3* p0x24) {
    tPedestrian* ped = (tPedestrian*)field_0x0;

    if (field_0x5 != 0xff) {
        if (field_0x5 != 0) {
            ped->flags |= 1;
            MakeCharacterRenderable2(ped->character, (int)(tS8)field_0x9);
        } else {
            ped->flags &= ~1;
            CharacterNoLongerRenderable(ped->character);
        }
    }
    if (field_0x7 != 0xff) {
        ped->character->field_0x14 = (int)(tS8)field_0x7;
        ped->character->field_0x5 = field_0xb;
        if ((field_0x6 & 4) != 0 && (field_0x7 & 4) == 0) {
            RecalculateOrientationOfRoot(ped->character);
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/replay_workers/004ca6e0_WorkerPedStatusUndo.c"
#else
// FUNCTION: CARMA2_C 0x004ca6e0
/* field_0x0 is the chunk owner, the tPedestrian* (pointer-sized). */
void C2_HOOK_FASTCALL WorkerPedStatusUndo(uintptr_t field_0x0, tU8 field_0x4, tU8 field_0x5, tU8 field_0x6, tU8 field_0x7, tU8 field_0x8, tU8 field_0xa, br_vector3* p0xc, br_vector3* p0x18, br_vector3* p0x24) {
    tPedestrian* ped;

    ped = (tPedestrian*)field_0x0;
    if (field_0x4 != 0xff) {
        if (field_0x4 != 0) {
            ped->flags |= 1;
            MakeCharacterRenderable2(ped->character, (int)(tS8)field_0x8);
        } else {
            *(tU8*)&ped->flags &= ~1;
            CharacterNoLongerRenderable(ped->character);
        }
    }
    if (field_0x6 == 0xff) {
        return;
    }
    if ((field_0x6 & 4) == 0) {
        if ((field_0x7 & 4) != 0) {
            ped->character->field_0x14 = (int)(tS8)field_0x6;
            ped->character->field_0x5 = field_0xa;
            SetCharacterDirection(ped->character, p0xc, p0x18);
            BrMatrix34Copy(&ped->character->field_0x8c, (br_matrix34*)p0x24);
            SetCharacterBonePositions(ped->character, 0, 0);
            return;
        }
    }
    if ((field_0x7 & 4) == 0 && (field_0x6 & 4) != 0) {
        BrMatrix34Copy(&ped->character->field_0x8c, (br_matrix34*)p0x24);
        SetCharacterBonePositions(ped->character, 0, 0);
        ped->character->field_0x14 = (int)(tS8)field_0x6;
        ped->character->field_0x5 = field_0xa;
        return;
    }
    ped->character->field_0x14 = (int)(tS8)field_0x6;
    ped->character->field_0x5 = field_0xa;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/replay_workers/004eb8f0_WorkerShrapnelShower.c"
#else
// FUNCTION: CARMA2_C 0x004eb8f0
void C2_HOOK_FASTCALL WorkerShrapnelShower(uintptr_t pOwner, int* pShrapnel_spec, tU32 pSeed, br_vector3* pArg4, br_vector3* pArg5, br_vector3* pArg6, br_actor* pArg7, int pTime, undefined4 pArg9, br_matrix34* pTransform, void* pFragment_owner, br_vector3* pPosition, float pDistance, br_vector3* pArg14, undefined4 pArg15) {
    tShrapnel_spec* spec = (tShrapnel_spec*)pShrapnel_spec;
    float fVar1;
    int iVar3;
    int iVar4;
    tU32 uVar5;
    int iVar6;
    int iVar8;
    undefined4 uVar9;
    int bVar12;
    tU8* local_c8;
    int local_c4;
    tNet_message* local_c0;
    tU32 local_70;
    br_matrix34 basis;
    br_matrix34 scale_matrix;
    br_matrix34 emission_transform;
    br_vector3 initial_velocity;
    br_vector3 initial_omega;
    float width;
    float height;
    if (gAction_replay_mode != 0) {
        BrMatrix34Copy(&basis, pTransform);
    } else     if (((spec->type == 2 || spec->type == 3)
                && (spec->initial_pos.type == 2)) && (gINT_006a3334 != 0)) {
            basis.m[0][0] = gMatrix34_006b78a0.m[1][0] - gMatrix34_006b78a0.m[0][0];
            basis.m[0][1] = gMatrix34_006b78a0.m[1][1] - gMatrix34_006b78a0.m[0][1];
            fVar1 = gMatrix34_006b78a0.m[1][2] - gMatrix34_006b78a0.m[0][2];
            basis.m[0][2] = (float)sqrt(fVar1 * fVar1 + basis.m[0][1] * basis.m[0][1] + basis.m[0][0] * basis.m[0][0]);
            if (basis.m[0][2] <= gFloat_0058aec4) {
                basis.m[0][0] = 1.0f;
                basis.m[0][1] = 0.0f;
                basis.m[0][2] = 0.0f;
            } else {
                basis.m[0][2] = (float)gDouble_0058aec8 / basis.m[0][2];
                basis.m[0][0] = basis.m[0][2] * basis.m[0][0];
                basis.m[0][1] = basis.m[0][2] * basis.m[0][1];
                basis.m[0][2] = basis.m[0][2] * fVar1;
            }
            basis.m[1][0] = gMatrix34_006b78a0.m[2][0] - gMatrix34_006b78a0.m[0][0];
            basis.m[1][1] = gMatrix34_006b78a0.m[2][1] - gMatrix34_006b78a0.m[0][1];
            fVar1 = gMatrix34_006b78a0.m[2][2] - gMatrix34_006b78a0.m[0][2];
            basis.m[1][2] = (float)sqrt(fVar1 * fVar1 + basis.m[1][1] * basis.m[1][1] + basis.m[1][0] * basis.m[1][0]);
            if (basis.m[1][2] <= gFloat_0058aec4) {
                basis.m[1][0] = 1.0f;
                basis.m[1][1] = 0.0f;
                basis.m[1][2] = 0.0f;
            } else {
                basis.m[1][2] = (float)gDouble_0058aec8 / basis.m[1][2];
                basis.m[1][0] = basis.m[1][2] * basis.m[1][0];
                basis.m[1][1] = basis.m[1][2] * basis.m[1][1];
                basis.m[1][2] = basis.m[1][2] * fVar1;
            }
            basis.m[2][2] = (float)sqrt(gVector3_006a4688.v[2] * gVector3_006a4688.v[2]
                    + gVector3_006a4688.v[1] * gVector3_006a4688.v[1]
                    + gVector3_006a4688.v[0] * gVector3_006a4688.v[0]);
            if (basis.m[2][2] <= gFloat_0058aec4) {
                basis.m[2][0] = 1.0f;
                basis.m[2][1] = 0.0f;
                basis.m[2][2] = 0.0f;
            } else {
                basis.m[2][2] = (float)gDouble_0058aec8 / basis.m[2][2];
                basis.m[2][0] = basis.m[2][2] * gVector3_006a4688.v[0];
                basis.m[2][1] = basis.m[2][2] * gVector3_006a4688.v[1];
                basis.m[2][2] = basis.m[2][2] * gVector3_006a4688.v[2];
            }
            basis.m[3][0] = gMatrix34_006b78a0.m[1][0];
            basis.m[3][1] = gMatrix34_006b78a0.m[1][1];
            basis.m[3][2] = gMatrix34_006b78a0.m[1][2];
    }

    switch (spec->type) {
    case 0:
        if (gAction_replay_mode != 0 || PointOutOfSight((br_vector3*)pArg6, gYon_squared, gYon_squared) == 0) {
            if (pPosition == NULL) {
                pPosition = (br_vector3*)&gVector3_00661678;
            }
            FUN_004f8b50((br_vector3*)pArg6, &gZero_vector__smash, pPosition,
                    (float)sqrt(pDistance) * gFloat_0058aee0,
                    spec->type_info.abstract.count_materials, spec->type_info.abstract.materials);
        }
        break;
    case 1:
        if (gAction_replay_mode != 0 || PointOutOfSight(pArg6, 0, gYon_squared) == 0) {
            int face_count;
            int vertex_count;
            const tU16* faces;
            const tU16* vertices;

            if (pOwner == 0) {
                face_count = 0;
                vertex_count = 0;
                faces = NULL;
                vertices = NULL;
            } else {
                /* 0x6c/0x70/0x74/0x78 are the 32-bit offsets. Pointers inside the part move on x64. */
                tCar_crush_smashable_part* part = (tCar_crush_smashable_part*)pOwner;

                vertex_count = part->field_0x6c;
                vertices = part->field_0x70;
                face_count = part->field_0x74;
                faces = (const tU16*)part->field_0x78;
            }
            CreateSmashedGlassFragments(pSeed, pArg4, pArg7,
                    (tU32)pTime, face_count, faces, vertex_count,
                    vertices, spec->type_info.shard.material, spec->type_info.shard.field_0x8,
                    spec->type_info.shard.field_0x4, (tSmashable_initial_speed_spec*)&spec->initial_speed,
                    (const int*)&spec->time_info, (tU32)pArg9, (br_matrix34*)pTransform);
        }
        break;
    case 2:
        if (gAction_replay_mode != 0 || PointOutOfSight((br_vector3*)pArg6, 0, gYon_squared) == 0) {
            local_c8 = gINT_006a3334 != 0 ? (tU8*)&basis : NULL;
            uVar5 = rand();
            srand(pSeed);
            iVar3 = spec->type_info.ghost.field_0x0;
            if (iVar3 >= 0) {
                iVar4 = IRandomBetween(iVar3, spec->type_info.ghost.field_0x4);
            } else {
                iVar4 = spec->type_info.ghost.count_actors;
            }
            if (local_c8 != NULL && spec->type_info.ghost.bounds_dx != gFloat_0058aec0
                    && spec->type_info.ghost.bounds_dy != gFloat_0058aec0) {
                width = (float)sqrt(
                    (gMatrix34_006b78a0.m[1][0] - gMatrix34_006b78a0.m[0][0]) * (gMatrix34_006b78a0.m[1][0] - gMatrix34_006b78a0.m[0][0]) +
                    (gMatrix34_006b78a0.m[1][1] - gMatrix34_006b78a0.m[0][1]) * (gMatrix34_006b78a0.m[1][1] - gMatrix34_006b78a0.m[0][1]) +
                    (gMatrix34_006b78a0.m[1][2] - gMatrix34_006b78a0.m[0][2]) * (gMatrix34_006b78a0.m[1][2] - gMatrix34_006b78a0.m[0][2]));
                height = (float)sqrt(
                    (gMatrix34_006b78a0.m[2][0] - gMatrix34_006b78a0.m[0][0]) * (gMatrix34_006b78a0.m[2][0] - gMatrix34_006b78a0.m[0][0]) +
                    (gMatrix34_006b78a0.m[2][1] - gMatrix34_006b78a0.m[0][1]) * (gMatrix34_006b78a0.m[2][1] - gMatrix34_006b78a0.m[0][1]) +
                    (gMatrix34_006b78a0.m[2][2] - gMatrix34_006b78a0.m[0][2]) * (gMatrix34_006b78a0.m[2][2] - gMatrix34_006b78a0.m[0][2]));
                if (width < gDouble_0058aee8 || height < gDouble_0058aee8) {
                    break;
                }
                BrMatrix34Scale(&scale_matrix, width / spec->type_info.ghost.bounds_dx, height / spec->type_info.ghost.bounds_dy, 1.0f);
                BrMatrix34Mul(&emission_transform, &scale_matrix, &basis);
                local_c8 = (tU8*)&emission_transform;
            }

            iVar6 = 0;
            if (iVar4 > 0) {
                do {
                    br_actor* src_actor;
                    tSmash_vertex* frag;
                    if (iVar3 >= 0) {
                        int idx = IRandomBetween(0, spec->type_info.ghost.count_actors - 1);
                        src_actor = spec->type_info.ghost.actors[idx];
                    } else {
                        src_actor = spec->type_info.ghost.actors[iVar6];
                    }
                    frag = FindShrapnelFragment(src_actor->model, (tU32)pArg9, 4);
                    if (frag == NULL) {
                        break;
                    }
                    fVar1 = PositionFragment(frag->actor,
                            &spec->initial_pos,
                            src_actor, pArg5, pArg6,
                            pArg7, (float*)pFragment_owner, (br_matrix34*)local_c8);
                    ApplyInitialMovement((undefined4*)&spec->initial_speed,
                            (br_vector3*)pArg4, &frag->v, &frag->omega,
                            fVar1, &gZero_vector__smash, pArg14,
                            &frag->actor->t.t.translate.t);
                    frag->field_0xc = pTime;
                    frag->time_last_move = pTime;
                    frag->end_time = pTime + spec->time_info.max_time;
                    iVar8 = IRandomBetween(spec->time_info.min_time, spec->time_info.max_time);
                    iVar6++;
                    frag->field_0x10 = iVar8 + pTime;
                } while (iVar6 < iVar4);
            }
            srand(uVar5);
        }
        break;
    case 3:
        bVar12 = gINT_006a3334 != 0;
        local_c0 = NULL;
        if (gNet_mode != 3 || gINT_006a8294 != 0) {
            iVar3 = spec->type_info.noncar.amount_min;
            if (iVar3 >= 0) {
                iVar4 = IRandomBetween(iVar3, spec->type_info.noncar.amount_max);
            } else {
                iVar4 = spec->type_info.noncar.count_actors;
            }
            local_c4 = 0;
            if (iVar4 > 0) {
                do {
                    br_actor* src_actor;
                    br_actor* cloned_actor;
                    tNon_car_spec* non_car;
                    uVar5 = rand();
                    local_70 = uVar5;
                    if (gMax_count_non_cars <= gProgram_state.track_spec.count_non_cars) {
                        break;
                    }
                    if (gNet_mode == 2) {
                        local_c0 = NetBuildGuaranteedMessage(0x22, 0);
                        local_c0->contents.shrapnel_non_car.seed = uVar5;
                        local_c0->contents.shrapnel_non_car.non_car_index = (tU16)gProgram_state.track_spec.count_non_cars;
                    }
                    if (iVar3 >= 0) {
                        iVar6 = IRandomBetween(0, spec->type_info.noncar.count_actors - 1);
                        src_actor = spec->type_info.noncar.actors[iVar6];
                    } else {
                        src_actor = spec->type_info.noncar.actors[local_c4];
                    }
                    if (gNet_mode == 2) {
                        local_c0->contents.shrapnel_non_car.actor_id = *(tU16*)(src_actor->identifier + 1);
                    }
                    cloned_actor = CloneActor(src_actor);
                    sprintf(cloned_actor->identifier + 4, "%04d.ACT", gProgram_state.track_spec.count_non_cars);
                    gProgram_state.track_spec.non_car_list[gProgram_state.track_spec.count_non_cars] = cloned_actor;
                    gProgram_state.track_spec.count_non_cars++;
                    BrActorAdd(gDont_render_actor, cloned_actor);
                    fVar1 = PositionFragment(cloned_actor,
                            &spec->initial_pos, cloned_actor,
                            pArg5, pArg6, pArg7,
                            (float*)pFragment_owner, &basis);
                    if (cloned_actor->type_data != NULL || (non_car = DoPullActorFromWorld(cloned_actor)) == NULL) {
                        BrActorRemove(cloned_actor);
                        BrActorFree(cloned_actor);
                        gProgram_state.track_spec.count_non_cars--;
                        break;
                    }
                    uVar5 = rand();
                    ApplyInitialMovement((undefined4*)&spec->initial_speed,
                            (br_vector3*)pArg4, &initial_velocity, &initial_omega,
                            fVar1, &gZero_vector__smash, pArg14,
                            &cloned_actor->t.t.translate.t);
                    non_car->collision_info->v.v[0] = (float)(initial_velocity.v[0] * gDouble_0058aeb8);
                    non_car->collision_info->v.v[1] = (float)(initial_velocity.v[1] * gDouble_0058aeb8);
                    non_car->collision_info->v.v[2] = (float)(initial_velocity.v[2] * gDouble_0058aeb8);
                    non_car->collision_info->omega.v[0] = (float)(initial_omega.v[0] * gDouble_0058aef0);
                    non_car->collision_info->omega.v[1] = (float)(initial_omega.v[1] * gDouble_0058aef0);
                    non_car->collision_info->omega.v[2] = (float)(initial_omega.v[2] * gDouble_0058aef0);
                    non_car->collision_info->disable_move_rotate = 0;
                    srand(local_70);
                    iVar8 = PercentageChance(spec->type_info.noncar.probability_fire);
                    if (iVar8 != 0 && spec->type_info.noncar.count_fire_columns > 0) {
                        iVar8 = 0;
                        do {
                            v11model* prep = (v11model*)cloned_actor->model->prepared;
                            int smokiness;

                            uVar9 = IRandomBetween(0, prep->groups[0].nvertices);
                            smokiness = IRandomBetween(spec->type_info.noncar.min_smokiness, spec->type_info.noncar.max_smokiness);
                            /* As the original (0x004ebf52): (2, actor, non-car as the car, no object, smokiness,
                             * vertex, 10000000 ms). The old 5-int cast dropped colour and lifetime and cut the
                             * non-car pointer to 32 bits, crashing in CreateSmokeColumn2 on x64. */
                            CreateSmokeColumn2(2, cloned_actor, (tCar_spec*)non_car, NULL, smokiness, (int)uVar9, 0x989680);
                            iVar8++;
                        } while (iVar8 < spec->type_info.noncar.count_fire_columns);
                    }
                    if (gNet_mode == 2) {
                        BrMatrix34Copy(&basis, &gMatrix34_006b78a0);
                        local_c0->contents.shrapnel_non_car.velocity.v[0] = non_car->collision_info->v.v[0];
                        local_c0->contents.shrapnel_non_car.velocity.v[1] = non_car->collision_info->v.v[1];
                        local_c0->contents.shrapnel_non_car.velocity.v[2] = non_car->collision_info->v.v[2];
                        local_c0->contents.shrapnel_non_car.omega.v[0] = non_car->collision_info->omega.v[0];
                        local_c0->contents.shrapnel_non_car.omega.v[1] = non_car->collision_info->omega.v[1];
                        local_c0->contents.shrapnel_non_car.omega.v[2] = non_car->collision_info->omega.v[2];
                        local_c0->contents.shrapnel_non_car.probability_fire = spec->type_info.noncar.probability_fire;
                        local_c0->contents.shrapnel_non_car.count_fire_columns = spec->type_info.noncar.count_fire_columns;
                        local_c0->contents.shrapnel_non_car.min_smokiness = spec->type_info.noncar.min_smokiness;
                        local_c0->contents.shrapnel_non_car.max_smokiness = spec->type_info.noncar.max_smokiness;
                    }
                    FUN_004c8940(gProgram_state.track_spec.count_non_cars - 1);
                    if (gNet_mode == 2) {
                        NetGuaranteedSendMessageToAllPlayers(gCurrent_net_game, local_c0, 0);
                    }
                    srand(uVar5);
                    local_c4++;
                } while (local_c4 < iVar4);
            }
        }
        break;
    }
    if (spec->type == 2 || spec->type == 1) {
        PipeSingleShrapnelShower(pArg9, pTime, pSeed, pOwner, pArg4,
                pPosition, pDistance, pArg5, pArg6,
                pShrapnel_spec, (br_bounds3*)pFragment_owner, pArg7,
                spec->type == 2 ? &basis : pTransform,
                pArg14, &gMatrix34_006b78a0);
        gCount_shrapnel_shower_calls++;
    }
}
#endif

typedef struct {
    uintptr_t subject_index; /* the chunk owner: pointer-sized, so data is at +8 on x64 */
    union {
        tPipe_smudge_data smudge;
    } data;
} tPipe_chunk_smudge_view;

// FUNCTION: CARMA2_HW 0x004c9070
void C2_HOOK_FASTCALL WorkerSmudge(tPipe_chunk** pChunk, int pScale) {
    int i;
    int v;
    tU8 inc;
    br_model* model_ptr;
    tCar_spec* car;

#define chunk (*(tPipe_chunk_smudge_view**)pChunk)

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPipe_chunk_smudge_view, data, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPipe_smudge_data, vertex_changes, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmudged_vertex, light_index, 0x2);
    C2_HOOK_BUG_ON(sizeof(tSmudged_vertex) != 0x4);

    if ((chunk->subject_index >> 8) == eVehicle_self) {
        car = &gProgram_state.current_car;
    } else {
        car = GetCarSpec(chunk->subject_index >> 8, chunk->subject_index & 0xff);
    }
    model_ptr = car->car_actor->model;
    for (i = 0; i < chunk->data.smudge.vertex_count; i++) {
        v = chunk->data.smudge.vertex_changes[i].vertex_index;
        inc = chunk->data.smudge.vertex_changes[i].light_index * pScale;
        model_ptr->prepared->groups->vertex_colours[v] = ((model_ptr->prepared->groups->vertex_colours[v] & 0xff000000u) + ((br_colour)inc << 24)) & 0xff000000u;
        if (model_ptr->flags & BR_MODF_UPDATEABLE) {
            model_ptr->vertices[model_ptr->prepared->groups->vertex_user[v]].index = BR_ALPHA(model_ptr->prepared->groups->vertex_colours[v]) + inc;
        }
    }

#undef chunk
}
