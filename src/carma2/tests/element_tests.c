#include "car.h"
#include "opponent.h"
#include "smashing.h"
#include "sound.h"
#include "piping.h"
#include "globvars.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int gNumber_of_powerups;
extern int gAmbient_sound;
extern br_scalar gFloat_005896d4;
extern const br_scalar gFloat_00589800;

static int g_failed;

static void expect_int(const char* name, int got, int want) {
    if (got != want) {
        printf("FAIL %s: got %d, want %d\n", name, got, want);
        g_failed = 1;
    }
}

static void expect_near(const char* name, float got, float want) {
    float d;

    d = got - want;
    if (d < 0.f) {
        d = -d;
    }
    if (d > 0.0001f) {
        printf("FAIL %s: got %f, want %f\n", name, got, want);
        g_failed = 1;
    }
}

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
    expect_int("pickup 68", ActorCollectibleIndex(placed), 68);

    child = ActorNamed(NULL);
    child->parent = placed;
    expect_int("pickup on parent", ActorCollectibleIndex(child), 68);

    pickup[2] = '9';
    pickup[3] = '9';
    expect_int("index past the table", ActorCollectibleIndex(placed), -1);

    memcpy(model, "&68POWERUP1.ACT", 16);
    ordinary = ActorNamed(model);
    expect_int("model file is not a placed pickup", ActorCollectibleIndex(ordinary), -1);
    expect_int("null actor", ActorCollectibleIndex(NULL), -1);

    free(child);
    free(placed);
    free(ordinary);
}

static void test_skid(void) {
    tCar_spec* car;
    tPhysics_object* collision;
    tFace_ref* face;
    br_material material;
    br_pixelmap map;
    tFace_ref* faces[1];
    float scale;
    float want_x;
    float want_z;

    car = calloc(1, sizeof(*car));
    collision = calloc(1, sizeof(*collision));
    face = calloc(1, sizeof(*face));
    car->collision_info = collision;
    BrMatrix34Identity(&collision->transform_matrix);
    car->wpos[0].v[0] = 1.f;
    car->wpos[0].v[1] = 4.f;
    car->wpos[0].v[2] = 2.f;
    car->oldd[0] = 1.f;
    face->normal.v[1] = 1.f;
    faces[0] = NULL;
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("null face records nothing", car->new_skidding, 0);

    memset(&material, 0, sizeof(material));
    memset(&map, 0, sizeof(map));
    map.type = 0x12;
    material.colour_map = &map;
    face->material = &material;
    faces[0] = face;
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("alpha map is not a skid", car->new_skidding, 0);

    material.colour_map = NULL;
    material.identifier = "XXXXX|XXXXX";
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("smashable material is not a skid", car->new_skidding, 0);

    material.identifier = "ROAD";
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("grounded wheel sets skid bit 0", car->new_skidding, 1);
    scale = gFloat_005896d4;
    want_x = (1.f - gFloat_00589800) * scale;
    want_z = 2.f * scale;
    expect_near("skid x", car->special_start[0].v[0], want_x);
    expect_near("skid dropped onto the face", car->special_start[0].v[1], 0.f);
    expect_near("skid z", car->special_start[0].v[2], want_z);

    car->wpos[0].v[0] = 50.f;
    ConditionallyNoteSkid(car, faces, 0);
    expect_near("second note keeps the first point", car->special_start[0].v[0], want_x);

    free(face);
    free(collision);
    free(car);
}

static void test_pursue_start(void) {
    tOpponent_spec* opponent;
    tCar_spec* car;

    opponent = calloc(1, sizeof(*opponent));
    car = calloc(1, sizeof(*car));
    memcpy(car->driver_name, "Test", 5);
    opponent->car_spec = car;
    ProcessPursueAndTwat(opponent, ePOC_start);
    expect_int("chase starts undecided", opponent->pursue_car_data.state, ePCS_what_now);
    expect_int("direct line has one section", opponent->pursue_car_data.direct_line_nodes[0].number_of_sections, 1);
    expect_int("direct line section id", opponent->pursue_car_data.direct_line_nodes[0].sections[0], 10000);
    expect_near("direct line width", opponent->pursue_car_data.direct_line_section.width, 0.5f);
    free(car);
    free(opponent);
}

