/* Action-replay tests (piping.c, replay*.c): pipe chunk lengths and round trips on 32- and 64-bit layouts, session
 * bookkeeping, chunk walking, car-position replay and the replay workers.
 * Runs without game data, a window or a renderer. */
#include "drmem.h"
#include "globvars.h"
#include "globvrpb.h"
#include "piping.h"
#include "replay.h"
#include "replay_callbacks.h"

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

/* The game's pipe buffers come from malloc, so they start C2_PIPE_ALIGNMENT-aligned; the tests round a
 * static buffer (declared C2_PIPE_ALIGNMENT bytes larger) up the same way. */
#define ALIGNED_PIPE_BUFFER(pRaw) ((tU8*)C2_PIPE_PAD((uintptr_t)(pRaw)))

/* Alignment the tPipe_chunk_* reader structs need: that of their widest members, the pointer-sized owner and
 * pointers (8 on x64, 4 on x86). Spelled out instead of using C2_PIPE_ALIGNMENT so that the checks below
 * still fail if the pipe stops aligning. */
struct tPipe_reader_alignment_probe {
    char c;
    uintptr_t owner;
};
#define PIPE_READER_ALIGNMENT ((uintptr_t)offsetof(struct tPipe_reader_alignment_probe, owner))

static tU8 g_pipe_space_raw[0x4000 + C2_PIPE_ALIGNMENT];
#define g_pipe_space ALIGNED_PIPE_BUFFER(g_pipe_space_raw)

