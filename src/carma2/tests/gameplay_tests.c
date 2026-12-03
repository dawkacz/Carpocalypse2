/* Gameplay subsystem unit tests (smashing, crush helpers) (c2_common).
 * Runs without game data, window, or renderer.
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

#include <brender/brender.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int C2_HOOK_FASTCALL ScaleCollisionImpulses(tCollision_contact* pContacts, float* pImpulses, int pCount, int* pIndices, int pNum_impacts, float pThreshold);
extern int C2_HOOK_FASTCALL TooFarToCrush(const br_model* pModel, int pCount, const br_vector3* pVertices, float pMax_dist_sq);

extern br_actor* gNon_track_actor;

static int g_failed;
static const char* g_test;

static void ExpectInt(const char* what, int got, int want) {
    if (got != want) {
        printf("FAIL %s: %s: got %d, want %d\n", g_test, what, got, want);
        g_failed = 1;
    }
}

static void ExpectTrue(const char* what, int cond) {
    if (!cond) {
        printf("FAIL %s: %s: expected true\n", g_test, what);
        g_failed = 1;
    }
}

static void ExpectNear(const char* what, double got, double want, double tol) {
    if (!(fabs(got - want) <= tol)) {
        printf("FAIL %s: %s: got %g, want %g\n", g_test, what, got, want);
        g_failed = 1;
    }
}

static void ExpectPtr(const char* what, const void* got, const void* want) {
    if (got != want) {
        printf("FAIL %s: %s: got %p, want %p\n", g_test, what, got, want);
        g_failed = 1;
    }
}

/* Builds a pointer that needs more than 32 bits on 64-bit targets (so any truncation through int/undefined4 is
 * detectable) and is merely a distinctive non-null value on 32-bit targets. The result is only compared, never
 * dereferenced. */
static void* HighPointer(unsigned int pSalt) {
#if UINTPTR_MAX > 0xffffffffu
    return (void*)(((uintptr_t)0x7f + 1u) << 32 | (uintptr_t)(0x1000u + pSalt * 16u));
#else
    return (void*)(uintptr_t)(0x10000000u + pSalt * 16u);
#endif
}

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

static void test_crush_helpers(void) {
    br_model model;
    br_vector3 vertex;
    tCollision_contact contacts[2];
    float impulses[2];
    int indices[2] = { 0, 1 };

    /* TooFarToCrush: a crush point is in range when both model bounds
     * corners lie within (bounds diagonal^2 + max_dist_sq) of it. */
    memset(&model, 0, sizeof(model));
    BrVector3Set(&model.bounds.min, -1.f, -1.f, -1.f);
    BrVector3Set(&model.bounds.max, 1.f, 1.f, 1.f);
    BrVector3Set(&vertex, 0.f, 0.f, 0.f);
    ExpectInt("centre point not too far", TooFarToCrush(&model, 1, &vertex, 0.f), 0);
    BrVector3Set(&vertex, 10.f, 0.f, 0.f);
    ExpectInt("far point is too far", TooFarToCrush(&model, 1, &vertex, 0.f), 1);

    /* ScaleCollisionImpulses: impacts summing above the threshold are scaled
     * down proportionally so their total equals it, and contacts retyped. */
    memset(contacts, 0, sizeof(contacts));
    impulses[0] = 4.f;
    impulses[1] = 6.f;
    ExpectInt("total under threshold is left alone", ScaleCollisionImpulses(contacts, impulses, 2, indices, 2, 20.f), 0);
    ExpectNear("unscaled impulse 0", impulses[0], 4.f, 1e-6);
    ExpectInt("total over threshold is scaled", ScaleCollisionImpulses(contacts, impulses, 2, indices, 2, 5.f), 1);
    ExpectNear("scaled impulse 0", impulses[0], 2.f, 1e-5);
    ExpectNear("scaled impulse 1", impulses[1], 3.f, 1e-5);
    ExpectInt("contact retyped", contacts[0].type, 9);
}


/* Regression: tCrush_info carries an extra tail on every 64-bit target (not just _WIN64), because MoveNonCar stores
 * a dword past the 32-bit tail. Also checks the pointer-typed fields are pointer-sized. */