static void test_env_sound_off(void) {
    gAmbient_sound = 0;
    DoEnvSound(NULL, NULL, kSoundFx_Saturated, NULL, 0.f, NULL);
    gAmbient_sound = 1;
    DoEnvSound(NULL, NULL, kSoundFx_None, NULL, 0.f, NULL);
    gAmbient_sound = 0;
}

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
extern int C2_HOOK_FASTCALL CalcShrapnelLength(tPipe_chunk* pChunk);

static tU8 g_pipe_space[0x4000];

/* A pointer value that loses its top half if anything on the way keeps it in 32 bits. */
static void* FakePointer(uintptr_t pTag) {
#if UINTPTR_MAX > 0xffffffffu
    return (void*)(uintptr_t)(0x0000123400000000ull | pTag);
#else
    return (void*)(uintptr_t)(0x10000000u | pTag);
#endif
}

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
    expect_int(name, (int)((tPipe_chunk*)gLocal_buffer)->count, 1);
    sprintf(name, "%s length", pName);
    expect_int(name, (int)(gMr_chunky - pChunk), LengthOfChunk(pChunk, pType));
}

static void expect_ptr(const char* pName, const void* pGot, const void* pWant) {
    if (pGot != pWant) {
        printf("FAIL %s: got %p, want %p\n", pName, pGot, pWant);
        g_failed = 1;
    }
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
            expect_int(name, (int)gReplay_callbacks[i].length, (int)x86_lengths[i]);
        } else if (gReplay_callbacks[i].length < x86_lengths[i]) {
            expect_int(name, (int)gReplay_callbacks[i].length, (int)x86_lengths[i]);
        }
    }
    /* The ped incident chunk keeps two pointers after its first word (GetPipeCarStateAtTime). */
    expect_int("ped incident fits", gReplay_callbacks[1].length >= sizeof(tPipe_ped_incident), 1);
    expect_int("explosion fits", gReplay_callbacks[31].length == sizeof(tExplosion), 1);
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
    actor.parent = FakePointer(0x10);
    BrMatrix34Identity(&mat);
    mat.m[3][0] = 1.5f;
    actor.t.t.mat = mat;
    BrVector3Set(&pos, 1.f, 2.f, 3.f);

    chunk = BeginPipeSession(0x19);
    FUN_004c75b0((uintptr_t)FakePointer(0x20), &actor);
    ExpectOneChunk("relink", chunk, 0x19);
    expect_ptr("relink actor", ((tPipe_chunk_relink*)chunk)->actor, &actor);
    expect_ptr("relink old parent", ((tPipe_chunk_relink*)chunk)->field_0x8, FakePointer(0x10));
    expect_ptr("relink new parent", ((tPipe_chunk_relink*)chunk)->field_0xc, FakePointer(0x20));

    chunk = BeginPipeSession(ePipe_chunk_flap_bits);
    AddFlapToPipingSession(FakePointer(0x30), 1234);
    ExpectOneChunk("flap", chunk, ePipe_chunk_flap_bits);
    expect_ptr("flap actor", ((tPipe_chunk_flap*)chunk)->field_0x4, FakePointer(0x30));
    expect_int("flap angle", ((tPipe_chunk_flap*)chunk)->field_0x8, 1234);

    chunk = BeginPipeSession(ePipe_chunk_unk_22);
    FUN_004c7500(7, &mat, FakePointer(0x40));
    ExpectOneChunk("skid", chunk, ePipe_chunk_unk_22);
    expect_int("skid num", (int)((tPipe_chunk_skid_adjust*)chunk)->skid_num, 7);
    expect_near("skid matrix", ((tPipe_chunk_skid_adjust*)chunk)->matrix.m[3][0], 1.5f);
    expect_ptr("skid material", ((tPipe_chunk_skid_adjust*)chunk)->material, FakePointer(0x40));

    chunk = BeginPipeSession(ePipe_chunk_shrapnel);
    AddShrapnelToPipingSession(0x8003, &pos, 77, FakePointer(0x50));
    ExpectOneChunk("shrapnel", chunk, ePipe_chunk_shrapnel);
    expect_ptr("shrapnel material", ((tPipe_chunk_shrapnel_replay*)chunk)->field_0x14, FakePointer(0x50));
    expect_int("shrapnel age", ((tPipe_chunk_shrapnel_replay*)chunk)->field_0x10, 77);
    chunk = BeginPipeSession(ePipe_chunk_shrapnel);
    AddShrapnelToPipingSession(3, &pos, 0, NULL);
    ExpectOneChunk("shrapnel short", chunk, ePipe_chunk_shrapnel);
    expect_near("shrapnel pos", ((br_vector3*)((tPipe_chunk_shrapnel_replay*)chunk)->field_0x4)->v[2], 3.f);

    chunk = BeginPipeSession(ePipe_chunk_repulse_ray);
    AddRepulseRayToPipingSession(2, FakePointer(0x60), FakePointer(0x70), 999);
    ExpectOneChunk("repulse", chunk, ePipe_chunk_repulse_ray);
    expect_ptr("repulse origin", ((tPipe_chunk_repulse_ray_replay*)chunk)->origin, FakePointer(0x60));
    expect_ptr("repulse victim", ((tPipe_chunk_repulse_ray_replay*)chunk)->victim, FakePointer(0x70));
    expect_int("repulse time", (int)((tPipe_chunk_repulse_ray_replay*)chunk)->time, 999);

    chunk = BeginPipeSession(ePipe_chunk_non_car);
    AddNonCarActorToPipingSession(5, &actor);
    ExpectOneChunk("non car", chunk, ePipe_chunk_non_car);
    expect_ptr("non car actor", ((tPipe_chunk_non_car_replay*)chunk)->field_0x4, &actor);
    expect_near("non car matrix", ((tPipe_chunk_non_car_replay*)chunk)->field_0x8.m[3][0], 1.5f);

    for (i = 0; i < 7; i++) {
        BrVector3Set(&positions[i], (float)i, 0.f, 0.f);
    }
    chunk = BeginPipeSession(ePipe_chunk_burning_ped);
    AddBurningPedToSession(1, FakePointer(0x80), positions);
    ExpectOneChunk("napalm", chunk, ePipe_chunk_burning_ped);
    expect_ptr("napalm ped", ((tPipe_chunk_napalm_bolt*)chunk)->field_0x4, FakePointer(0x80));
    expect_near("napalm last position", ((tPipe_chunk_napalm_bolt*)chunk)->field_0x8[6].v[0], 6.f);

    chunk = BeginPipeSession(0x10);
    FUN_004c71e0(4, &mat, 0x40000000u /* 2.0f */, 0, 11, 22, FakePointer(0x90), &pos, FakePointer(0xa0));
    ExpectOneChunk("oil", chunk, 0x10);
    expect_near("oil full size", ((tPipe_chunk_oil_spill*)chunk)->field_0x34, 2.f);
    expect_int("oil spill time", (int)((tPipe_chunk_oil_spill*)chunk)->field_0x3c, 11);
    expect_near("oil pos", ((tPipe_chunk_oil_spill*)chunk)->field_0x48.v[1], 2.f);
    expect_ptr("oil car", ((tPipe_chunk_oil_spill*)chunk)->field_0x44, FakePointer(0x90));
    expect_ptr("oil pixelmap", ((tPipe_chunk_oil_spill*)chunk)->field_0x54, FakePointer(0xa0));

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

    PipeSingleFlap(FakePointer(0x30), 1234);

    chunk = record + sizeof(tPipe_chunk);
    expect_int("single session type", ((tPipe_chunk*)record)->type, ePipe_chunk_flap_bits);
    expect_int("single session count", (int)((tPipe_chunk*)record)->count, 1);
    expect_ptr("single owner", (void*)((tPipe_chunk_flap*)chunk)->field_0x0, FakePointer(0x30));
    expect_ptr("single flap actor", ((tPipe_chunk_flap*)chunk)->field_0x4, FakePointer(0x30));
    expect_int("single flap angle", ((tPipe_chunk_flap*)chunk)->field_0x8, 1234);
    expect_int("single session length", (int)(gPipe_record_ptr - record),
        (int)(sizeof(tPipe_chunk) + LengthOfChunk(chunk, ePipe_chunk_flap_bits) + sizeof(tS16)));

    /* Invariant: the shrapnel shower recorder keeps the full spec, actor and smashed-part pointers (it took them as
     * undefined4, so on x64 the replay read a truncated spec and crashed in WorkerShrapnelShower). */
    memset(record, 0, sizeof(record));
    gPipe_record_ptr = record;
    gPipe_buffer_working_end = record;
    PipeSingleShrapnelShower(7, 100, 5, (uintptr_t)FakePointer(0x70), NULL, NULL, 0.f, NULL, NULL, FakePointer(0x40), NULL,
        FakePointer(0x50), NULL, NULL, NULL);
    expect_int("shower type", ((tPipe_chunk*)record)->type, 0x1e);
    expect_ptr("shower spec", ((tPipe_chunk_shrapnel_shower*)chunk)->field_0x84, FakePointer(0x40));
    expect_ptr("shower actor", ((tPipe_chunk_shrapnel_shower*)chunk)->field_0x50, FakePointer(0x50));
    expect_ptr("shower part", (void*)((tPipe_chunk_shrapnel_shower*)chunk)->field_0x4, FakePointer(0x70));
    expect_int("shower seed", (int)((tPipe_chunk_shrapnel_shower*)chunk)->field_0x44, 5);
    expect_int("shower time", (int)((tPipe_chunk_shrapnel_shower*)chunk)->field_0x48, 100);

    /* Invariant: the ped dismember recorder keeps the whole ped pointer as owner (it took an int, so on
     * x64 UndoPedDismember dereferenced a truncated ped and crashed). */
    {
        extern void C2_HOOK_FASTCALL FUN_004c8bf0(uintptr_t pId, tU8 pValue_1, char pValue_2, char pValue_3);
        tPipe_chunk_ped_dismember* d = (tPipe_chunk_ped_dismember*)chunk;

        memset(record, 0, sizeof(record));
        gPipe_record_ptr = record;
        gPipe_buffer_working_end = record;
        FUN_004c8bf0((uintptr_t)FakePointer(0x60), 7, 3, -2);
        expect_int("dismember type", ((tPipe_chunk*)record)->type, 44);
        expect_ptr("dismember ped", (void*)d->field_0x0, FakePointer(0x60));
        expect_int("dismember bone", d->field_0x4, 7);
        expect_int("dismember prev", d->field_0x6, 3);
        expect_int("dismember field_0x7", d->field_0x7, -2);
    }

    gPipe_buffer_start = NULL;
    gPipe_record_ptr = NULL;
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

    expect_near("apply car pos x", car->pos.v[0], 10.1f);
    expect_near("apply car pos y", car->pos.v[1], 20.2f);
    expect_near("apply car pos z", car->pos.v[2], 30.3f);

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

    expect_near("check car pos x", gCar_pos.v[0], 10.1f);
    expect_near("check car pos y", gCar_pos.v[1], 20.2f);
    expect_near("check car pos z", gCar_pos.v[2], 30.3f);

    gPipe_play_ptr = saved_play;
    gPipe_record_ptr = saved_record;
    gReplay_rate = 0.f;
    gCar_ptr = NULL;
}

int main(void) {
    test_collectible_index();
    test_skid();
    test_pursue_start();
    test_env_sound_off();
    test_replay_chunk_lengths();
    test_replay_chunk_round_trip();
    test_replay_single_session();
    test_replay_apply_car_pos();
    test_replay_check_car_pos();
    if (g_failed) {
        printf("element tests failed\n");
        return 1;
    }
    printf("element tests passed\n");
    return 0;
}
