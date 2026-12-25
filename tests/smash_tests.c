/* Smash subsystem tests (smashing.c, smash.c): smash targets and material identifiers, glass fragments, repair
 * animations, the smash actor search and trigger connotations, and collectible indices.
 * Runs without game data, a window or a renderer.
 */
#include "car.h"
#include "carpocalypse2_macros.h"
#include "crush.h"
#include "drmem.h"
#include "globvars.h"
#include "globvrpb.h"
#include "netgame.h"
#include "network.h"
#include "oil.h"
#include "opponent.h"
#include "physics.h"
#include "racemem.h"
#include "smash.h"
#include "smashing.h"
#include "world.h"
#include "test_harness.h"

#include <brender/brender.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern br_actor* gNon_track_actor;

static void test_smash_targets(void) {
    br_model m;
    br_actor a;

    memset(&m, 0, sizeof(m));
    memset(&a, 0, sizeof(a));

    InitSmashTargets();
    ExpectInt("init clears target count", gCount_smashable_race_targets, 0);

    AddSmashableRaceTarget(&m, &a, 42);
    ExpectInt("adds target", gCount_smashable_race_targets, 1);
    ExpectTrue("target model stored", gSmashable_race_targets[0].model == &m);
    ExpectTrue("target actor stored", gSmashable_race_targets[0].actor == &a);
    ExpectInt("target field_0x8 stored", gSmashable_race_targets[0].field_0x8, 42);

    InitSmashTargets();
    ExpectInt("re-init resets count", gCount_smashable_race_targets, 0);
}

static void test_smash_material_identifier(void) {
    br_material* mat;
    char* id;

    mat = BrMaterialAllocate("GLASS01.MAT");
    id = BrResStrDup(mat, "GLASS01.MAT");
    mat->identifier = id;
    SplondificatalizeIdentifier(mat, &mat->identifier, 2);
    ExpectTrue("identifier contains pipe marker", strchr(mat->identifier, '|') != NULL);
    ExpectTrue("identifier preserves .MAT suffix", strstr(mat->identifier, ".MAT") != NULL);
    BrMaterialFree(mat);
}

static void test_glass_fragments(void) {
    br_model m;
    tSmash_vertex* frag;

    memset(&m, 0, sizeof(m));
    /* FindShrapnelFragment parents the fragment actor to the non-track root,
     * which the race loader normally creates. */
    gNon_track_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    InitGlassFragments();
    frag = FindShrapnelFragment(&m, 123, 5);
    ExpectTrue("allocates a fragment", frag != NULL);
    /* A fragment is live while end_time != 0; KillFragment must end it. */
    frag->end_time = 1;
    KillFragment(frag);
    ExpectInt("KillFragment clears end_time", (int)frag->end_time, 0);
}

/* Regression: tRepair_animation.field_0x8 used to be undefined4, truncating the tCar_spec* on x64. AddRepairAnimationToQueue
 * must round-trip a >4 GiB car pointer, reuse the slot of a smashable already queued, and ignore requests once all 25
 * slots are taken. */