static void test_types_64bit_layout(void) {
#if UINTPTR_MAX > 0xffffffffu
    ExpectTrue("tCrush_info has 64-bit non_car_tail", sizeof(tCrush_info) >= offsetof(tCrush_info, non_car_tail) + 0x10);
    ExpectInt("tCrush_info.non_car_tail is the last member", (int)(sizeof(tCrush_info) - offsetof(tCrush_info, non_car_tail)), 0x10);
#else
    ExpectTrue("tCrush_info tail is the 32-bit layout", sizeof(tCrush_info) == 0x104);
#endif
    ExpectInt("tOil_spill_info.field_0x50 is pointer-sized", (int)sizeof(((tOil_spill_info*)0)->field_0x50), (int)sizeof(void*));
    ExpectInt("tRepair_animation.field_0x8 is pointer-sized", (int)sizeof(((tRepair_animation*)0)->field_0x8), (int)sizeof(void*));
    ExpectTrue("tRepair_animation.field_0x8 does not overlap field_0x4",
        offsetof(tRepair_animation, field_0x8) >= offsetof(tRepair_animation, field_0x4) + sizeof(tU32));
}

/* Regression: tRepair_animation.field_0x8 used to be undefined4, truncating the tCar_spec* on x64. AddRepairAnimationToQueue
 * must round-trip a >4 GiB car pointer, reuse the slot of a smashable already queued, and ignore requests once all 25
 * slots are taken. */
static void test_repair_animation_pointers(void) {
    tCar_crush_smashable_part smashable;
    tCar_crush_smashable_part* fake_part[26];
    tCar_spec* car_a = (tCar_spec*)HighPointer(1);
    tCar_spec* car_b = (tCar_spec*)HighPointer(2);
    int i;
    int used;

    memset(gRepair_animations, 0, sizeof(gRepair_animations));
    for (i = 0; i < 26; i++) {
        fake_part[i] = (tCar_crush_smashable_part*)HighPointer(100 + i);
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

/* Regression: tOil_spill_info.field_0x50 was undefined4 and QueueOilSpill2 took it as int, so the wheel material was
 * truncated on x64 before GetOilFrictionFactors copied it into tCar_spec.field_0x16fc[]. Uses >4 GiB fake material
 * pointers (never dereferenced) and a real tCar_spec whose wheels sit inside the spill. */
static void test_oil_spill_material_pointer(void) {
    static br_actor spill_actors[32];
    static br_actor car_master;
    static br_model car_model;
    br_material* spill_material = (br_material*)HighPointer(7);
    br_material* wheel_material = (br_material*)HighPointer(9);
    tCar_spec* car;
    br_scalar fl, fr, rl, rr;
    int i;
    int slot;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gOily_spills); i++) {
        memset(&gOily_spills[i], 0, sizeof(gOily_spills[i]));
        memset(&spill_actors[i], 0, sizeof(spill_actors[i]));
        gOily_spills[i].actor = &spill_actors[i];
    }
    memset(&car_master, 0, sizeof(car_master));
    BrMatrix34Identity(&car_master.t.t.mat);

    car = (tCar_spec*)calloc(1, sizeof(*car));
    ExpectTrue("allocated car spec", car != NULL);
    if (car == NULL) {
        return;
    }
    car->driver = eDriver_local_human;
    car->car_master_actor = &car_master;

    QueueOilSpill2(NULL, &car_master, &car_model, 500,
        0.35f, 0.6f, 0.00003f, 0.0001f, 1.0f, 1.5f, 2.5f, 0.01f, 0.15f,
        spill_material, wheel_material);

    slot = -1;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gOily_spills); i++) {
        if (gOily_spills[i].car_actor == &car_master) {
            slot = i;
            break;
        }
    }
    ExpectTrue("spill queued into a free slot", slot >= 0);
    if (slot >= 0) {
        ExpectPtr("spill actor material set", gOily_spills[slot].actor->material, spill_material);
        ExpectPtr("wheel material stored untruncated", gOily_spills[slot].field_0x50, wheel_material);
        ExpectPtr("car model stored", gOily_spills[slot].car_model, &car_model);

        /* All four wheels at the spill centre, so each must pick up the spill's wheel material. */
        car->shadow_intersection_flags = 1 << slot;
        GetOilFrictionFactors(car, &fl, &fr, &rl, &rr);
        for (i = 0; i < 4; i++) {
            ExpectPtr("wheel material copied to the car without truncation", car->field_0x16fc[i], wheel_material);
        }
    }

    /* Re-queuing the same actor within 5 s is ignored (keeps the first spill's material). */
    QueueOilSpill2(NULL, &car_master, &car_model, 500,
        0.35f, 0.6f, 0.00003f, 0.0001f, 1.0f, 1.5f, 2.5f, 0.01f, 0.15f,
        spill_material, (br_material*)HighPointer(11));
    if (slot >= 0) {
        ExpectPtr("duplicate spill does not overwrite the wheel material", gOily_spills[slot].field_0x50, wheel_material);
    }
    free(car);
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

