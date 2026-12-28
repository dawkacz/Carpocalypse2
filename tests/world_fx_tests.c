/* World and effects tests (world.c, world2.c, oil.c, depth.c, explosions.c, skidmark.c, lighting.c, graphics.c,
 * mainloop.c): oil spills, actor and model helpers, world enumeration callbacks, road materials, sky and camera
 * wobble, explosions, skid marks, lighting, map checkpoints, lollipop actors and the frame/replay timing.
 *
 * Mostly behavioural regression tests for small C2_NAKED leaves. Each test states the invariant it enforces; the
 * expected values were derived by hand from the original x86 asm (the CARPOCALYPSE2_MATCHING __asm blocks) because
 * the original exe and an MSVC toolchain are not available to CI. On 32-bit x86 builds that have the generated
 * asm_wave4_f_elem.c (regen_asm_wave4_f.sh), test_asm_wave4_f_elem also compares the oil/plane leaves with the asm.
 * Runs without game data, a window or a renderer.
 */
#include "carpocalypse2_macros.h"
#include "depth.h"
#include "explosions.h"
#include "finteray.h"
#include "brucetrk.h"
#include "globvars.h"
#include "globvrpb.h"
#include "graphics.h"
#include "lighting.h"
#include "loading.h"
#include "mainloop.h"
#include "oil.h"
#include "skidmark.h"
#include "smash.h"
#include "spark.h"
#include "trig.h"
#include "world.h"
#include "world2.h"

#include "test_harness.h"

#include <brender/brender.h>

#include <float.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#define MAKE_FOLDER(P) _mkdir(P)
#define REMOVE_FOLDER(P) _rmdir(P)
#else
#include <sys/stat.h>
#include <unistd.h>
#define MAKE_FOLDER(P) mkdir((P), 0700)
#define REMOVE_FOLDER(P) rmdir(P)
#endif

extern void C2_HOOK_FASTCALL SmoothificateWorldMaterial(br_material* pMaterial);
extern tU32 gLost_time;
extern br_pixelmap* gWater_shade_table;
extern int gNbPixelBits;
extern br_actor* gLast_actor;
extern br_actor* gLast_actor_position_cache_actor;
extern br_vector3 gLast_actor_position_cache;
extern br_model* gAdditional_models[1000];
extern int gNumber_of_additional_models;
extern intptr_t C2_HOOK_CDECL DuplicatePowerupActorModel(br_actor* pActor, int* pHighest);
extern intptr_t C2_HOOK_CDECL RemoveAdditionalActorModel(br_actor* pActor, void* pArg);

/* Makes GetTotalTime() return pTime: outside replay/net mode it is gFrame_period + gLast_tick_count - gLost_time. */
static void SetTotalTime(tU32 pTime) {
    gAction_replay_mode = 0;
    gNet_mode = eNet_mode_none;
    gFrame_period = pTime;
    gLast_tick_count = 0;
    gLost_time = 0;
}

static br_model* AllocPreparedModel(const char* pName, int pVertices, int pFaces) {
    br_model* model;

    model = BrModelAllocate((char*)pName, pVertices, pFaces);
    /* BR_MODF_PREPREPARED makes BrModelUpdate a no-op, so no renderer or vertex data is needed. */
    model->flags |= BR_MODF_PREPREPARED;
    return model;
}

static tU32 g_oil_total_time;

static void ResetOilSpillTable(br_actor* pActors, br_model* pModels[32]) {
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gOily_spills); i++) {
        memset(&gOily_spills[i], 0, sizeof(gOily_spills[i]));
        memset(&pActors[i], 0, sizeof(pActors[i]));
        pActors[i].model = pModels[i];
        pActors[i].render_style = BR_RSTYLE_NONE;
        BrMatrix34Identity(&pActors[i].t.t.mat);
        gOily_spills[i].actor = &pActors[i];
    }
}

/* Invariant: QueueOilSpill2 (0x004a6c80) takes the first free slot; when the table is full it recycles the slot with
 * the lowest spill_time; a car that already spilled within the last 5000 ms is refused (no slot touched); the new
 * slot is armed with render_style NONE, spill_time = now + offset and sizes drawn from the supplied ranges. */
static void test_queue_oil_spill2_slot_selection(void) {
    static br_actor actors[32];
    static br_model* models[32];
    static br_actor car_actors[40];
    static br_model model;
    br_material* spill_material = (br_material*)(uintptr_t)0x1000;
    br_material* wheel_material = (br_material*)(uintptr_t)0x2000;
    tCar_spec* car;
    int i;

    for (i = 0; i < 32; i++) {
        models[i] = NULL;
    }
    ResetOilSpillTable(actors, models);
    car = (tCar_spec*)calloc(1, sizeof(*car));
    SetTotalTime(10000);

    QueueOilSpill2(NULL, &car_actors[0], &model, 500, 0.35f, 0.6f, 0.00003f, 0.0001f, 0.1f, 1.5f, 2.5f, 0.01f, 0.15f,
        spill_material, wheel_material);
    ExpectPtr("first free slot is 0", gOily_spills[0].car_actor, &car_actors[0]);
    ExpectInt("spill_time = now + offset", (int)gOily_spills[0].spill_time, 10500);
    ExpectInt("armed render_style NONE", actors[0].render_style, BR_RSTYLE_NONE);
    ExpectPtr("material stored on the actor", actors[0].material, spill_material);
    ExpectPtr("wheel material stored", gOily_spills[0].field_0x50, wheel_material);
    ExpectNear("start size", gOily_spills[0].current_size, 0.1, 1e-6);
    ExpectTrue("full_size in range", gOily_spills[0].full_size >= 0.35f && gOily_spills[0].full_size <= 0.6f);
    ExpectTrue("grow_rate in range", gOily_spills[0].grow_rate >= 0.00003f && gOily_spills[0].grow_rate <= 0.0001f);
    ExpectNear("friction min", gOily_spills[0].field_0x40, 0.01, 1e-6);
    ExpectNear("friction max", gOily_spills[0].field_0x44, 0.15, 1e-6);
    ExpectNear("oil min", gOily_spills[0].field_0x48, 1.5, 1e-6);
    ExpectNear("oil max", gOily_spills[0].field_0x4c, 2.5, 1e-6);

    /* A car re-spilling within 5000 ms is refused; no other slot is used. */
    gOily_spills[0].car = car;
    gOily_spills[0].spill_time = 7000;
    QueueOilSpill2(car, &car_actors[0], &model, 500, 0.35f, 0.6f, 0.00003f, 0.0001f, 0.1f, 1.5f, 2.5f, 0.01f, 0.15f,
        spill_material, wheel_material);
    ExpectPtr("slot 1 untouched after refusal", gOily_spills[1].car_actor, NULL);
    ExpectInt("slot 0 spill_time untouched", (int)gOily_spills[0].spill_time, 7000);

    /* Once the previous spill is 5000 ms old the same car may spill again, in the next free slot. */
    gOily_spills[0].spill_time = 5000;
    QueueOilSpill2(car, &car_actors[0], &model, 0, 0.35f, 0.6f, 0.00003f, 0.0001f, 0.1f, 1.5f, 2.5f, 0.01f, 0.15f,
        spill_material, wheel_material);
    ExpectPtr("second spill in slot 1", gOily_spills[1].car_actor, &car_actors[0]);

    /* Full table: the slot with the lowest spill_time is recycled. */
    for (i = 0; i < 32; i++) {
        gOily_spills[i].car = NULL;
        gOily_spills[i].car_actor = &car_actors[i];
        gOily_spills[i].spill_time = 9000 + i;
    }
    gOily_spills[17].spill_time = 100;
    QueueOilSpill2(NULL, &car_actors[39], &model, 0, 0.35f, 0.6f, 0.00003f, 0.0001f, 0.1f, 1.5f, 2.5f, 0.01f, 0.15f,
        spill_material, wheel_material);
    ExpectPtr("oldest slot recycled", gOily_spills[17].car_actor, &car_actors[39]);
    ExpectPtr("other slot kept", gOily_spills[16].car_actor, &car_actors[16]);
    free(car);
}

/* Invariant: RemoveCarsOilSlicks detaches only the slicks that belong to the given car (car and car_actor cleared),
 * and GetOilSpillCount / GetOilSpillDetails expose the table: an occupied slot reports its actor and full size, an
 * empty one reports a NULL actor. */
static void test_oil_remove_cars_slicks_and_details(void) {
    static br_actor actors[32];
    static br_model* models[32];
    static br_actor car_actor;
    tCar_spec* car_a = (tCar_spec*)calloc(1, sizeof(tCar_spec));
    tCar_spec* car_b = (tCar_spec*)calloc(1, sizeof(tCar_spec));
    br_actor* actor;
    br_scalar size;
    int i;

    for (i = 0; i < 32; i++) {
        models[i] = NULL;
    }
    ResetOilSpillTable(actors, models);
    gOily_spills[2].car = car_a;
    gOily_spills[2].car_actor = &car_actor;
    gOily_spills[2].full_size = 0.5f;
    gOily_spills[5].car = car_b;
    gOily_spills[5].car_actor = &car_actor;
    gOily_spills[9].car = car_a;
    gOily_spills[9].car_actor = &car_actor;

    ExpectInt("GetOilSpillCount", GetOilSpillCount(), 32);
    actor = (br_actor*)1;
    size = 0.f;
    GetOilSpillDetails(2, &actor, &size);
    ExpectPtr("occupied slot actor", actor, &actors[2]);
    ExpectNear("occupied slot size", size, 0.5, 1e-6);
    GetOilSpillDetails(3, &actor, &size);
    ExpectPtr("empty slot actor is NULL", actor, NULL);

    RemoveCarsOilSlicks(car_a);
    ExpectPtr("car_a slot 2 car cleared", gOily_spills[2].car, NULL);
    ExpectPtr("car_a slot 2 car_actor cleared", gOily_spills[2].car_actor, NULL);
    ExpectPtr("car_a slot 9 car_actor cleared", gOily_spills[9].car_actor, NULL);
    ExpectPtr("car_b slot kept", gOily_spills[5].car, car_b);
    ExpectPtr("car_b car_actor kept", gOily_spills[5].car_actor, &car_actor);
    free(car_a);
    free(car_b);
}

/* Invariant: MungeIndexedOilsHeightAboveGround copies the spill's ground position (tOil_spill_info.position) into
 * the spill actor's translation, and SetInitialOilStuff sizes the quad to +-field_0x20 in X/Z only (Y untouched) and
 * makes the actor visible (BR_RSTYLE_FACES). */
static void test_oil_height_and_initial_stuff(void) {
    static br_actor actors[32];
    static br_model* models[32];
    br_model* model;
    br_material material;
    int i;

    model = AllocPreparedModel("oil", 4, 2);
    for (i = 0; i < 32; i++) {
        models[i] = model;
    }
    ResetOilSpillTable(actors, models);
    memset(&material, 0, sizeof(material));
    actors[4].material = &material;
    BrVector3Set(&gOily_spills[4].position, 1.f, 2.f, 3.f);
    MungeIndexedOilsHeightAboveGround(4);
    ExpectNear("translation x", actors[4].t.t.translate.t.v[0], 1.0, 1e-6);
    ExpectNear("translation y", actors[4].t.t.translate.t.v[1], 2.0, 1e-6);
    ExpectNear("translation z", actors[4].t.t.translate.t.v[2], 3.0, 1e-6);

    gOily_spills[4].field_0x20 = 0.25f;
    model->vertices[0].p.v[1] = 0.07f;
    SetInitialOilStuff(&gOily_spills[4], model);
    ExpectNear("v0.x", model->vertices[0].p.v[0], -0.25, 1e-6);
    ExpectNear("v0.z", model->vertices[0].p.v[2], -0.25, 1e-6);
    ExpectNear("v1.x", model->vertices[1].p.v[0], 0.25, 1e-6);
    ExpectNear("v2.z", model->vertices[2].p.v[2], 0.25, 1e-6);
    ExpectNear("v3.x", model->vertices[3].p.v[0], -0.25, 1e-6);
    ExpectNear("vertex heights kept", model->vertices[0].p.v[1], 0.07, 1e-6);
    ExpectInt("actor visible", actors[4].render_style, BR_RSTYLE_FACES);
}