/* Empties the scratch session; returns where the next subchunk (owner first) will be written. */
static tU8* BeginPipeSession(int pType) {
    memset(g_pipe_space, 0xcd, 0x4000);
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
    static tU8 local_buffer_raw[15000 + C2_PIPE_ALIGNMENT];
    static tU8 record_raw[0x1000 + C2_PIPE_ALIGNMENT];
    tU8* local_buffer = ALIGNED_PIPE_BUFFER(local_buffer_raw);
    tU8* record = ALIGNED_PIPE_BUFFER(record_raw);
    tU8* chunk;

    memset(record, 0, 0x1000);
    gLocal_buffer = local_buffer;
    gPipe_buffer_start = record;
    gPipe_record_ptr = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = record;
    gPipe_buffer_phys_end = record + 0x1000;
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
        (int)(sizeof(tPipe_chunk) + LengthOfChunk(chunk, ePipe_chunk_flap_bits) + C2_PIPE_TRAILER_SIZE));

    /* Invariant: the shrapnel shower recorder keeps the full spec, actor and smashed-part pointers (it took them as
     * undefined4, so on x64 the replay read a truncated spec and crashed in WorkerShrapnelShower). */
    memset(record, 0, 0x1000);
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

        memset(record, 0, 0x1000);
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
    static tU8 local_buffer_raw[15000 + C2_PIPE_ALIGNMENT];
    static tU8 record_raw[0x1000 + C2_PIPE_ALIGNMENT];
    tU8* local_buffer = ALIGNED_PIPE_BUFFER(local_buffer_raw);
    tU8* record = ALIGNED_PIPE_BUFFER(record_raw);
    uintptr_t owner_a = (uintptr_t)C2TestTaggedPointer(0x30);
    uintptr_t owner_b = (uintptr_t)C2TestTaggedPointer(0x40);
    uintptr_t owner_c = (uintptr_t)C2TestTaggedPointer(0x50);
    tPipe_chunk_data* found;
    tU8* chunk;

    memset(record, 0, 0x1000);
    gLocal_buffer = local_buffer;
    gPipe_buffer_start = record;
    gPipe_record_ptr = record;
    gPipe_play_ptr = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = record;
    gPipe_buffer_phys_end = record + 0x1000;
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
    /* Every session and subchunk is pipe-aligned (piping.h), so the found subchunk is read in place. */
    found = FindNextChunk(ePipe_chunk_flap_bits, owner_b);
    ExpectInt("second session found", found != NULL, 1);
    if (found != NULL) {
        ExpectInt("second subchunk aligned", (int)((uintptr_t)found % PIPE_READER_ALIGNMENT), 0);
        ExpectInt("second flap angle", ((tPipe_chunk_flap*)found)->field_0x8, 22);
        ExpectPtr("second owner", (void*)((tPipe_chunk_flap*)found)->field_0x0, (void*)owner_b);
    }
    found = FindNextChunk(ePipe_chunk_flap_bits, owner_c);
    ExpectInt("third session found", found != NULL, 1);
    if (found != NULL) {
        ExpectInt("third subchunk aligned", (int)((uintptr_t)found % PIPE_READER_ALIGNMENT), 0);
        ExpectInt("third flap angle", ((tPipe_chunk_flap*)found)->field_0x8, 33);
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

/* Invariant: in non-matching builds every replay session and every subchunk starts aligned for the reader
 * structs (PIPE_READER_ALIGNMENT), with zeroed padding, so the reader structs can be used in place (no misaligned loads on armv7, nothing for
 * UBSan); LengthOfSession matches what was recorded, the trailer walks back to each session start, and
 * ARGetStartTime finds the frame-finish time after a pointer-sized owner. */
static void test_pipe_sessions_aligned(void) {
    extern void C2_HOOK_FASTCALL ARDoSingleSession(int pType, uintptr_t pOwner, void* pData, tU32 pSize);
    extern void C2_HOOK_CDECL ARAddVariedDataToSession(int pType, uintptr_t pOwner, int pCount, ...);
    extern void C2_HOOK_FASTCALL ARStartPipingSession(tPipe_chunk_type pType);
    extern void C2_HOOK_FASTCALL AREndPipingSession(void);
    extern void C2_HOOK_FASTCALL PipeSingleScreenWobble(int pWobble_x, int pWobble_y);
    extern tU32 C2_HOOK_FASTCALL ARGetStartTime(void);
    static tU8 local_buffer_raw[15000 + C2_PIPE_ALIGNMENT];
    static tU8 record_raw[0x1000 + C2_PIPE_ALIGNMENT];
    tU8* local_buffer = ALIGNED_PIPE_BUFFER(local_buffer_raw);
    tU8* record = ALIGNED_PIPE_BUFFER(record_raw);
    tU8* starts[5];
    tU8* walk;
    tU32 frame_time = 4321;
    int count = 0;
    int i;
    char name[64];

    memset(record, 0xcd, 0x1000);
    memset(local_buffer, 0xcd, 15000);
    gLocal_buffer = local_buffer;
    gPipe_buffer_start = record;
    gPipe_record_ptr = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = record;
    gPipe_buffer_phys_end = record + 0x1000;
    gPipe_callbacks = gReplay_callbacks;
    gPed_676914 = 0;
    gProgram_state.racing = 1;

    /* Data lengths of 2 (wobble), 4 (frame time) and the flap's: none is a multiple of 8 with the owner. */
    starts[count++] = gPipe_record_ptr;
    PipeSingleScreenWobble(3, -4);
    starts[count++] = gPipe_record_ptr;
    ARDoSingleSession(ePipe_chunk_frame_finish, 0, &frame_time, sizeof(frame_time));
    starts[count++] = gPipe_record_ptr;
    PipeSingleFlap(C2TestTaggedPointer(0x30), 11);
    starts[count++] = gPipe_record_ptr;
    ARStartPipingSession(ePipe_chunk_flap_bits);
    for (i = 0; i < 3; i++) {
        ARAddVariedDataToSession(ePipe_chunk_flap_bits, (uintptr_t)C2TestTaggedPointer(0x40 + i), 2,
            SIZE_OFFSET_PIPE_CHUNK(tPipe_chunk_flap, field_0x4), (uintptr_t)C2TestTaggedPointer(0x40 + i),
            SIZE_OFFSET_PIPE_CHUNK(tPipe_chunk_flap, field_0x8), (uintptr_t)(100 + i));
    }
    AREndPipingSession();
    starts[count] = gPipe_record_ptr;

    for (i = 0; i < count; i++) {
        tPipe_chunk* session = (tPipe_chunk*)starts[i];
        tU8* chunk = starts[i] + sizeof(tPipe_chunk);
        tU8* trailer;
        tU32 c;

        sprintf(name, "session %d aligned", i);
        ExpectInt(name, (int)((uintptr_t)starts[i] % PIPE_READER_ALIGNMENT), 0);
        sprintf(name, "session %d length", i);
        ExpectInt(name, (int)LengthOfSession(session), (int)(starts[i + 1] - starts[i]));
        for (c = 0; c < session->count; c++) {
            int data = LengthOfChunkData(chunk, session->type);
            int stride = LengthOfChunk(chunk, session->type);
            int b;

            sprintf(name, "session %d chunk %u aligned", i, (unsigned)c);
            ExpectInt(name, (int)((uintptr_t)chunk % PIPE_READER_ALIGNMENT), 0);
            sprintf(name, "session %d chunk %u stride", i, (unsigned)c);
            ExpectInt(name, stride, (int)C2_PIPE_PAD(sizeof(uintptr_t) + data));
            for (b = (int)sizeof(uintptr_t) + data; b < stride; b++) {
                if (chunk[b] != 0) {
                    C2TestFail("session %d chunk %u padding byte %d is 0x%02x, want 0", i, (unsigned)c, b, chunk[b]);
                    break;
                }
            }
            chunk += stride;
        }
        trailer = starts[i + 1] - C2_PIPE_TRAILER_SIZE;
        sprintf(name, "session %d trailer slot follows the last chunk", i);
        ExpectPtr(name, chunk, trailer);
        sprintf(name, "session %d trailer offset", i);
        ExpectInt(name, *(tU16*)trailer, (int)(trailer - starts[i]));
    }

    ExpectInt("wobble x", (tS8)((tPipe_chunk_screen_wobble*)PIPE_CHUNK_DATA(starts[0] + sizeof(tPipe_chunk)))->wobble_x, 3);
    for (i = 0; i < 3; i++) {
        tPipe_chunk_flap* flap = (tPipe_chunk_flap*)(starts[3] + sizeof(tPipe_chunk) + i * LengthOfChunk(NULL, ePipe_chunk_flap_bits));

        sprintf(name, "varied flap %d owner", i);
        ExpectPtr(name, (void*)flap->field_0x0, C2TestTaggedPointer(0x40 + i));
        sprintf(name, "varied flap %d angle", i);
        ExpectInt(name, flap->field_0x8, 100 + i);
    }

    walk = gPipe_record_ptr;
    for (i = count - 1; i >= 0; i--) {
        sprintf(name, "step back to session %d", i);
        ExpectInt(name, MoveSessionPointerBackOne(&walk), 0);
        ExpectPtr(name, walk, starts[i]);
    }
    ExpectInt("oldest session stops the walk", MoveSessionPointerBackOne(&walk), 1);

    /* ARGetStartTime skips the oldest session and returns the first frame-finish time after it. */
    ExpectInt("start time", (int)ARGetStartTime(), (int)frame_time);

    gPipe_buffer_start = NULL;
    gPipe_record_ptr = NULL;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = NULL;
    gPipe_buffer_phys_end = NULL;
    gLocal_buffer = NULL;
    gProgram_state.racing = 0;
}

/* What it takes of a car to be torn in two: one model on the car's own actor, and an actor for the other half. */
typedef struct {
    tCar_crush_spec crush;
    br_actor body_actor;
    br_actor other_actor;
    br_model* models[2];
    br_model* whole;
} tTorn_car;

/* A flat square around the origin, two triangles, from -1 to 1 in x and z. */
static br_model* MakeSquareModel(void) {
    br_model* model = BrModelAllocate("square", 4, 2);
    int i;

    for (i = 0; i < 4; i++) {
        BrVector3Set(&model->vertices[i].p, (i & 1) ? 1.f : -1.f, 0.f, (i & 2) ? 1.f : -1.f);
    }
    model->faces[0].vertices[0] = 0;
    model->faces[0].vertices[1] = 2;
    model->faces[0].vertices[2] = 1;
    model->faces[1].vertices[0] = 1;
    model->faces[1].vertices[1] = 2;
    model->faces[1].vertices[2] = 3;
    model->flags |= BR_MODF_KEEP_ORIGINAL | BR_MODF_UPDATEABLE; /* as on the game's cars: tearing reads the vertices */
    BrModelAdd(model);
    return model;
}

static void MakeCarToTear(tTorn_car* pTorn, tCar_spec* pCar, int pCar_ID) {
    memset(pTorn, 0, sizeof(*pTorn));
    memset(pCar, 0, sizeof(*pCar));
    pTorn->whole = MakeSquareModel();
    pTorn->models[0] = pTorn->whole;
    BrMatrix34Identity(&pTorn->body_actor.t.t.mat);
    pTorn->body_actor.model = pTorn->whole;
    pTorn->body_actor.user = pTorn->models;
    pTorn->crush.model_actor = &pTorn->other_actor;
    pCar->car_ID = (tU16)pCar_ID;
    pCar->car_model_actor = &pTorn->body_actor;
    pCar->car_crush_spec = &pTorn->crush;
    pCar->count_detail_levels = 1;
}

/* The car is in two halves on the right sides of the plane x = 0.25, with the whole model put aside; or it is whole. */
static void ExpectTorn(const char* pName, const tTorn_car* pTorn, int pTorn_in_two) {
    static const float ragged = 0.03f; /* FUN_00430150 moves the vertices of a cut by up to 0.029 */
    char name[96];
    int i;

    sprintf(name, "%s: whole model on the car", pName);
    ExpectInt(name, pTorn->models[0] == pTorn->whole, !pTorn_in_two);
    sprintf(name, "%s: actor shows the car's model", pName);
    ExpectPtr(name, pTorn->body_actor.model, pTorn->models[0]);
    if (pTorn_in_two && pTorn->models[0] != pTorn->whole) {
        sprintf(name, "%s: whole model put aside", pName);
        ExpectPtr(name, pTorn->crush.field_0x4c4[0], pTorn->whole);
        for (i = 0; i < pTorn->models[0]->nvertices; i++) {
            sprintf(name, "%s: vertex %d of the car's half", pName, i);
            ExpectInt(name, pTorn->models[0]->vertices[i].p.v[0] >= 0.25f - ragged, 1);
        }
        for (i = 0; i < pTorn->other_actor.model->nvertices; i++) {
            sprintf(name, "%s: vertex %d of the other half", pName, i);
            ExpectInt(name, pTorn->other_actor.model->vertices[i].p.v[0] <= 0.25f + ragged, 1);
        }
    }
}

/* Invariant: a replay runs over the moment when a car is torn in two, and over its repair, in both directions, for the
 * player's car and for another one. Both functions took the chunk's car_ID for a pointer, so rewinding over a torn car
 * crashed the game. */
static void test_replay_of_a_torn_car(void) {
    static const float plane[4] = { 1.f, 0.f, 0.f, 0.25f };
    static tU8 local_buffer_raw[15000 + C2_PIPE_ALIGNMENT];
    static tU8 record_raw[0x1000 + C2_PIPE_ALIGNMENT];
    static tCar_spec other_car;
    static tTorn_car torn[2];
    tU8* record = ALIGNED_PIPE_BUFFER(record_raw);
    tCar_spec* cars[2];
    tPipe_chunk* chunk;
    int i;
    int welded;

    cars[0] = &gProgram_state.current_car;
    cars[1] = &other_car;
    gProgram_state.AI_vehicles.opponents[0].car_spec = &other_car;
    gLocal_buffer = ALIGNED_PIPE_BUFFER(local_buffer_raw);
    gPipe_buffer_start = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_phys_end = record + 0x1000;
    gPipe_callbacks = gReplay_callbacks;
    gPed_676914 = 0;
    gProgram_state.racing = 1;
    MakeCarToTear(&torn[0], cars[0], 0);
    MakeCarToTear(&torn[1], cars[1], eVehicle_opponent << 8);
    for (i = 0; i < 2; i++) {
        for (welded = 0; welded < 2; welded++) {
            memset(record, 0, 0x1000);
            gPipe_record_ptr = record;
            gPipe_buffer_working_end = record;
            FUN_004c86f0(cars[i]->car_ID, (void*)plane, !welded);
            ExpectInt("torn car session type", ((tPipe_chunk*)record)->type, 0x1b);

            chunk = (tPipe_chunk*)(record + sizeof(tPipe_chunk));
            if (welded) {
                gReplay_callbacks[0x1b].undo(&chunk, NULL);
                ExpectTorn("welded, backwards", &torn[i], 1);
                ExpectTorn("welded, backwards, other car", &torn[!i], 0);
                gReplay_callbacks[0x1b].apply(&chunk);
                ExpectTorn("welded, forwards", &torn[i], 0);
            } else {
                gReplay_callbacks[0x1b].apply(&chunk);
                ExpectTorn("torn, forwards", &torn[i], 1);
                ExpectTorn("torn, forwards, other car", &torn[!i], 0);
                gReplay_callbacks[0x1b].undo(&chunk, NULL);
                ExpectTorn("torn, backwards", &torn[i], 0);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        BrModelRemove(torn[i].whole);
        BrModelFree(torn[i].whole);
    }
    memset(&gProgram_state.current_car, 0, sizeof(gProgram_state.current_car));
    gProgram_state.AI_vehicles.opponents[0].car_spec = NULL;
    gPipe_buffer_start = NULL;
    gPipe_record_ptr = NULL;
    gPipe_buffer_working_end = NULL;
    gPipe_buffer_phys_end = NULL;
    gLocal_buffer = NULL;
    gProgram_state.racing = 0;
}

/* What the counting allocator below has handed out and not got back. */
static int g_live_blocks;

static void* C2_HOOK_CDECL CountedAllocate(br_size_t pSize, br_uint_8 pType) {
    (void)pType;
    g_live_blocks++;
    return calloc(1, pSize);
}

static void C2_HOOK_CDECL CountedFree(void* pBlock) {
    g_live_blocks--;
    free(pBlock);
}

static br_size_t C2_HOOK_CDECL CountedInquire(br_uint_8 pType) {
    (void)pType;
    return 0;
}

static br_uint_32 C2_HOOK_CDECL CountedAlign(br_uint_8 pType) {
    (void)pType;
    return 1;
}

/* Every race sets the replay up and disposes of it. Invariant: that leaves no memory behind, and all races use the
 * same buffer for the recording, as in the original. Regressions: the port kept the 16 KB for crushed cars and got
 * 8 MB of new memory for the recording, for every race. */
static void test_replay_memory_is_given_back(void) {
    static br_allocator counting_allocator = {
        "replay_tests", CountedAllocate, CountedFree, CountedInquire, CountedAlign
    };
    br_allocator* previous;
    tU8* first_buffer;

    gAusterity_mode = 0;
    gNet_mode = eNet_mode_none;
    previous = BrAllocatorSet(&counting_allocator);
    g_live_blocks = 0;

    InitialiseActionReplay();
    first_buffer = gPipe_buffer_start;
    ExpectTrue("a race can be recorded", ARIsActionReplayAvailable() && gCrush_space != NULL && gLocal_buffer != NULL);
    ExpectTrue("the recording has room", gPipe_buffer_phys_end - gPipe_buffer_start >= 0x10000);
    DisposeActionReplay();
    ExpectInt("all memory is given back", g_live_blocks, 0);
    ExpectPtr("no space for crushed cars any more", gCrush_space, NULL);
    ExpectTrue("no recording any more", !ARIsActionReplayAvailable());

    InitialiseActionReplay();
    ExpectPtr("the next race records into the same buffer", gPipe_buffer_start, first_buffer);
    DisposeActionReplay();
    ExpectInt("all memory is given back again", g_live_blocks, 0);

    gNet_mode = eNet_mode_host;
    InitialiseActionReplay();
    ExpectTrue("a network game is not recorded", !ARIsActionReplayAvailable() && gCrush_space == NULL);
    DisposeActionReplay();
    ExpectInt("a network game leaves nothing either", g_live_blocks, 0);
    gNet_mode = eNet_mode_none;
    BrAllocatorSet(previous);
}

extern int C2_HOOK_FASTCALL PipeNonCarObject(tPhysics_object* pCollision_info, void* pUser_data);

/* Invariant: PipeNonCarObject (0x004207a0), called for each moving object while its session is open, adds one
 * chunk with the place of the object to that session. An object that lies still is not recorded. */
static void test_moving_objects_are_recorded(void) {
    static tNon_car_spec non_car;
    static tPhysics_object body;
    br_actor actor;
    tU8* chunk;
    tPipe_chunk_non_car* data;

    memset(&non_car, 0, sizeof(non_car));
    memset(&body, 0, sizeof(body));
    memset(&actor, 0, sizeof(actor));
    non_car.car_ID = 0x305;
    actor.type_data = &non_car;
    BrMatrix34Translate(&actor.t.t.mat, 1.f, 2.f, 3.f);
    body.actor = &actor;
    body.owner = &non_car;

    chunk = BeginPipeSession(ePipe_chunk_non_car);
    PipeNonCarObject(&body, NULL);
    ExpectOneChunk("moving object", chunk, ePipe_chunk_non_car);
    ExpectInt("its number", (long long)*(uintptr_t*)chunk, 0x305);
    data = (tPipe_chunk_non_car*)(chunk + sizeof(uintptr_t));
    ExpectTrue("its actor", data->actor == &actor);
    ExpectNear("its place", data->matrix.m[3][2], 3.0, 0.0);

    BeginPipeSession(ePipe_chunk_non_car);
    body.disable_move_rotate = 1;
    PipeNonCarObject(&body, NULL);
    ExpectInt("an object at rest is left out", (int)((tPipe_chunk*)gLocal_buffer)->count, 0);
    ExpectInt("the object knows that it rests", ((tU8*)&non_car)[0xfc], 1);
    gProgram_state.racing = 0;
}

/* Starts a recording as a race does: the sessions go to the returned memory, one after the other. */
static tU8* BeginRecording(void) {
    static tU8 local_buffer_raw[15000 + C2_PIPE_ALIGNMENT];
    static tU8 record_raw[0x1000 + C2_PIPE_ALIGNMENT];
    tU8* record = ALIGNED_PIPE_BUFFER(record_raw);

    memset(record, 0, 0x1000);
    gLocal_buffer = ALIGNED_PIPE_BUFFER(local_buffer_raw);
    gPipe_buffer_start = gPipe_record_ptr = gPipe_buffer_working_end = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_phys_end = record + 0x1000;
    gPipe_callbacks = gReplay_callbacks;
    gAction_replay_mode = 0; /* nothing is recorded while a replay is on */
    gProgram_state.racing = 1;
    return record;
}

/* Leaves the recorder as it is before a race. */
static void EndRecording(void) {
    gPipe_buffer_start = gPipe_record_ptr = gPipe_play_ptr = gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = gPipe_buffer_phys_end = NULL;
    gLocal_buffer = NULL;
    gMr_chunky = NULL;
    gProgram_state.racing = 0;
}

extern tU32 gLast_replay_frame_time;
extern tU32 gLast_tick_count;
extern tU32 gFrame_period;
extern tU32 gLost_time;
extern float gReplay_rate;
extern int C2_HOOK_FASTCALL GetPipeCarStateAtTime(tS32 pOffset, tS32* pMode, br_scalar* pTowards, uintptr_t* pData, tS32* pTime);

/* Ends a recorded frame at pTime (ms). */
static void RecordFrameEnd(tU32 pTime) {
    gLast_tick_count = pTime;
    gFrame_period = gLost_time = 0;
    PipeSingleFrameFinish();
}

/* Invariant: the replay's camera for incidents finds the next one in the direction of the replay, however many
 * recorded frames away: GetPipeCarStateAtTime (0x004c6c90) searches with ARScanBuffer (0x00402e10), which without a
 * check of the time goes on to the end of the recording. It used to give up after one session. */
static void test_replay_finds_the_next_incident(void) {
    static tCar_spec car;
    br_vector3 where = { { 1.f, 2.f, 3.f } };
    tU8* middle = NULL;
    uintptr_t data[4];
    br_scalar force;
    tS32 mode;
    tS32 time;
    int frame;

    BeginRecording();
    memset(&car, 0, sizeof(car));
    /* Ten frames of 40 ms. The player's own car (number 0) has an accident in the second and in the eighth. */
    for (frame = 1; frame <= 10; frame++) {
        if (frame == 2 || frame == 8) {
            PipeSingleCarIncident(&car, &where, (float)frame);
        }
        if (frame == 6) {
            middle = gPipe_record_ptr;
        }
        RecordFrameEnd(1000 + 40 * frame);
    }

    gAction_replay_mode = 1; /* the time is that of the replay */
    gPipe_play_ptr = middle;
    gLast_replay_frame_time = 1000 + 40 * 5;
    gReplay_rate = 1.f;
    ExpectTrue("forwards: found", GetPipeCarStateAtTime(-1, &mode, &force, data, &time) != 0);
    ExpectInt("a car", mode, 1);
    ExpectNear("the one in the eighth frame", force, 8.0, 0.0);
    ExpectInt("two frames ahead", time, 80);
    ExpectTrue("which car", data[0] == (uintptr_t)&gProgram_state.current_car);

    gReplay_rate = -1.f;
    ExpectTrue("backwards: found", GetPipeCarStateAtTime(-1, &mode, &force, data, &time) != 0);
    ExpectNear("the one in the second frame", force, 2.0, 0.0);
    ExpectTrue("behind", time < 0);

    gPipe_play_ptr = gPipe_record_ptr;
    gLast_replay_frame_time = 1000 + 40 * 10;
    ExpectTrue("from the end: found", GetPipeCarStateAtTime(-1, &mode, &force, data, &time) != 0);
    ExpectNear("the last one", force, 8.0, 0.0);
    gReplay_rate = 1.f;
    gPipe_play_ptr = middle;
    gLast_replay_frame_time = 1000 + 40 * 5;
    ExpectInt("none so far ahead", GetPipeCarStateAtTime(81, &mode, &force, data, &time), 0);

    gReplay_rate = 0.f;
    gAction_replay_mode = 0;
    EndRecording();
}

extern tSmoke_column gSmoke_column[10];
extern br_pixelmap* gFlame_map[20];
extern void C2_HOOK_FASTCALL FlameAnimate(int pColumn, const br_vector3* pPos, tU32 pTime);

/* Invariant: the flames of a burning car are recorded with their own size, both when one goes out and when one starts
 * (FlameAnimate, 0x004fbdd0). The scales used to go to the recorder as whole numbers through another function type,
 * which works only where both are passed the same way (32-bit x86): elsewhere the replay drew flames as big as houses.
 * The original records the horizontal scale in the place of all four numbers (0x004c70f0). */
static void test_flames_keep_their_size_in_the_replay(void) {
    static br_actor actors[4];
    static br_material material;
    static br_pixelmap map;
    tU8* record;
    tSmoke_column* column = &gSmoke_column[2];
    br_vector3 pos = { { 1.f, 2.f, 3.f } };
    tU8* data;
    float value;
    int i;
    int k;

    record = BeginRecording();
    memset(actors, 0, sizeof(actors));
    memset(column, 0, sizeof(*column));
    column->flame_actor = &actors[0];
    column->lifetime = 1000;
    actors[0].children = &actors[1];
    for (i = 0; i < 3; i++) {
        actors[1 + i].next = i < 2 ? &actors[2 + i] : NULL;
        actors[1 + i].material = &material;
        column->scale_x[i] = .001f * (float)(i + 1);
        column->scale_y[i] = 7.f;
        column->offset_x[i] = 8.f;
        column->offset_z[i] = 9.f;
        gFlame_map[i] = &map;
    }
    column->frame_count[0] = 19;  /* goes out now */
    column->frame_count[1] = -1;  /* starts now */
    column->frame_count[2] = -4;  /* waits */

    FlameAnimate(2, &pos, 1);

    data = record;
    for (i = 0; i < 2; i++) {
        ExpectInt("a flame", (int)((tPipe_chunk*)data)->type, 18);
        ExpectInt("which one", (int)*(uintptr_t*)(data + offsetof(tPipe_chunk, data)), (2 << 4) + i);
        for (k = 0; k < 4; k++) {
            memcpy(&value, PIPE_CHUNK_DATA(data + offsetof(tPipe_chunk, data)) + 4 + 4 * k, sizeof(value));
            ExpectNear("its scale", value, .001 * (i + 1), 1e-9);
        }
        data += LengthOfSession((tPipe_chunk*)data);
    }
    ExpectTrue("nothing else recorded", data == gPipe_record_ptr);

    memset(column, 0, sizeof(*column));
    memset(gFlame_map, 0, sizeof(gFlame_map));
    EndRecording();
}

extern int gPed_move_fsm[118][7];
extern void C2_HOOK_FASTCALL SetPedMove(tPedestrian* pPed, int pAction, int pWalk_speed_factor, int pArg4, int pArg5, int pArg6, int pArg7);

/* Invariant: a pedestrian that has no move yet (-1, as BuildPedestrian leaves it) gets its first one without a look at
 * what lies in front of the list of moves, and the replay records that there was none (SetPedMove, 0x004cbcd0). */
static void test_first_move_of_a_pedestrian(void) {
    tU8* record;
    static tPedestrian ped;
    static tPed_character_instance character;
    static tPed_personality personality;
    static tPed_form form;
    tPed_form_move moves[2];
    tPipe_ped_move_data* recorded;
    int move;

    memset(moves, 0, sizeof(moves));
    moves[0].id = 77; /* in front of the list */
    form.moves = &moves[1];
    form.count_moves = 0;
    personality.form = &form;
    character.personality = &personality;
    character.field_0x4 = -1;
    character.field_0x7 = -1;
    ped.character = &character;
    /* a move that nobody has and that stands for none */
    for (move = 0; move < (int)(sizeof(gPed_move_fsm) / sizeof(gPed_move_fsm[0])) - 1 && gPed_move_fsm[move][1] != -1; move++) {
    }
    ExpectInt("a move without another in its place", gPed_move_fsm[move][1], -1);

    record = BeginRecording();
    SetPedMove(&ped, move, 0, 0, 0, 0, -1);
    recorded = (tPipe_ped_move_data*)PIPE_CHUNK_DATA(record + offsetof(tPipe_chunk, data));
    ExpectInt("one move recorded", (int)((tPipe_chunk*)record)->count, 1);
    ExpectInt("no move before", recorded->original_move_id, -1);

    EndRecording();
}

extern tProximity_ray gProximity_rays[20];

/* Invariant: a race starts without the rays of the last one: ResetProxRay (0x004d61f0) clears the start time of all, which
 * says that a ray is free. */
static void test_proximity_rays_are_cleared(void) {
    int i;

    for (i = 0; i < 20; i++) {
        gProximity_rays[i].start_time = 1000 + i;
    }
    ResetProxRay();
    for (i = 0; i < 20; i++) {
        ExpectInt("free", (int)gProximity_rays[i].start_time, 0);
    }
}

extern tCrush_info_buffer gDetached_bit_crush_info_buffer;
extern int gNum_active_non_cars;
extern tU16 gNext_crush_actor_id;
extern br_actor* gNon_track_actor;
extern tPhysics_object* C2_HOOK_FASTCALL DetachBit(tCar_spec* pCar, br_actor* pActor, br_bounds3* pBounds);

/* Invariant: a part that comes off a car is written into the replay by its own number, by which the replay finds it, not by
 * the number of the car (DetachBit, 0x00433350). */
static void test_replay_knows_a_lost_part(void) {
    static tU8 local_buffer_raw[15000 + C2_PIPE_ALIGNMENT];
    static tU8 record_raw[0x4000 + C2_PIPE_ALIGNMENT];
    static tCar_spec car;
    static tCar_crush_spec crush_spec;
    static tCar_crush_buffer_entry crush_data;
    static tCar_crush_detach_data detach_data;
    static tUser_crush_data body_user;
    static tUser_crush_data part_user;
    static br_model body_model;
    static br_model part_model;
    static v11model part_prepared;
    static br_vertex vertices[1];
    static tPhysics_object car_body;
    static tPhysics_object part_body;
    static tPhysics_shape shape;
    static tCrush_info info;
    tCrush_info_buffer saved_buffer = gDetached_bit_crush_info_buffer;
    br_actor* saved_non_track = gNon_track_actor;
    int saved_count = gNum_active_non_cars;
    int saved_id = gNext_crush_actor_id;
    char name[] = "PART.ACT";
    br_actor* body = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    br_actor* part = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    tU8* record = ALIGNED_PIPE_BUFFER(record_raw);
    br_bounds3 bounds;

    gLocal_buffer = ALIGNED_PIPE_BUFFER(local_buffer_raw);
    gPipe_buffer_start = record;
    gPipe_record_ptr = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = record;
    gPipe_buffer_phys_end = record + 0x4000;
    gPipe_callbacks = gReplay_callbacks;
    gPed_676914 = 0;
    gProgram_state.racing = 1;

    gNon_track_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrActorAdd(gNon_track_actor, body);
    BrActorAdd(body, part);
    part->identifier = name;
    body_model.vertices = vertices;
    body_user.models[0] = &body_model;
    body->user = &body_user;
    crush_data.detach_data = &detach_data;
    part_model.prepared = &part_prepared;
    part_user.models[0] = &part_model;
    part_user.crush_data = &crush_data;
    part->user = &part_user;
    car.car_ID = 0x203;
    car.car_crush_spec = &crush_spec;
    car.collision_info = &car_body;
    car_body.actor = body;
    part_body.shape = &shape;
    info.collision_object = &part_body;
    gDetached_bit_crush_info_buffer.crush_infos = &info;
    gDetached_bit_crush_info_buffer.capacity = 1;
    gNext_crush_actor_id = 12345;
    gNum_active_non_cars = 99; /* it is not simulated here */
    BrVector3Set(&bounds.min, -1.f, -1.f, -1.f);
    BrVector3Set(&bounds.max, 1.f, 1.f, 1.f);

    ExpectPtr("comes off", DetachBit(&car, part, &bounds), &part_body);
    {
        int found = 0;
        tU8* p = record;

        while (p < gPipe_record_ptr) {
            tPipe_chunk* session = (tPipe_chunk*)p;
            tU8* chunk = p + sizeof(tPipe_chunk);

            if (session->type == ePipe_chunk_non_car) {
                ExpectInt("its own number", (int)*(uintptr_t*)chunk, 12345);
                found++;
            }
            p = chunk + LengthOfChunk(chunk, session->type) + C2_PIPE_TRAILER_SIZE;
        }
        ExpectInt("written once", found, 1);
    }

    gPipe_buffer_start = NULL;
    gPipe_record_ptr = NULL;
    gPipe_buffer_working_end = NULL;
    gPipe_buffer_phys_end = NULL;
    gLocal_buffer = NULL;
    gDetached_bit_crush_info_buffer = saved_buffer;
    gNon_track_actor = saved_non_track;
    gNum_active_non_cars = saved_count;
    gNext_crush_actor_id = saved_id;
}

extern void C2_HOOK_FASTCALL AddCarToPipingSession(int pCar_id, br_matrix34* pMatrix, br_vector3* pV, float pSpeedo_speed, float pRevs, int pGear, int pFrame_collision_flag, undefined4 pArg7);

/* Invariant: a car's record in the replay ends with the last value it is given, tCar_spec.field_0x18cc, which the replay
 * puts back (AddCarToPipingSession, part of PipeCarPositions, 0x004c6640). In the port the flags were there a second time. */
static void test_replay_keeps_the_last_value_of_a_car(void) {
    extern void C2_HOOK_FASTCALL ARStartPipingSession(tPipe_chunk_type pType);
    extern void C2_HOOK_FASTCALL AREndPipingSession(void);
    static tU8 local_buffer_raw[15000 + C2_PIPE_ALIGNMENT];
    static tU8 record_raw[0x1000 + C2_PIPE_ALIGNMENT];
    tU8* record = ALIGNED_PIPE_BUFFER(record_raw);
    /* the owner comes first */
    const tPipe_car_chunk* chunk = (const tPipe_car_chunk*)(record + sizeof(tPipe_chunk) + sizeof(uintptr_t));
    br_matrix34 mat;
    br_vector3 v = { { 1.f, 2.f, 3.f } };

    BrMatrix34Identity(&mat);
    gLocal_buffer = ALIGNED_PIPE_BUFFER(local_buffer_raw);
    gPipe_buffer_start = record;
    gPipe_record_ptr = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = record;
    gPipe_buffer_phys_end = record + 0x1000;
    gPipe_callbacks = gReplay_callbacks;
    gPed_676914 = 0;
    gProgram_state.racing = 1;

    ARStartPipingSession(ePipe_chunk_car);
    AddCarToPipingSession(0x201, &mat, &v, 0.f, 3000.f, 2, 1, 0x12345);
    AREndPipingSession();
    ExpectInt("a car", ((tPipe_chunk*)record)->type, ePipe_chunk_car);
    ExpectInt("the last value", chunk->field_0x40, 0x12345);

    gPipe_buffer_start = NULL;
    gPipe_record_ptr = NULL;
    gPipe_buffer_working_end = NULL;
    gPipe_buffer_phys_end = NULL;
    gLocal_buffer = NULL;
}

static const tC2_test g_tests[] = {

    C2_TEST(replay_chunk_lengths),
    C2_TEST(replay_chunk_round_trip),
    C2_TEST(replay_single_session),
    C2_TEST(replay_apply_car_pos),
    C2_TEST(replay_check_car_pos),
    C2_TEST(find_next_chunk),
    C2_TEST(pipe_sessions_aligned),
    C2_TEST(replay_powerup_respawn_worker),
    C2_TEST(replay_of_a_torn_car),
    C2_TEST(replay_memory_is_given_back),
    C2_TEST(moving_objects_are_recorded),
    C2_TEST(replay_finds_the_next_incident),
    C2_TEST(flames_keep_their_size_in_the_replay),
    C2_TEST(first_move_of_a_pedestrian),
    C2_TEST(proximity_rays_are_cleared),
    C2_TEST(replay_knows_a_lost_part),
    C2_TEST(replay_keeps_the_last_value_of_a_car),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    return C2_RUN_TESTS("replay", g_tests, argc, argv, NULL);
}