/* Allocates a zeroed tCar_spec (6500 bytes on x86; larger on x64, where the pointer members widen). */
static tCar_spec* NewCar(void) {
    tCar_spec* car = (tCar_spec*)calloc(1, sizeof(tCar_spec));

    ExpectTrue("allocated car spec", car != NULL);
    return car;
}

/* Regression: NetPlayersChanged scrubbed a leaver's car out of the survivors' "who hit whom" links through raw
 * x86 offsets (+0x1560/0x1564/0xc8/0x13ec/0x13f0). Those are pointers, so on x64 the offsets hit the wrong
 * fields. Invariant: exactly the five links equal to the removed car are cleared, every other pointer survives
 * whole (the survivor pointers are > 32 bits on x64 so any truncation would show). */
static void test_net_clear_car_references(void) {
    tCar_spec* survivor = NewCar();
    tCar_spec* removed = NewCar();
    tCar_spec* third = NewCar();

    if (survivor == NULL || removed == NULL || third == NULL) {
        return;
    }
    survivor->last_person_to_hit_us = removed;
    survivor->last_person_we_hit = removed;
    survivor->field_0xc8 = (undefined*)removed;
    survivor->last_hit_by = removed;
    survivor->field_0x13f0 = (undefined*)removed;
    NetClearCarReferencesTo(survivor, removed);
    ExpectPtr("last_person_to_hit_us cleared", survivor->last_person_to_hit_us, NULL);
    ExpectPtr("last_person_we_hit cleared", survivor->last_person_we_hit, NULL);
    ExpectPtr("field_0xc8 cleared", survivor->field_0xc8, NULL);
    ExpectPtr("last_hit_by cleared", survivor->last_hit_by, NULL);
    ExpectPtr("field_0x13f0 cleared", survivor->field_0x13f0, NULL);

    survivor->last_person_to_hit_us = third;
    survivor->last_person_we_hit = third;
    survivor->field_0xc8 = (undefined*)third;
    survivor->last_hit_by = third;
    survivor->field_0x13f0 = (undefined*)third;
    survivor->collision_info = (tPhysics_object*)HighPointer(3);
    NetClearCarReferencesTo(survivor, removed);
    ExpectPtr("link to another car kept (to_hit_us)", survivor->last_person_to_hit_us, third);
    ExpectPtr("link to another car kept (we_hit)", survivor->last_person_we_hit, third);
    ExpectPtr("link to another car kept (0xc8)", survivor->field_0xc8, (undefined*)third);
    ExpectPtr("link to another car kept (hit_by)", survivor->last_hit_by, third);
    ExpectPtr("link to another car kept (0x13f0)", survivor->field_0x13f0, (undefined*)third);
    ExpectPtr("unrelated pointer member untouched", survivor->collision_info, HighPointer(3));

    survivor->last_hit_by = removed;
    NetClearCarReferencesTo(survivor, removed);
    ExpectPtr("a single matching link is cleared alone", survivor->last_hit_by, NULL);
    ExpectPtr("its neighbours are untouched", survivor->last_person_we_hit, third);
    NetClearCarReferencesTo(NULL, removed);

#if UINTPTR_MAX == 0xffffffffu
    ExpectInt("tCar_spec size", (int)sizeof(tCar_spec), 0x1964);
    ExpectInt("last_person_to_hit_us offset", (int)offsetof(tCar_spec, last_person_to_hit_us), 0x1560);
    ExpectInt("last_person_we_hit offset", (int)offsetof(tCar_spec, last_person_we_hit), 0x1564);
    ExpectInt("field_0xc8 offset", (int)offsetof(tCar_spec, field_0xc8), 0xc8);
    ExpectInt("last_hit_by offset", (int)offsetof(tCar_spec, last_hit_by), 0x13ec);
    ExpectInt("field_0x13f0 offset", (int)offsetof(tCar_spec, field_0x13f0), 0x13f0);
    ExpectInt("invulnerable_no_damage offset", (int)offsetof(tCar_spec, invulnerable_no_damage), 0x1b8);
    ExpectInt("invulnerable_no_wastage offset", (int)offsetof(tCar_spec, invulnerable_no_wastage), 0x1bc);
    ExpectInt("power_up_levels offset", (int)offsetof(tCar_spec, power_up_levels), 0x18a8);
    ExpectInt("power_up_slots offset", (int)offsetof(tCar_spec, power_up_slots), 0x18b4);
    ExpectInt("tNet_game_player_info size", (int)sizeof(tNet_game_player_info), 0xd4);
#endif
    free(survivor);
    free(removed);
    free(third);
}