static void test_repair_animation_pointers(void) {
    tCar_crush_smashable_part smashable;
    tCar_crush_smashable_part* fake_part[26];
    tCar_spec* car_a = (tCar_spec*)C2TestHighPointer(1);
    tCar_spec* car_b = (tCar_spec*)C2TestHighPointer(2);
    int i;
    int used;

    memset(gRepair_animations, 0, sizeof(gRepair_animations));
    for (i = 0; i < 26; i++) {
        fake_part[i] = (tCar_crush_smashable_part*)C2TestHighPointer(100 + i);
    }

    AddRepairAnimationToQueue(car_a, fake_part[0]);
    ExpectPtr("smashable stored in first free slot", gRepair_animations[0].field_0x0, fake_part[0]);
    ExpectPtr("car pointer round-trips without truncation", gRepair_animations[0].field_0x8, car_a);

    AddRepairAnimationToQueue(car_b, fake_part[0]);
    ExpectPtr("queueing the same smashable reuses its slot (car updated)", gRepair_animations[0].field_0x8, car_b);
    ExpectPtr("no second slot claimed for the same smashable", gRepair_animations[1].field_0x0, NULL);

    for (i = 1; i < 26; i++) {
        AddRepairAnimationToQueue(car_a, fake_part[i]);
    }
    used = 0;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gRepair_animations); i++) {
        if (gRepair_animations[i].field_0x0 != NULL) {
            used++;
        }
    }
    ExpectInt("queue is capped at 25 animations", used, 25);
    ExpectPtr("26th request dropped, last slot keeps its smashable", gRepair_animations[24].field_0x0, fake_part[24]);

    /* MungeAnimationRepairs must release an animation whose smashable has no repair levels left, without touching
     * the (fake) car pointer. */
    memset(gRepair_animations, 0, sizeof(gRepair_animations));
    memset(&smashable, 0, sizeof(smashable));
    gRepair_animations[3].field_0x0 = &smashable;
    gRepair_animations[3].field_0x4 = (tU32)-1000;
    gRepair_animations[3].field_0x8 = car_a;
    MungeAnimationRepairs();
    ExpectPtr("finished animation is released", gRepair_animations[3].field_0x0, NULL);
    ExpectPtr("car pointer untouched by release", gRepair_animations[3].field_0x8, car_a);

    memset(gRepair_animations, 0, sizeof(gRepair_animations));
}

/* Regression: FUN_004edb20 is passed to DRActorEnumRecurse as a br_actor_enum_cbfn, so it must have that exact
 * signature (intptr_t return, void* context); assigning it below fails to compile otherwise. */
static void test_smash_actor_search_callback(void) {
    br_actor_enum_cbfn* callback = FUN_004edb20;
    br_bounds3 bounds;
    tSmash_actor_search_context search;
    br_actor outside;
    br_actor inside[21];
    char ids[21][4];
    char outside_id[4] = "&10";
    int i;

    BrVector3Set(&bounds.min, -1.f, -1.f, -1.f);
    BrVector3Set(&bounds.max, 1.f, 1.f, 1.f);
    memset(&search, 0, sizeof(search));
    search.bounds = &bounds;
    search.field_0x4 = -1;

    memset(&outside, 0, sizeof(outside));
    outside.identifier = outside_id;
    BrVector3Set(&outside.t.t.translate.t, 5.f, 0.f, 0.f);
    ExpectTrue("actor outside bounds is skipped", callback(&outside, &search) == 0);
    ExpectInt("outside actor not collected", search.count, 0);

    for (i = 0; i < 21; i++) {
        memset(&inside[i], 0, sizeof(inside[i]));
        ids[i][0] = '&';
        ids[i][1] = '1';
        ids[i][2] = '0';
        ids[i][3] = '\0';
        inside[i].identifier = ids[i];
        BrVector3Set(&inside[i].t.t.translate.t, 0.f, 0.f, 0.f);
    }
    ExpectTrue("actor inside bounds is accepted", callback(&inside[0], &search) == 0);
    ExpectInt("inside actor collected", search.count, 1);
    ExpectPtr("collected actor pointer is stored whole", search.actors[0], &inside[0]);

    for (i = 1; i < 20; i++) {
        callback(&inside[i], &search);
    }
    ExpectInt("context holds 20 actors", search.count, 20);
    ExpectTrue("a full context asks the enumeration to stop", callback(&inside[20], &search) == -1);
    ExpectInt("count not exceeded", search.count, 20);
}