/* Invariant: OKToSpillOil's ground probe points straight down the search box, never up and never uninitialised:
 * ray_dir = normalise((0, min.y - max.y, 0)), falling back to +X for a flat box. (Regression: the ported C read an
 * uninitialised direction and then pointed it +Y, so spills could never find the ground.) */
static void test_oil_spill_ray_direction(void) {
    br_bounds bounds;
    br_vector3 dir;

    memset(&bounds, 0, sizeof(bounds));
    bounds.min.v[1] = -0.3f;
    bounds.max.v[1] = 0.9f;
    BrVector3Set(&dir, 9.f, 9.f, 9.f);
    GetOilSpillRayDirection(&bounds, &dir);
    ExpectNear("x", dir.v[0], 0.0, 1e-7);
    ExpectNear("y points down", dir.v[1], -1.0, 1e-7);
    ExpectNear("z", dir.v[2], 0.0, 1e-7);

    bounds.min.v[1] = 0.5f;
    bounds.max.v[1] = 0.5f;
    GetOilSpillRayDirection(&bounds, &dir);
    ExpectNear("flat box falls back to +X (x)", dir.v[0], 1.0, 1e-7);
    ExpectNear("flat box falls back to +X (y)", dir.v[1], 0.0, 1e-7);
    ExpectNear("flat box falls back to +X (z)", dir.v[2], 0.0, 1e-7);

    bounds.min.v[1] = 0.5f;
    bounds.max.v[1] = 0.5f + 2.0e-7f;
    GetOilSpillRayDirection(&bounds, &dir);
    ExpectNear("sub-epsilon height falls back to +X", dir.v[0], 1.0, 1e-7);
}

/* Invariant (ProcessOilSpills, 0x004a6e50):
 *  - a visible slick of a car grows only while the car stays within sqrt(0.2) of where it spilled; once it has
 *    driven away stop_time is recorded and the slick freezes (regression: the condition was inverted, so a slick
 *    froze while the car was still on top of it and never recorded stop_time);
 *  - a slick whose stop_time is still in the future keeps growing;
 *  - size is clamped to full_size; a slick past its stop_time is left alone;
 *  - an empty slot is hidden; in replay a pending slick is shown at its initial size. */
static void test_process_oil_spills_growth_and_freeze(void) {
    static br_actor actors[32];
    static br_model* models[32];
    static br_material material;
    br_model* model;
    tCar_spec* near_car = (tCar_spec*)calloc(1, sizeof(tCar_spec));
    tCar_spec* far_car = (tCar_spec*)calloc(1, sizeof(tCar_spec));
    int i;

    model = AllocPreparedModel("oil", 4, 2);
    for (i = 0; i < 32; i++) {
        models[i] = model;
    }
    ResetOilSpillTable(actors, models);
    BrVector3Set(&near_car->pos, 0.1f, 0.f, 0.f);
    BrVector3Set(&far_car->pos, 10.f, 0.f, 0.f);

    g_oil_total_time = 1000;
    SetTotalTime(g_oil_total_time);

    /* Slot 0: car drove away -> freeze + stop_time recorded, size untouched. */
    actors[0].render_style = BR_RSTYLE_FACES;
    gOily_spills[0].car_actor = &actors[0];
    gOily_spills[0].car = far_car;
    gOily_spills[0].spill_time = 500;
    gOily_spills[0].field_0x20 = 0.1f;
    gOily_spills[0].current_size = 0.1f;
    gOily_spills[0].grow_rate = 0.001f;
    gOily_spills[0].full_size = 1.f;
    /* Slot 1: car still on top -> grows to 0.1 + 500 * 0.001 = 0.6. */
    actors[1].render_style = BR_RSTYLE_FACES;
    gOily_spills[1] = gOily_spills[0];
    gOily_spills[1].actor = &actors[1];
    gOily_spills[1].car_actor = &actors[1];
    gOily_spills[1].car = near_car;
    /* Slot 2: stop_time in the future, car far away -> still grows. */
    actors[2].render_style = BR_RSTYLE_FACES;
    gOily_spills[2] = gOily_spills[0];
    gOily_spills[2].actor = &actors[2];
    gOily_spills[2].car_actor = &actors[2];
    gOily_spills[2].stop_time = 2000;
    /* Slot 3: growth would exceed full_size -> clamped. */
    actors[3].render_style = BR_RSTYLE_FACES;
    gOily_spills[3] = gOily_spills[1];
    gOily_spills[3].actor = &actors[3];
    gOily_spills[3].car_actor = &actors[3];
    gOily_spills[3].full_size = 0.3f;
    /* Slot 4: stop_time already reached -> frozen, but still placed on the ground. */
    actors[4].render_style = BR_RSTYLE_FACES;
    gOily_spills[4] = gOily_spills[0];
    gOily_spills[4].actor = &actors[4];
    gOily_spills[4].car_actor = &actors[4];
    gOily_spills[4].stop_time = 900;
    BrVector3Set(&gOily_spills[4].position, 4.f, 5.f, 6.f);
    /* Slot 5: no car_actor but visible -> hidden. */
    actors[5].render_style = BR_RSTYLE_FACES;

    ProcessOilSpills(0);

    ExpectInt("slot0 stop_time recorded", (int)gOily_spills[0].stop_time, 1000);
    ExpectNear("slot0 size frozen", gOily_spills[0].current_size, 0.1, 1e-6);
    ExpectInt("slot0 stays visible", actors[0].render_style, BR_RSTYLE_FACES);

    ExpectInt("slot1 not frozen", (int)gOily_spills[1].stop_time, 0);
    ExpectNear("slot1 grown", gOily_spills[1].current_size, 0.6, 1e-5);

    ExpectInt("slot2 stop_time kept", (int)gOily_spills[2].stop_time, 2000);
    ExpectNear("slot2 grown despite distance", gOily_spills[2].current_size, 0.6, 1e-5);

    ExpectNear("slot3 clamped to full_size", gOily_spills[3].current_size, 0.3, 1e-6);

    ExpectInt("slot4 stop_time kept", (int)gOily_spills[4].stop_time, 900);
    ExpectNear("slot4 size frozen", gOily_spills[4].current_size, 0.1, 1e-6);
    ExpectNear("slot4 placed x", actors[4].t.t.translate.t.v[0], 4.0, 1e-6);
    ExpectNear("slot4 placed z", actors[4].t.t.translate.t.v[2], 6.0, 1e-6);

    ExpectInt("empty slot hidden", actors[5].render_style, BR_RSTYLE_NONE);

    /* Replay: a pending, car-less slick whose time has come is shown at field_0x20 without a ground probe. */
    memset(&gOily_spills[6], 0, sizeof(gOily_spills[6]));
    gOily_spills[6].actor = &actors[6];
    actors[6].render_style = BR_RSTYLE_NONE;
    actors[6].material = &material;
    gOily_spills[6].car_actor = &actors[6];
    gOily_spills[6].spill_time = 100;
    gOily_spills[6].field_0x20 = 0.2f;
    gAction_replay_mode = 1;
    gLast_replay_frame_time = 1000;
    ProcessOilSpills(0);
    gAction_replay_mode = 0;
    ExpectInt("replay slick shown", actors[6].render_style, BR_RSTYLE_FACES);
    ExpectNear("replay slick quad", model->vertices[2].p.v[0], 0.2, 1e-6);

    free(near_car);
    free(far_car);
}

/* Invariant: GetOilFrictionFactors starts every wheel factor at 1 and only drivers above 5 are affected. A wheel
 * that has oil on it reports its stored friction (index map: [2] front-left, [3] front-right, [0] rear-left,
 * [1] rear-right), and a wheel that is inside a spill listed in shadow_intersection_flags picks up that spill's
 * oil amount, friction and wheel material. */
static void test_get_oil_friction_factors(void) {
    static br_actor actors[32];
    static br_model* models[32];
    static br_actor car_master;
    tCar_spec* car = (tCar_spec*)calloc(1, sizeof(tCar_spec));
    br_material* wheel_material = (br_material*)(uintptr_t)0x3000;
    br_scalar fl, fr, rl, rr;
    int i;

    for (i = 0; i < 32; i++) {
        models[i] = NULL;
    }
    ResetOilSpillTable(actors, models);
    memset(&car_master, 0, sizeof(car_master));
    BrMatrix34Identity(&car_master.t.t.mat);
    car->car_master_actor = &car_master;
    car->driver = eDriver_local_human;

    GetOilFrictionFactors(NULL, &fl, &fr, &rl, &rr);
    ExpectNear("NULL car fl", fl, 1.0, 0.0);
    ExpectNear("NULL car rr", rr, 1.0, 0.0);

    car->oil_remaining[2] = 1.f;
    car->maybe_blood_remaining[2] = 0.3f;
    car->oil_remaining[1] = 2.f;
    car->maybe_blood_remaining[1] = 0.6f;
    car->maybe_blood_remaining[3] = 0.9f; /* no oil on this wheel: ignored */
    GetOilFrictionFactors(car, &fl, &fr, &rl, &rr);
    ExpectNear("wheel 2 -> fl", fl, 0.3, 1e-6);
    ExpectNear("wheel 3 -> fr (no oil)", fr, 1.0, 1e-6);
    ExpectNear("wheel 0 -> rl (no oil)", rl, 1.0, 1e-6);
    ExpectNear("wheel 1 -> rr", rr, 0.6, 1e-6);

    car->driver = 5;
    GetOilFrictionFactors(car, &fl, &fr, &rl, &rr);
    ExpectNear("non-player driver fl", fl, 1.0, 0.0);
    ExpectNear("non-player driver rr", rr, 1.0, 0.0);
    car->driver = eDriver_local_human;

    /* Spill 3 sits at the origin; wheels 2 and 0 are inside it, wheels 3 and 1 far outside. */
    memset(car->oil_remaining, 0, sizeof(car->oil_remaining));
    memset(car->maybe_blood_remaining, 0, sizeof(car->maybe_blood_remaining));
    gOily_spills[3].current_size = 1.f;
    gOily_spills[3].field_0x40 = 0.25f;
    gOily_spills[3].field_0x44 = 0.25f;
    gOily_spills[3].field_0x48 = 2.f;
    gOily_spills[3].field_0x4c = 2.f;
    gOily_spills[3].field_0x50 = wheel_material;
    BrVector3Set(&car->wpos[2], 0.f, 0.f, 0.f);
    BrVector3Set(&car->wpos[0], 0.f, 0.f, 0.f);
    BrVector3Set(&car->wpos[3], 100.f, 0.f, 0.f);
    BrVector3Set(&car->wpos[1], 100.f, 0.f, 0.f);
    car->shadow_intersection_flags = 1 << 3;
    GetOilFrictionFactors(car, &fl, &fr, &rl, &rr);
    ExpectNear("fl in spill", fl, 0.25, 1e-6);
    ExpectNear("rl in spill", rl, 0.25, 1e-6);
    ExpectNear("fr outside spill", fr, 1.0, 1e-6);
    ExpectNear("rr outside spill", rr, 1.0, 1e-6);
    ExpectNear("oil on wheel 2", car->oil_remaining[2], 2.0, 1e-6);
    ExpectPtr("wheel material on wheel 0", car->field_0x16fc[0], wheel_material);
    ExpectPtr("no wheel material on wheel 1", car->field_0x16fc[1], NULL);

    /* A spill whose oil range is 0 is ignored even when flagged. */
    memset(car->oil_remaining, 0, sizeof(car->oil_remaining));
    memset(car->maybe_blood_remaining, 0, sizeof(car->maybe_blood_remaining));
    gOily_spills[3].field_0x4c = 0.f;
    GetOilFrictionFactors(car, &fl, &fr, &rl, &rr);
    ExpectNear("zero-range spill ignored", fl, 1.0, 1e-6);
    free(car);
}

/* Invariant: AddProximities (0x00476240) appends, for every face of the actor's model that uses the funk's material,
 * its three vertex positions, its unit normal and plane distance d = -face.d to the funk's proximity array, and
 * remembers the source vertices in gFunk_temp_vertices; it always returns 0 so the actor enumeration continues. */