/* Regression: the player-info record crosses the wire as its 0xd4-byte 32-bit memory image. On x64 sizeof() is
 * larger, so copying whole structs overran the wire slot and shifted every following record. Invariant: the wire
 * helpers touch exactly NET_PLAYER_INFO_WIRE_SIZE bytes, carry the id at wire offset 0xd0, never transmit the
 * pointer members, and a round trip preserves every pointer-free field. */
static void test_net_player_info_wire(void) {
    tNet_game_player_info src;
    tNet_game_player_info dst;
    tU8 wire[NET_PLAYER_INFO_WIRE_SIZE + 16];
    tU32 wire_id;

    memset(&src, 0, sizeof(src));
    src.ID = 0x1234;
    strcpy(src.player_name, "wire player");
    src.player_status = (tPlayer_status)3;
    src.car_index = 17;
    src.score2 = -42;
    src.credits = 9000;
    src.next_car_index = 5;
    src.field_0xd0 = 0x5a5a;
    src.car = (tCar_spec*)HighPointer(1);
    src.field_0xcc = (tNet_message*)HighPointer(2);

    memset(wire, 0xee, sizeof(wire));
    NetPlayerInfoToWire(wire, &src);
    ExpectTrue("slot after the record is untouched", wire[NET_PLAYER_INFO_WIRE_SIZE] == 0xee && wire[sizeof(wire) - 1] == 0xee);
    ExpectTrue("sender's pointer members are never transmitted", memchr(wire, 0x7f, NET_PLAYER_INFO_WIRE_SIZE) == NULL);
    memcpy(&wire_id, wire + NET_PLAYER_INFO_WIRE_ID_OFFSET, sizeof(wire_id));
    ExpectInt("id travels at the 32-bit offset 0xd0", (int)wire_id, 0x5a5a);

    memset(&dst, 0xcc, sizeof(dst));
    NetPlayerInfoFromWire(&dst, wire);
    ExpectInt("ID round trips", (int)dst.ID, 0x1234);
    ExpectTrue("name round trips", strcmp(dst.player_name, "wire player") == 0);
    ExpectInt("status round trips", (int)dst.player_status, 3);
    ExpectInt("car_index round trips", dst.car_index, 17);
    ExpectInt("score2 round trips", dst.score2, -42);
    ExpectInt("credits round trips", dst.credits, 9000);
    ExpectInt("next_car_index round trips", dst.next_car_index, 5);
    ExpectInt("field_0xd0 round trips", (int)dst.field_0xd0, 0x5a5a);
    ExpectPtr("car pointer is rebound locally, not received", dst.car, NULL);
    ExpectPtr("message stack pointer is not received", dst.field_0xcc, NULL);

#if UINTPTR_MAX == 0xffffffffu
    ExpectInt("record size is the wire size on x86", (int)sizeof(tNet_game_player_info), NET_PLAYER_INFO_WIRE_SIZE);
    ExpectInt("car offset", (int)offsetof(tNet_game_player_info, car), 0xc8);
    ExpectInt("field_0xcc offset", (int)offsetof(tNet_game_player_info, field_0xcc), 0xcc);
    ExpectInt("field_0xd0 offset", (int)offsetof(tNet_game_player_info, field_0xd0), 0xd0);
#endif
}

