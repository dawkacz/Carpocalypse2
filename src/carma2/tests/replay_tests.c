/* Action-replay tests (piping.c, replay*.c): pipe chunk lengths and round trips on 32- and 64-bit layouts, session
 * bookkeeping, chunk walking, car-position replay and the replay workers.
 * Runs without game data, a window or a renderer. */
#include "drmem.h"
#include "globvars.h"
#include "piping.h"

#include "test_harness.h"

#include <brender/brender.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

static tU8 g_pipe_space[0x4000];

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
    ExpectInt(name, (int)((tPipe_chunk*)gLocal_buffer)->count, 1);
    sprintf(name, "%s length", pName);
    ExpectInt(name, (int)(gMr_chunky - pChunk), LengthOfChunk(pChunk, pType));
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
            ExpectInt(name, (int)gReplay_callbacks[i].length, (int)x86_lengths[i]);
        } else if (gReplay_callbacks[i].length < x86_lengths[i]) {
            ExpectInt(name, (int)gReplay_callbacks[i].length, (int)x86_lengths[i]);
        }
    }
    /* The ped incident chunk keeps two pointers after its first word (GetPipeCarStateAtTime). */
    ExpectInt("ped incident fits", gReplay_callbacks[1].length >= sizeof(tPipe_ped_incident), 1);
    ExpectInt("explosion fits", gReplay_callbacks[31].length == sizeof(tExplosion), 1);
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
    actor.parent = C2TestTaggedPointer(0x10);
    BrMatrix34Identity(&mat);
    mat.m[3][0] = 1.5f;
    actor.t.t.mat = mat;
    BrVector3Set(&pos, 1.f, 2.f, 3.f);

    chunk = BeginPipeSession(0x19);
    FUN_004c75b0((uintptr_t)C2TestTaggedPointer(0x20), &actor);
    ExpectOneChunk("relink", chunk, 0x19);
    ExpectPtr("relink actor", ((tPipe_chunk_relink*)chunk)->actor, &actor);
    ExpectPtr("relink old parent", ((tPipe_chunk_relink*)chunk)->field_0x8, C2TestTaggedPointer(0x10));
    ExpectPtr("relink new parent", ((tPipe_chunk_relink*)chunk)->field_0xc, C2TestTaggedPointer(0x20));

    chunk = BeginPipeSession(ePipe_chunk_flap_bits);
    AddFlapToPipingSession(C2TestTaggedPointer(0x30), 1234);
    ExpectOneChunk("flap", chunk, ePipe_chunk_flap_bits);
    ExpectPtr("flap actor", ((tPipe_chunk_flap*)chunk)->field_0x4, C2TestTaggedPointer(0x30));
    ExpectInt("flap angle", ((tPipe_chunk_flap*)chunk)->field_0x8, 1234);

    chunk = BeginPipeSession(ePipe_chunk_unk_22);
    FUN_004c7500(7, &mat, C2TestTaggedPointer(0x40));
    ExpectOneChunk("skid", chunk, ePipe_chunk_unk_22);
    ExpectInt("skid num", (int)((tPipe_chunk_skid_adjust*)chunk)->skid_num, 7);
    ExpectNear("skid matrix", ((tPipe_chunk_skid_adjust*)chunk)->matrix.m[3][0], 1.5f, 1e-4);
    ExpectPtr("skid material", ((tPipe_chunk_skid_adjust*)chunk)->material, C2TestTaggedPointer(0x40));

    chunk = BeginPipeSession(ePipe_chunk_shrapnel);
    AddShrapnelToPipingSession(0x8003, &pos, 77, C2TestTaggedPointer(0x50));
    ExpectOneChunk("shrapnel", chunk, ePipe_chunk_shrapnel);
    ExpectPtr("shrapnel material", ((tPipe_chunk_shrapnel_replay*)chunk)->field_0x14, C2TestTaggedPointer(0x50));
    ExpectInt("shrapnel age", ((tPipe_chunk_shrapnel_replay*)chunk)->field_0x10, 77);
    chunk = BeginPipeSession(ePipe_chunk_shrapnel);
    AddShrapnelToPipingSession(3, &pos, 0, NULL);
    ExpectOneChunk("shrapnel short", chunk, ePipe_chunk_shrapnel);
    ExpectNear("shrapnel pos", ((br_vector3*)((tPipe_chunk_shrapnel_replay*)chunk)->field_0x4)->v[2], 3.f, 1e-4);

    chunk = BeginPipeSession(ePipe_chunk_repulse_ray);
    AddRepulseRayToPipingSession(2, C2TestTaggedPointer(0x60), C2TestTaggedPointer(0x70), 999);
    ExpectOneChunk("repulse", chunk, ePipe_chunk_repulse_ray);
    ExpectPtr("repulse origin", ((tPipe_chunk_repulse_ray_replay*)chunk)->origin, C2TestTaggedPointer(0x60));
    ExpectPtr("repulse victim", ((tPipe_chunk_repulse_ray_replay*)chunk)->victim, C2TestTaggedPointer(0x70));
    ExpectInt("repulse time", (int)((tPipe_chunk_repulse_ray_replay*)chunk)->time, 999);

    chunk = BeginPipeSession(ePipe_chunk_non_car);
    AddNonCarActorToPipingSession(5, &actor);
    ExpectOneChunk("non car", chunk, ePipe_chunk_non_car);
    ExpectPtr("non car actor", ((tPipe_chunk_non_car_replay*)chunk)->field_0x4, &actor);
    ExpectNear("non car matrix", ((tPipe_chunk_non_car_replay*)chunk)->field_0x8.m[3][0], 1.5f, 1e-4);

    for (i = 0; i < 7; i++) {
        BrVector3Set(&positions[i], (float)i, 0.f, 0.f);
    }
    chunk = BeginPipeSession(ePipe_chunk_burning_ped);
    AddBurningPedToSession(1, C2TestTaggedPointer(0x80), positions);
    ExpectOneChunk("napalm", chunk, ePipe_chunk_burning_ped);
    ExpectPtr("napalm ped", ((tPipe_chunk_napalm_bolt*)chunk)->field_0x4, C2TestTaggedPointer(0x80));
    ExpectNear("napalm last position", ((tPipe_chunk_napalm_bolt*)chunk)->field_0x8[6].v[0], 6.f, 1e-4);

    chunk = BeginPipeSession(0x10);
    FUN_004c71e0(4, &mat, 0x40000000u /* 2.0f */, 0, 11, 22, C2TestTaggedPointer(0x90), &pos, C2TestTaggedPointer(0xa0));
    ExpectOneChunk("oil", chunk, 0x10);
    ExpectNear("oil full size", ((tPipe_chunk_oil_spill*)chunk)->field_0x34, 2.f, 1e-4);
    ExpectInt("oil spill time", (int)((tPipe_chunk_oil_spill*)chunk)->field_0x3c, 11);
    ExpectNear("oil pos", ((tPipe_chunk_oil_spill*)chunk)->field_0x48.v[1], 2.f, 1e-4);
    ExpectPtr("oil car", ((tPipe_chunk_oil_spill*)chunk)->field_0x44, C2TestTaggedPointer(0x90));
    ExpectPtr("oil pixelmap", ((tPipe_chunk_oil_spill*)chunk)->field_0x54, C2TestTaggedPointer(0xa0));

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

    PipeSingleFlap(C2TestTaggedPointer(0x30), 1234);

    chunk = record + sizeof(tPipe_chunk);
    ExpectInt("single session type", ((tPipe_chunk*)record)->type, ePipe_chunk_flap_bits);
    ExpectInt("single session count", (int)((tPipe_chunk*)record)->count, 1);
    ExpectPtr("single owner", (void*)((tPipe_chunk_flap*)chunk)->field_0x0, C2TestTaggedPointer(0x30));
    ExpectPtr("single flap actor", ((tPipe_chunk_flap*)chunk)->field_0x4, C2TestTaggedPointer(0x30));
    ExpectInt("single flap angle", ((tPipe_chunk_flap*)chunk)->field_0x8, 1234);
    ExpectInt("single session length", (int)(gPipe_record_ptr - record),
        (int)(sizeof(tPipe_chunk) + LengthOfChunk(chunk, ePipe_chunk_flap_bits) + sizeof(tS16)));

    /* Invariant: the shrapnel shower recorder keeps the full spec, actor and smashed-part pointers (it took them as
     * undefined4, so on x64 the replay read a truncated spec and crashed in WorkerShrapnelShower). */
    memset(record, 0, sizeof(record));
    gPipe_record_ptr = record;
    gPipe_buffer_working_end = record;
    PipeSingleShrapnelShower(7, 100, 5, (uintptr_t)C2TestTaggedPointer(0x70), NULL, NULL, 0.f, NULL, NULL, C2TestTaggedPointer(0x40), NULL,
        C2TestTaggedPointer(0x50), NULL, NULL, NULL);
    ExpectInt("shower type", ((tPipe_chunk*)record)->type, 0x1e);
    ExpectPtr("shower spec", ((tPipe_chunk_shrapnel_shower*)chunk)->field_0x84, C2TestTaggedPointer(0x40));
    ExpectPtr("shower actor", ((tPipe_chunk_shrapnel_shower*)chunk)->field_0x50, C2TestTaggedPointer(0x50));
    ExpectPtr("shower part", (void*)((tPipe_chunk_shrapnel_shower*)chunk)->field_0x4, C2TestTaggedPointer(0x70));
    ExpectInt("shower seed", (int)((tPipe_chunk_shrapnel_shower*)chunk)->field_0x44, 5);
    ExpectInt("shower time", (int)((tPipe_chunk_shrapnel_shower*)chunk)->field_0x48, 100);

    /* Invariant: the ped dismember recorder keeps the whole ped pointer as owner (it took an int, so on
     * x64 UndoPedDismember dereferenced a truncated ped and crashed). */
    {
        extern void C2_HOOK_FASTCALL FUN_004c8bf0(uintptr_t pId, tU8 pValue_1, char pValue_2, char pValue_3);
        tPipe_chunk_ped_dismember* d = (tPipe_chunk_ped_dismember*)chunk;

        memset(record, 0, sizeof(record));
        gPipe_record_ptr = record;
        gPipe_buffer_working_end = record;
        FUN_004c8bf0((uintptr_t)C2TestTaggedPointer(0x60), 7, 3, -2);
        ExpectInt("dismember type", ((tPipe_chunk*)record)->type, 44);
        ExpectPtr("dismember ped", (void*)d->field_0x0, C2TestTaggedPointer(0x60));
        ExpectInt("dismember bone", d->field_0x4, 7);
        ExpectInt("dismember prev", d->field_0x6, 3);
        ExpectInt("dismember field_0x7", d->field_0x7, -2);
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
 * chunk (owner word first) of the first session of the requested type whose whole uintptr_t owner matches,
 * or NULL once it reaches the record pointer. Regression: it compared only the low 32 bits of the owner, so
 * on x64 an owner that differs only in its top half matched (and this test, searching for 0x30, passed only
 * thanks to that truncation and failed on 32-bit targets). */
static void test_find_next_chunk(void) {
    extern tPipe_chunk_data* C2_HOOK_FASTCALL FindNextChunk(tPipe_chunk_type pType, uintptr_t pOwner);
    static tU8 local_buffer[15000];
    static tU8 record[0x1000];
    uintptr_t owner_a = (uintptr_t)C2TestTaggedPointer(0x30);
    uintptr_t owner_b = (uintptr_t)C2TestTaggedPointer(0x40);
    uintptr_t owner_c = (uintptr_t)C2TestTaggedPointer(0x50);
    tPipe_chunk_data* found;
    tPipe_chunk_flap flap;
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

    ExpectPtr("empty buffer", FindNextChunk(ePipe_chunk_flap_bits, owner_a), NULL);

    PipeSingleFlap((void*)owner_a, 11);
    PipeSingleFlap((void*)owner_b, 22);
    PipeSingleFlap((void*)owner_c, 33);

    found = FindNextChunk(ePipe_chunk_flap_bits, owner_a);
    ExpectPtr("first session", found, record + sizeof(tPipe_chunk));
    /* 0x30 is owner_a's low byte (and, on x64, its whole low dword): only the full owner may match. */
    ExpectPtr("low bits of an owner do not match it", FindNextChunk(ePipe_chunk_flap_bits, 0x30), NULL);
    /* Sessions after the first start 2-byte aligned (each ends with a 2-byte trailer), so the found subchunk is
     * copied into an aligned tPipe_chunk_flap before its fields are read. */
    found = FindNextChunk(ePipe_chunk_flap_bits, owner_b);
    ExpectInt("second session found", found != NULL, 1);
    if (found != NULL) {
        memcpy(&flap, found, sizeof(flap));
        ExpectInt("second flap angle", flap.field_0x8, 22);
        ExpectPtr("second owner", (void*)flap.field_0x0, (void*)owner_b);
    }
    found = FindNextChunk(ePipe_chunk_flap_bits, owner_c);
    ExpectInt("third session found", found != NULL, 1);
    if (found != NULL) {
        memcpy(&flap, found, sizeof(flap));
        ExpectInt("third flap angle", flap.field_0x8, 33);
    }
    ExpectPtr("unknown owner", FindNextChunk(ePipe_chunk_flap_bits, (uintptr_t)C2TestTaggedPointer(0x60)), NULL);
    ExpectPtr("other type", FindNextChunk(ePipe_chunk_car, owner_a), NULL);

    chunk = gPipe_record_ptr;
    gPipe_play_ptr = chunk;
    ExpectPtr("play == record", FindNextChunk(ePipe_chunk_flap_bits, owner_a), NULL);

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

    ExpectNear("apply car pos x", car->pos.v[0], 10.1f, 1e-4);
    ExpectNear("apply car pos y", car->pos.v[1], 20.2f, 1e-4);
    ExpectNear("apply car pos z", car->pos.v[2], 30.3f, 1e-4);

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

    ExpectNear("check car pos x", gCar_pos.v[0], 10.1f, 1e-4);
    ExpectNear("check car pos y", gCar_pos.v[1], 20.2f, 1e-4);
    ExpectNear("check car pos z", gCar_pos.v[2], 30.3f, 1e-4);

    gPipe_play_ptr = saved_play;
    gPipe_record_ptr = saved_record;
    gReplay_rate = 0.f;
    gCar_ptr = NULL;
}

extern void C2_HOOK_FASTCALL WorkerPowerupRespawn(br_actor* pActor, int pUnused);

/* WorkerPowerupRespawn takes the powerup actor pointer (it took an int and wrote through a truncated
 * address). Invariant: the actor is switched to BR_RSTYLE_FACES and nothing else is touched. */
static void test_replay_powerup_respawn_worker(void) {
    br_actor* actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    actor->render_style = BR_RSTYLE_NONE;
    WorkerPowerupRespawn(actor, 0);
    ExpectInt("render style restored", actor->render_style, BR_RSTYLE_FACES);
    BrActorFree(actor);
}

static const tC2_test g_tests[] = {

    C2_TEST(replay_chunk_lengths),
    C2_TEST(replay_chunk_round_trip),
    C2_TEST(replay_single_session),
    C2_TEST(replay_apply_car_pos),
    C2_TEST(replay_check_car_pos),
    C2_TEST(find_next_chunk),
    C2_TEST(replay_powerup_respawn_worker),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    return C2_RUN_TESTS("replay", g_tests, argc, argv, NULL);
}