static void test_add_proximities(void) {
    br_model* model;
    br_actor* actor;
    br_material funk_material;
    br_material other_material;
    tFunkotronic_spec funk;
    tFunk_temp_buffer* saved_temp;
    int result;

    memset(&funk_material, 0, sizeof(funk_material));
    memset(&other_material, 0, sizeof(other_material));
    model = AllocPreparedModel("prox", 4, 2);
    BrVector3Set(&model->vertices[0].p, 0.f, 0.f, 0.f);
    BrVector3Set(&model->vertices[1].p, 1.f, 0.f, 0.f);
    BrVector3Set(&model->vertices[2].p, 0.f, 1.f, 0.f);
    BrVector3Set(&model->vertices[3].p, 5.f, 6.f, 7.f);
    model->faces[0].vertices[0] = 0;
    model->faces[0].vertices[1] = 1;
    model->faces[0].vertices[2] = 2;
    model->faces[0].material = &other_material;
    model->faces[1].vertices[0] = 3;
    model->faces[1].vertices[1] = 1;
    model->faces[1].vertices[2] = 2;
    model->faces[1].material = &funk_material;
    model->faces[1].n.v[0] = 0.f;
    model->faces[1].n.v[1] = 0.f;
    model->faces[1].n.v[2] = 4.f;
    model->faces[1].d = 2.5f;

    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    actor->model = model;

    memset(&funk, 0, sizeof(funk));
    funk.material = &funk_material;
    funk.proximity_array = (tFunk_proximity*)calloc(4, sizeof(tFunk_proximity));
    saved_temp = gFunk_temp_vertices;
    gFunk_temp_vertices = (tFunk_temp_buffer*)calloc(4, sizeof(tFunk_temp_buffer));

    result = (int)AddProximities(actor, NULL, &funk);
    ExpectInt("returns 0", result, 0);
    ExpectInt("only the matching face is added", funk.proximity_count, 1);
    ExpectNear("vertex 0 x", funk.proximity_array[0].v[0].v[0], 5.0, 1e-7);
    ExpectNear("vertex 0 z", funk.proximity_array[0].v[0].v[2], 7.0, 1e-7);
    ExpectNear("vertex 1 x", funk.proximity_array[0].v[1].v[0], 1.0, 1e-7);
    ExpectNear("vertex 2 y", funk.proximity_array[0].v[2].v[1], 1.0, 1e-7);
    ExpectNear("normal normalised", funk.proximity_array[0].n.v[2], 1.0, 1e-6);
    ExpectNear("d = -face.d", funk.proximity_array[0].d, -2.5, 1e-7);
    ExpectPtr("temp vertex 0", gFunk_temp_vertices[0].vertices[0], &model->vertices[3]);
    ExpectPtr("temp vertex 2", gFunk_temp_vertices[0].vertices[2], &model->vertices[2]);

    free(gFunk_temp_vertices);
    gFunk_temp_vertices = saved_temp;
    free(funk.proximity_array);
}

/* Invariant: FUN_0047b390 walks pHeight rows of pWidth pixel pairs; for each pair a non-zero first pixel is OR-ed with
 * pMask and written to the SECOND pixel of the pair (the original stores after advancing), a zero first pixel leaves
 * the pair alone, and each row skip is pm_row_bytes / 2 pixels on top of the 2 * pWidth consumed. */
static void test_funk_pixelmap_mask(void) {
    br_uint_16 pixels[20];
    br_device_pixelmap pm;

    memset(pixels, 0, sizeof(pixels));
    memset(&pm, 0, sizeof(pm));
    pm.pm_pixels = pixels;
    pm.pm_row_bytes = 12; /* skip of 6 pixels */
    pixels[0] = 0x0001;   /* row 0 pair 0: first non-zero -> pixels[1] */
    pixels[2] = 0x0007;   /* row 0 pair 1: first non-zero -> pixels[3] */
    pixels[10] = 0x0010;  /* row 1 starts after 2 * 2 + 6 pixels: pair 0 -> pixels[11] */
    pixels[12] = 0x0000;  /* row 1 pair 1: zero first pixel -> pixels[13] untouched */
    pixels[13] = 0x1234;
    FUN_0047b390(&pm, 2, 2, 0x8000);
    ExpectInt("row0 pair0", pixels[1], 0x8001);
    ExpectInt("row0 pair1", pixels[3], 0x8007);
    ExpectInt("row1 pair0 (after row skip)", pixels[11], 0x8010);
    ExpectInt("row1 pair1 zero first pixel", pixels[13], 0x1234);
    ExpectInt("first pixels are read-only", pixels[0], 0x0001);
    ExpectInt("pixel past the walked area", pixels[14], 0);
}

/* Invariant: ControlBoundFunkGroovePlus (0x004748d0) returns 0 for a negative slot, leaves a "held" binding
 * (field_0x4 != 0) alone, and otherwise advances the bound float by pValue modulo 1. The sum and reduction are
 * done in double (x87 + double fmod) and narrowed once, so 1 - 2^-24 + 0.5 keeps its low bit
 * (regression: float arithmetic rounded the sum to 1.5 and returned exactly 0.5). */
static void test_control_bound_funk_groove_plus(void) {
    float value = 0.75f;
    float held = 0.4f;
    float result;
    float near_one;

    gGroove_funk_bindings[5].v = &value;
    gGroove_funk_bindings[5].field_0x4 = 0;
    gGroove_funk_bindings[6].v = &held;
    gGroove_funk_bindings[6].field_0x4 = 1;

    ExpectNear("negative slot returns 0", ControlBoundFunkGroovePlus(-1, 0, 0.5f), 0.0, 0.0);
    result = ControlBoundFunkGroovePlus(5, 0, 0.5f);
    ExpectNear("wraps modulo 1", result, 0.25, 1e-7);
    ExpectNear("stored back", value, 0.25, 1e-7);
    result = ControlBoundFunkGroovePlus(5, 0, 0.5f);
    ExpectNear("no wrap below 1", result, 0.75, 1e-7);
    result = ControlBoundFunkGroovePlus(6, 0, 0.5f);
    ExpectNear("held binding unchanged", result, 0.4, 1e-7);
    ExpectNear("held value unchanged", held, 0.4, 1e-7);

    near_one = nextafterf(1.f, 0.f);
    value = near_one;
    result = ControlBoundFunkGroovePlus(5, 0, 0.5f);
    /* 1.5 - 2^-24 is a float tie that rounds to 1.5 (-> 0.5); the double path keeps 0.5 - 2^-24. */
    ExpectTrue("double-precision sum keeps the low bit", result == 0.5f - ldexpf(1.f, -24));
    gGroove_funk_bindings[5].v = NULL;
    gGroove_funk_bindings[6].v = NULL;
}

/* Invariant: FindHighestSpecialActorNumber raises *pHighest to the 4-digit number of every 12-character "&..." actor
 * name ("&xxxNNNN.ACT"), ignores other names, and always returns 0 to keep enumerating. */
static void test_find_highest_special_actor_number(void) {
    br_actor actor;
    int highest = 3;
    char name_a[] = "&abc0007.ACT";
    char name_b[] = "&abc0002.ACT";
    char name_c[] = "&abc00123.ACT";
    char name_d[] = "@abc0099.ACT";
    char name_e[] = "&ab0050.ACT";

    memset(&actor, 0, sizeof(actor));
    actor.identifier = name_a;
    ExpectInt("returns 0", (int)FindHighestSpecialActorNumber(&actor, &highest), 0);
    ExpectInt("raised to 7", highest, 7);
    actor.identifier = name_b;
    FindHighestSpecialActorNumber(&actor, &highest);
    ExpectInt("lower number ignored", highest, 7);
    actor.identifier = name_c;
    FindHighestSpecialActorNumber(&actor, &highest);
    ExpectInt("wrong length ignored", highest, 7);
    actor.identifier = name_d;
    FindHighestSpecialActorNumber(&actor, &highest);
    ExpectInt("'@' prefix ignored", highest, 7);
    actor.identifier = name_e;
    FindHighestSpecialActorNumber(&actor, &highest);
    ExpectInt("11-character name ignored", highest, 7);
    actor.identifier = NULL;
    FindHighestSpecialActorNumber(&actor, &highest);
    ExpectInt("NULL identifier ignored", highest, 7);
}

/* Invariant: RecenterActorModels moves every vertex of the actor tree by -centre(bounds) and returns +centre in
 * pOffset; when the last-actor position cache is current it uses the cached position instead; an actor without a
 * model moves nothing and reports a zero offset. */
static void test_recenter_actor_models(void) {
    br_actor* actor;
    br_actor* child;
    br_actor* other;
    br_model* model;
    br_model* child_model;
    br_vector3 offset;
    br_actor* saved_last;
    br_actor* saved_cache_actor;
    br_vector3 saved_cache;

    saved_last = gLast_actor;
    saved_cache_actor = gLast_actor_position_cache_actor;
    saved_cache = gLast_actor_position_cache;

    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    child = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    BrActorAdd(actor, child);
    model = AllocPreparedModel("recenter", 2, 1);
    child_model = AllocPreparedModel("recenter_child", 1, 1);
    BrVector3Set(&model->vertices[0].p, 0.f, 0.f, 0.f);
    BrVector3Set(&model->vertices[1].p, 2.f, 4.f, 6.f);
    BrVector3Set(&child_model->vertices[0].p, 1.f, 1.f, 1.f);
    BrVector3Set(&model->bounds.min, 0.f, 0.f, 0.f);
    BrVector3Set(&model->bounds.max, 2.f, 4.f, 6.f);
    actor->model = model;
    child->model = child_model;

    other = BrActorAllocate(BR_ACTOR_NONE, NULL);
    gLast_actor = actor;
    gLast_actor_position_cache_actor = other; /* cache not current */
    BrVector3Set(&offset, 99.f, 99.f, 99.f);
    RecenterActorModels(actor, &offset);
    ExpectNear("offset x", offset.v[0], 1.0, 1e-6);
    ExpectNear("offset y", offset.v[1], 2.0, 1e-6);
    ExpectNear("offset z", offset.v[2], 3.0, 1e-6);
    ExpectNear("vertex 1 moved x", model->vertices[1].p.v[0], 1.0, 1e-6);
    ExpectNear("vertex 0 moved y", model->vertices[0].p.v[1], -2.0, 1e-6);
    ExpectNear("child vertex moved z", child_model->vertices[0].p.v[2], -2.0, 1e-6);

    /* Cache current: the offset is minus the cached position, whatever the bounds say. */
    gLast_actor_position_cache_actor = actor;
    BrVector3Set(&gLast_actor_position_cache, 10.f, 20.f, 30.f);
    RecenterActorModels(actor, &offset);
    ExpectNear("cached offset x", offset.v[0], 10.0, 1e-6);
    ExpectNear("cached offset z", offset.v[2], 30.0, 1e-6);
    ExpectNear("vertex moved by cache", model->vertices[1].p.v[0], 1.0 - 10.0, 1e-6);

    /* No model: zero offset, nothing to move. */
    other->model = NULL;
    BrVector3Set(&offset, 5.f, 5.f, 5.f);
    RecenterActorModels(other, &offset);
    ExpectNear("no-model offset x", offset.v[0], 0.0, 1e-7);
    ExpectNear("no-model offset z", offset.v[2], 0.0, 1e-7);

    gLast_actor = saved_last;
    gLast_actor_position_cache_actor = saved_cache_actor;
    gLast_actor_position_cache = saved_cache;
}

/* Invariant: DuplicatePowerupActorModel gives a powerup actor a private numbered name "@xxxNNNN.ACT" (NNNN = the
 * incremented *pHighest) and a private copy "@xxxNNNN.DAT" of its model, registers it in gAdditional_models, and
 * copies the source model's flag word (regression: the port forced BR_MODF_UPDATEABLE instead of copying the
 * flags). Actors whose name already starts with '@' are left alone. */