static tNet_game_details g_test_net_game;

/* Allocates the three message pools exactly as NetInitialise does, minus the platform bring-up. */
static void NetTestInitMessagePools(void) {
    int i;

    gMessage_header_size = 0;
    gMin_messages = (tMin_message*)calloc(200, sizeof(tMin_message));
    gMid_messages = (tMid_message*)calloc(200, sizeof(tMid_message));
    gMax_messages = (tMax_message*)calloc(200, sizeof(tMax_message));
    for (i = 0; i < 200; i++) {
        ((tNet_message*)&gMin_messages[i])->contents.raw.header.type = eNetMsg_none;
        ((tNet_message*)&gMid_messages[i])->contents.raw.header.type = eNetMsg_none;
        ((tNet_message*)&gMax_messages[i])->contents.raw.header.type = eNetMsg_none;
    }
    gNext_guarantee = 0;
}

static void NetTestFreeMessagePools(void) {
    free(gMin_messages);
    free(gMid_messages);
    free(gMax_messages);
    gMin_messages = NULL;
    gMid_messages = NULL;
    gMax_messages = NULL;
}

/* Returns the guarantee-list slot that holds pMessage, or -1. */
static int FindGuarantee(const tNet_message* pMessage) {
    int i;

    for (i = 0; i < gNext_guarantee; i++) {
        if (gGuarantee_list[i].message == pMessage) {
            return i;
        }
    }
    return -1;
}

/* Regression: the pNotifyFail callback pointer of NetGuaranteedSendMessageToPlayer / ToHost / ToAllPlayers
 * travelled through 32-bit parameters (and an int cast) and was truncated on x64 before reaching the guarantee
 * list, so a failed send would call a garbage address. Invariant: the pointer stored with the queued guaranteed
 * message is bit-identical to the one passed in. */
static void test_net_guaranteed_send_notify_fail(void) {
    tNet_message* message;
    int slot;
    void* notify = HighPointer(40);
    tNet_message* stack;
    int err;

    NetTestInitMessagePools();
    memset(gNet_players, 0, sizeof(gNet_players));
    gNumber_of_net_players = 3;
    gThis_net_player_index = 1;
    gLocal_net_ID = 0x100;
    gNet_players[0].ID = 0x200;
    gNet_players[1].ID = 0x100;
    gNet_players[2].ID = 0x300;
    gCurrent_net_game = &g_test_net_game;

    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_5, 0);
    ExpectTrue("guaranteed message built", message != NULL);
    if (message == NULL) {
        NetTestFreeMessagePools();
        return;
    }
    err = NetGuaranteedSendMessageToPlayer(&g_test_net_game, message, 0x300, notify);
    ExpectInt("send to a known remote player succeeds", err, 0);
    slot = FindGuarantee(message);
    ExpectTrue("message queued for resend", slot >= 0);
    if (slot >= 0) {
        ExpectPtr("notify-fail pointer kept whole (player)", (void*)gGuarantee_list[slot].NotifyFail, notify);
        ExpectInt("guarantee targets the player", (int)gGuarantee_list[slot].local_id, 0x300);
    }
    stack = gNet_players[2].field_0xcc;
    ExpectTrue("message stacked for the player", stack != NULL);
    ExpectInt("unknown player id is refused", NetGuaranteedSendMessageToPlayer(&g_test_net_game, message, 0x999, notify), -1);

    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_5, 0);
    if (message != NULL) {
        notify = HighPointer(41);
        gNet_players[0].ID = 0x200;
        gCurrent_net_game->host_ID = 0x200;
        NetGuaranteedSendMessageToHost(&g_test_net_game, message, notify);
        slot = FindGuarantee(message);
        ExpectTrue("host message queued", slot >= 0);
        if (slot >= 0) {
            ExpectPtr("notify-fail pointer kept whole (host)", (void*)gGuarantee_list[slot].NotifyFail, notify);
        }
    }

    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_5, 0);
    if (message != NULL) {
        notify = HighPointer(42);
        NetGuaranteedSendMessageToAllPlayers(&g_test_net_game, message, notify);
        slot = FindGuarantee(message);
        ExpectTrue("broadcast message queued", slot >= 0);
        if (slot >= 0) {
            ExpectPtr("notify-fail pointer kept whole (all players)", (void*)gGuarantee_list[slot].NotifyFail, notify);
        }
    }

    ExpectInt("pool capacity matches sizeof(tMin_message)", NET_MIN_MESSAGE_CAPACITY, (int)sizeof(tMin_message) - 4);
    ExpectInt("pool capacity matches sizeof(tMid_message)", NET_MID_MESSAGE_CAPACITY, (int)sizeof(tMid_message) - 4);
    ExpectInt("pool capacity matches sizeof(tMax_message)", NET_MAX_MESSAGE_CAPACITY, (int)sizeof(tMax_message) - 4);

    NetTestFreeMessagePools();
    gCurrent_net_game = NULL;
    gNumber_of_net_players = 0;
}