/* Regression: ApplySmashTriggerEffect took a shortcut for smashable mode 3 (Remove): it hid the actor, played its
 * own copy of the first sound / explosion, and returned without the connotations' shrapnel shower, side effects,
 * award or race-variable changes. The original runs those through SmashItIntoVerySmallPiecesIndeed for every mode
 * that changed something. Invariant: removing a visible actor sets *pFlag and applies the connotation's variable
 * change exactly once (observable through the race-variable memory); hitting the now-removed actor again changes
 * nothing (returns -1, no flag, no second variable change); a hit under the removal threshold does nothing. */
static void test_smash_trigger_remove_runs_connotations(void) {
    enum { kVariable = 7 };
    tSmashable_item_spec* spec;
    tPhysics_object* object;
    tRace_list_spec* race_spec;
    br_actor* universe;
    br_actor* actor;
    br_vector3 point;
    br_vector3 normal;
    br_vector3 direction;
    tRace_list_spec* old_race_spec;
    br_actor* old_universe;
    int old_replay_mode;
    int flag;
    int before;
    float result;

    spec = (tSmashable_item_spec*)calloc(1, sizeof(*spec));
    object = (tPhysics_object*)calloc(1, sizeof(*object));
    race_spec = (tRace_list_spec*)calloc(1, sizeof(*race_spec));
    ExpectTrue("allocated fixtures", spec != NULL && object != NULL && race_spec != NULL);
    if (spec == NULL || object == NULL || race_spec == NULL) {
        return;
    }
    universe = BrActorAllocate(BR_ACTOR_NONE, NULL);
    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrActorAdd(universe, actor);
    actor->render_style = BR_RSTYLE_DEFAULT;

    spec->mode = kSmashableMode_Remove;
    spec->mode_data.shrapnel.removal_threshold = 2.f;
    spec->mode_data.shrapnel.connotations.award.frequency = kRepeatability_None;
    spec->mode_data.shrapnel.connotations.variable_changes.count = 1;
    spec->mode_data.shrapnel.connotations.variable_changes.runtime_changes[0].field_0x0 = 3;
    spec->mode_data.shrapnel.connotations.variable_changes.runtime_changes[0].field_0x2 = kVariable;
    object->actor = actor;
    BrVector3Set(&point, 0.f, 0.f, 0.f);
    BrVector3Set(&normal, 0.f, 1.f, 0.f);
    BrVector3Set(&direction, 1.f, 0.f, 0.f);

    old_race_spec = gCurrent_race.race_spec;
    old_universe = gUniverse_actor;
    old_replay_mode = gAction_replay_mode;
    gCurrent_race.race_spec = race_spec;
    gUniverse_actor = universe;
    /* replay mode skips the on-screen test that guards the explosion animation */
    gAction_replay_mode = 1;

    before = GetRuntimeVariable(kVariable);
    flag = 0;
    result = ApplySmashTriggerEffect(spec, object, actor, 1.f, &point, &normal, &direction, &flag, 0);
    ExpectInt("under-threshold hit sets no flag", flag, 0);
    ExpectInt("under-threshold hit changes no variable", GetRuntimeVariable(kVariable), before);
    ExpectTrue("under-threshold hit leaves the actor visible", actor->render_style == BR_RSTYLE_DEFAULT);

    flag = 0;
    result = ApplySmashTriggerEffect(spec, object, actor, 10.f, &point, &normal, &direction, &flag, 0);
    ExpectNear("removal returns the spec threshold", result, 2.0, 0.0001);
    ExpectInt("removal sets the smashed flag", flag, 1);
    ExpectTrue("removal hides the actor", actor->render_style == BR_RSTYLE_NONE);
    ExpectInt("removal applies the connotation's variable change", GetRuntimeVariable(kVariable), before + 3);

    flag = 0;
    result = ApplySmashTriggerEffect(spec, object, actor, 10.f, &point, &normal, &direction, &flag, 0);
    ExpectNear("already removed: solid again", result, -1.0, 0.0001);
    ExpectInt("already removed: no flag", flag, 0);
    ExpectInt("already removed: no second variable change", GetRuntimeVariable(kVariable), before + 3);

    AccumulateRuntimeVariable(kVariable, -3);
    gAction_replay_mode = old_replay_mode;
    gUniverse_actor = old_universe;
    gCurrent_race.race_spec = old_race_spec;
    BrActorRemove(actor);
    BrActorFree(actor);
    BrActorFree(universe);
    free(race_spec);
    free(object);
    free(spec);
}