static void test_duplicate_powerup_actor_model(void) {
    br_actor* actor;
    br_model* model;
    int highest = 41;
    int saved_count;
    br_model* original;

    saved_count = gNumber_of_additional_models;
    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    actor->identifier = BrResStrDup(actor, "POWER1.ACT");
    model = BrModelAllocate("powerup.dat", 3, 1);
    model->flags |= BR_MODF_PREPREPARED | BR_MODF_KEEP_ORIGINAL;
    BrVector3Set(&model->vertices[2].p, 1.f, 2.f, 3.f);
    model->faces[0].vertices[1] = 2;
    actor->model = model;
    original = model;

    ExpectInt("returns 0", (int)DuplicatePowerupActorModel(actor, &highest), 0);
    ExpectInt("highest incremented", highest, 42);
    ExpectTrue("actor renamed", strcmp(actor->identifier, "@OWE0042.ACT") == 0);
    ExpectTrue("model replaced", actor->model != original);
    ExpectTrue("model renamed", actor->model != NULL && strcmp(actor->model->identifier, "@OWE0042.DAT") == 0);
    ExpectNear("vertices copied", actor->model->vertices[2].p.v[2], 3.0, 1e-7);
    ExpectInt("faces copied", actor->model->faces[0].vertices[1], 2);
    ExpectInt("flag word copied", actor->model->flags, original->flags);
    ExpectInt("registered", gNumber_of_additional_models, saved_count + 1);
    ExpectPtr("registered pointer", gAdditional_models[saved_count], actor->model);

    /* Already-numbered actors are skipped. */
    ExpectInt("returns 0 again", (int)DuplicatePowerupActorModel(actor, &highest), 0);
    ExpectInt("highest unchanged for '@' actor", highest, 42);
    ExpectInt("registry unchanged", gNumber_of_additional_models, saved_count + 1);
    gNumber_of_additional_models = saved_count;
}

/* Invariant: RemoveAdditionalActorModel frees the actor's model if it is registered in gAdditional_models and closes
 * the gap in the registry (order preserved); an actor with an unregistered model changes nothing. */
static void test_remove_additional_actor_model(void) {
    br_model* models[3];
    br_actor* actor;
    br_actor* stranger;
    int saved_count;
    int i;

    saved_count = gNumber_of_additional_models;
    gNumber_of_additional_models = 3;
    for (i = 0; i < 3; i++) {
        models[i] = AllocPreparedModel("additional", 1, 1);
        BrModelAdd(models[i]);
        gAdditional_models[i] = models[i];
    }
    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    actor->model = models[1];
    stranger = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    stranger->model = AllocPreparedModel("stranger", 1, 1);

    ExpectInt("returns 0", (int)RemoveAdditionalActorModel(stranger, NULL), 0);
    ExpectInt("unregistered model keeps count", gNumber_of_additional_models, 3);

    ExpectInt("returns 0 for registered", (int)RemoveAdditionalActorModel(actor, NULL), 0);
    ExpectInt("count decremented", gNumber_of_additional_models, 2);
    ExpectPtr("first kept", gAdditional_models[0], models[0]);
    ExpectPtr("gap closed", gAdditional_models[1], models[2]);
    gNumber_of_additional_models = saved_count;
}

/* Invariant: FUN_00447ef0 (0x00447ef0) classifies a face as road-like when 0.7 * cross.y > |(cross.x, cross.z)|,
 * with cross = (v0 - v1) x (v1 - v2). An upward flat face passes, a vertical wall fails, the winding matters, and the
 * slope threshold sits at tan = 0.7 on either side of which the answer flips. */
static void test_face_is_road_like(void) {
    br_model* model;
    float q;

    model = AllocPreparedModel("road", 3, 2);
    /* Face 0: v0 = origin, v1 = (0,0,1), v2 = (1,-q,1): cross = (q, 1, 0). */
    BrVector3Set(&model->vertices[0].p, 0.f, 0.f, 0.f);
    BrVector3Set(&model->vertices[1].p, 0.f, 0.f, 1.f);
    BrVector3Set(&model->vertices[2].p, 1.f, 0.f, 1.f);
    model->faces[0].vertices[0] = 0;
    model->faces[0].vertices[1] = 1;
    model->faces[0].vertices[2] = 2;
    ExpectInt("flat upward face", FUN_00447ef0(model, 0), 1);

    model->faces[1].vertices[0] = 0;
    model->faces[1].vertices[1] = 2;
    model->faces[1].vertices[2] = 1;
    ExpectInt("reversed winding faces down", FUN_00447ef0(model, 1), 0);

    q = 0.69f;
    BrVector3Set(&model->vertices[2].p, 1.f, -q, 1.f);
    ExpectInt("slope inside threshold", FUN_00447ef0(model, 0), 1);
    q = 0.71f;
    BrVector3Set(&model->vertices[2].p, 1.f, -q, 1.f);
    ExpectInt("slope outside threshold", FUN_00447ef0(model, 0), 0);

    /* Wall: v0 = origin, v1 = (1,0,0), v2 = (0,1,0): cross = (0, 0, 1). */
    BrVector3Set(&model->vertices[1].p, 1.f, 0.f, 0.f);
    BrVector3Set(&model->vertices[2].p, 0.f, 1.f, 0.f);
    ExpectInt("vertical face", FUN_00447ef0(model, 0), 0);
}

/* Invariant: DoWobbleCamera (0x00445730) adds sin(angle) * magnitude to the first two camera matrix rows, with
 * angle = (int)fmod(time / period * 360, 360) degrees and the nine per-element periods/magnitudes of the original;
 * the third row's magnitudes start at zero so it is unchanged. */
static void test_do_wobble_camera(void) {
    static const float periods[6] = { 3000.f, 3000.f, 4000.f, 2200.f, 3300.f, 3100.f };
    static const float mags[6] = { 0.02f, 0.02f, 0.02f, 0.15f, 0.05f, 0.02f };
    br_actor* camera;
    int i;
    int j;
    float f_time = 750.f;

    camera = BrActorAllocate(BR_ACTOR_NONE, NULL);
    memset(&camera->t.t.mat, 0, sizeof(camera->t.t.mat));
    camera->t.t.mat.m[2][1] = 5.f;
    SetTotalTime(750);
    DoWobbleCamera(camera);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            int k = i * 3 + j;
            int angle = (int)fmod(f_time / periods[k] * 360.f, 360.f);
            ExpectNear("wobble element", camera->t.t.mat.m[i][j], FastScalarSin(angle) * mags[k], 1e-6);
        }
    }
    ExpectNear("sin(90 deg) quarter period", camera->t.t.mat.m[0][0], 0.02, 1e-6);
    ExpectNear("row 2 unchanged", camera->t.t.mat.m[2][1], 5.0, 0.0);
    ExpectNear("row 2 zero element", camera->t.t.mat.m[2][0], 0.0, 0.0);

    DoWobbleCamera(camera);
    ExpectNear("wobble accumulates", camera->t.t.mat.m[0][0], 0.04, 1e-6);
}

/* Invariant: MungeSkyVs (0x00445500) sets the sky dome's V coordinates from the colour map height H: the 12 cap
 * vertices at the top get 1 - t, the 8 at the bottom t, and each of the 17 four-vertex rings gets
 * t + (17 - i) * h / 18 / H, where t = 0 and h = H, or with map interpolation t = 1/H and h = H - 2. */
static void test_munge_sky_vs(void) {
    br_model* model;
    br_material material;
    br_pixelmap map;
    int i;
    int j;

    model = AllocPreparedModel("sky", 88, 1);
    memset(&map, 0, sizeof(map));
    map.height = 36;
    memset(&material, 0, sizeof(material));
    material.colour_map = &map;

    MungeSkyVs(model, &material);
    for (i = 0; i < 12; i++) {
        ExpectNear("top cap", model->vertices[i].map.v[1], 1.0, 1e-6);
    }
    for (i = 80; i < 88; i++) {
        ExpectNear("bottom cap", model->vertices[i].map.v[1], 0.0, 1e-6);
    }
    for (i = 0; i < 17; i++) {
        for (j = 0; j < 4; j++) {
            ExpectNear("ring", model->vertices[12 + i * 4 + j].map.v[1], (17.0 - i) / 18.0, 1e-5);
        }
    }

    material.flags |= BR_MATF_MAP_INTERPOLATION;
    MungeSkyVs(model, &material);
    ExpectNear("interpolated top cap", model->vertices[0].map.v[1], 1.0 - 1.0 / 36.0, 1e-6);
    ExpectNear("interpolated bottom cap", model->vertices[80].map.v[1], 1.0 / 36.0, 1e-6);
    ExpectNear("interpolated first ring", model->vertices[12].map.v[1], 1.0 / 36.0 + 17.0 * 34.0 / 18.0 / 36.0, 1e-5);
    ExpectNear("interpolated last ring", model->vertices[12 + 16 * 4 + 3].map.v[1], 1.0 / 36.0 + 1.0 * 34.0 / 18.0 / 36.0, 1e-5);

    model->vertices[0].map.v[1] = 7.f;
    material.colour_map = NULL;
    MungeSkyVs(model, &material);
    ExpectNear("no colour map: untouched", model->vertices[0].map.v[1], 7.0, 0.0);
}

/* Invariant: ResetExplosions (0x004eaac0) clears start/finished of all 50 explosion slots and the active flag of
 * all 20 smash explosions, and nothing else. */
static void test_reset_explosions(void) {
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gExplosions); i++) {
        gExplosions[i].start = 123;
        gExplosions[i].finished = 1;
        gExplosions[i].period = 77;
    }
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gSmash_explosions); i++) {
        gSmash_explosions[i].active = 1;
        gSmash_explosions[i].type = 1;
    }
    ResetExplosions();
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gExplosions); i++) {
        ExpectInt("explosion start", (int)gExplosions[i].start, 0);
        ExpectInt("explosion finished", gExplosions[i].finished, 0);
        ExpectInt("explosion period kept", (int)gExplosions[i].period, 77);
    }
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gSmash_explosions); i++) {
        ExpectInt("smash explosion inactive", gSmash_explosions[i].active, 0);
        ExpectInt("smash explosion type kept", gSmash_explosions[i].type, 1);
    }
}

extern int gNext_explosion_slot;

/* Invariant: Explode (0x004ead00) reuses FINISHED slots once all 50 have been used (only ResetExplosions zeroes
 * start), scanning from gNext_explosion_slot + 1; with every slot still playing the sprite is dropped. Each sprite
 * is offset by [min, max] factor * bounds.max (bounds.min is ignored) with a random sign. The old port took an
 * unfinished slot instead, so after 50 sprites per race no explosion (barrels, pickups, wrecks) appeared again. */
static void test_explode_reuses_finished_slots(void) {
    tExplosion_animation_frame frame;
    tExplosion_animation_group group;
    tExplosion_animation animation;
    br_bounds3 bounds;
    br_actor actor;
    int i;

    memset(&group, 0, sizeof(group));
    memset(&actor, 0, sizeof(actor));
    frame.opacity = 100.f;
    frame.map = (br_pixelmap*)&frame;
    group.min_count = group.max_count = 1;
    group.count_frames = 1;
    group.min_frametime_ms = group.max_frametime_ms = 40;
    group.min_scaling_factor = group.max_scaling_factor = 1.f;
    BrVector3Set(&group.min_xyz_factor, .5f, .5f, .5f);
    BrVector3Set(&group.max_xyz_factor, .5f, .5f, .5f);
    group.frames = &frame;
    animation.count_groups = 1;
    animation.groups = &group;
    BrVector3Set(&bounds.min, -100.f, -100.f, -100.f);
    BrVector3Set(&bounds.max, 2.f, 4.f, 6.f);
    SetTotalTime(1000);

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gExplosions); i++) {
        gExplosions[i].start = 1;
        gExplosions[i].finished = 0;
    }
    gExplosions[3].finished = 1;
    gExplosions[9].finished = 1;
    gNext_explosion_slot = 3;
    Explode(&animation, &actor, &bounds, NULL);
    ExpectInt("next finished slot after the cursor", gNext_explosion_slot, 9);
    ExpectInt("slot 9 restarted", (int)gExplosions[9].start, 1000);
    ExpectInt("slot 9 playing", gExplosions[9].finished, 0);
    ExpectInt("slot 3 untouched", (int)gExplosions[3].start, 1);
    ExpectInt("frame copied", gExplosions[9].frames[0].map == frame.map, 1);
    ExpectInt("actor stored", gExplosions[9].collision_actor == &actor, 1);
    ExpectNear("x offset from bounds.max", fabs(gExplosions[9].field_0x1c.v[0]), 1.0, 1e-6);
    ExpectNear("y offset from bounds.max", fabs(gExplosions[9].field_0x1c.v[1]), 2.0, 1e-6);
    ExpectNear("z offset from bounds.max", fabs(gExplosions[9].field_0x1c.v[2]), 3.0, 1e-6);

    /* Wraps past slot 49 back to slot 3. */
    Explode(&animation, &actor, &bounds, NULL);
    ExpectInt("wrapped to slot 3", gNext_explosion_slot, 3);
    ExpectInt("slot 3 restarted", (int)gExplosions[3].start, 1000);

    /* Every slot playing: nothing is overwritten and the cursor stays. */
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gExplosions); i++) {
        gExplosions[i].start = 1;
        gExplosions[i].finished = 0;
    }
    Explode(&animation, &actor, &bounds, NULL);
    ExpectInt("no slot: cursor kept", gNext_explosion_slot, 3);
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gExplosions); i++) {
        ExpectInt("no slot: start kept", (int)gExplosions[i].start, 1);
    }
    ResetExplosions();
}