/* NetPlayersChanged with an unchanged roster: every record the host sends is matched to the known player by id,
 * the per-player state (including the car pointer) is carried over, and the table is replaced with a copy of the
 * whole array. Invariant: with sizeof(tNet_game_player_info) differing on x64, record N must still land at
 * gNet_players[N] and the car pointers must survive untruncated. */
static void test_net_players_changed_same_roster(void) {
    tNet_game_player_info incoming[3];
    int i;

    memset(gNet_players, 0, sizeof(gNet_players));
    memset(incoming, 0, sizeof(incoming));
    gCurrent_net_game = &g_test_net_game;
    g_test_net_game.type = (tNet_game_type)1;
    gNet_mode = eNet_mode_host;
    for (i = 0; i < 3; i++) {
        gNet_players[i].ID = 0x10 + i;
        gNet_players[i].car = (tCar_spec*)HighPointer(60 + i);
        gNet_players[i].car_index = 100 + i;
        gNet_players[i].score2 = 1000 + i;
        gNet_players[i].credits = 2000 + i;
        gNet_players[i].wasted = 3 + i;
        gNet_players[i].next_car_index = 50 + i;
        gNet_players[i].player_status = (tPlayer_status)(2 + i);
        incoming[i].ID = 0x10 + i;
        incoming[i].car_index = -1;
        incoming[i].score2 = -1;
        incoming[i].player_status = (tPlayer_status)0;
        strcpy(incoming[i].player_name, i == 0 ? "a" : i == 1 ? "b" : "c");
    }
    gNumber_of_net_players = 3;

    NetPlayersChanged(3, incoming);

    ExpectInt("player count kept", gNumber_of_net_players, 3);
    for (i = 0; i < 3; i++) {
        ExpectInt("id in place", (int)gNet_players[i].ID, 0x10 + i);
        ExpectPtr("car pointer carried over whole", gNet_players[i].car, HighPointer(60 + i));
        ExpectInt("car_index carried over", gNet_players[i].car_index, 100 + i);
        ExpectInt("score2 carried over", gNet_players[i].score2, 1000 + i);
        ExpectInt("credits carried over", gNet_players[i].credits, 2000 + i);
        ExpectInt("wasted carried over", gNet_players[i].wasted, 3 + i);
        ExpectInt("next_car_index carried over", gNet_players[i].next_car_index, 50 + i);
        ExpectInt("status carried over", (int)gNet_players[i].player_status, 2 + i);
    }
    ExpectTrue("incoming names copied record by record",
        strcmp(gNet_players[0].player_name, "a") == 0 && strcmp(gNet_players[1].player_name, "b") == 0 && strcmp(gNet_players[2].player_name, "c") == 0);
    ExpectInt("service re-enabled on return", gNet_service_disable, 0);
    memset(gNet_players, 0, sizeof(gNet_players));
    gNumber_of_net_players = 0;
    gCurrent_net_game = NULL;
    gNet_mode = eNet_mode_none;
}

