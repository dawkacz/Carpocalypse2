#include "explosions.h"

#include "animation.h"

#include "errors.h"

#include "globvars.h"
#include "graphics.h"
#include "loading.h"
#include "piping.h"

#include "smashing.h"

#include "utility.h"
#include "world.h"

#include "brender/brender.h"

#include "c2_fn.h"
#include "c2_hooks.h"
#include "c2_string.h"

#include "carpocalypse2_macros.h"

// GLOBAL: CARMA2_HW 0x006a55c8
extern tExplosion gExplosions[50];
extern const double gDouble_0058aeb8;

// GLOBAL: CARMA2_HW 0x006a6d40

// GLOBAL: CARMA2_HW 0x006a55c8
extern tExplosion gExplosions[50];
// GLOBAL: CARMA2_HW 0x006a6d40
tSmash_explosion gSmash_explosions[20];

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern float C2_HOOK_STDCALL FRandomBetween(float pA, float pB);
extern tU32 C2_HOOK_FASTCALL GetTotalTime(void);
extern int C2_HOOK_FASTCALL IRandomBetween(int pA, int pB);
extern int C2_HOOK_FASTCALL PercentageChance(int pC);
extern br_uint_8 bl;
extern tSmashable_item_spec gPowerup_respawn_smashable;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern br_actor* C2_HOOK_CDECL BrActorAdd();
extern br_actor* C2_HOOK_CDECL BrActorRemove();
extern void C2_HOOK_CDECL BrMaterialUpdate();
extern void C2_HOOK_CDECL BrMatrix34ApplyV();
extern void C2_HOOK_CDECL BrMatrix34PreRotateZ();
extern void C2_HOOK_CDECL BrMatrix34PreScale();
extern int C2_HOOK_FASTCALL PointOutOfSight(const br_vector3* pPoint, undefined4 pArg2, br_scalar pMax_distance);
extern br_actor* gCamera;
extern char gConst_kangeroo_force_factor[];
extern br_actor* gNon_track_actor;
extern int gPed_676914;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gFloat_0058aeb0[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchFloat_0058aeb0[];
#endif
#ifdef C2_USE_ASM
#include "asm/game/explosions/004eaac0_ResetExplosions.c"
#else
// FUNCTION: CARMA2_C 0x004eaac0
void C2_HOOK_FASTCALL ResetExplosions(void) {
    int i;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gExplosions) != 50);
    C2_HOOK_BUG_ON(sizeof(gExplosions[0]) != 0x78);
    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gSmash_explosions) != 20);
    C2_HOOK_BUG_ON(sizeof(gSmash_explosions[0]) != 0xc8);

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gExplosions); i++) {
        gExplosions[i].start = 0;
        gExplosions[i].finished = 0;
    }
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gSmash_explosions); i++) {
        gSmash_explosions[i].active = 0;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004f5ec0
void C2_HOOK_FASTCALL ReadExplosionInfo(FILE* pF, int* pChance_explosion, int* pExplosion_sound_id, tExplosion_animation* pExplosion_groups) {
    tPath_name the_path;
    char* name;
    char s[256];

    /* Wasted explosion settings */

    /* Percentage chance of car exploding */
    *pChance_explosion = GetAnInt(pF);
    /* Sound ID */
    *pExplosion_sound_id = GetAnInt(pF);

    PathCat(the_path, gApplication_path, "COMMON");
    /* Name of pixelmap file */
    GetALineAndDontArgue(pF, s);
    name = strtok(s, "\t ,/");
    name[strlen(name) - 4] = '\0';
    PathCat(the_path, the_path, name);
    LoadAllImagesInDirectory(&gMisc_storage_space, the_path);
    ReadExplosion(pF, pExplosion_groups);
}

/* PointOutOfSight, except that in action replay nothing counts as out of sight: MungeExplosions (0x004eab63)
 * skips the test while replaying, so the explosions of a replay always show. Returns non-zero when hidden. */
int C2_HOOK_FAKE_THISCALL PointOutOfSightNotAR(const br_vector3* pPoint, undefined4 pArg2, float pMax_distance) {

    if (gAction_replay_mode) {
        return 0;
    }
    return PointOutOfSight(pPoint, pArg2, pMax_distance);
}

#ifdef C2_USE_ASM
#include "asm/game/explosions/004eaaf0_MungeExplosions.c"
#else
// FUNCTION: CARMA2_C 0x004eaaf0
void C2_HOOK_FASTCALL C2_FN(MungeExplosions)(void) {
    int i;
    tU32 now;

    now = GetTotalTime();
    for (i = 0; i < CARPOCALYPSE2_ASIZE(gExplosions); i++) {
        tExplosion* explosion = &gExplosions[i];
        int frame;
        undefined prev_frame;
        br_vector3 tv;

        if (explosion->start == 0) {
            continue;
        }
        frame = (now - explosion->start) / explosion->period;
        prev_frame = explosion->field_0x8;
        if (now < explosion->start) {
            if (explosion->actor->parent != NULL) {
                BrActorRemove(explosion->actor);
            }
            continue;
        }
        if (frame >= explosion->count_frames) {
            if (explosion->actor->parent != NULL) {
                BrActorRemove(explosion->actor);
            }
            explosion->finished = 1;
            continue;
        }
        if (PointOutOfSightNotAR(&explosion->collision_actor->t.t.translate.t CARPOCALYPSE2_THISCALL_EDX, 0.f)) {
            if (explosion->actor->parent != NULL) {
                BrActorRemove(explosion->actor);
            }
            continue;
        }
        explosion->field_0x8 = frame;
        if (explosion->actor->parent == NULL) {
            BrActorAdd(gNon_track_actor, explosion->actor);
        }
        if (frame != prev_frame) {
            explosion->actor->material->colour_map = explosion->frames[frame].map;
            BrMaterialUpdate(explosion->actor->material, BR_MATU_ALL);
        }
        if (explosion->actor->material->colour_map == NULL) {
            if (explosion->actor->parent != NULL) {
                BrActorRemove(explosion->actor);
            }
            continue;
        }
        explosion->actor->t.t.mat = gCamera->t.t.mat;
        BrMatrix34ApplyV(&tv, &explosion->field_0x1c, &explosion->collision_actor->t.t.mat);
        /* Camera copy above plants the sprite on the camera. Retail replaces that with the collectible position. */
        BrVector3Add(&explosion->actor->t.t.translate.t, &explosion->collision_actor->t.t.translate.t, &tv);
        BrMatrix34PreScale(&explosion->actor->t.t.mat,
            (float)explosion->actor->material->colour_map->width * explosion->field_0x14 / 128.f,
            (float)explosion->actor->material->colour_map->height * explosion->field_0x14 / 128.f,
            1.f);
        BrMatrix34PreRotateZ(&explosion->actor->t.t.mat, explosion->angle);
    }
}
#endif

// GLOBAL: CARMA2_HW 0x006a82a0
int gNext_explosion_slot;

// FUNCTION: CARMA2_HW 0x004c8920
void C2_HOOK_FASTCALL PipeSingleExplosion(int pIndex, const tExplosion* pData) {
    ARDoSingleVariedSession(ePipe_chunk_explosion, pIndex, 1, sizeof(tExplosion), 0, pData);
}

// FUNCTION: CARMA2_HW 0x004c89f0
void C2_HOOK_FASTCALL FUN_004c89f0(uintptr_t pOwner) {
    return ARDoSingleSession(0x23, pOwner, &gZero_vector__smash, sizeof(gZero_vector__smash.v[0]));
}

#ifdef C2_USE_ASM
#include "asm/game/explosions/004ead00_Explode.c"
#else
// FUNCTION: CARMA2_C 0x004ead00
void C2_HOOK_FASTCALL Explode(tExplosion_animation* pExplosion_animation, br_actor* pActor, br_bounds3* pBounds, br_vector3* pPos) {
    /* Spawns the sprites of every group of pExplosion_animation around pActor. Each sprite is offset, in pActor's
     * model space, by a random magnitude in [min_factor * bounds.max, max_factor * bounds.max] per axis with a
     * random sign, plus pPos (optional) and the group offset. A sprite takes the first never-used slot
     * (start == 0), otherwise the next finished slot after gNext_explosion_slot; with none free it is dropped. */
    int i;
    int j;
    int k;
    int count;
    tU32 now;
    tExplosion_animation_group* group;
    float min_x, max_x;
    float min_y, max_y;
    float min_z, max_z;
    float px;
    float py;
    float pz;
    float scaling;
    int frametime;
    tU32 start;
    int angle;
    tExplosion* slot;
    int slot_index;

    now = GetTotalTime();
    if (pActor == NULL) {
        return;
    }
    for (i = 0; i < pExplosion_animation->count_groups; i++) {
        group = &pExplosion_animation->groups[i];
        count = IRandomBetween((tS16)group->min_count, (tS16)group->max_count);
        /* Both ends scale bounds.max (0x004ead41: [esi+0xc/0x10/0x14]), never bounds.min. */
        min_x = group->min_xyz_factor.v[0] * pBounds->max.v[0];
        max_x = group->max_xyz_factor.v[0] * pBounds->max.v[0];
        min_y = group->min_xyz_factor.v[1] * pBounds->max.v[1];
        max_y = group->max_xyz_factor.v[1] * pBounds->max.v[1];
        min_z = group->min_xyz_factor.v[2] * pBounds->max.v[2];
        max_z = group->max_xyz_factor.v[2] * pBounds->max.v[2];
        for (j = 0; j < count; j++) {
            /* Each sprite draws its own offset, so a group spreads out instead of stacking on one point. */
            px = FRandomBetween(min_x, max_x);
            px *= PercentageChance(50) ? 1.f : -1.f;
            py = FRandomBetween(min_y, max_y);
            py *= PercentageChance(50) ? 1.f : -1.f;
            pz = FRandomBetween(min_z, max_z);
            pz *= PercentageChance(50) ? 1.f : -1.f;
            if (pPos != NULL) {
                px += pPos->v[0];
                py += pPos->v[1];
                pz += pPos->v[2];
            }
            px += group->offset.v[0];
            py += group->offset.v[1];
            pz += group->offset.v[2];
            if (group->rotate_modus != kExplosionRotateModus_NoRotate) {
                angle = IRandomBetween(0, 0xffff);
            } else {
                angle = 0;
            }
            scaling = FRandomBetween(group->min_scaling_factor, group->max_scaling_factor);
            frametime = IRandomBetween((tS16)group->min_frametime_ms, (tS16)group->max_frametime_ms);
            start = now + IRandomBetween((tS16)group->min_start_delay_ms, (tS16)group->max_start_delay_ms);
            slot = NULL;
            for (k = 0; k < (int)CARPOCALYPSE2_ASIZE(gExplosions); k++) {
                if (gExplosions[k].start == 0) {
                    slot = &gExplosions[k];
                    slot_index = k;
                    break;
                }
            }
            if (slot == NULL) {
                /* Only ResetExplosions zeroes start, so after 50 sprites in a race every slot is reused from here:
                 * scan once round from gNext_explosion_slot + 1 for a FINISHED slot (0x004eaf4e). */
                k = gNext_explosion_slot;
                do {
                    k++;
                    if (k >= (int)CARPOCALYPSE2_ASIZE(gExplosions)) {
                        k = 0;
                    }
                    if (gExplosions[k].finished != 0) {
                        gNext_explosion_slot = k;
                        slot = &gExplosions[k];
                        slot_index = k;
                        break;
                    }
                } while (k != gNext_explosion_slot);
                if (slot == NULL) {
                    return;
                }
            }
            slot->start = start;
            slot->period = frametime;
            slot->count_frames = (tU8)group->count_frames;
            slot->field_0x14 = (float)(scaling * gDouble_0058aeb8);
            slot->collision_actor = pActor;
            slot->finished = 0;
            slot->field_0x8 = 0xff;
            for (k = 0; k < group->count_frames; k++) {
                slot->frames[k].opacity = group->frames[k].opacity;
                slot->frames[k].map = group->frames[k].map;
            }
            slot->field_0x1c.v[0] = px;
            slot->field_0x1c.v[1] = py;
            slot->field_0x1c.v[2] = pz;
            slot->angle = (br_angle)angle;
            C2_SEAM(ExplosionSprite);
            PipeSingleExplosion(slot_index, slot);
        }
    }
}
#endif
// FUNCTION: CARMA2_HW 0x004f5fa0
void C2_HOOK_FASTCALL AddFacesToModel(br_model* pModel, int pFace_count, const tU16* pFace_data, br_material* pMaterial) {
    br_face* face;
    const tU16* face_data;
    int i;

    face = &pModel->faces[pModel->nfaces];
    if (pFace_count > 0) {
        face_data = pFace_data;
        i = pFace_count;
        do {
            face->material = pMaterial;
            face->vertices[0] = face_data[0];
            face->vertices[1] = face_data[1];
            face->vertices[2] = face_data[2];
            face->smoothing = face_data[3];
            face->flags = 0;
            face++;
            face_data += 4;
            i--;
        } while (i != 0);
    }
    pModel->nfaces += (br_int_16)pFace_count;
    DRModelUpdateAndKevificateMaterials(pModel, BR_MODU_ALL);
}