/* Invariant: in action replay PointOutOfSightNotAR never hides a point, as MungeExplosions (0x004eab63) skips the
 * sight test while replaying. The old port hid every explosion during a replay. */
static void test_point_out_of_sight_not_ar_replay(void) {
    br_vector3 point;
    int saved = gAction_replay_mode;

    BrVector3Set(&point, 1e6f, 1e6f, 1e6f);
    gAction_replay_mode = 1;
    ExpectInt("replay: in sight", PointOutOfSightNotAR(&point CARPOCALYPSE2_THISCALL_EDX, 0.f), 0);
    gAction_replay_mode = saved;
}

/* Invariant: StretchMark (0x004ea2c0) lays a skid quad along from->to: X axis = the segment, Y axis = the surface
 * normal, Z axis = segment x normal scaled to the texture step, position = the midpoint, and the U coordinates run
 * from start/step to (start + length)/step. A segment shorter than 0.001 collapses the quad to a 0.001 speck. */
static void test_stretch_mark(void) {
    tSkid mark;
    br_actor* actor;
    br_model* model;
    br_vector3 from;
    br_vector3 to;
    br_matrix34* mat;

    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    model = AllocPreparedModel("skid", 4, 2);
    actor->model = model;
    mat = &actor->t.t.mat;
    memset(&mark, 0, sizeof(mark));
    mark.actor = actor;
    BrVector3Set(&mark.normal, 0.f, 1.f, 0.f);
    BrVector3Set(&from, 0.f, 0.f, 0.f);
    BrVector3Set(&to, 2.f, 0.f, 0.f);

    StretchMark(&mark, &from, &to, 1.f, 0.5f);
    ExpectNear("x axis x", mat->m[0][0], 2.0, 1e-6);
    ExpectNear("x axis y", mat->m[0][1], 0.0, 1e-6);
    ExpectNear("y axis = normal", mat->m[1][1], 1.0, 1e-6);
    ExpectNear("z axis z = step", mat->m[2][2], 0.5, 1e-6);
    ExpectNear("z axis x", mat->m[2][0], 0.0, 1e-6);
    ExpectNear("midpoint x", mat->m[3][0], 1.0, 1e-6);
    ExpectNear("mark pos x", mark.pos.v[0], 1.0, 1e-6);
    ExpectNear("u at start", model->vertices[0].map.v[0], 2.0, 1e-6);
    ExpectNear("u at start (v1)", model->vertices[1].map.v[0], 2.0, 1e-6);
    ExpectNear("u at end", model->vertices[2].map.v[0], 6.0, 1e-6);
    ExpectNear("u at end (v3)", model->vertices[3].map.v[0], 6.0, 1e-6);

    /* Diagonal segment: x axis keeps the full segment length. */
    BrVector3Set(&to, 3.f, 0.f, 4.f);
    StretchMark(&mark, &from, &to, 0.f, 1.f);
    ExpectNear("diag x axis x", mat->m[0][0], 3.0, 1e-6);
    ExpectNear("diag x axis z", mat->m[0][2], 4.0, 1e-6);
    ExpectNear("diag z axis length", sqrt(mat->m[2][0] * mat->m[2][0] + mat->m[2][2] * mat->m[2][2]), 1.0, 1e-5);
    ExpectNear("diag u end", model->vertices[2].map.v[0], 5.0, 1e-5);

    /* Degenerate segment. */
    BrVector3Set(&to, 0.0005f, 0.f, 0.f);
    StretchMark(&mark, &from, &to, 0.f, 1.f);
    ExpectNear("speck x scale", mat->m[0][0], 0.001, 1e-7);
    ExpectNear("speck y scale", mat->m[1][1], 1.0, 1e-7);
    ExpectNear("speck z scale", mat->m[2][2], 0.001, 1e-7);
}

/* Invariant: SmoothificatePowerupMaterial (0x004f6a20) makes the material fully lit and smooth (ka = kd = 1,
 * SMOOTH | LIGHT set, PRELIT cleared) and tags it with user = 0x5ba0; SmoothificateWorldMaterial (0x004f6a90) does
 * nothing unless the screen is 16-bit, treats a 0x5ba0-tagged material as a powerup and otherwise applies the
 * level's ambient/diffuse_else lighting with no specular and clears the tag. */
static void test_smoothificate_materials(void) {
    br_material mat;
    int saved_bits = gNbPixelBits;
    tLighting_data saved_lighting = gLighting_data;

    memset(&mat, 0, sizeof(mat));
    mat.ka = 0.2f;
    mat.kd = 0.3f;
    mat.ks = 0.4f;
    mat.flags = BR_MATF_PRELIT;
    SmoothificatePowerupMaterial(&mat);
    ExpectNear("powerup ka", mat.ka, 1.0, 0.0);
    ExpectNear("powerup kd", mat.kd, 1.0, 0.0);
    ExpectNear("powerup ks untouched", mat.ks, 0.4, 1e-7);
    ExpectInt("powerup flags", (int)mat.flags, BR_MATF_SMOOTH | BR_MATF_LIGHT);
    ExpectInt("powerup tag", (int)(uintptr_t)mat.user, 0x5ba0);

    gLighting_data.ambient_else = 0.25f;
    gLighting_data.diffuse_else = 0.75f;

    gNbPixelBits = 8;
    memset(&mat, 0, sizeof(mat));
    mat.ka = 0.9f;
    SmoothificateWorldMaterial(&mat);
    ExpectNear("8-bit: untouched", mat.ka, 0.9, 1e-7);

    gNbPixelBits = 16;
    mat.flags = BR_MATF_PRELIT;
    mat.ks = 0.5f;
    mat.user = (void*)(uintptr_t)0x1234;
    SmoothificateWorldMaterial(&mat);
    ExpectNear("world ka", mat.ka, 0.25, 1e-7);
    ExpectNear("world kd", mat.kd, 0.75, 1e-7);
    ExpectNear("world ks cleared", mat.ks, 0.0, 0.0);
    ExpectInt("world flags", (int)mat.flags, BR_MATF_SMOOTH | BR_MATF_LIGHT);
    ExpectPtr("world tag cleared", mat.user, NULL);

    mat.user = (void*)(uintptr_t)0x5ba0;
    mat.ka = 0.1f;
    SmoothificateWorldMaterial(&mat);
    ExpectNear("tagged material treated as powerup", mat.ka, 1.0, 0.0);
    ExpectNear("tagged material kd", mat.kd, 1.0, 0.0);
    ExpectInt("tag kept", (int)(uintptr_t)mat.user, 0x5ba0);

    gNbPixelBits = saved_bits;
    gLighting_data = saved_lighting;
}

/* Invariant: QueueWastedMessage (0x00492620) appends the message index to a 5-entry queue, restarting the display
 * clock when the queue was empty; when the queue is full it first drops the oldest entry (and restarts the clock). */
static void test_queue_wasted_message(void) {
    int i;

    SetTotalTime(4000);
    gQueued_wasted_messages_count = 0;
    gLast_wasted_message_start = 1;
    QueueWastedMessage(11);
    ExpectInt("count 1", gQueued_wasted_messages_count, 1);
    ExpectInt("first entry", gQueued_wasted_messages[0], 11);
    ExpectInt("clock restarted for empty queue", (int)gLast_wasted_message_start, 4000);

    SetTotalTime(4500);
    QueueWastedMessage(12);
    ExpectInt("count 2", gQueued_wasted_messages_count, 2);
    ExpectInt("second entry", gQueued_wasted_messages[1], 12);
    ExpectInt("clock kept while queue not empty", (int)gLast_wasted_message_start, 4000);

    for (i = 13; i <= 15; i++) {
        QueueWastedMessage(i);
    }
    ExpectInt("full queue", gQueued_wasted_messages_count, 5);

    SetTotalTime(5000);
    QueueWastedMessage(16);
    ExpectInt("still 5 entries", gQueued_wasted_messages_count, 5);
    ExpectInt("oldest dropped", gQueued_wasted_messages[0], 12);
    ExpectInt("shifted", gQueued_wasted_messages[3], 15);
    ExpectInt("newest last", gQueued_wasted_messages[4], 16);
    ExpectInt("clock restarted on overflow", (int)gLast_wasted_message_start, 5000);
}

/* Invariant: in replay mode UpdateFramePeriod (0x00492680) takes the frame period from the replay clock
 * (|replay time - previous tick|), moves gLast_tick_count to the replay time and feeds the camera the same period.
 * Both periods are clamped to at most 1000 ms. Intentional departure from the original (documented in
 * mainloop.c): the lower clamp is 1 ms where the original used 10 ms. */
static void test_update_frame_period_replay(void) {
    tU32 camera_period = 0;
    int saved_replay = gAction_replay_mode;
    tU32 saved_frame = gFrame_period;
    tU32 saved_tick = gLast_tick_count;
    tU32 saved_replay_time = gLast_replay_frame_time;
    tU32 saved_old_camera = gOld_camera_time;

    gAction_replay_mode = 1;
    gOld_camera_time = 0;

    gLast_tick_count = 4900;
    gLast_replay_frame_time = 5000;
    UpdateFramePeriod(&camera_period);
    ExpectInt("frame period", (int)gFrame_period, 100);
    ExpectInt("camera period follows frame period", (int)camera_period, 100);
    ExpectInt("tick count follows replay clock", (int)gLast_tick_count, 5000);

    gLast_tick_count = 5000;
    gLast_replay_frame_time = 4950;
    gOld_camera_time = 0;
    UpdateFramePeriod(&camera_period);
    ExpectInt("rewinding replay: absolute difference", (int)gFrame_period, 50);

    gLast_tick_count = 5000;
    gLast_replay_frame_time = 6500;
    gOld_camera_time = 0;
    UpdateFramePeriod(&camera_period);
    ExpectInt("frame period clamped to 1000", (int)gFrame_period, 1000);
    ExpectInt("camera period clamped to 1000", (int)camera_period, 1000);

    gLast_tick_count = 7000;
    gLast_replay_frame_time = 7000;
    gOld_camera_time = 0;
    UpdateFramePeriod(&camera_period);
    ExpectInt("zero-length frame floors at 1 ms", (int)gFrame_period, 1);
    ExpectInt("camera floors at 1 ms", (int)camera_period, 1);

    gAction_replay_mode = saved_replay;
    gFrame_period = saved_frame;
    gLast_tick_count = saved_tick;
    gLast_replay_frame_time = saved_replay_time;
    gOld_camera_time = saved_old_camera;
}