/* Regression: the "race board" (GetCarSpec for net players, GetRaceLeader, CalcPlayerScores, ViewOpponent, the
 * net leader camera) was read through a tRace_board_entry view starting at gNet_players[0].last_score_index.
 * On x64 that view put car 56 bytes past last_score_index while gNet_players[i].car is 52 bytes past it, so
 * every race-board car read returned half of car glued to half of field_0xcc. Invariant: those readers return
 * exactly gNet_players[i].car (full pointer) and rank by gNet_players[i].last_score_index. */
static void test_race_board_reads_net_players(void) {
    int i;

    memset(gNet_players, 0, sizeof(gNet_players));
    for (i = 0; i < 4; i++) {
        gNet_players[i].car = (tCar_spec*)HighPointer(80 + i);
        /* Poison the neighbour a misaligned read would have pulled bytes from. */
        gNet_players[i].field_0xcc = (tNet_message*)HighPointer(90 + i);
    }
    gNet_players[0].last_score_index = 5;
    gNet_players[1].last_score_index = 3;
    gNet_players[2].last_score_index = 1;
    gNet_players[3].last_score_index = 4;
    gNumber_of_net_players = 4;
    gThis_net_player_index = 1;

    /* Net-player vehicle indices skip the local player: 0 -> player 0, 1 -> player 2, 2 -> player 3. */
    ExpectPtr("GetCarSpec net 0", GetCarSpec(eVehicle_net_player, 0), HighPointer(80));
    ExpectPtr("GetCarSpec net 1 skips self", GetCarSpec(eVehicle_net_player, 1), HighPointer(82));
    ExpectPtr("GetCarSpec net 2", GetCarSpec(eVehicle_net_player, 2), HighPointer(83));

    gCurrent_net_game = &g_test_net_game;
    g_test_net_game.type = eNet_game_type_fight_to_death;
    gIt_or_fox = -1;
    ExpectPtr("leader is lowest meter", GetRaceLeader(), HighPointer(82));
    g_test_net_game.type = eNet_game_type_foxy;
    gIt_or_fox = 3;
    ExpectPtr("foxy leader is the fox", GetRaceLeader(), HighPointer(83));

    memset(gNet_players, 0, sizeof(gNet_players));
    gNumber_of_net_players = 0;
    gThis_net_player_index = 0;
    gIt_or_fox = -1;
    gCurrent_net_game = NULL;
}

/* Regression: FUN_00498ab0 copied the compressed physics state to tPhysics_object+0x260/0x294/0x2fc/0x481/0x484/
 * 0x48c by raw offset. tPhysics_object starts with pointers, so on x64 those offsets land in other fields.
 * Invariant: the fields are addressed by name and the 0x34-byte run starting at field_0x260 is contiguous up to
 * field_0x294 on every pointer width; flags 8/2/4 select the optional blocks. */