extern int gNumber_of_powerups;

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
    ExpectInt("pickup 68", ActorCollectibleIndex(placed), 68);

    child = ActorNamed(NULL);
    child->parent = placed;
    ExpectInt("pickup on parent", ActorCollectibleIndex(child), 68);

    pickup[2] = '9';
    pickup[3] = '9';
    ExpectInt("index past the table", ActorCollectibleIndex(placed), -1);

    memcpy(model, "&68POWERUP1.ACT", 16);
    ordinary = ActorNamed(model);
    ExpectInt("model file is not a placed pickup", ActorCollectibleIndex(ordinary), -1);
    ExpectInt("null actor", ActorCollectibleIndex(NULL), -1);

    free(child);
    free(placed);
    free(ordinary);
}

extern void C2_HOOK_FASTCALL ActuallySmashCarPart(tCar_spec* pCar_spec, tCar_crush_smashable_part* pSmashable, int pLevel);

/* Invariant: a smashed window or lamp shows its broken texture as it is or mirrored, so that two of them do not
 * look the same. ActuallySmashCarPart (0x004ed2b0) never scales it. */
static void test_broken_glass_is_mirrored(void) {
    static tSmashable_level level;
    static tCar_crush_smashable_part part;
    static const int flags[] = { 4, 8, 4 | 8, 0x10 };
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(flags); i++) {
        int seen_plain = 0;
        int seen_mirrored = 0;
        int all_unscaled = 1;
        int seed;

        for (seed = 0; seed < 64; seed++) {
            br_material material;
            const br_matrix23* map = &material.map_transform;
            float determinant;

            memset(&level, 0, sizeof(level));
            memset(&part, 0, sizeof(part));
            memset(&material, 0, sizeof(material));
            BrMatrix23Identity(&material.map_transform);
            level.flags = flags[i];
            part.levels = &level;
            part.funk_material = &material;
            part.funk = -1;
            srand(seed);
            ActuallySmashCarPart(NULL, &part, 0);
            determinant = map->m[0][0] * map->m[1][1] - map->m[0][1] * map->m[1][0];
            if (flags[i] != 0x10) {
                all_unscaled &= fabsf(map->m[0][0]) == 1.f && fabsf(map->m[1][1]) == 1.f;
                all_unscaled &= (flags[i] & 4) || map->m[0][0] == 1.f;
                all_unscaled &= (flags[i] & 8) || map->m[1][1] == 1.f;
                seen_plain |= determinant == 1.f;
                seen_mirrored |= determinant == -1.f;
            } else {
                /* turned by half: both axes at once */
                all_unscaled &= fabsf(map->m[0][0]) == 1.f || map->m[0][0] == 0.f;
                seen_plain |= map->m[0][0] == 1.f;
                seen_mirrored |= map->m[0][0] == -1.f && map->m[1][1] == -1.f;
            }
        }
        ExpectTrue("never scaled", all_unscaled);
        ExpectTrue("sometimes as it is", seen_plain);
        ExpectTrue("sometimes mirrored", seen_mirrored);
    }
}

static const tC2_test g_tests[] = {
    C2_TEST(smash_targets),
    C2_TEST(smash_material_identifier),
    C2_TEST(glass_fragments),
    C2_TEST(repair_animation_pointers),
    C2_TEST(smash_actor_search_callback),
    C2_TEST(smash_trigger_remove_runs_connotations),
    C2_TEST(collectible_index),
    C2_TEST(broken_glass_is_mirrored),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    return C2_RUN_TESTS("smash", g_tests, argc, argv, NULL);
}