extern const br_scalar gFloat_0058a46c;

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
        ExpectInt("oil actor render_style reset", actors[i].render_style, BR_RSTYLE_NONE);
        ExpectInt("oil car reset", gOily_spills[i].car == NULL, 1);
        ExpectInt("oil car_actor reset", gOily_spills[i].car_actor == NULL, 1);
        ExpectInt("oil stop_time reset", (int)gOily_spills[i].stop_time, 0);
    }

    /* PointInSpill: scales pPoint by gFloat_0058a46c and compares against actor->t.t.mat.m[3]. */
    actors[0].t.t.mat.m[3][0] = 2.0f;
    actors[0].t.t.mat.m[3][1] = 1.0f;
    actors[0].t.t.mat.m[3][2] = 3.0f;
    gOily_spills[0].current_size = 1.0f; /* range_squared = 1.0 * 0.8 = 0.8 */

    BrVector3Set(&pt, 2.0f / gFloat_0058a46c, 1.0f / gFloat_0058a46c, 3.0f / gFloat_0058a46c);
    ExpectInt("point at oil center", PointInSpill(&pt, 0), 1);

    BrVector3Set(&pt, (2.0f + 0.5f) / gFloat_0058a46c, (1.0f + 0.05f) / gFloat_0058a46c, (3.0f - 0.5f) / gFloat_0058a46c);
    ExpectInt("point inside oil radius & height", PointInSpill(&pt, 0), 1);

    BrVector3Set(&pt, (2.0f + 0.95f) / gFloat_0058a46c, 1.0f / gFloat_0058a46c, 3.0f / gFloat_0058a46c);
    ExpectInt("point outside oil X", PointInSpill(&pt, 0), 0);

    BrVector3Set(&pt, 2.0f / gFloat_0058a46c, 1.0f / gFloat_0058a46c, (3.0f - 0.95f) / gFloat_0058a46c);
    ExpectInt("point outside oil Z", PointInSpill(&pt, 0), 0);

    BrVector3Set(&pt, 2.0f / gFloat_0058a46c, (1.0f + 0.15f) / gFloat_0058a46c, 3.0f / gFloat_0058a46c);
    ExpectInt("point outside oil Y (>= 0.1)", PointInSpill(&pt, 0), 0);
}

/* Invariant: DistanceFromPlane computes |dot(pPos, n) + d| / |n|^2, and
 * CalcMapCheckpoint applies gCurrent_race.map_transformation to checkpoint pos. */
static void test_graphics_plane_and_map_checkpoint(void) {
    br_vector3 pos;
    tRace_info saved_race;

    BrVector3Set(&pos, 3.f, 4.f, 5.f);
    ExpectNear("DistanceFromPlane axis plane", DistanceFromPlane(&pos, 0.f, 0.f, 1.f, 0.f, -10.f), 6.f, 1e-4);
    /* (1*3 + 2*4 + 2*5 - 3) / (1+4+4) = 18 / 9 = 2 */
    ExpectNear("DistanceFromPlane general plane", DistanceFromPlane(&pos, 0.f, 1.f, 2.f, 2.f, -3.f), 2.f, 1e-4);
    /* Negative side is returned as non-negative magnitude. */
    ExpectNear("DistanceFromPlane negative side abs", DistanceFromPlane(&pos, 0.f, 1.f, 2.f, 2.f, -39.f), 2.f, 1e-4);

    saved_race = gCurrent_race;
    memset(&gCurrent_race, 0, sizeof(gCurrent_race));
    BrMatrix34Identity(&gCurrent_race.map_transformation);
    gCurrent_race.map_transformation.m[0][0] = 2.f;
    gCurrent_race.map_transformation.m[1][1] = 0.5f;
    gCurrent_race.map_transformation.m[3][0] = 100.f;
    gCurrent_race.map_transformation.m[3][1] = 50.f;
    BrVector3Set(&gCurrent_race.checkpoints[2].pos, 10.f, 20.f, 5.f);
    CalcMapCheckpoint(NULL, 2, 0, 0);
    ExpectNear("CalcMapCheckpoint x", gCurrent_race.checkpoints[2].map_position.v[0], 120.f, 1e-4);
    ExpectNear("CalcMapCheckpoint y", gCurrent_race.checkpoints[2].map_position.v[1], 60.f, 1e-4);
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
    ExpectNear("lollipop Y col x", subject.t.t.mat.m[0][1], 0.f, 1e-4);
    ExpectNear("lollipop Y col y", subject.t.t.mat.m[1][1], 1.f, 1e-4);
    ExpectNear("lollipop Y col z", subject.t.t.mat.m[2][1], 0.f, 1e-4);
    ExpectNear("lollipop Z col length",
        subject.t.t.mat.m[0][2] * subject.t.t.mat.m[0][2]
        + subject.t.t.mat.m[1][2] * subject.t.t.mat.m[1][2]
        + subject.t.t.mat.m[2][2] * subject.t.t.mat.m[2][2], 1.f, 1e-4);

    BrMatrix34Identity(&subject.t.t.mat);
    BrVector3Set((br_vector3*)ref_to_world.m[3], 0.f, 5.f, 5.f);
    LollipopizeActor(&subject, &ref_to_world, eLollipop_x_match);
    ExpectNear("lollipop X col x", subject.t.t.mat.m[0][0], 1.f, 1e-4);
    ExpectNear("lollipop X col y", subject.t.t.mat.m[1][0], 0.f, 1e-4);
    ExpectNear("lollipop X col z", subject.t.t.mat.m[2][0], 0.f, 1e-4);

    BrMatrix34Identity(&subject.t.t.mat);
    BrVector3Set((br_vector3*)ref_to_world.m[3], 3.f, 4.f, 0.f);
    LollipopizeActor(&subject, &ref_to_world, eLollipop_z_match);
    ExpectNear("lollipop Z col x", subject.t.t.mat.m[0][2], 0.f, 1e-4);
    ExpectNear("lollipop Z col y", subject.t.t.mat.m[1][2], 0.f, 1e-4);
    ExpectNear("lollipop Z col z", subject.t.t.mat.m[2][2], 1.f, 1e-4);

    gNon_track_actor = saved_non_track;
}

#if defined(_M_IX86) && defined(C2_HAVE_ASM_WAVE4_F_ELEM)
/* Differential bench for WS-P3-F Batch 1 game/S3 leaves (asm_wave4_f_elem.c).
 * NOT RUN in non-x86 / no-EXE builds; regenerate with sh tests/regen_asm_wave4_f.sh. */
void CALL_ASM_ResetOilSpills(void);
int CALL_ASM_PointInSpill(br_vector3* pPoint, int pIndex);
br_scalar CALL_ASM_DistanceFromPlane(br_vector3* pPos, br_scalar arg2, br_scalar pA, br_scalar pB, br_scalar pC, br_scalar pD);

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
        ExpectInt("asm ResetOilSpills render_style", oil_actors[i].render_style, BR_RSTYLE_NONE);
        ExpectInt("asm ResetOilSpills stop_time", (int)gOily_spills[i].stop_time, 0);
    }

    oil_actors[0].t.t.mat.m[3][0] = 1.f;
    oil_actors[0].t.t.mat.m[3][1] = 2.f;
    oil_actors[0].t.t.mat.m[3][2] = 3.f;
    gOily_spills[0].current_size = 2.f;
    BrVector3Set(&pos, 1.f / gFloat_0058a46c, 2.f / gFloat_0058a46c, 3.f / gFloat_0058a46c);
    ExpectInt("asm PointInSpill match", CALL_ASM_PointInSpill(&pos, 0), PointInSpill(&pos, 0));
    ExpectNear("asm DistanceFromPlane match",
        CALL_ASM_DistanceFromPlane(&pos, 0.f, 1.f, 2.f, 2.f, -5.f),
        DistanceFromPlane(&pos, 0.f, 1.f, 2.f, 2.f, -5.f), 1e-4);
}

#endif

/* Regression: tOil_spill_info.field_0x50 was undefined4 and QueueOilSpill2 took it as int, so the wheel material was
 * truncated on x64 before GetOilFrictionFactors copied it into tCar_spec.field_0x16fc[]. Uses >4 GiB fake material
 * pointers (never dereferenced) and a real tCar_spec whose wheels sit inside the spill. */
static void test_oil_spill_material_pointer(void) {
    static br_actor spill_actors[32];
    static br_actor car_master;
    static br_model car_model;
    br_material* spill_material = (br_material*)C2TestHighPointer(7);
    br_material* wheel_material = (br_material*)C2TestHighPointer(9);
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
        spill_material, (br_material*)C2TestHighPointer(11));
    if (slot >= 0) {
        ExpectPtr("duplicate spill does not overwrite the wheel material", gOily_spills[slot].field_0x50, wheel_material);
    }
    free(car);
}

extern int gCurrent_dropped_actor_index;

/* ---- world.c / world2.c / loading.c: enum callbacks and net-message layouts ---- */

/* The world/loading enum callbacks are br_actor_enum_cbfn (intptr_t return, void* user data), so
 * DRActorEnumRecurse never reads garbage upper bits of the return register and the user data can
 * carry a full 64-bit pointer. Assigning them to the typedef also fails to compile cleanly if a
 * callback drifts back to an int return or a typed second parameter. */
static void test_world_enum_callbacks(void) {
    br_actor_enum_cbfn* attach_groove_cb = AttachGroovidelic;
    br_actor_enum_cbfn* attach_crush_cb = ActorModelAttachCrushData;
    br_actor_enum_cbfn* linky_cb = LinkyCallback;
    br_actor_enum_cbfn* move_cb = MoveModelVertices;
    br_actor* actor;
    br_model* model;
    br_model* drone_models[2];
    br_vector3 offset = { { 1.f, -2.f, 0.5f } };
    tUser_crush_data user;
    tLinkyCallback_context ctx;
    tBrender_storage saved_storage;
    br_vector3 before;

    ExpectTrue("AttachGroovidelic is an enum callback", attach_groove_cb != NULL);

    /* MoveModelVertices: the offset reaches the callback through the void* user data. */
    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    model = BrModelAllocate("move", 2, 1);
    model->vertices[0].p.v[0] = 10.f;
    model->vertices[0].p.v[1] = 10.f;
    model->vertices[0].p.v[2] = 10.f;
    model->vertices[1].p.v[0] = 0.f;
    model->vertices[1].p.v[1] = 0.f;
    model->vertices[1].p.v[2] = 0.f;
    actor->model = model;
    ExpectTrue("MoveModelVertices returns 0 (continue)", move_cb(actor, &offset) == 0);
    ExpectNear("vertex 0 x moved", model->vertices[0].p.v[0], 11.0, 1e-6);
    ExpectNear("vertex 0 y moved", model->vertices[0].p.v[1], 8.0, 1e-6);
    ExpectNear("vertex 1 z moved", model->vertices[1].p.v[2], 0.5, 1e-6);
    actor->model = NULL;
    before = offset;
    ExpectTrue("MoveModelVertices without a model continues", move_cb(actor, &offset) == 0);
    ExpectNear("offset untouched", offset.v[0], before.v[0], 0.0);

    /* ActorModelAttachCrushData: only model actors without crush data/groove get a default entry. */
    memset(&user, 0, sizeof(user));
    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    actor->identifier = BrResStrDup(actor, "BODY");
    actor->user = &user;
    ExpectTrue("ActorModelAttachCrushData continues", attach_crush_cb(actor, NULL) == 0);
    ExpectTrue("crush data attached", user.crush_data != NULL);
    if (user.crush_data != NULL) {
        ExpectInt("default crush id", user.crush_data->id, 0xe9);
        ExpectStr("crush actor name", user.crush_data->actor_name, "BODY");
        ExpectNear("default softness", user.crush_data->softness_factor, 1.0, 1e-6);
    }
    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    ExpectTrue("non-model actors are skipped", attach_crush_cb(actor, NULL) == 0);

    /* LinkyCallback: the drone model range travels in the void* context; matching models are swapped in. */
    saved_storage = gDroneStorage;
    drone_models[0] = BrModelAllocate("other", 1, 1);
    drone_models[0]->identifier = BrResStrDup(drone_models[0], "OTHER");
    drone_models[1] = BrModelAllocate("hull", 1, 1);
    drone_models[1]->identifier = BrResStrDup(drone_models[1], "HULL");
    gDroneStorage.models = drone_models;
    ctx.drone = NULL;
    ctx.model_start = 0;
    ctx.model_end = 2;
    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    actor->model = BrModelAllocate("hull", 1, 1);
    actor->model->identifier = BrResStrDup(actor->model, "hull");
    ExpectTrue("LinkyCallback continues", linky_cb(actor, &ctx) == 0);
    ExpectTrue("LinkyCallback relinks to the drone's model", actor->model == drone_models[1]);
    gDroneStorage = saved_storage;
}

/* The spawned-actor renumbering passes the actor number through the callback's void* argument,
 * so it must survive a pointer-sized round trip and be read back as a plain int. */