static void test_net_car_physics_state_unpack(void) {
    tCar_spec* car = NewCar();
    tPhysics_object* phys = (tPhysics_object*)calloc(1, sizeof(tPhysics_object));
    tU8 src[0x34 + 0xc + 16 + 3 + 8 + 8];
    tU8* p;
    float f[4] = { 1.5f, -2.5f, 3.25f, 4.0f };
    int i;

    ExpectInt("physics state run is 0x34 bytes", (int)(offsetof(tPhysics_object, field_0x294) - offsetof(tPhysics_object, field_0x260)), NET_CAR_PHYS_STATE_SIZE);
    ExpectInt("flags byte is the 0x32nd byte of the run", (int)(offsetof(tPhysics_object, field_0x292) - offsetof(tPhysics_object, field_0x260)), 0x32);
    ExpectInt("message_time is the 8th byte of the run", (int)(offsetof(tPhysics_object, message_time) - offsetof(tPhysics_object, field_0x260)), 8);
    if (car == NULL || phys == NULL) {
        free(car);
        free(phys);
        return;
    }
    car->collision_info = phys;

    memset(src, 0, sizeof(src));
    for (i = 0; i < 0x34; i++) {
        src[i] = (tU8)(0x40 + i);
    }
    src[0x32] = 8 | 2 | 4;
    p = src + 0x34;
    p[0] = 0x01; /* network data type 1: 0xc bytes, no continuation */
    for (i = 1; i < 0xc; i++) {
        p[i] = (tU8)(0x90 + i);
    }
    p += 0xc;
    memcpy(p, f, sizeof(f));
    p += sizeof(f);
    p[0] = 0x77;
    p[1] = 0x34;
    p[2] = 0x12;
    p += 3;
    for (i = 0; i < 8; i++) {
        p[i] = (tU8)(0xa0 + i);
    }

    for (i = 0; i < 4; i++) {
        phys->field_0x48c[i] = 99.f;
    }
    FUN_00498ab0(car, src);
    ExpectInt("flags byte lands in field_0x292", phys->field_0x292, 8 | 2 | 4);
    ExpectInt("message_time lands in place", (int)phys->message_time, 0x48 | 0x49 << 8 | 0x4a << 16 | 0x4b << 24);
    ExpectInt("first run byte lands in field_0x260", *(tU8*)&phys->field_0x260, 0x40);
    ExpectInt("network data lands in field_0x294", (int)*(tU8*)&phys->field_0x294, 0x01);
    for (i = 0; i < 4; i++) {
        ExpectNear("field_0x48c unpacked", phys->field_0x48c[i], f[i], 0.0);
    }
    ExpectInt("field_0x481 unpacked", phys->field_0x481, 0x77);
    ExpectInt("field_0x482 unpacked", phys->field_0x482, 0x1234);
    ExpectInt("field_0x484 starts the 8-byte vector block", *(tU8*)&phys->field_0x484, 0xa0);
    ExpectInt("field_0x48a ends the 8-byte vector block", (int)phys->field_0x48a, 0xa6 | 0xa7 << 8);

    src[0x32] = 0;
    FUN_00498ab0(car, src);
    for (i = 0; i < 4; i++) {
        ExpectNear("without flag 8 the 0x48c block is zeroed", phys->field_0x48c[i], 0.0, 0.0);
    }
    free(car);
    free(phys);
}

typedef struct {
    const char* name;
    void (*fn)(void);
} tTest;

static const tTest g_tests[] = {
    { "smash_targets", test_smash_targets },
    { "smash_material_identifier", test_smash_material_identifier },
    { "glass_fragments", test_glass_fragments },
    { "crush_helpers", test_crush_helpers },
    { "types_64bit_layout", test_types_64bit_layout },
    { "repair_animation_pointers", test_repair_animation_pointers },
    { "oil_spill_material_pointer", test_oil_spill_material_pointer },
    { "smash_actor_search_callback", test_smash_actor_search_callback },
    { "smash_trigger_remove_runs_connotations", test_smash_trigger_remove_runs_connotations },
    { "net_clear_car_references", test_net_clear_car_references },
    { "net_player_info_wire", test_net_player_info_wire },
    { "net_guaranteed_send_notify_fail", test_net_guaranteed_send_notify_fail },
    { "net_players_changed_same_roster", test_net_players_changed_same_roster },
    { "net_car_physics_state_unpack", test_net_car_physics_state_unpack },
    { "race_board_reads_net_players", test_race_board_reads_net_players },
};

int main(int argc, char** argv) {
    size_t i;
    int ran = 0;
    int total_failed = 0;

    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    for (i = 0; i < sizeof(g_tests) / sizeof(g_tests[0]); i++) {
        if (argc > 1 && strstr(g_tests[i].name, argv[1]) == NULL) {
            continue;
        }
        g_test = g_tests[i].name;
        g_failed = 0;
        g_tests[i].fn();
        printf("%s %s\n", g_failed ? "FAIL" : "ok  ", g_test);
        total_failed |= g_failed;
        ran++;
    }
    printf("%d test(s), %s\n", ran, total_failed ? "FAILED" : "all passed");
    return total_failed;
}
