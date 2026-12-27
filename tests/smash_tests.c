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
extern tSmashable_item_spec gPowerup_respawn_smashable;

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

static br_actor* ActorNamed(const char* identifier) {
    br_actor* actor;

    actor = calloc(1, sizeof(*actor));
    actor->identifier = (char*)identifier;
    return actor;
}

extern int gSize_powerup_queue;
extern tSmashable_item_spec gPowerup_pickup_smashable;
extern float C2_HOOK_FASTCALL SmashEnvironment(tPhysics_object* pObject, undefined4* pArg2, float pArg3, br_vector3* pArg4, br_vector3* pArg5, br_vector3* pArg6, int pArg7, int pArg8);

/* Invariant: driving into a placed collectible, "&\243NN....", gives its powerup NN once, takes it away by the same way as
 * everything that breaks, with what the track's file says for it (SmashEnvironment, 0x004f1140), and does not slow the car
 * down. The port had code of its own for it, which left no trace in the replay, where collectibles stayed. */
static void test_collectibles_are_taken(void) {
    static tCar_spec car;
    static tPhysics_object body;
    static tFace_ref face;
    static br_model barrel;
    static br_actor camera;
    static br_camera lens;
    static tRace_list_spec race_spec;
    tRace_list_spec* saved_race = gCurrent_race.race_spec;
    br_actor* saved_camera = gCamera;
    char pickup[16];
    tSmashable_item_spec saved_spec = gPowerup_pickup_smashable;
    br_actor* placed;
    br_vector3 pos;
    br_vector3 normal;
    int queued = gSize_powerup_queue;
    int count;

    memcpy(pickup, "&?680005.ACT", 13);
    pickup[1] = (char)0xa3;
    placed = ActorNamed(pickup);
    placed->type = BR_ACTOR_MODEL;
    placed->model = &barrel;
    placed->render_style = BR_RSTYLE_FACES;
    car.driver = eDriver_local_human;
    body.owner = &car;
    body.flags_0x238 = 1;
    face.a = placed;
    lens.yon_z = 100.f;
    camera.type_data = &lens;
    gCamera = &camera;
    gCurrent_race.race_spec = &race_spec;
    BrVector3Set(&pos, 1.f, 2.f, 3.f);
    BrVector3Set(&normal, 0.f, 0.f, 1.f);
    memset(&gPowerup_pickup_smashable, 0, sizeof(gPowerup_pickup_smashable));
    gPowerup_pickup_smashable.mode = kSmashableMode_Remove;
    gPowerup_pickup_smashable.trigger_type = kSmashableTrigger_Model | kSmashableTrigger_Number;
    gPowerup_pickup_smashable.mode_data.shrapnel.connotations.variable_changes.count = 1;
    gPowerup_pickup_smashable.mode_data.shrapnel.connotations.variable_changes.runtime_changes[0].field_0x2 = 7;
    gPowerup_pickup_smashable.mode_data.shrapnel.connotations.variable_changes.runtime_changes[0].field_0x0 = 3;
    count = GetRuntimeVariable(7);

    ExpectNear("does not stop the car", SmashEnvironment(&body, (undefined4*)&face, 5.f, &pos, &normal, &normal, 0, 0), 0.f, 0.f);
    ExpectInt("is gone", placed->render_style, BR_RSTYLE_NONE);
    ExpectInt("and given", gSize_powerup_queue - queued, 1);
    ExpectNear("nor again", SmashEnvironment(&body, (undefined4*)&face, 5.f, &pos, &normal, &normal, 0, 0), 0.f, 0.f);
    ExpectInt("only once", gSize_powerup_queue - queued, 1);
    ExpectInt("counts for the race, once", GetRuntimeVariable(7) - count, 3);

    AccumulateRuntimeVariable(7, -3);
    gPowerup_pickup_smashable = saved_spec;
    gSize_powerup_queue = queued;
    gCamera = saved_camera;
    gCurrent_race.race_spec = saved_race;
    free(placed);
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
        int attempt;

        srand(1);
        for (attempt = 0; attempt < 64; attempt++) {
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

/* The parts of a smashed thing start with a share of the speed of what hit them, and fly from the middle of the thing, in
 * the direction of the hit's normal and upwards, each by the limits of the data (ApplyInitialMovement, 0x004eb180). */
static void test_debris_flies_off(void) {
    tSmashable_initial_speed_spec spec;
    br_vector3 hit = { { 4.f, 0.f, -2.f } };
    br_vector3 normal = { { 0.f, 0.f, 3.f } };
    br_vector3 still = { { 0.f, 0.f, 0.f } };
    br_vector3 fragment = { { 0.f, 5.f, 0.f } };
    br_vector3 v;
    br_vector3 omega;
    int i;

    memset(&spec, 0, sizeof(spec));
    spec.impactee_velocity_factor = 0.5f;
    ApplyInitialMovement((undefined4*)&spec, &hit, &v, &omega, 2.f, &still, NULL, NULL);
    ExpectNear("half the speed, twice for the scale, x", v.v[0], 4.0, 1e-5);
    ExpectNear("y", v.v[1], 0.0, 1e-5);
    ExpectNear("z", v.v[2], -2.0, 1e-5);
    ExpectNear("no spin", BrVector3Length(&omega), 0.0, 1e-5);

    for (i = 0; i < 50; i++) {
        memset(&spec, 0, sizeof(spec));
        spec.min_speed = 3.f;
        spec.max_speed = 6.f;
        spec.random_spin_rate_max = 8.f;
        ApplyInitialMovement((undefined4*)&spec, &still, &v, &omega, 1.f, &still, &fragment, &still);
        ExpectTrue("away from the middle", v.v[1] >= 3.f && v.v[1] <= 6.f && v.v[0] == 0.f && v.v[2] == 0.f);
        ExpectTrue("spins no faster than the limit", BrVector3Length(&omega) <= 8.f);

        memset(&spec, 0, sizeof(spec));
        spec.random_normal_velocity_max = 4.f;
        spec.random_up_velocity_max = 1.f;
        ApplyInitialMovement((undefined4*)&spec, &still, &v, &omega, 1.f, &normal, &fragment, &still);
        ExpectTrue("along the normal", v.v[2] >= 0.f && v.v[2] <= 4.f && v.v[0] == 0.f);
        ExpectTrue("and up", v.v[1] >= 0.f && v.v[1] <= 1.f);
    }
}

/* Invariant: a powerup that comes back spills what the data say, at its place (DoPowerupRespawnSmash, 0x004ecea0). The port
 * read the effects from another part of the spec, so it came back without a sound, an explosion or a puddle. */
static void test_powerup_comes_back_with_a_puddle(void) {
    static br_actor actor;
    static br_model model;
    static br_material puddle;
    static br_actor spills[32];
    tSlick_spec* slick = &gPowerup_respawn_smashable.mode_data.shrapnel.connotations.special_effects.slick;
    int in_replay = gPed_676914;
    int found = -1;
    int i;

    memset(&gPowerup_respawn_smashable, 0, sizeof(gPowerup_respawn_smashable));
    memset(gOily_spills, 0, sizeof(gOily_spills));
    for (i = 0; i < 32; i++) {
        gOily_spills[i].actor = &spills[i];
    }
    actor.model = &model;
    BrMatrix34Identity(&actor.t.t.mat);
    slick->field_0x4 = slick->field_0x8 = 2.f;
    slick->field_0xc = slick->field_0x10 = 1.f;
    slick->material = &puddle;
    gPed_676914 = 1;
    DoPowerupRespawnSmash(&actor);
    for (i = 0; i < 32; i++) {
        if (gOily_spills[i].car_actor == &actor) {
            found = i;
        }
    }
    if (ExpectTrue("a puddle", found >= 0)) {
        ExpectPtr("of what the data say", spills[found].material, &puddle);
        ExpectNear("and its size", gOily_spills[found].full_size, 2.0, 1e-5);
    }

    gPed_676914 = in_replay;
    memset(&gPowerup_respawn_smashable, 0, sizeof(gPowerup_respawn_smashable));
    memset(gOily_spills, 0, sizeof(gOily_spills));
}

extern tSmash_explosion gSmash_explosions[20];
extern void C2_HOOK_FASTCALL MungeDelayedSideEffects(void);
extern tU32 gLost_time;
extern tU32 gLast_tick_count;

/* Invariant: a delayed effect starts at its time on the game's clock, which stands still in a pause, and its place in the list
 * is free when all of its objects have started, also those that something else has knocked loose before (DoDelayedNonCar in
 * MungeDelayedSideEffects, 0x004ecc80). In the port those were never crossed off, and the time was the computer's. */
static void test_delayed_effects_come_to_an_end(void) {
    tSmash_explosion* effect = &gSmash_explosions[3];
    static br_actor loose[2];
    static int something;
    tU32 tick_count = gLast_tick_count;
    tU32 lost_time = gLost_time;

    loose[0].type_data = &something;
    loose[1].type_data = &something;
    memset(gSmash_explosions, 0, sizeof(gSmash_explosions));
    effect->active = 1;
    effect->type = 0;
    effect->what.non_car.count_actions = 2;
    effect->what.non_car.actor_time_actions[0].actor = &loose[0];
    effect->what.non_car.actor_time_actions[0].time = 0x70000100;
    effect->what.non_car.actor_time_actions[1].actor = &loose[1];
    effect->what.non_car.actor_time_actions[1].time = 0x70000200;
    gLost_time = 0;
    gLast_tick_count = 0x70000000 - gFrame_period;
    MungeDelayedSideEffects();
    ExpectInt("too early", effect->what.non_car.count_actions, 2);
    gLast_tick_count += 0x180;
    MungeDelayedSideEffects();
    ExpectInt("one left", effect->what.non_car.count_actions, 1);
    ExpectPtr("the later one", effect->what.non_car.actor_time_actions[0].actor, &loose[1]);
    ExpectInt("still waiting", effect->active, 1);
    gLast_tick_count += 0x100;
    MungeDelayedSideEffects();
    ExpectInt("done", effect->active, 0);

    /* 1000 of the computer's milliseconds later, but the game stood still */
    effect->active = 1;
    effect->what.non_car.count_actions = 1;
    effect->what.non_car.actor_time_actions[0].time = 0x70000400;
    gLast_tick_count += 1000;
    gLost_time = 1000;
    MungeDelayedSideEffects();
    ExpectInt("a pause does not count", effect->active, 1);

    memset(gSmash_explosions, 0, sizeof(gSmash_explosions));
    gLast_tick_count = tick_count;
    gLost_time = lost_time;
}

extern void C2_HOOK_FASTCALL FUN_004edbe0(tSmashable_item_spec* pArg1, tPhysics_object* pArg2, tShrapnel_side_effects* pArg3, const br_vector3* pArg4, float pArg5);

/* A triangle of one unit at the origin that stands in the track as pIdentifier. */
static br_actor* PlacedTriangle(br_actor* pTrack, char* pIdentifier, br_material* pMaterial) {
    br_model* model = BrModelAllocate(NULL, 3, 1);
    br_actor* actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    model->vertices[1].p.v[0] = 1.f;
    model->vertices[2].p.v[2] = -1.f;
    model->faces[0].vertices[1] = 1;
    model->faces[0].vertices[2] = 2;
    model->faces[0].material = pMaterial;
    model->flags |= BR_MODF_KEEP_ORIGINAL;
    BrModelAdd(model);
    actor->model = model;
    actor->material = pMaterial;
    actor->render_style = BR_RSTYLE_FACES;
    actor->identifier = pIdentifier;
    BrActorAdd(pTrack, actor);
    return actor;
}

/* Invariant: the blast of something that breaks also sets off the numbered things around it, "&NN...", but not those that
 * have come loose already, "&NN!..." (FUN_004edbe0, 0x004edbe0). In the port it was the other way round for these: they
 * were set off even by a blast that is not for numbered things. */
static void test_a_blast_passes_loose_things_by(void) {
    static tSmashable_item_spec spec;
    static tPhysics_object body;
    static tShrapnel_side_effects effects;
    static tSmash_side_effect effect;
    static tTrack_square column;
    static tTrack_square* columns[1];
    char fixed_name[] = "&120001.ACT";
    char loose_name[] = "&12!001.ACT";
    tTrack_spec saved_spec = gProgram_state.track_spec;
    tSmashable_item_spec* saved_trigger = gSmashable_track_indexable_triggers[12];
    tSmashable_item_spec* saved_specs = gTrack_smashable_environment_specs;
    br_actor* saved_track = gTrack_actor;
    br_actor* track = BrActorAllocate(BR_ACTOR_NONE, NULL);
    br_material* material = BrMaterialAllocate(NULL);
    br_actor* fixed = PlacedTriangle(track, fixed_name, material);
    br_actor* loose = PlacedTriangle(track, loose_name, material);
    int set_off_fixed = 0;
    int set_off_loose = 0;
    int i;

    columns[0] = &column;
    column.actor_0x0 = track;
    gProgram_state.track_spec.origin_x = gProgram_state.track_spec.origin_z = -500.f;
    gProgram_state.track_spec.column_size_x = gProgram_state.track_spec.column_size_z = 1000.f;
    gProgram_state.track_spec.ncolumns_x = gProgram_state.track_spec.ncolumns_z = 1;
    gProgram_state.track_spec.columns = columns;
    gTrack_actor = track;
    gSmashable_track_indexable_triggers[12] = &spec;
    gTrack_smashable_environment_specs = calloc(256, sizeof(tSmashable_item_spec));
    BrMatrix34Identity(&body.transform_matrix);
    effect.field_0x4 = 1; /* a box in the world */
    BrVector3Set(&effect.bounds.min, -2.f, -2.f, -2.f);
    BrVector3Set(&effect.bounds.max, 2.f, 2.f, 2.f);
    effects.count_side_effects = 1;
    effects.side_effects = &effect;
    memset(gSmash_explosions, 0, sizeof(gSmash_explosions));

    FUN_004edbe0(&spec, &body, &effects, &effect.bounds.min, 1.f);
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gSmash_explosions); i++) {
        if (gSmash_explosions[i].active != 0) {
            set_off_fixed += gSmash_explosions[i].what.smash.face.a == fixed;
            set_off_loose += gSmash_explosions[i].what.smash.face.a == loose;
        }
    }
    ExpectInt("the one in its place", set_off_fixed, 1);
    ExpectInt("the loose one", set_off_loose, 0);

    memset(gSmash_explosions, 0, sizeof(gSmash_explosions));
    free(gTrack_smashable_environment_specs);
    gTrack_smashable_environment_specs = saved_specs;
    gSmashable_track_indexable_triggers[12] = saved_trigger;
    gProgram_state.track_spec = saved_spec;
    gTrack_actor = saved_track;
    fixed->identifier = NULL;
    loose->identifier = NULL;
    BrActorFree(track);
}

static const tC2_test g_tests[] = {
    C2_TEST(smash_targets),
    C2_TEST(smash_material_identifier),
    C2_TEST(glass_fragments),
    C2_TEST(repair_animation_pointers),
    C2_TEST(smash_actor_search_callback),
    C2_TEST(smash_trigger_remove_runs_connotations),
    C2_TEST(collectibles_are_taken),
    C2_TEST(broken_glass_is_mirrored),
    C2_TEST(debris_flies_off),
    C2_TEST(powerup_comes_back_with_a_puddle),
    C2_TEST(delayed_effects_come_to_an_end),
    C2_TEST(a_blast_passes_loose_things_by),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    return C2_RUN_TESTS("smash", g_tests, argc, argv, NULL);
}