static void test_rename_special_actor_number(void) {
    br_actor_enum_cbfn* rename_cb = RenameSpecialActor;
    br_actor* actor;
    int saved_index = gCurrent_dropped_actor_index;

    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    actor->identifier = BrResStrDup(actor, "AB.ACT");
    gCurrent_dropped_actor_index = -1;
    ExpectTrue("RenameSpecialActor continues", rename_cb(actor, (void*)(intptr_t)42) == 0);
    ExpectStr("number embedded in the identifier", actor->identifier, "AB000042.ACT");

    gCurrent_dropped_actor_index = saved_index;
}

/* FUN_00448480 (a tPMFMCB) must read the face material through br_face (stride 0x28 on x86,
 * wider on 64-bit), not through raw x86 offsets: an upward-facing textured face gets a cloned
 * "<name>.road" material without a colour map; others get none. */
static void test_road_material_callback(void) {
    br_pixelmap fake_texture;
    br_model* model;
    br_material* textured;
    br_material* road;

    memset(&fake_texture, 0, sizeof(fake_texture));
    textured = BrMaterialAllocate("roadsrf");
    textured->identifier = BrResStrDup(textured, "roadsrf");
    textured->colour_map = &fake_texture;
    model = BrModelAllocate("road", 3, 2);
    model->vertices[0].p.v[0] = 0.f;
    model->vertices[0].p.v[1] = 0.f;
    model->vertices[0].p.v[2] = 0.f;
    model->vertices[1].p.v[0] = 1.f;
    model->vertices[1].p.v[1] = 0.f;
    model->vertices[1].p.v[2] = 0.f;
    model->vertices[2].p.v[0] = 0.f;
    model->vertices[2].p.v[1] = 0.f;
    model->vertices[2].p.v[2] = 1.f;
    /* Face 0 winds so its edge cross product points straight up; face 1 is the reverse (points down). */
    model->faces[0].vertices[0] = 0;
    model->faces[0].vertices[1] = 2;
    model->faces[0].vertices[2] = 1;
    model->faces[0].material = textured;
    model->faces[1] = model->faces[0];
    model->faces[1].vertices[1] = 1;
    model->faces[1].vertices[2] = 2;

    ExpectTrue("downward face is not a road", FUN_00448480(model, 1) == NULL);
    road = FUN_00448480(model, 0);
    ExpectTrue("upward textured face gets a road material", road != NULL);
    if (road != NULL) {
        ExpectStr("road material name", road->identifier, "roadsrf.road");
        ExpectTrue("road material is untextured", road->colour_map == NULL);
        ExpectTrue("source material keeps its texture", textured->colour_map == &fake_texture);
        ExpectTrue("second request reuses the registered material", FUN_00448480(model, 0) == road);
    }
    textured->colour_map = NULL;
    ExpectTrue("an untextured face needs no road material", FUN_00448480(model, 0) == NULL);
}

/* Invariant: at the start of the game, InitDepthEffects takes the material of the sky from the data, builds the curtain that
 * the sky is drawn on, and sets the colours of smoke. Regression: the port used a version of its own, which left all smoke
 * black. */
static void test_init_depth_effects(void) {
    static const char* const tables[] = { "DEPTHCUE.TAB", "FOG.TAB", "ACIDFOG.TAB", "BLUEGIT.TAB" };
    br_pixelmap* table = BrPixelmapAllocate(BR_PMT_INDEX_8, 256, 16, NULL, 0);
    br_pixelmap screen;
    br_pixelmap* old_screen = gScreen;
    br_actor* old_universe = gUniverse_actor;
    br_material* found_later;
    char old_path[sizeof(gApplication_path)];
    char path[64];
    int with_material;
    int i;

    memset(&screen, 0, sizeof(screen));
    screen.type = BR_PMT_RGB_565;
    memcpy(old_path, gApplication_path, sizeof(old_path));
    strcpy(gApplication_path, "c2_world_fx_data");
    gDir_separator = "/";
    MAKE_FOLDER("c2_world_fx_data");
    MAKE_FOLDER("c2_world_fx_data/SHADETAB");
    memset(table->pixels, 1, 256 * 16);
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(tables); i++) {
        sprintf(path, "c2_world_fx_data/SHADETAB/%s", tables[i]);
        ExpectTrue(tables[i], BrPixelmapSave(path, table) != 0);
    }
    gScreen = &screen;

    for (with_material = 1; with_material >= 0; with_material--) {
        br_material* material = NULL;
        br_face* faces;

        if (with_material) {
            material = BrMaterialAllocate("HORIZON.MAT");
            material->flags = BR_MATF_ALWAYS_VISIBLE;
            BrMaterialAdd(material);
        }
        gUniverse_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
        memset(gShade_list, 0, sizeof(gShade_list));
        gWater_shade_table = NULL;

        InitDepthEffects();

        found_later = BrMaterialFind("HORIZON.MAT");
        ExpectPtr("the sky's material", gHorizon_material, found_later);
        if (with_material) {
            ExpectPtr("the one of the data", gHorizon_material, material);
            ExpectInt("with its flags, and smooth", gHorizon_material->flags, BR_MATF_ALWAYS_VISIBLE | BR_MATF_MAP_INTERPOLATION);
        } else {
            ExpectInt("our own is not lit", gHorizon_material->flags & (BR_MATF_LIGHT | BR_MATF_MAP_INTERPOLATION), BR_MATF_MAP_INTERPOLATION);
        }
        ExpectTrue("the table for water", gWater_shade_table != NULL);
        ExpectInt("dark smoke", gShade_list[1], 0x404040);
        ExpectInt("white smoke", gShade_list[3], 0xc8c8c8);
        ExpectInt("glow of a fire", gShade_list[7], 0xfedf43);

        ExpectPtr("the sky is in the world", gForward_sky_actor->parent, gUniverse_actor);
        ExpectInt("but only drawn when its time comes", gForward_sky_actor->render_style, BR_RSTYLE_NONE);
        ExpectPtr("its model", gForward_sky_actor->model, gForward_sky_model);
        ExpectInt("points", gForward_sky_model->nvertices, 88);
        ExpectInt("triangles", gForward_sky_model->nfaces, 126);
        faces = gForward_sky_model->faces;
        ExpectInt("last triangle", faces[125].vertices[0] * 10000 + faces[125].vertices[1] * 100 + faces[125].vertices[2], 828786);

        BrActorFree(gUniverse_actor);
        BrModelRemove(gForward_sky_model);
        BrMaterialRemove(gHorizon_material);
        BrMaterialFree(gHorizon_material);
        gHorizon_material = NULL;
        gForward_sky_actor = NULL;
        gForward_sky_model = NULL;
    }

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(tables); i++) {
        sprintf(path, "c2_world_fx_data/SHADETAB/%s", tables[i]);
        remove(path);
    }
    REMOVE_FOLDER("c2_world_fx_data/SHADETAB");
    REMOVE_FOLDER("c2_world_fx_data");
    BrPixelmapFree(table);
    memcpy(gApplication_path, old_path, sizeof(old_path));
    gUniverse_actor = old_universe;
    gScreen = old_screen;
}

extern tFunkotronic_spec* gFunkotronics_array;
extern int gFunkotronics_array_size;
extern tExtra_render gExtra_renders[6];
extern int gCount_extra_renders;
extern void C2_HOOK_FASTCALL FunkThoseTronics(void);

/* Puts material effects of a track that do nothing into the list. */
static void MakeIdleFunks(tFunkotronic_spec* pFunks, int pCount, br_material* pMaterial) {
    int i;

    memset(pFunks, 0, pCount * sizeof(*pFunks));
    for (i = 0; i < pCount; i++) {
        pFunks[i].material = pMaterial;
        pFunks[i].matrix_mod_type = eMatrix_mod_none;
        pFunks[i].lighting_animation_type = eMove_none;
        pFunks[i].texture_animation_type = eTexture_animation_none;
    }
    gFunkotronics_array = pFunks;
    gFunkotronics_array_size = pCount;
}

/* Invariant: a screen that shows a camera's picture takes the camera nearest to the player, and the effects after it in the
 * list go on (FunkThoseTronics, 0x00477230). In the port the loop over the cameras changed the counter of the loop over
 * the effects, so effects were left out, or done again and again. */
static void test_screens_show_the_nearest_camera(void) {
    static tFunkotronic_spec funks[4];
    static br_actor cameras[3];
    static br_material material;
    br_vector3 saved_pos = gProgram_state.current_car.pos;
    int i;

    MakeIdleFunks(funks, 4, &material);
    BrVector3Set(&cameras[0].t.t.translate.t, 10.f, 0.f, 0.f);
    BrVector3Set(&cameras[1].t.t.translate.t, 2.f, 0.f, 0.f);
    BrVector3Set(&cameras[2].t.t.translate.t, 0.f, -5.f, 0.f);
    BrVector3Set(&gProgram_state.current_car.pos, 0.f, 0.f, 0.f);
    for (i = 0; i < 2; i++) {
        funks[i].texture_animation_type = eTexture_animation_camera;
        funks[i].texture_animation_data.camera_info.count = 3 - i;
        funks[i].texture_animation_data.camera_info.actors[0] = &cameras[2 * i];
        funks[i].texture_animation_data.camera_info.actors[1] = &cameras[1 - i];
        funks[i].texture_animation_data.camera_info.actors[2] = &cameras[2];
    }
    gCount_extra_renders = 0;
    FunkThoseTronics();
    ExpectInt("both screens", gCount_extra_renders, 2);
    ExpectPtr("the nearest camera", gExtra_renders[0].actor, &cameras[1]);
    ExpectPtr("the nearest of two", gExtra_renders[1].actor, &cameras[2]);
    gCount_extra_renders = 0;
    gFunkotronics_array = NULL;
    gFunkotronics_array_size = 0;
    gProgram_state.current_car.pos = saved_pos;
}

/* Invariant: a texture that flashes between two places is at the positive one in the first half of its period, and at the
 * negative one in the second (FunkThoseTronics, 0x00477230). In the port it was the other way round. */
static void test_textures_flash_in_time(void) {
    static tFunkotronic_spec funk;
    static br_material material;
    tU32 tick_count = gLast_tick_count;
    tU32 lost_time = gLost_time;

    MakeIdleFunks(&funk, 1, &material);
    funk.matrix_mod_type = eMatrix_mod_slither;
    funk.matrix_mode = eMove_flash;
    funk.matrix_mod_data.slither_info.x_period = 100.f;
    funk.matrix_mod_data.slither_info.x_magnitude = .25f;
    funk.matrix_mod_data.slither_info.y_period = 1000.f;
    funk.matrix_mod_data.slither_info.y_magnitude = .5f;
    gLost_time = 0;
    gLast_tick_count = 75 - gFrame_period;
    FunkThoseTronics();
    ExpectNear("in the second half", material.map_transform.m[2][0], -.25, 1e-6);
    ExpectNear("in the first half", material.map_transform.m[2][1], .5, 1e-6);
    gFunkotronics_array = NULL;
    gFunkotronics_array_size = 0;
    gLast_tick_count = tick_count;
    gLost_time = lost_time;
}

/* Invariant: the number of a special actor counts only if its name has the usual length; a shorter or longer name after one
 * with a number does not take that number over (FindHighestSpecialActorNumber, 0x00507ea0), and gives 0. */
static void test_highest_special_actor(void) {
    static br_actor actor;
    int highest = -1;

    actor.identifier = "&short";
    FindHighestSpecialActorNumber(&actor, &highest);
    ExpectInt("a special actor without a number", highest, 0);
    actor.identifier = "&01\2430017.ACT";
    FindHighestSpecialActorNumber(&actor, &highest);
    ExpectInt("a number", highest, 17);
    actor.identifier = "&01\2430003.ACT";
    FindHighestSpecialActorNumber(&actor, &highest);
    ExpectInt("a lower number", highest, 17);
}

/* A rectangle of 2 by 1 in the plane z = 3, turned to +z, of two triangles. */
static br_model* RectangleModel(br_material* pMaterial) {
    static const float corners[4][2] = { { 0.f, 0.f }, { 2.f, 0.f }, { 2.f, 1.f }, { 0.f, 1.f } };
    br_model* model = BrModelAllocate(NULL, 4, 2);
    int i;

    for (i = 0; i < 4; i++) {
        BrVector3Set(&model->vertices[i].p, corners[i][0], corners[i][1], 3.f);
    }
    for (i = 0; i < 2; i++) {
        model->faces[i].vertices[0] = 0;
        model->faces[i].vertices[1] = (br_uint_16)(1 + i);
        model->faces[i].vertices[2] = (br_uint_16)(2 + i);
        model->faces[i].material = pMaterial;
        BrVector3Set(&model->faces[i].n, 0.f, 0.f, 1.f);
        model->faces[i].d = 3.f;
    }
    return model;
}

