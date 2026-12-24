/* A log of what gets smashed: see object_log.h. */
#include "devtools/object_log.h"

#include "errors.h"

#include <stdlib.h>

/* Asked each time: a smash is rare enough, and it can be switched while the game runs in a debugger. */
static int Enabled(void) {
    return getenv("C2_OBJLOG") != NULL;
}

void C2_HOOK_FASTCALL ObjectLog_SmashInput(const tCar_crush_smashable_part* pSmashable, const br_actor* pActor, float pImpulse, int pLevel) {
    int level;

    if (!Enabled()) {
        return;
    }
    dr_dprintf("SMASHINPUT part=%p material=%p actor=%p input=%.7g current=%d count=%d",
        (const void*)pSmashable, (const void*)pSmashable->funk_material, (const void*)pActor, pImpulse, pLevel, pSmashable->count_smashable_levels);
    for (level = 1; level < pSmashable->count_smashable_levels && level <= 3; level++) {
        dr_dprintf("SMASHTHRESH part=%p level=%d threshold=%.7g collision=%d", (const void*)pSmashable, level,
            pSmashable->levels[level].trigger_threshold, pSmashable->levels[level].collision_type);
    }
}

void C2_HOOK_FASTCALL ObjectLog_SmashApplied(const tQueued_smash* pSmash, const tCar_crush_smashable_part* pSmashable, const br_actor* pActor, int pOld_level) {
    int level = (int)pSmashable->field_0x4c;

    if (!Enabled()) {
        return;
    }
    dr_dprintf("SMASHLOG actor=%p model=%p material=%p car=%p from=%d to=%d count=%d collision=%d name=%.48s", (const void*)pActor,
        (const void*)pActor->model, (const void*)pSmashable->funk_material, (const void*)pSmash->car, pOld_level, level,
        pSmashable->count_smashable_levels, pSmashable->levels[level].collision_type, pSmashable->funk_material->identifier);
}

void C2_HOOK_FASTCALL ObjectLog_GlassFragments(const br_actor* pActor, int pFace_count, int pVertex_count, const tU16* pIndices) {
    const br_model* model = pActor->model;
    int minimum = 65535;
    int maximum = 0;
    int i;

    if (!Enabled()) {
        return;
    }
    for (i = 0; i < pVertex_count && i < 200; i++) {
        if (pIndices[i] < minimum) {
            minimum = pIndices[i];
        }
        if (pIndices[i] > maximum) {
            maximum = pIndices[i];
        }
    }
    dr_dprintf("GLASSFRAG actor=%p user=%p model=%p faces=%d vertices=%d indices=%p range=%d..%d",
        (const void*)pActor, pActor->user, (const void*)model, pFace_count, pVertex_count, (const void*)pIndices, minimum, maximum);
    dr_dprintf("GLASSFRAG model_name=%.48s actor_name=%.48s",
        model->identifier != NULL ? model->identifier : "<NULL>",
        pActor->identifier != NULL ? pActor->identifier : "<NULL>");
    dr_dprintf("GLASSFRAG model_nv=%u nf=%u flags=%04x source=%p prepared=%p stored=%p",
        model->nvertices, model->nfaces, model->flags, (const void*)model->vertices, (const void*)model->prepared, (const void*)model->stored);
    for (i = 0; i < pVertex_count && i < 200; i++) {
        dr_dprintf("GLASSFRAG index[%d]=%u%s", i, pIndices[i], pIndices[i] >= model->nvertices ? " OUTSIDE_MODEL" : "");
    }
}