/* Invariant: the edge that two faces of a track share in one plane, or in a dent, is marked on both of them, so that
 * nothing gets caught on it from either side (MungeTrackModel, a part of LoadTrack, 0x00504bf0). In the port the mark for
 * the first of them went to a wrong edge of the second. */
static void test_shared_edges_of_the_track(void) {
    br_material* material = BrMaterialAllocate(NULL);
    br_model* model = RectangleModel(material);

    model->flags |= BR_MODF_KEEP_ORIGINAL | BR_MODF_UPDATEABLE;
    BrModelAdd(model);
    MungeTrackModel(model);
    /* the diagonal: the last edge of the first face, the first one of the second */
    ExpectInt("first face", model->faces[0].flags & 7, 4);
    ExpectInt("second face", model->faces[1].flags & 7, 1);
    BrModelRemove(model);
    BrModelFree(model);
    BrMaterialFree(material);
}

/* Invariant: each group of a track model knows the material of its faces, and so do the faces under a wheel: their first
 * letter is the grip and the dust (LoadTrack at 0x0050646e, FindFacesInBox). The port put the material in place of the
 * pointer to it, so every wheel was on entry 0 of the material modifiers. One face for each material is the hard case
 * on 64-bit: the pointer takes the room of two face colours, and must not touch the next group or what follows. */
static void test_track_faces_know_their_material(void) {
    enum { kFaces = 8 };
    static const char* const names[kFaces] = { "ROAD", "0GRASS", "1EARTH", "2GRAVEL", "3SAND", "4MUD", "5PLANKS", "WALL" };
    br_model* model = BrModelAllocate("STRIP", kFaces + 2, kFaces);
    br_material* materials[kFaces];
    br_uint_16 users[kFaces][3];
    br_matrix34 identity;
    tFace_ref faces[kFaces];
    tBounds bounds;
    v11model* prepared;
    int found;
    int i;

    /* a strip on the ground, turned up: face i has its middle at x = (i + 1) / 2 */
    for (i = 0; i < kFaces + 2; i++) {
        BrVector3Set(&model->vertices[i].p, i * .5f, 0.f, (float)(i & 1));
    }
    for (i = 0; i < kFaces; i++) {
        materials[i] = BrMaterialAllocate(names[i]);
        BrMaterialAdd(materials[i]);
        model->faces[i].vertices[0] = (br_uint_16)i;
        model->faces[i].vertices[1] = (br_uint_16)((i & 1) ? i + 2 : i + 1);
        model->faces[i].vertices[2] = (br_uint_16)((i & 1) ? i + 1 : i + 2);
        model->faces[i].material = materials[i];
        model->faces[i].smoothing = 1;
    }
    model->flags |= BR_MODF_KEEP_ORIGINAL;
    BrModelAdd(model);
    prepared = V11MODEL(model);
    ExpectInt("a group for each material", prepared->ngroups, kFaces);
    for (i = 0; i < prepared->ngroups; i++) {
        memcpy(users[i], prepared->groups[i].vertex_user, sizeof(users[i]));
    }

    SetTrackGroupMaterials(model);

    for (i = 0; i < prepared->ngroups; i++) {
        v11group* group = &prepared->groups[i];

        ExpectInt("room for a pointer", (int)((uintptr_t)group->face_colours.materials % sizeof(br_material*)), 0);
        ExpectPtr("the material of the group", *group->face_colours.materials, model->faces[group->face_user[0]].material);
        ExpectInt("the corners are left alone", memcmp(users[i], group->vertex_user, sizeof(users[i])), 0);
    }

    BrMatrix34Identity(&identity);
    memset(&bounds, 0, sizeof(bounds));
    bounds.mat = &identity;
    BrVector3Set(&bounds.original_bounds.min, -1.f, -1.f, -1.f);
    BrVector3Set(&bounds.original_bounds.max, 10.f, 1.f, 2.f);
    FillInBounds(&bounds);
    memset(faces, 0, sizeof(faces));
    found = kFaces - ModelPickBox(NULL, &bounds, model, NULL, faces, kFaces, NULL);
    ExpectInt("all faces found", found, kFaces);
    for (i = 0; i < found; i++) {
        int face = (int)((faces[i].v[0].v[0] + faces[i].v[1].v[0] + faces[i].v[2].v[0]) / 1.5f + .5f) - 1;

        ExpectPtr("the material of the face", faces[i].material, materials[face]);
    }

    BrModelRemove(model);
    BrModelFree(model);
    for (i = 0; i < kFaces; i++) {
        BrMaterialRemove(materials[i]);
        BrMaterialFree(materials[i]);
    }
}

/* The number of edges of a cube with sides of pSize that MungeTrackModel leaves unmarked. */
static int UnmarkedEdgesOfCube(float pSize) {
    static const br_uint_16 corners[12][3] = {
        { 0, 1, 3 }, { 0, 3, 2 }, { 4, 6, 7 }, { 4, 7, 5 }, { 0, 4, 5 }, { 0, 5, 1 },
        { 2, 3, 7 }, { 2, 7, 6 }, { 0, 2, 6 }, { 0, 6, 4 }, { 1, 5, 7 }, { 1, 7, 3 },
    };
    br_model* model = BrModelAllocate("CUBE", 8, 12);
    int count = 0;
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        BrVector3Set(&model->vertices[i].p, (i >> 2) * pSize, ((i >> 1) & 1) * pSize, (i & 1) * pSize);
    }
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 3; j++) {
            model->faces[i].vertices[j] = corners[i][j];
        }
        model->faces[i].smoothing = 1;
    }
    model->flags |= BR_MODF_KEEP_ORIGINAL | BR_MODF_UPDATEABLE;
    BrModelAdd(model);
    MungeTrackModel(model);
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 3; j++) {
            count += (model->faces[i].flags & (1 << j)) == 0;
        }
    }
    BrModelRemove(model);
    BrModelFree(model);
    return count;
}

/* Invariant: a thing with corners keeps each of its edges on one face, for cars to bump into. The original takes a corner
 * for flat when a product of three lengths there is under 0.0001 (0x0058b198), so very small things have no edges, and a
 * car goes through them. The collectibles of the test tracks have to mind this (Mesh.open_edges in
 * scripts/testdata/brfile.py). */
static void test_small_things_have_no_edges(void) {
    ExpectInt("the edges of a cube", UnmarkedEdgesOfCube(.05f), 12);
    ExpectInt("the edges of a small one", UnmarkedEdgesOfCube(.04f), 0);
}

/* Invariant: a mirror (AddFunkotronics, 0x00474ac0) shows the picture of a camera that is reflected in its plane, once over
 * its whole area. The port did not reflect the camera, and the picture had the texture coordinates of the model. */
static void test_mirrors_reflect(void) {
    br_actor* saved_universe = gUniverse_actor;
    br_actor* saved_camera = gCamera;
    br_actor* universe = BrActorAllocate(BR_ACTOR_NONE, NULL);
    br_actor* camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    br_actor* wall = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    br_material* material = BrMaterialAllocate("MIRROR.MAT");
    br_model* model = RectangleModel(material);
    FILE* f = tmpfile();
    tFunkotronic_spec* funk = NULL;
    br_vector3 p;
    br_vector3 reflected;
    int i;

    ExpectTrue("a file for the mirror", f != NULL);
    if (f == NULL) {
        return;
    }
    fputs("MIRROR.MAT\ndistance\nno movement\nno light\nmirror\n10\n1\nEND OF FUNK\n", f);
    rewind(f);
    BrMaterialAdd(material);
    ((br_camera*)camera->type_data)->hither_z = .5f;
    ((br_camera*)camera->type_data)->yon_z = 50.f;
    for (i = 0; i < model->nvertices; i++) {
        BrVector2Set(&model->vertices[i].map, 9.f, 9.f);
    }
    wall->model = model;
    BrActorAdd(universe, wall);
    gUniverse_actor = universe;
    gCamera = camera;

    AddFunkotronics(f, 777, 0, NULL);
    for (i = 0; i < gFunkotronics_array_size; i++) {
        if (gFunkotronics_array[i].owner == 777) {
            funk = &gFunkotronics_array[i];
        }
    }
    ExpectTrue("a mirror", funk != NULL && funk->texture_animation_type == eTexture_animation_mirror);
    if (funk != NULL) {
        BrVector3Set(&p, 1.f, 2.f, 5.f);
        BrMatrix34ApplyP(&reflected, &p, &funk->texture_animation_data.mirror_info.mat);
        ExpectNear("x", reflected.v[0], 1.f, 1e-5);
        ExpectNear("y", reflected.v[1], 2.f, 1e-5);
        ExpectNear("two units behind the mirror, not in front", reflected.v[2], 1.f, 1e-5);
        ExpectNear("sees twice as far", ((br_camera*)funk->texture_animation_data.mirror_info.actor->type_data)->yon_z, 100.f, 0.f);
#ifdef CARPOCALYPSE2_FIX_BUGS
        for (i = 0; i < 4; i++) {
            ExpectNear("u", model->vertices[i].map.v[0], model->vertices[i].p.v[0] / 2.f, 1e-5);
            ExpectNear("v", model->vertices[i].map.v[1], model->vertices[i].p.v[1], 1e-5);
        }
#endif
        BrActorRemove(funk->texture_animation_data.mirror_info.actor);
        BrActorFree(funk->texture_animation_data.mirror_info.actor);
        BrMemFree(funk->proximity_array);
        funk->owner = -999;
    }

    gUniverse_actor = saved_universe;
    gCamera = saved_camera;
    BrActorFree(universe);
    BrActorFree(camera);
    BrModelFree(model);
    BrMaterialRemove(material);
    BrMaterialFree(material);
    fclose(f);
}

static const tC2_test g_tests[] = {
    C2_TEST(queue_oil_spill2_slot_selection),
    C2_TEST(oil_remove_cars_slicks_and_details),
    C2_TEST(oil_height_and_initial_stuff),
    C2_TEST(oil_spill_ray_direction),
    C2_TEST(process_oil_spills_growth_and_freeze),
    C2_TEST(get_oil_friction_factors),
    C2_TEST(add_proximities),
    C2_TEST(funk_pixelmap_mask),
    C2_TEST(control_bound_funk_groove_plus),
    C2_TEST(find_highest_special_actor_number),
    C2_TEST(recenter_actor_models),
    C2_TEST(duplicate_powerup_actor_model),
    C2_TEST(remove_additional_actor_model),
    C2_TEST(face_is_road_like),
    C2_TEST(do_wobble_camera),
    C2_TEST(munge_sky_vs),
    C2_TEST(reset_explosions),
    C2_TEST(explode_reuses_finished_slots),
    C2_TEST(point_out_of_sight_not_ar_replay),
    C2_TEST(stretch_mark),
    C2_TEST(smoothificate_materials),
    C2_TEST(queue_wasted_message),
    C2_TEST(update_frame_period_replay),
    C2_TEST(oil_spills_reset_and_point_in_spill),
    C2_TEST(graphics_plane_and_map_checkpoint),
    C2_TEST(lollipopize_actor),
#if defined(_M_IX86) && defined(C2_HAVE_ASM_WAVE4_F_ELEM)
    C2_TEST(asm_wave4_f_elem),
#endif
    C2_TEST(oil_spill_material_pointer),
    C2_TEST(world_enum_callbacks),
    C2_TEST(rename_special_actor_number),
    C2_TEST(road_material_callback),
    C2_TEST(init_depth_effects),
    C2_TEST(screens_show_the_nearest_camera),
    C2_TEST(textures_flash_in_time),
    C2_TEST(highest_special_actor),
    C2_TEST(shared_edges_of_the_track),
    C2_TEST(track_faces_know_their_material),
    C2_TEST(small_things_have_no_edges),
    C2_TEST(mirrors_reflect),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("world_fx", g_tests, argc, argv, NULL);
}
