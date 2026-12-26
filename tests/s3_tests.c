/* S3 audio engine and DRS3 dispatch unit tests (c2_s3_tests).
 *
 * WS-P3-F Wave 4 Batch 2: the pure/near-pure leaves of s3/src/3d.c, audio.c, sample.c, resource.c and the
 * dispatch leaves of game/sound.c. Runs without game data, a window or an audio device: the SDL3 PDS3* backend
 * tolerates channels that have no voice/stream, which is all these tests create.
 *
 * Each test states the invariant it pins. Where the ported C intentionally differs from the original asm
 * (documented next to the code), the test pins the C behaviour; the x86-only benches at the bottom compare the C
 * with the original asm directly.
 */
#include "carpocalypse2_types.h"
#include "drmem.h"
#include "globvars.h"
#include "sound.h"
#include "test_harness.h"

#include <brender/brender.h>
#include <s3/s3.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* S3 internals the headers do not expose (or expose under a different calling convention). */
extern int gS3_enabled;
extern int gS3_CDA_enabled;
extern tS3_state gS3_state;
extern tS3_channel gS3_channel_template;
extern tS3_channel* gS3_unbound_channels;
extern tS3_channel* gS3_last_unbound_channel;
extern br_uint_32 gS3_tag_seed;
extern br_uint_32 gS3_last_service_time;
extern br_uint_32 gS3_last_service_time_spatial;
extern int gS3_delta_time;
extern int gS3_inside_cockpit;
extern int gS3_effects_enabled;
extern tS3_sample_filter gS3_sample_filter_func;
extern tS3_sample_filter gS3_sample_filter_disable_func;
extern tS3_error_codes gS3_last_error;
extern float gFLOAT_006b2c6c;
extern float gFLOAT_006b2c4c;
extern float gFLOAT_006b2c68;
extern br_vector3 gS3_listener_position_now;
extern br_vector3 gS3_listener_vel_now;
extern br_vector3 gS3_listener_left_now;
extern br_vector3 gS3_listener_position_old;
extern br_vector3* gS3_listener_pos_ptr;
extern br_vector3* gS3_listener_vel_ptr;
extern br_vector3* gS3_listener_left_ptr;
extern int gS3_listener_pos_is_brender;
extern int gS3_listener_vel_is_brender;
extern int gS3_listener_left_is_brender;
extern int gSound_enabled;
extern tS3_outlet* gIndexed_outlets[7];

extern void C2_HOOK_FASTCALL S3UpdateListenerVectors(void);
extern int C2_HOOK_FASTCALL S3Calculate3D(tS3_channel* pChannel, int pAmbient);
extern int C2_HOOK_FASTCALL S3UpdateSourcePosition(tS3_sound_source* pSource);
extern void C2_HOOK_FASTCALL S3BindListenerPosition(tS3_vector3* pos);
extern void C2_HOOK_FASTCALL S3BindListenerPositionBRender(br_vector3* pos);
extern tS3_channel* C2_HOOK_FASTCALL S3GetChannelForTag(int pTag);
extern tS3_channel* C2_HOOK_FASTCALL S3AllocateChannel(tS3_outlet* pOutlet, int pPriority);
extern void C2_HOOK_FASTCALL S3CalculateRandomizedFields(tS3_channel* chan, tS3_descriptor* desc);
extern int C2_HOOK_FASTCALL S3CalculatePriority(int pPriority, int pVolumeFactor);
extern int C2_HOOK_FASTCALL S3GenerateTag(tS3_outlet* outlet);
extern int C2_HOOK_FASTCALL S3UnbindChannels(tS3_outlet* pOutlet);
extern int C2_HOOK_FASTCALL S3FreeUnboundChannels(void);
extern int C2_HOOK_FASTCALL S3CountActiveChannels(tS3_outlet* pOutlet);
extern int C2_HOOK_FASTCALL S3ServiceChannel(tS3_channel* pChannel);
extern int C2_HOOK_FASTCALL S3StopCDAChannel(tS3_channel* pChannel);
extern tS3_sound_source* C2_HOOK_FASTCALL S3CreateSoundSourceInternal(void* pPosition, void* pVelocity, tS3_outlet* pBound_outlet);
extern double C2_HOOK_STDCALL S3FRandomBetween(double pMin, double pMax);
extern double C2_HOOK_STDCALL S3FRandomBetween2(double pMin, double pMax);
extern int C2_HOOK_FASTCALL S3IRandomBetween(int pMin, int pMax, int pDefault);
extern int C2_HOOK_FASTCALL S3IRandomBetween__dup(int pMin, int pMax, int pDefault);
extern int C2_HOOK_FASTCALL S3IRandomBetweenLog(int pMin, int pMax, int pDefault);
extern int C2_HOOK_FASTCALL S3ExecuteSampleFilterFuncs(tS3_channel* pChannel);
extern int C2_HOOK_FASTCALL S3SetSampleFilterCallbacks(tS3_sample_filter pEnable, tS3_sample_filter pDisable);
extern void C2_HOOK_FASTCALL S3SoundBankReaderSkipWhitespace(tS3_soundbank_read_ctx* pContext);
extern int C2_HOOK_FASTCALL S3SoundBankReadEntry(tS3_soundbank_read_ctx* pContext, const char* pDir_name, int pLow_memory_mode);
extern int C2_HOOK_FASTCALL S3SoundBankReaderReadFilename(char** pPath, tS3_soundbank_read_ctx* pContext, const char* pDir_name);
extern tS3_descriptor* C2_HOOK_FASTCALL S3CreateDescriptor(void);
extern tS3_error_codes C2_HOOK_FASTCALL S3LoadSample(int pSample_id);
extern int C2_HOOK_FASTCALL S3ReleaseSound(int pSound_id);
extern void C2_HOOK_FASTCALL S3ReleaseSoundList(int* pSound_ids, int pSound_count);
extern tS3_buffer_desc* C2_HOOK_FASTCALL S3GetBufferDescription(int pSample_id);
extern void* C2_HOOK_FASTCALL S3MemAllocate(br_size_t size, br_uint_8 type);
extern void C2_HOOK_FASTCALL S3MemFree(void* p);
extern FILE* C2_HOOK_FASTCALL S3_low_memory_fopen(const char* pPath, const char* pMode);
extern int C2_HOOK_FASTCALL S3SoundStillPlaying(int pTag);
extern void C2_HOOK_FASTCALL S3Service(int inside_cockpit, int unk1);
extern void C2_HOOK_FASTCALL S3UpdateSoundSource(tS3_outlet* outlet, tS3_sound_tag tag, tS3_sound_source* src, float pMax_distance_squared, int pPeriod, tS3_repeats pAmbient_repeats, tS3_volume pVolume, int pPitch, tS3_speed pSpeed);
extern int C2_HOOK_FASTCALL S3StartSound3D(tS3_outlet* pOutlet, int pSound, const br_vector3* pInitial_position, const br_vector3* pInitial_velocity, int pRepeats, int pVolume, int pPitch, int pSpeed);
extern int C2_HOOK_FASTCALL S3BindAmbientSoundToOutlet(tS3_outlet* pOutlet, int pSound, tS3_sound_source* source, float pMax_distance, int pPeriod, int pRepeats, int pVolume, int pPitch, int pSpeed);
extern int C2_HOOK_FASTCALL S3StartSound(tS3_outlet* pOutlet, tS3_sound_id pSound);
extern int C2_HOOK_FASTCALL S3SetOutletVolume(tS3_outlet* pOutlet, int pVolume);
extern int C2_HOOK_FASTCALL S3SetVolume(int pVolume);
extern int C2_HOOK_FASTCALL S3StopOutletSound(tS3_outlet* pOutlet);
extern int C2_HOOK_FASTCALL S3StopAllOutletSounds(void);
extern int C2_HOOK_FASTCALL S3ReleaseSoundSource(tS3_sound_source* src);
extern tS3_sound_source* C2_HOOK_FASTCALL S3CreateSoundSource(void* pPosition, void* pVelocity, tS3_outlet* pBound_outlet);
extern tS3_sound_source* C2_HOOK_FASTCALL S3CreateSoundSourceBR(br_vector3* pPosition, br_vector3* pVelocity, tS3_outlet* pBound_outlet);
extern tS3_error_codes C2_HOOK_FASTCALL S3ReleaseOutlet(tS3_outlet* pOutlet);
extern tS3_error_codes C2_HOOK_FASTCALL S3StopSound(int pTag);
extern int C2_HOOK_FASTCALL S3SetChannelVolume(int pChannel_tag, int pVolume);
extern int C2_HOOK_STDCALL FUN_005648ac(int pArg);
extern int C2_HOOK_STDCALL FUN_004557c0(int pArg);

/* Puts every S3 global the tests touch back to a known pristine, S3-enabled state. Does not free anything
 * (the tests intentionally leak their small fixtures; see the ASAN note in ci.yml). */
static void s3_reset(void) {
    memset(&gS3_state, 0, sizeof(gS3_state));
    memset(&gS3_channel_template, 0, sizeof(gS3_channel_template));
    gS3_enabled = 1;
    gS3_CDA_enabled = 1;
    gS3_unbound_channels = NULL;
    gS3_last_unbound_channel = NULL;
    gS3_tag_seed = 0;
    gS3_delta_time = 0;
    gS3_inside_cockpit = 0;
    gS3_last_error = eS3_error_none;
    gS3_effects_enabled = 0;
    gS3_listener_pos_ptr = NULL;
    gS3_listener_vel_ptr = NULL;
    gS3_listener_left_ptr = NULL;
    gS3_listener_pos_is_brender = 0;
    gS3_listener_vel_is_brender = 0;
    gS3_listener_left_is_brender = 0;
    memset(&gS3_listener_position_now, 0, sizeof(gS3_listener_position_now));
    memset(&gS3_listener_vel_now, 0, sizeof(gS3_listener_vel_now));
    memset(&gS3_listener_left_now, 0, sizeof(gS3_listener_left_now));
    memset(&gS3_listener_position_old, 0, sizeof(gS3_listener_position_old));
    gFLOAT_006b2c68 = 100.f;
}

/* Allocates a zeroed S3 object through the S3 allocator so the production release paths may free it. */
static void* s3_alloc(size_t size) {
    void* p;

    p = S3MemAllocate(size, kMem_S3_source);
    memset(p, 0, size);
    return p;
}

/* Appends a new outlet (id pId) to gS3_state.outlets, as S3CreateOutlet would (without the PD channel structs). */
static tS3_outlet* mk_outlet(int pId) {
    tS3_outlet* o;
    tS3_outlet* last;

    o = s3_alloc(sizeof(*o));
    o->id = pId;
    o->volume = 255;
    if (gS3_state.outlets == NULL) {
        gS3_state.outlets = o;
    } else {
        for (last = gS3_state.outlets; last->next != NULL; last = last->next) {
        }
        last->next = o;
        o->prev = last;
    }
    gS3_state.count_outlets++;
    return o;
}

/* Appends a zeroed channel owned by pOutlet to its channel list. */
static tS3_channel* mk_channel(tS3_outlet* pOutlet) {
    tS3_channel* c;
    tS3_channel* last;

    c = s3_alloc(sizeof(*c));
    c->owner_outlet = pOutlet;
    if (pOutlet->channel_list == NULL) {
        pOutlet->channel_list = c;
    } else {
        for (last = pOutlet->channel_list; last->next != NULL; last = last->next) {
        }
        last->next = c;
    }
    return c;
}

/* Appends a descriptor to gS3_state.descriptors. When pSample_rate > 0 it gets an (empty) buffer description
 * with that sample rate and "no randomisation" volume/pitch ranges (-1), so no file is ever loaded. */
static tS3_descriptor* mk_desc(int pId, int pType, int pFlags, int pSample_rate) {
    tS3_descriptor* d;
    tS3_descriptor* last;

    d = s3_alloc(sizeof(*d));
    d->sample_id = pId;
    d->type = pType;
    d->flags = pFlags;
    d->min_volume = d->max_volume = -1;
    d->min_pitch = d->max_pitch = -1;
    d->min_speed = d->max_speed = -1;
    d->low_memory_alternative = -1;
    if (pSample_rate > 0) {
        d->buffer_description = s3_alloc(sizeof(tS3_buffer_desc));
        d->buffer_description->sample_rate = pSample_rate;
    }
    if (gS3_state.descriptors == NULL) {
        gS3_state.descriptors = d;
    } else {
        for (last = gS3_state.descriptors; last->next != NULL; last = last->next) {
        }
        last->next = d;
        d->prev = last;
    }
    gS3_state.root_descriptor = d;
    return d;
}

/* S3UpdateListenerVectors: derives the listener velocity from successive positions and the "left" vector from
 * the position when no vectors are bound, and copies bound vectors verbatim otherwise. */
static void test_listener_vectors(void) {
    br_vector3 pos;
    br_vector3 vel;
    br_vector3 left;
    tS3_vector3 s3pos;
    float want;

    s3_reset();
    /* Unbound: velocity = (now - old) * delta_ms / 1000; old catches up; left = position - (1,0,0). */
    gS3_delta_time = 500;
    BrVector3Set(&gS3_listener_position_now, 2.f, 4.f, -6.f);
    BrVector3Set(&gS3_listener_position_old, 0.f, 0.f, 0.f);
    S3UpdateListenerVectors();
    ExpectNear("unbound vel.x", gS3_listener_vel_now.v[0], 1.0, 1e-4);
    ExpectNear("unbound vel.y", gS3_listener_vel_now.v[1], 2.0, 1e-4);
    ExpectNear("unbound vel.z", gS3_listener_vel_now.v[2], -3.0, 1e-4);
    ExpectNear("old position follows x", gS3_listener_position_old.v[0], 2.0, 1e-4);
    ExpectNear("old position follows z", gS3_listener_position_old.v[2], -6.0, 1e-4);
    ExpectNear("left.x = pos.x - 1", gS3_listener_left_now.v[0], 1.0, 1e-4);
    ExpectNear("left.y = pos.y", gS3_listener_left_now.v[1], 4.0, 1e-4);
    ExpectNear("left.z = pos.z", gS3_listener_left_now.v[2], -6.0, 1e-4);

    /* The velocity product is formed in extended precision and rounded to float only once. */
    gS3_delta_time = 7;
    BrVector3Set(&gS3_listener_position_now, 0.1f, 0.f, 0.f);
    BrVector3Set(&gS3_listener_position_old, 0.f, 0.f, 0.f);
    S3UpdateListenerVectors();
    want = (float)(((double)0.1f - (double)0.f) * (double)7 / 1000.0);
    ExpectInt("velocity rounds once", gS3_listener_vel_now.v[0] == want, 1);

    /* Bound BRender vectors are copied verbatim and the old position is left alone. */
    BrVector3Set(&pos, 10.f, 20.f, 30.f);
    BrVector3Set(&vel, -1.f, -2.f, -3.f);
    BrVector3Set(&left, 0.f, 0.f, 1.f);
    gS3_listener_pos_ptr = &pos;
    gS3_listener_pos_is_brender = 1;
    gS3_listener_vel_ptr = &vel;
    gS3_listener_vel_is_brender = 1;
    gS3_listener_left_ptr = &left;
    gS3_listener_left_is_brender = 1;
    BrVector3Set(&gS3_listener_position_old, 5.f, 5.f, 5.f);
    S3UpdateListenerVectors();
    ExpectNear("bound pos.y", gS3_listener_position_now.v[1], 20.0, 1e-4);
    ExpectNear("bound vel.z", gS3_listener_vel_now.v[2], -3.0, 1e-4);
    ExpectNear("bound left.z", gS3_listener_left_now.v[2], 1.0, 1e-4);
    ExpectNear("bound mode keeps old position", gS3_listener_position_old.v[0], 5.0, 1e-4);

    /* Binding the position also snapshots it as the old position (so the first velocity is zero). */
    S3BindListenerPositionBRender(&pos);
    ExpectNear("bind snapshots old.x", gS3_listener_position_old.v[0], 10.0, 1e-4);
    ExpectInt("bind marks BRender", gS3_listener_pos_is_brender, 1);
    s3pos.x = 7.f;
    s3pos.y = 8.f;
    s3pos.z = 9.f;
    S3BindListenerPosition(&s3pos);
    gS3_listener_vel_ptr = NULL;
    S3UpdateListenerVectors();
    ExpectInt("S3 vector bind clears BRender flag", gS3_listener_pos_is_brender, 0);
    ExpectNear("S3 vector copies x", gS3_listener_position_now.v[0], 7.0, 1e-4);
    ExpectNear("S3 vector copies z", gS3_listener_position_now.v[2], 9.0, 1e-4);
}

/* S3Set3DSoundEnvironment: -1 selects the defaults (.25, 1.2, 130000), derives the doppler scale
 * sqrt(a3/a2) * a1 and zeroes the listener state. */
static void test_3d_environment(void) {
    s3_reset();
    BrVector3Set(&gS3_listener_position_now, 1.f, 2.f, 3.f);
    S3Set3DSoundEnvironment(-1.f, -1.f, -1.f);
    ExpectNear("default a1", gFLOAT_006b2c6c, 0.25, 1e-4);
    ExpectNear("default speed of sound", gFLOAT_006b2c4c, sqrt(130000.f / 1.2f), 1e-4);
    ExpectNear("doppler scale", gFLOAT_006b2c68, (float)sqrt(130000.f / 1.2f) * 0.25f, 1e-4);
    ExpectNear("listener zeroed", gS3_listener_position_now.v[1], 0.0, 1e-4);
    S3Set3DSoundEnvironment(0.5f, 4.f, 16.f);
    ExpectNear("explicit a1", gFLOAT_006b2c6c, 0.5, 1e-4);
    ExpectNear("explicit scale", gFLOAT_006b2c68, 1.0, 1e-4);
}

/* Fills a channel the way S3Calculate3D's tests need: 22500 = 150^2 range, volume 200, rate 1000. */
static void setup_3d_channel(tS3_channel* c, float x, float y, float z) {
    memset(c, 0, sizeof(*c));
    c->max_distance_squared = 22500.f;
    c->source_volume = 200;
    c->source_rate = 1000;
    c->position.x = x;
    c->position.y = y;
    c->position.z = z;
}

/* S3Calculate3D: range test, distance falloff 1/(d/6+1) (x1.3 outside the cockpit), volume clamp [0,255], pan
 * from the normalised left/direction dot product, doppler clamp [0.5,2] for ambient sources, and the bound-source
 * position/velocity refresh. */
static void test_calculate_3d(void) {
    tS3_channel c;
    tS3_sound_source src;
    br_vector3 src_pos;
    br_vector3 src_vel;

    s3_reset();
    BrVector3Set(&gS3_listener_left_now, 1.f, 0.f, 0.f);

    /* Out of range: returns 0 and leaves the mix state alone. */
    setup_3d_channel(&c, 200.f, 0.f, 0.f);
    c.volume_multiplier = 77;
    c.rate = 55;
    ExpectInt("out of range returns 0", S3Calculate3D(&c, 0), 0);
    ExpectInt("out of range keeps volume", c.volume_multiplier, 77);
    ExpectInt("out of range keeps rate", c.rate, 55);

    /* In the cockpit there is no 1.3 boost: 200 / (3/6 + 1). */
    gS3_inside_cockpit = 1;
    setup_3d_channel(&c, 3.f, 0.f, 0.f);
    ExpectInt("in range returns 1", S3Calculate3D(&c, 0), 1);
    ExpectInt("cockpit volume at distance 3", c.volume_multiplier, 133);
    ExpectInt("non-ambient rate unchanged", c.rate, 1000);
    ExpectNear("source on the left axis pans -1", c.field_0x28, -1.0, 1e-4);

    gS3_inside_cockpit = 0;
    setup_3d_channel(&c, 3.f, 0.f, 0.f);
    S3Calculate3D(&c, 0);
    ExpectInt("outside-cockpit boost x1.3", c.volume_multiplier, 173);

    /* At the listener the factor is 1 (1.3 outside), clamped to 255. */
    setup_3d_channel(&c, 0.f, 0.f, 0.f);
    S3Calculate3D(&c, 0);
    ExpectInt("volume clamps to 255", c.volume_multiplier, 255);
    gS3_inside_cockpit = 1;
    setup_3d_channel(&c, 0.f, 0.f, 0.f);
    S3Calculate3D(&c, 0);
    ExpectInt("cockpit volume at distance 0", c.volume_multiplier, 200);

    /* Pan is the negated dot of the unit left vector and the unit direction. */
    setup_3d_channel(&c, 0.f, 0.f, 5.f);
    S3Calculate3D(&c, 0);
    ExpectNear("perpendicular source pans 0", c.field_0x28, 0.0, 1e-4);
    setup_3d_channel(&c, -4.f, 0.f, 0.f);
    S3Calculate3D(&c, 0);
    ExpectNear("opposite side pans +1", c.field_0x28, 1.0, 1e-4);

    /* A degenerate (zero) left vector falls back to (1,0,0) instead of producing NaN. */
    BrVector3Set(&gS3_listener_left_now, 0.f, 0.f, 0.f);
    setup_3d_channel(&c, 3.f, 0.f, 0.f);
    S3Calculate3D(&c, 0);
    ExpectNear("zero left falls back to (1,0,0)", c.field_0x28, -1.0, 1e-4);
    BrVector3Set(&gS3_listener_left_now, 1.f, 0.f, 0.f);

    /* Doppler: approaching source raises the rate, receding lowers it, both clamped to [0.5, 2]. */
    setup_3d_channel(&c, 10.f, 0.f, 0.f);
    c.velocity.x = -20.f;
    S3Calculate3D(&c, 1);
    ExpectInt("doppler approaching", c.rate, 1200);
    setup_3d_channel(&c, 10.f, 0.f, 0.f);
    c.velocity.x = 20.f;
    S3Calculate3D(&c, 1);
    ExpectInt("doppler receding", c.rate, 800);
    setup_3d_channel(&c, 10.f, 0.f, 0.f);
    c.velocity.x = -1000.f;
    S3Calculate3D(&c, 1);
    ExpectInt("doppler upper clamp", c.rate, 2000);
    setup_3d_channel(&c, 10.f, 0.f, 0.f);
    c.velocity.x = 1000.f;
    S3Calculate3D(&c, 1);
    ExpectInt("doppler lower clamp", c.rate, 500);
    setup_3d_channel(&c, 10.f, 0.f, 0.f);
    c.velocity.x = -20.f;
    gS3_listener_vel_now.v[0] = -20.f;
    S3Calculate3D(&c, 1);
    ExpectInt("doppler uses relative velocity", c.rate, 1000);
    gS3_listener_vel_now.v[0] = 0.f;
    setup_3d_channel(&c, 0.f, 0.f, 0.f);
    c.velocity.x = -20.f;
    S3Calculate3D(&c, 1);
    ExpectInt("no doppler at distance 0", c.rate, 1000);

    /* A bound source refreshes the channel position; without a velocity pointer the velocity is derived from the
     * previous position, which then catches up. */
    memset(&src, 0, sizeof(src));
    BrVector3Set(&src_pos, 3.f, 0.f, 0.f);
    src.position_ptr = &src_pos;
    src.brender_vector = 1;
    setup_3d_channel(&c, 99.f, 99.f, 99.f);
    c.sound_source_ptr = &src;
    c.prev_position.x = 1.f;
    gS3_delta_time = 500;
    ExpectInt("bound source in range", S3Calculate3D(&c, 0), 1);
    ExpectNear("position refreshed", c.position.x, 3.0, 1e-4);
    ExpectNear("derived velocity", c.velocity.x, 1.0, 1e-4);
    ExpectNear("prev position catches up", c.prev_position.x, 3.0, 1e-4);

    BrVector3Set(&src_vel, 4.f, 5.f, 6.f);
    src.velocity_ptr = &src_vel;
    c.prev_position.x = 123.f;
    S3Calculate3D(&c, 0);
    ExpectNear("bound velocity copied", c.velocity.z, 6.0, 1e-4);
    ExpectNear("bound velocity leaves prev position", c.prev_position.x, 123.0, 1e-4);
}

/* S3CalculatePriority / S3GenerateTag / S3GetChannelForTag. */
static void test_priority_and_tags(void) {
    tS3_outlet* o1;
    tS3_outlet* o2;
    tS3_channel* c1;
    tS3_channel* c2;
    int tag;

    s3_reset();
    ExpectInt("priority = factor/40 + priority", S3CalculatePriority(5, 80), 7);
    ExpectInt("priority truncates", S3CalculatePriority(5, 79), 6);
    ExpectInt("priority negative factor", S3CalculatePriority(5, -80), 3);

    o1 = mk_outlet(1);
    o2 = mk_outlet(2);
    ExpectInt("first tag", S3GenerateTag(o1), 256 | 1);
    ExpectInt("second tag", S3GenerateTag(o2), 512 | 2);
    ExpectInt("seed advanced", (int)gS3_tag_seed, 512);

    c1 = mk_channel(o1);
    c2 = mk_channel(o2);
    c1->tag = 0x301;
    c2->tag = 0x402;
    ExpectInt("tag 0 has no channel", S3GetChannelForTag(0) == NULL, 1);
    ExpectInt("find in first outlet", S3GetChannelForTag(0x301) == c1, 1);
    ExpectInt("find in second outlet", S3GetChannelForTag(0x402) == c2, 1);
    ExpectInt("unknown outlet id", S3GetChannelForTag(0x103) == NULL, 1);
    ExpectInt("known outlet, unknown tag", S3GetChannelForTag(0x501) == NULL, 1);
    tag = 0x302;
    ExpectInt("tag found only in the outlet its low byte names", S3GetChannelForTag(tag) == NULL, 1);
}

/* S3AllocateChannel: first free (not needs_service) channel wins and becomes active; when none is free the
 * lowest-priority active channel is preempted only if the request outranks it, and NULL is returned either way. */
static void test_allocate_channel(void) {
    tS3_outlet* o;
    tS3_channel* c0;
    tS3_channel* c1;
    tS3_channel* c2;
    tS3_descriptor* d10;
    tS3_descriptor* d5;
    tS3_descriptor* d8;
    tS3_outlet* empty;

    s3_reset();
    empty = mk_outlet(9);
    ExpectInt("empty outlet", S3AllocateChannel(empty, 100) == NULL, 1);

    o = mk_outlet(1);
    d10 = mk_desc(100, 0, 0, 1000);
    d5 = mk_desc(101, 0, 0, 1000);
    d8 = mk_desc(102, 0, 0, 1000);
    d10->priority = 10;
    d5->priority = 5;
    d8->priority = 8;
    c0 = mk_channel(o);
    c1 = mk_channel(o);
    c2 = mk_channel(o);

    ExpectInt("first free channel", S3AllocateChannel(o, 0) == c0, 1);
    ExpectInt("allocated channel is active", c0->active, 1);

    c0->active = 1;
    c1->active = 1;
    c1->needs_service = 1;
    ExpectInt("needs_service channels are skipped", S3AllocateChannel(o, 0) == c2, 1);

    /* Everything busy: priorities 10, 5, 8. */
    c0->active = c1->active = c2->active = 1;
    c1->needs_service = 0;
    c0->descriptor = d10;
    c1->descriptor = d5;
    c2->descriptor = d8;
    c0->tag = 0x101;
    c1->tag = 0x201;
    c2->tag = 0x301;
    ExpectInt("request below lowest priority gets nothing", S3AllocateChannel(o, 3) == NULL, 1);
    ExpectInt("and preempts nothing", c1->needs_service, 0);
    ExpectInt("request equal to lowest priority preempts nothing", S3AllocateChannel(o, 5) == NULL, 1);
    ExpectInt("still not preempted", c1->needs_service, 0);
    ExpectInt("outranking request returns NULL (original quirk)", S3AllocateChannel(o, 6) == NULL, 1);
    ExpectInt("lowest-priority channel was stopped", c1->needs_service, 1);
    ExpectInt("stopped channel stays reserved", c1->active, 1);
    ExpectInt("other channels untouched", c0->needs_service | c2->needs_service, 0);
}

/* S3UnbindChannels moves every channel of an outlet onto the unbound list (zeroed, active ones stopped first)
 * and S3FreeUnboundChannels releases that list; S3ReleaseOutlet does both and unlinks the outlet. */
static void test_unbind_and_release_outlet(void) {
    tS3_outlet* o1;
    tS3_outlet* o2;
    tS3_outlet* o3;
    tS3_channel* a;
    tS3_channel* b;
    tS3_descriptor* d;

    s3_reset();
    o1 = mk_outlet(1);
    o2 = mk_outlet(2);
    o3 = mk_outlet(3);
    d = mk_desc(100, 0, 0, 1000);
    a = mk_channel(o2);
    b = mk_channel(o2);
    a->active = 1;
    a->tag = 0x102;
    a->descriptor = d;
    a->type = 0;
    b->tag = 0x202;

    ExpectInt("release NULL outlet", S3ReleaseOutlet(NULL), eS3_error_bad_id);
    ExpectInt("release middle outlet", S3ReleaseOutlet(o2), eS3_error_none);
    ExpectInt("outlet count", gS3_state.count_outlets, 2);
    ExpectInt("outlet list relinked", o1->next == o3 && o3->prev == o1, 1);
    ExpectInt("channels moved to the unbound list", gS3_unbound_channels == a && a->next == b && b->next == NULL, 1);
    ExpectInt("unbound channel zeroed", a->tag | a->active | b->tag, 0);
    ExpectInt("free unbound channels", S3FreeUnboundChannels(), 0);
    gS3_unbound_channels = NULL;

    ExpectInt("release head outlet", S3ReleaseOutlet(o1), eS3_error_none);
    ExpectInt("new head", gS3_state.outlets == o3 && o3->prev == NULL, 1);
    ExpectInt("release last outlet", S3ReleaseOutlet(o3), eS3_error_none);
    ExpectInt("list emptied", gS3_state.outlets == NULL && gS3_state.count_outlets == 0, 1);
}

/* S3CreateSoundSource (all variants) and S3ReleaseSoundSource: append at the tail, bound-vector flag, count/list upkeep. */
static void test_sound_source_lifecycle(void) {
    br_vector3 p;
    tS3_sound_source* s1;
    tS3_sound_source* s2;
    tS3_sound_source* s3;
    tS3_outlet* o;

    s3_reset();
    o = mk_outlet(1);
    gS3_enabled = 0;
    ExpectInt("disabled BR create", S3CreateSoundSourceBR(&p, NULL, o) == NULL, 1);
    ExpectInt("disabled create", S3CreateSoundSource(&p, NULL, o) == NULL, 1);
    gS3_enabled = 1;

    s1 = S3CreateSoundSourceBR(&p, NULL, o);
    s2 = S3CreateSoundSource(&p, &p, o);
    s3 = S3CreateSoundSourceInternal(NULL, NULL, NULL);
    ExpectInt("first is list head", gS3_state.sources == s1, 1);
    ExpectInt("sources appended in order", s1->next == s2 && s2->next == s3 && s3->prev == s2 && s2->prev == s1, 1);
    ExpectInt("BR flag", s1->brender_vector, 1);
    ExpectInt("plain flag", s2->brender_vector, 0);
    ExpectInt("fields stored", s2->position_ptr == &p && s2->velocity_ptr == &p && s2->bound_outlet == o, 1);
    ExpectInt("count", gS3_state.count_sources, 3);

    ExpectInt("release NULL", S3ReleaseSoundSource(NULL), 0);
    ExpectInt("release middle", S3ReleaseSoundSource(s2), 0);
    ExpectInt("middle unlinked", s1->next == s3 && s3->prev == s1, 1);
    ExpectInt("count after middle", gS3_state.count_sources, 2);
    ExpectInt("release head", S3ReleaseSoundSource(s1), 0);
    ExpectInt("head replaced", gS3_state.sources == s3 && s3->prev == NULL, 1);
    gS3_enabled = 0;
    ExpectInt("disabled release is a no-op", S3ReleaseSoundSource(s3), 0);
    ExpectInt("still linked", gS3_state.sources == s3 && gS3_state.count_sources == 1, 1);
    gS3_enabled = 1;
    ExpectInt("release last", S3ReleaseSoundSource(s3), 0);
    ExpectInt("list emptied", gS3_state.sources == NULL && gS3_state.count_sources == 0, 1);
}

/* Random helpers stay inside their documented ranges regardless of the C runtime's RAND_MAX (glibc's is
 * 0x7fffffff, the original CRT's 0x7fff). */
static void test_random_ranges(void) {
    int i;
    int v;
    int lo;
    int hi;
    int seen_low;
    int seen_high;
    double f;
    double fmin;
    double fmax;

    srand(1234);
    fmin = 1e30;
    fmax = -1e30;
    for (i = 0; i < 5000; i++) {
        f = S3FRandomBetween(2.0, 5.0);
        if (f < fmin) {
            fmin = f;
        }
        if (f > fmax) {
            fmax = f;
        }
        f = S3FRandomBetween2(-3.0, -1.0);
        if (f < -3.0 - 1e-9 || f > -1.0 + 1e-9) {
            ExpectInt("S3FRandomBetween2 range", 0, 1);
            break;
        }
    }
    ExpectInt("S3FRandomBetween lower bound", fmin >= 2.0 - 1e-9, 1);
    ExpectInt("S3FRandomBetween upper bound", fmax <= 5.0 + 1e-9, 1);
    ExpectInt("S3FRandomBetween spreads", fmax - fmin > 2.5, 1);

    seen_low = seen_high = 0;
    for (i = 0; i < 5000; i++) {
        v = S3IRandomBetween(10, 20, 99);
        lo = S3IRandomBetween__dup(10, 20, 99);
        if (v < 10 || v > 19 || lo < 10 || lo > 19) {
            ExpectInt("S3IRandomBetween range [10,19]", 0, 1);
            break;
        }
        seen_low |= v == 10;
        seen_high |= v == 19;
    }
    ExpectInt("S3IRandomBetween reaches the low end", seen_low, 1);
    ExpectInt("S3IRandomBetween reaches the high end", seen_high, 1);
    ExpectInt("-1 selects the default", S3IRandomBetween(-1, 20, 99), 99);
    ExpectInt("-1 selects the default (dup)", S3IRandomBetween__dup(-1, 20, 99), 99);
    ExpectInt("min >= max returns min", S3IRandomBetween(20, 10, 99), 20);
    ExpectInt("min == max returns min", S3IRandomBetween__dup(7, 7, 99), 7);

    ExpectInt("log: -1 selects default", S3IRandomBetweenLog(-1, 0x20000, 22050), 22050);
    ExpectInt("log: min >= max selects default", S3IRandomBetweenLog(0x10000, 0x10000, 22050), 22050);
    lo = 1 << 30;
    hi = 0;
    for (i = 0; i < 2000; i++) {
        v = S3IRandomBetweenLog(0x10000, 0x20000, 22050);
        if (v < lo) {
            lo = v;
        }
        if (v > hi) {
            hi = v;
        }
    }
    ExpectInt("log: rate within [1.0x, 2.0x]", lo >= 22049 && hi <= 44100, 1);
    ExpectInt("log: rate spreads", hi - lo > 10000, 1);
}

/* S3CalculateRandomizedFields: volume (default 128), pan reset, and rate for sample descriptors only. */
static void test_randomized_fields(void) {
    tS3_channel c;
    tS3_descriptor d;
    tS3_buffer_desc bd;
    int i;
    int ok;

    memset(&c, 0, sizeof(c));
    memset(&d, 0, sizeof(d));
    memset(&bd, 0, sizeof(bd));
    bd.sample_rate = 11025;
    d.min_volume = d.max_volume = -1;
    d.min_pitch = d.max_pitch = -1;
    d.type = 0;
    d.buffer_description = &bd;
    c.field_0x28 = 0.75f;
    c.rate = 5;

    S3CalculateRandomizedFields(&c, &d);
    ExpectInt("default volume", c.source_volume, 128);
    ExpectInt("volume multiplier follows", c.volume_multiplier, 128);
    ExpectNear("pan is reset (asm: mov [eax+0x28],0)", c.field_0x28, 0.0, 1e-4);
    ExpectInt("unscaled pitch uses the sample rate", c.rate, 11025);

    d.type = 1;
    c.rate = 5;
    S3CalculateRandomizedFields(&c, &d);
    ExpectInt("MIDI descriptor leaves rate alone", c.rate, 5);
    d.type = 0;
    d.buffer_description = NULL;
    S3CalculateRandomizedFields(&c, &d);
    ExpectInt("unloaded sample leaves rate alone", c.rate, 5);

    d.min_volume = 10;
    d.max_volume = 20;
    ok = 1;
    srand(99);
    for (i = 0; i < 1000; i++) {
        S3CalculateRandomizedFields(&c, &d);
        ok &= c.source_volume >= 10 && c.source_volume < 20 && c.volume_multiplier == c.source_volume;
    }
    ExpectInt("randomised volume in [10,20)", ok, 1);
}

/* Sample/descriptor bookkeeping: S3GetBufferDescription, S3LoadSample's no-load paths, S3ReleaseSound(List),
 * S3_low_memory_fopen stub and S3CreateDescriptor linkage. */
static void test_sample_and_descriptors(void) {
    tS3_descriptor* sample;
    tS3_descriptor* midi;
    tS3_descriptor* sample2;
    tS3_descriptor* head;
    tS3_descriptor* fresh;
    tS3_buffer_desc* bd;
    int ids[2];

    s3_reset();
    sample = mk_desc(100, 0, 0, 22050);
    midi = mk_desc(200, 1, 0, 0);
    sample2 = mk_desc(300, 0, 0, 11025);
    bd = sample->buffer_description;

    ExpectInt("buffer description by id", S3GetBufferDescription(100) == bd, 1);
    ExpectInt("unknown id has no buffer", S3GetBufferDescription(999) == NULL, 1);
    ExpectInt("midi has no buffer", S3GetBufferDescription(200) == NULL, 1);
    ExpectInt("loaded sample reports success", S3LoadSample(100), eS3_error_none);
    ExpectInt("load of unknown id", S3LoadSample(999), eS3_error_bad_id);
    ExpectInt("load of MIDI is a no-op", S3LoadSample(200), eS3_error_none);
    gS3_enabled = 0;
    ExpectInt("disabled: no buffer", S3GetBufferDescription(100) == NULL, 1);
    ExpectInt("disabled: load is a no-op", S3LoadSample(999), eS3_error_none);
    ExpectInt("disabled: release is a no-op", S3ReleaseSound(100), eS3_error_none);
    gS3_enabled = 1;

    ExpectInt("release unknown id", S3ReleaseSound(999), eS3_error_bad_id);
    ExpectInt("release midi (no channels)", S3ReleaseSound(200), eS3_error_none);
    ExpectInt("release sample", S3ReleaseSound(100), eS3_error_none);
    ExpectInt("buffer dropped", sample->buffer_description == NULL, 1);
    ExpectInt("releasing again reports 0", S3ReleaseSound(100), 0);
    ids[0] = 300;
    ids[1] = 999;
    S3ReleaseSoundList(ids, 2);
    ExpectInt("release list drops listed samples", sample2->buffer_description == NULL, 1);
    (void)midi;

    head = mk_desc(400, 0, 0, 0);
    ExpectInt("root is the newest descriptor", gS3_state.root_descriptor == head, 1);
    fresh = S3CreateDescriptor();
    ExpectInt("created descriptor linked after root", head->next == fresh && fresh->prev == head, 1);
    ExpectInt("created descriptor becomes root", gS3_state.root_descriptor == fresh, 1);
    ExpectInt("created descriptor zeroed", fresh->sample_id | fresh->type | fresh->flags | (fresh->next != NULL), 0);

    ExpectInt("low-memory fopen is a stub returning NULL", S3_low_memory_fopen("any", "rb") == NULL, 1);
}

/* Soundbank text reader: whitespace skipping, filename extraction and full entry parsing, including the
 * "0 means 1.0" pitch/speed default (stored as 0x10000, not an arbitrary constant). */
static void test_soundbank_reader(void) {
    tS3_soundbank_read_ctx ctx;
    char text1[] = "// comment\n  \n-5 tail\n";
    char text2[] = "wave/a.wav rest";
    char text3[] = " leading";
    char bank[] =
        "1234\t\t// id\n"
        "0,0\n"
        "engine.wav\t// file\n"
        "50\n"
        "3\n"
        "100,200\n"
        "0,0\n"
        "0.5,2.0\n"
        "0\n"
        "2\n"
        "7\n"
        "8\n"
        "// next entry\n"
        "2000\n"
        "2,0\n"
        "cda9.wav\n"
        "10\n"
        "0\n"
        "-1,-1\n"
        "0,0\n"
        "0,0\n"
        "0\n"
        "0\n";
    char* path = NULL;
    tS3_descriptor* d1;
    tS3_descriptor* d2;
    tS3_descriptor* head;

    memset(&ctx, 0, sizeof(ctx));
    ctx.data = text1;
    ctx.data_len = (int)strlen(text1);
    S3SoundBankReaderSkipWhitespace(&ctx);
    ExpectStr("skips comment and blank lines", ctx.data, "-5 tail\n");
    ExpectInt("counts skipped lines", ctx.nlines, 2);
    ctx.data = text1 + strlen(text1);
    ctx.data_len = 0;
    S3SoundBankReaderSkipWhitespace(&ctx);
    ExpectInt("empty buffer is untouched", ctx.data == text1 + strlen(text1), 1);

    s3_reset();
    memset(&ctx, 0, sizeof(ctx));
    ctx.data = text2;
    ctx.data_len = (int)strlen(text2);
    ExpectInt("filename read", S3SoundBankReaderReadFilename(&path, &ctx, "SOUND/"), 1);
    ExpectStr("filename prefixed with directory", path, "SOUND/wave/a.wav");
    ExpectStr("reader stops at whitespace", ctx.data, " rest");
    S3MemFree(path);
    memset(&ctx, 0, sizeof(ctx));
    ctx.data = text3;
    ctx.data_len = (int)strlen(text3);
    ExpectInt("empty filename fails", S3SoundBankReaderReadFilename(&path, &ctx, "SOUND/"), 0);

    head = mk_desc(1, 0, 0, 0);
    memset(&ctx, 0, sizeof(ctx));
    ctx.data = bank;
    ctx.data_len = (int)strlen(bank);
    ExpectInt("first entry parses", S3SoundBankReadEntry(&ctx, "SOUND/", 2), 1);
    d1 = head->next;
    ExpectInt("sample id", d1->sample_id, 1234);
    ExpectInt("type", d1->type, 0);
    ExpectInt("flags", d1->flags, 0);
    ExpectStr("path", d1->path, "SOUND/engine.wav");
    ExpectInt("priority", d1->priority, 50);
    ExpectInt("repeat rate", d1->repeat_rate, 3);
    ExpectInt("min volume", d1->min_volume, 100);
    ExpectInt("max volume", d1->max_volume, 200);
    ExpectInt("zero min pitch means 1.0", d1->min_pitch, 0x10000);
    ExpectInt("zero max pitch means 1.0", d1->max_pitch, 0x10000);
    ExpectInt("min speed 0.5", d1->min_speed, 0x8000);
    ExpectInt("max speed 2.0", d1->max_speed, 0x20000);
    ExpectInt("effects", d1->effects_enabled, 0);
    ExpectInt("second low-memory alternative selected by mode 2", d1->low_memory_alternative, 8);

    ExpectInt("second entry parses", S3SoundBankReadEntry(&ctx, "SOUND/", 0), 1);
    d2 = d1->next;
    ExpectInt("second sample id", d2->sample_id, 2000);
    ExpectInt("CDA type", d2->type, 2);
    ExpectStr("CDA tracks have no directory prefix", d2->path, "cda9.wav");
    ExpectInt("no alternative selected", d2->low_memory_alternative, -1);
    ExpectInt("negative volumes preserved", d2->min_volume, -1);
    ExpectInt("zero speed means 1.0", d2->min_speed, 0x10000);

    ExpectInt("end of bank fails", S3SoundBankReadEntry(&ctx, "SOUND/", 0), 0);
}

/* The soundbank layout scripts/testdata/make_boot_data.py (sound_entry / cda_entry) writes for the synthetic test
 * game: full-line "//" comments before each record (no trailing comments), min == max volume (no randomisation),
 * "0" pitch/speed ratios, a loop (repeat 0) and a one-shot (repeat 1) WAV, then a CDA record whose "file name"
 * is a bare track number. Invariant: every record parses to exactly the values written, and the bank ends cleanly,
 * so a generator/loader drift would show up here without game data. */
static void test_generated_test_soundbank_layout(void) {
    tS3_soundbank_read_ctx ctx;
    char bank[] =
        "// Synthesised test soundbank: see scripts/testdata/sounds.py\r\n"
        "// engine noise, normal\r\n"
        "5100\r\n0,0\r\nENGNORM.WAV\r\n6\r\n0\r\n200,200\r\n0.5,2\r\n0,0\r\n0\r\n0\r\n"
        "// horn\r\n"
        "5209\r\n0,0\r\nHORN.WAV\r\n7\r\n1\r\n200,200\r\n0,0\r\n0,0\r\n0\r\n0\r\n"
        "// music: MUSIC/Track02.ogg\r\n"
        "9600\r\n2,0\r\n2\r\n5\r\n1\r\n200,200\r\n0,0\r\n0,0\r\n0\r\n0\r\n";
    tS3_descriptor* head;
    tS3_descriptor* engine;
    tS3_descriptor* horn;
    tS3_descriptor* music;

    s3_reset();
    head = mk_desc(1, 0, 0, 0);
    memset(&ctx, 0, sizeof(ctx));
    ctx.data = bank;
    ctx.data_len = (int)strlen(bank);
    S3SoundBankReaderSkipWhitespace(&ctx);
    ExpectInt("engine record parses", S3SoundBankReadEntry(&ctx, "DATA/SOUND/", 0), 1);
    engine = head->next;
    ExpectInt("engine id", engine->sample_id, 5100);
    ExpectStr("engine file", engine->path, "DATA/SOUND/ENGNORM.WAV");
    ExpectInt("engine loops (repeat rate 0)", engine->repeat_rate, 0);
    ExpectInt("fixed volume has no spread", engine->min_volume == engine->max_volume && engine->min_volume == 200, 1);
    ExpectInt("engine pitch range is a ratio scaled by 0x10000", engine->min_pitch == 0x8000 && engine->max_pitch == 0x20000, 1);
    ExpectInt("no preload flag", engine->flags, 0);

    ExpectInt("horn record parses after a comment line", S3SoundBankReadEntry(&ctx, "DATA/SOUND/", 0), 1);
    horn = engine->next;
    ExpectInt("horn id", horn->sample_id, 5209);
    ExpectInt("horn plays once", horn->repeat_rate, 1);
    ExpectInt("unscaled pitch", horn->min_pitch == 0x10000 && horn->max_pitch == 0x10000, 1);

    ExpectInt("CDA record parses", S3SoundBankReadEntry(&ctx, "DATA/SOUND/", 0), 1);
    music = horn->next;
    ExpectInt("music id", music->sample_id, 9600);
    ExpectInt("music type is CDA", music->type, 2);
    ExpectStr("CDA file name is the bare track number", music->path, "2");
    ExpectInt("bank ends cleanly", S3SoundBankReadEntry(&ctx, "DATA/SOUND/", 0), 0);
}

/* S3SetSampleFilterCallbacks / S3ExecuteSampleFilterFuncs: the enable/disable filter hooks fire once per
 * descriptor state change. */
static int g_filter_enable_calls;
static int g_filter_disable_calls;
static int g_filter_last_tag;

static void C2_HOOK_FASTCALL filter_enable(tS3_effect_tag pEffect, tS3_sound_tag pTag) {
    (void)pEffect;
    g_filter_enable_calls++;
    g_filter_last_tag = pTag;
}

static void C2_HOOK_FASTCALL filter_disable(tS3_effect_tag pEffect, tS3_sound_tag pTag) {
    (void)pEffect;
    g_filter_disable_calls++;
    g_filter_last_tag = pTag;
}

static void test_sample_filters(void) {
    tS3_channel c;
    tS3_descriptor d;

    s3_reset();
    memset(&c, 0, sizeof(c));
    memset(&d, 0, sizeof(d));
    c.descriptor = &d;
    c.tag = 0x777;
    g_filter_enable_calls = g_filter_disable_calls = 0;

    S3SetSampleFilterCallbacks(filter_enable, NULL);
    ExpectInt("effects enabled", gS3_effects_enabled, 1);
    ExpectInt("disable defaults to the enable callback", gS3_sample_filter_disable_func == filter_enable, 1);
    S3SetSampleFilterCallbacks(filter_enable, filter_disable);
    ExpectInt("explicit disable callback", gS3_sample_filter_disable_func == filter_disable, 1);

    S3ExecuteSampleFilterFuncs(&c);
    ExpectInt("enable fires", g_filter_enable_calls, 1);
    ExpectInt("callback gets the tag", g_filter_last_tag, 0x777);
    ExpectInt("descriptor marked", d.effects_enabled, 1);
    S3ExecuteSampleFilterFuncs(&c);
    ExpectInt("enable fires once", g_filter_enable_calls, 1);

    S3SetSampleFilterCallbacks(NULL, NULL);
    ExpectInt("NULL enable disables effects", gS3_effects_enabled, 0);
    S3ExecuteSampleFilterFuncs(&c);
    /* A NULL disable callback falls back to the (unchanged) enable callback, so it is that one that fires. */
    ExpectInt("fallback disable callback fires", g_filter_enable_calls, 2);
    ExpectInt("explicit disable callback not used", g_filter_disable_calls, 0);
    ExpectInt("descriptor unmarked", d.effects_enabled, 0);
    S3SetSampleFilterCallbacks(filter_enable, filter_disable);
    S3SetSampleFilterCallbacks(NULL, filter_disable);
    S3ExecuteSampleFilterFuncs(&c);
    ExpectInt("effects stay off with no enable callback", g_filter_disable_calls, 0);
    c.descriptor->effects_enabled = 1;
    S3ExecuteSampleFilterFuncs(&c);
    ExpectInt("explicit disable callback fires", g_filter_disable_calls, 1);
    gS3_sample_filter_func = NULL;
    gS3_sample_filter_disable_func = NULL;
}

/* Builds an ambient-capable test source/outlet/descriptor fixture shared by the 3D start/bind/update tests. */
static tS3_descriptor* setup_ambient_fixture(tS3_outlet** pOutlet, tS3_sound_source** pSource) {
    tS3_descriptor* d;

    s3_reset();
    *pOutlet = mk_outlet(1);
    d = mk_desc(100, 0, 0, 1000);
    *pSource = s3_alloc(sizeof(tS3_sound_source));
    return d;
}

/* S3BindAmbientSoundToOutlet: error codes, parameter normalisation and the freshly-bound source state. */
static void test_bind_ambient(void) {
    tS3_outlet* o;
    tS3_sound_source* s;
    tS3_descriptor* midi;

    setup_ambient_fixture(&o, &s);
    midi = mk_desc(200, 1, 0, 0);
    (void)midi;

    ExpectInt("NULL source", S3BindAmbientSoundToOutlet(o, 100, NULL, 400.f, 10, 1, 100, 0, 0), eS3_error_nonexistant_source);
    ExpectInt("unknown sound", S3BindAmbientSoundToOutlet(o, 999, s, 400.f, 10, 1, 100, 0, 0), eS3_error_bad_id);
    ExpectInt("non-sample sound is accepted but ignored", S3BindAmbientSoundToOutlet(o, 200, s, 400.f, 10, 1, 100, 0, 0), eS3_error_none);
    ExpectInt("ignored sound leaves source alone", s->ambient | s->sound_id, 0);

    ExpectInt("bind succeeds", S3BindAmbientSoundToOutlet(o, 100, s, 400.f, 1500, 4, 300, -1, -5), eS3_error_none);
    ExpectInt("ambient", s->ambient, 1);
    ExpectInt("outlet", s->bound_outlet == o, 1);
    ExpectInt("sound id", s->sound_id, 100);
    ExpectInt("volume clamps to 255", s->volume, 255);
    ExpectNear("max distance (squared)", s->max_distance_sq, 400.0, 1e-4);
    ExpectInt("period", s->period, 1500);
    ExpectInt("negative pitch means 1.0", s->pitch, 0x10000);
    ExpectInt("negative speed means 1.0", s->speed, 0x10000);
    ExpectInt("repeats", s->ambient_repeats, 4);
    ExpectInt("first play is due immediately", s->time_since_last_played, 1500);
    ExpectInt("no channel yet", (s->channel != NULL) | s->tag, 0);

    S3BindAmbientSoundToOutlet(o, 100, s, 100.f, 0, -3, -1, 0x18000, 0x8000);
    ExpectInt("negative volume defaults to 128", s->volume, 128);
    ExpectInt("non-positive repeats become 0", s->ambient_repeats, 0);
    ExpectInt("explicit pitch kept", s->pitch, 0x18000);
    ExpectInt("explicit speed kept", s->speed, 0x8000);

    gS3_enabled = 0;
    s->volume = 5;
    ExpectInt("disabled bind is a no-op", S3BindAmbientSoundToOutlet(o, 100, s, 1.f, 1, 1, 77, 1, 1), eS3_error_none);
    ExpectInt("disabled leaves the source", s->volume, 5);
}

/* S3UpdateSoundSource: -1 means "leave alone", clamps, pitch/repeats/distance propagation to a bound channel and
 * the volume==0 teardown S3Service relies on. */
static void test_update_sound_source(void) {
    tS3_outlet* o;
    tS3_sound_source* s;
    tS3_descriptor* d;
    tS3_channel* c;

    d = setup_ambient_fixture(&o, &s);

    S3UpdateSoundSource(NULL, -1, s, 400.f, 1000, 3, 300, 0, -1);
    ExpectNear("max distance set", s->max_distance_sq, 400.0, 1e-4);
    ExpectInt("period set", s->period, 1000);
    ExpectInt("repeats set", s->ambient_repeats, 3);
    ExpectInt("volume clamped", s->volume, 255);
    ExpectInt("pitch <= 0 resets to 1.0", s->pitch, 0x10000);
    ExpectInt("speed -1 leaves it", s->speed, 0);

    S3UpdateSoundSource(NULL, -1, s, -1.f, -1, -1, -1, -1, -1);
    ExpectNear("all -1: distance kept", s->max_distance_sq, 400.0, 1e-4);
    ExpectInt("all -1: period kept", s->period, 1000);
    ExpectInt("all -1: volume kept", s->volume, 255);
    S3UpdateSoundSource(NULL, -1, s, -1.f, -1, -7, -5, -1, -9);
    ExpectInt("negative repeats clamp to 0", s->ambient_repeats, 0);
    ExpectInt("negative volume clamps to 0", s->volume, 0);
    ExpectInt("negative speed resets to 1.0", s->speed, 0x10000);

    s->volume = 50;
    S3UpdateSoundSource(NULL, 9999, s, -1.f, -1, -1, 10, -1, -1);
    ExpectInt("unknown sound id aborts the update", s->volume, 50);
    S3UpdateSoundSource(NULL, 100, s, -1.f, -1, -1, 10, -1, -1);
    ExpectInt("known sound id selects it", s->sound_id, 100);
    ExpectInt("and applies the update", s->volume, 10);

    gS3_enabled = 0;
    S3UpdateSoundSource(NULL, -1, s, -1.f, -1, -1, 99, -1, -1);
    ExpectInt("disabled: no-op", s->volume, 10);
    gS3_enabled = 1;
    S3UpdateSoundSource(NULL, -1, NULL, -1.f, -1, -1, 99, -1, -1);

    /* With a bound channel the changes propagate to it. */
    c = mk_channel(o);
    c->active = 1;
    c->tag = 0x101;
    c->descriptor = d;
    c->sound_source_ptr = s;
    s->channel = c;
    s->tag = 0x101;
    S3UpdateSoundSource(NULL, -1, s, 900.f, -1, 6, 120, 0x20000, -1);
    ExpectNear("channel max distance", c->max_distance_squared, 900.0, 1e-4);
    ExpectInt("channel repetitions", c->repetitions, 6);
    ExpectInt("channel volume", c->volume_multiplier, 120);
    ExpectInt("channel source rate follows pitch", c->source_rate, 2000);
    ExpectInt("channel stays bound", s->channel == c && s->tag == 0x101, 1);

    /* Volume 0 (what S3Service passes when an ambient channel dies) silences and unbinds. */
    S3UpdateSoundSource(NULL, -1, s, -1.f, -1, -1, 0, -1, -1);
    ExpectInt("source volume 0", s->volume, 0);
    ExpectInt("source unbound", (s->channel != NULL) | s->tag, 0);
    ExpectInt("channel queued for service", c->needs_service, 1);
    ExpectInt("channel no longer spatial", c->spatial_sound, 0);
}

/* S3StartSound3D / S3UpdateSourcePosition start paths that stay out of range (so no audio device is touched):
 * they still leave the computed channel template behind, which pins the pitch/speed rate scaling. */
static void test_3d_start_rate_scaling(void) {
    tS3_outlet* o;
    tS3_sound_source* s;
    tS3_descriptor* d;
    br_vector3 far_pos;
    br_vector3 vel;
    tS3_vector3 far_s3;

    d = setup_ambient_fixture(&o, &s);
    BrVector3Set(&far_pos, 1000.f, 0.f, 0.f);
    BrVector3Set(&vel, 0.f, 0.f, 0.f);

    ExpectInt("unknown sound", S3StartSound3D(o, 999, &far_pos, &vel, 1, 100, -1, -1), 0);
    ExpectInt("last error is bad_id", (int)gS3_last_error, eS3_error_bad_id);
    gS3_enabled = 0;
    ExpectInt("disabled", S3StartSound3D(o, 100, &far_pos, &vel, 1, 100, -1, -1), 0);
    gS3_enabled = 1;
    d->type = 1;
    ExpectInt("non-sample sound", S3StartSound3D(o, 100, &far_pos, &vel, 1, 100, -1, -1), 0);
    d->type = 0;

    /* pitch 1.2349 -> int(1234.89) = 1234, THEN speed 3.0 -> 3702 (scaling the untruncated 1234.89 would give 3704). */
    ExpectInt("out of range returns 0", S3StartSound3D(o, 100, &far_pos, &vel, 1, 300, 80929, 0x30000), 0);
    ExpectInt("rate = pitch, truncate, speed", gS3_channel_template.rate, 3702);
    ExpectInt("source rate matches", gS3_channel_template.source_rate, 3702);
    ExpectInt("volume clamped to 255", gS3_channel_template.source_volume, 255);
    ExpectNear("range is 150 squared units", gS3_channel_template.max_distance_squared, 150.0, 1e-4);

    o->independent_pitch = 1;
    S3StartSound3D(o, 100, &far_pos, &vel, 1, 100, 80929, 0x30000);
    ExpectInt("independent-pitch outlets ignore speed", gS3_channel_template.rate, 1234);
    o->independent_pitch = 0;
    S3StartSound3D(o, 100, &far_pos, &vel, 1, 100, -1, -1);
    ExpectInt("-1 pitch/speed mean 1.0", gS3_channel_template.rate, 1000);

    /* The ambient restart path computes the rate the same way. */
    far_s3.x = 1000.f;
    far_s3.y = far_s3.z = 0.f;
    s->ambient = 1;
    s->bound_outlet = o;
    s->sound_id = 100;
    s->pitch = 80929;
    s->speed = 0x30000;
    s->volume = 90;
    s->max_distance_sq = 150.f;
    s->position_ptr = &far_s3;
    s->brender_vector = 0;
    s->tag = 5;
    ExpectInt("ambient out of range returns 0", S3UpdateSourcePosition(s), 0);
    ExpectInt("ambient rate", gS3_channel_template.rate, 3702);
    ExpectInt("ambient volume", gS3_channel_template.source_volume, 90);
    ExpectInt("source left unbound", (s->channel != NULL) | s->tag, 0);
    ExpectNear("previous position seeded from the source", gS3_channel_template.prev_position.x, 1000.0, 1e-4);

    ExpectInt("NULL source", S3UpdateSourcePosition(NULL), 0);
    s->ambient = 0;
    s->tag = 7;
    ExpectInt("non-ambient source untouched path", S3UpdateSourcePosition(s), 0);
    ExpectInt("non-ambient source is unbound", s->tag, 0);
    s->ambient = 1;
    s->sound_id = 999;
    ExpectInt("bad id", S3UpdateSourcePosition(s), 0);
    ExpectInt("bad id recorded", (int)gS3_last_error, eS3_error_bad_id);
    s->sound_id = 100;
    d->buffer_description = NULL;
    ExpectInt("unloaded sample", S3UpdateSourcePosition(s), eS3_error_nonexistant_source);
}

/* S3StartSound: only the failure paths that need no audio device. */
static void test_start_sound_failures(void) {
    tS3_outlet* o;
    tS3_outlet* empty;

    s3_reset();
    o = mk_outlet(1);
    empty = mk_outlet(2);
    mk_desc(100, 0, 0, 1000);
    ExpectInt("NULL outlet", S3StartSound(NULL, 100), 0);
    ExpectInt("NULL outlet error", (int)gS3_last_error, eS3_error_bad_id);
    gS3_last_error = eS3_error_none;
    ExpectInt("unknown sound", S3StartSound(o, 999), 0);
    ExpectInt("unknown sound error", (int)gS3_last_error, eS3_error_bad_id);
    ExpectInt("no channels to allocate", S3StartSound(empty, 100), 0);
    ExpectInt("channel alloc error", (int)gS3_last_error, eS3_error_channel_alloc);
    gS3_enabled = 0;
    ExpectInt("disabled", S3StartSound(o, 100), 0);
}

/* Outlet-level controls: volume clamp, S3SetVolume fan-out, active channel counting, stopping, S3StopSound. */
static void test_outlet_controls(void) {
    tS3_outlet* o1;
    tS3_outlet* o2;
    tS3_channel* a;
    tS3_channel* b;
    tS3_channel* c;
    tS3_descriptor* d;

    s3_reset();
    o1 = mk_outlet(1);
    o2 = mk_outlet(2);
    d = mk_desc(100, 0, 0, 1000);
    a = mk_channel(o1);
    b = mk_channel(o1);
    c = mk_channel(o2);

    ExpectInt("zero active channels", S3CountActiveChannels(o1), 0);
    a->active = 1;
    b->active = 1;
    c->active = 1;
    a->tag = 0x101;
    b->tag = 0x201;
    c->tag = 0x102;
    a->descriptor = b->descriptor = c->descriptor = d;
    a->spatial_sound = 1;
    ExpectInt("two active channels", S3CountActiveChannels(o1), 2);
    gS3_enabled = 0;
    ExpectInt("disabled count", S3CountActiveChannels(o1), 0);
    ExpectInt("disabled stop", S3StopOutletSound(o1), 0);
    ExpectInt("disabled leaves channels", a->needs_service, 0);
    gS3_enabled = 1;

    S3SetOutletVolume(o1, 400);
    ExpectInt("outlet volume clamps high", o1->volume, 255);
    S3SetOutletVolume(o1, 3);
    ExpectInt("outlet volume clamps low", o1->volume, 10);
    ExpectInt("NULL outlet volume", S3SetOutletVolume(NULL, 50), 0);
    S3SetVolume(-20);
    ExpectInt("global volume fans out (clamped to 0, then 10)", o2->volume, 10);
    S3SetVolume(128);
    ExpectInt("global volume o1", o1->volume, 128);
    ExpectInt("global volume o2", o2->volume, 128);

    ExpectInt("stop outlet", S3StopOutletSound(o1), 0);
    ExpectInt("spatial flag cleared", a->spatial_sound, 0);
    ExpectInt("channels queued for service", a->needs_service & b->needs_service, 1);
    ExpectInt("other outlet untouched", c->needs_service, 0);
    ExpectInt("stop all", S3StopAllOutletSounds(), 0);
    ExpectInt("other outlet stopped", c->needs_service, 1);

    c->needs_service = 0;
    ExpectInt("S3StopSound(0)", S3StopSound(0), eS3_error_bad_stag);
    ExpectInt("S3StopSound(unknown)", S3StopSound(0x999), eS3_error_bad_stag);
    ExpectInt("S3StopSound(tag)", S3StopSound(0x102), eS3_error_none);
    ExpectInt("stopped channel reserved for service", c->needs_service, 1);
    ExpectInt("stopped channel muted", c->source_volume, 0);
    ExpectInt("stopped channel reason", c->termination_reason, eS3_tr_stopped);
}

/* S3Service: needs_service channels are retired (tag cleared except for MIDI), the cockpit flag is latched even when
 * disabled, and a moved-things call refreshes the listener vectors. S3ServiceChannel/S3SoundStillPlaying report
 * "not playing" for channels without a device voice. */
static void test_service(void) {
    tS3_outlet* o;
    tS3_channel* sample;
    tS3_channel* midi;
    tS3_channel* idle;
    tS3_descriptor* d;
    br_vector3 listener;

    s3_reset();
    o = mk_outlet(1);
    d = mk_desc(100, 0, 0, 1000);
    sample = mk_channel(o);
    midi = mk_channel(o);
    idle = mk_channel(o);
    sample->active = 1;
    sample->needs_service = 1;
    sample->tag = 0x101;
    sample->descriptor = d;
    midi->type = 1;
    midi->active = 1;
    midi->needs_service = 1;
    midi->tag = 0x201;
    midi->descriptor = d;
    idle->tag = 0x301;

    gS3_enabled = 0;
    S3Service(1, 0);
    ExpectInt("disabled still latches the cockpit flag", gS3_inside_cockpit, 1);
    ExpectInt("disabled does not retire channels", sample->needs_service, 1);
    gS3_enabled = 1;

    BrVector3Set(&listener, 3.f, 0.f, 0.f);
    gS3_listener_pos_ptr = &listener;
    gS3_listener_pos_is_brender = 1;
    S3Service(0, 1);
    ExpectInt("cockpit flag follows the argument", gS3_inside_cockpit, 0);
    ExpectInt("sample channel retired", sample->active | sample->needs_service | sample->tag, 0);
    ExpectInt("MIDI channel retired", midi->active | midi->needs_service, 0);
    ExpectInt("MIDI tag survives", midi->tag, 0x201);
    ExpectInt("idle channel untouched", idle->tag, 0x301);
    ExpectNear("things-moved refreshes the listener", gS3_listener_position_now.v[0], 3.0, 1e-4);

    S3Service(0, 2);
    ExpectNear("things-moved == 2 skips the refresh", gS3_listener_position_now.v[0], 3.0, 1e-4);

    sample->type = 0;
    ExpectInt("sample without voice is not playing", S3ServiceChannel(sample), 0);
    sample->type = 2;
    ExpectInt("CDA channel not playing without a stream", S3ServiceChannel(sample), 0);
    sample->type = 77;
    ExpectInt("unknown channel type", S3ServiceChannel(sample), 0);
    sample->type = 0;
    sample->tag = 0x401;
    ExpectInt("still-playing: tag 0", S3SoundStillPlaying(0), 0);
    ExpectInt("still-playing: unknown tag", S3SoundStillPlaying(0x999), 0);
    ExpectInt("still-playing: no voice", S3SoundStillPlaying(0x401), 0);
    gS3_enabled = 0;
    ExpectInt("still-playing: disabled", S3SoundStillPlaying(0x401), 0);
    gS3_enabled = 1;

    ExpectInt("CDA stop returns success", S3StopCDAChannel(sample), 0);
}

/* game/sound.c leaves: outlet index table, the stubbed hardware query, and the gSound_enabled gating of the
 * DRS3 -> S3 dispatchers (with S3 itself disabled/empty so no piping or audio is touched). */
static void test_drs3_dispatch(void) {
    tS3_outlet* saved[7];
    tS3_outlet fake[3];
    tS3_outlet stray;
    int saved_enabled;
    tS3_outlet* o;
    tS3_channel* c;
    tS3_descriptor* d;

    saved_enabled = gSound_enabled;
    memcpy(saved, gIndexed_outlets, sizeof(saved));
    memset(gIndexed_outlets, 0, sizeof(gIndexed_outlets));
    gIndexed_outlets[1] = &fake[0];
    gIndexed_outlets[3] = &fake[1];
    gIndexed_outlets[6] = &fake[2];
    ExpectInt("outlet by index", GetOutletFromIndex(3) == &fake[1], 1);
    ExpectInt("empty slot", GetOutletFromIndex(2) == NULL, 1);
    ExpectInt("index by outlet", GetIndexFromOutlet(&fake[0]), 1);
    ExpectInt("index of the last slot", GetIndexFromOutlet(&fake[2]), 6);
    ExpectInt("unknown outlet maps to 0", GetIndexFromOutlet(&stray), 0);
    memcpy(gIndexed_outlets, saved, sizeof(saved));

    gSound_enabled = 0;
    ExpectInt("FUN_005648ac is a constant stub", FUN_005648ac(0), 12);
    ExpectInt("FUN_004557c0 disabled", FUN_004557c0(0), 0);
    ExpectInt("DRS3ReleaseSound disabled", DRS3ReleaseSound(100), 0);
    ExpectInt("DRS3StartSound disabled", (int)DRS3StartSound(NULL, 100), 0);
    ExpectInt("DRS3StartSound3D disabled", DRS3StartSound3D(NULL, 100, NULL, NULL, 1, 1, 1, 1), 0);
    ExpectInt("DRS3StopAllOutletSoundsExceptCDA disabled", DRS3StopAllOutletSoundsExceptCDA(), 0);
    ExpectInt("DRS3StartSoundNoPiping disabled", DRS3StartSoundNoPiping(NULL, 100), 0);
    ExpectInt("DRS3ChangeVolume disabled", DRS3ChangeVolume(1, 1), 0);
    ExpectInt("DRS3StopSound disabled", DRS3StopSound(1), 0);
    ExpectInt("DRS3SoundStillPlaying disabled", DRS3SoundStillPlaying(1), 0);
    ExpectInt("DRS3SetOutletVolume disabled", DRS3SetOutletVolume(NULL, 1), 0);
    ExpectInt("DRS3StopOutletSound disabled", DRS3StopOutletSound(NULL), 0);
    ExpectInt("DRS3LoadSample disabled", DRS3LoadSample(1), 0);

    gSound_enabled = 1;
    ExpectInt("FUN_004557c0 enabled", FUN_004557c0(0), 12);
    s3_reset();
    o = mk_outlet(1);
    d = mk_desc(100, 0, 0, 1000);
    c = mk_channel(o);
    c->active = 1;
    c->tag = 0x101;
    c->descriptor = d;
    ExpectInt("enabled passes through to S3Release", DRS3ReleaseSound(999), eS3_error_bad_id);
    ExpectInt("enabled passes through to S3LoadSample", DRS3LoadSample(999), eS3_error_bad_id);
    DRS3SetOutletVolume(o, 3);
    ExpectInt("DRS3SetOutletVolume reaches the outlet", o->volume, 10);
    ExpectInt("DRS3ChangeVolume reaches the channel", DRS3ChangeVolume(0x101, -1), eS3_error_none);
    ExpectInt("negative volume means 128", c->volume_multiplier, 128);
    ExpectInt("DRS3ChangeVolume unknown tag", DRS3ChangeVolume(0x999, 5), eS3_error_bad_stag);
    ExpectInt("DRS3SoundStillPlaying without voice", DRS3SoundStillPlaying(0x101), 0);
    ExpectInt("DRS3StartSoundNoPiping unknown sound", DRS3StartSoundNoPiping(o, 999), 0);
    ExpectInt("DRS3StopSound reaches the channel", DRS3StopSound(0x101), eS3_error_none);
    ExpectInt("channel queued for service", c->needs_service, 1);
    c->needs_service = 0;
    ExpectInt("DRS3StopOutletSound reaches the outlet", DRS3StopOutletSound(o), 0);
    ExpectInt("channel stopped", c->needs_service, 1);
    gSound_enabled = saved_enabled;
}

/* Reads everything written to a tmpfile back as a string (test fixture, <= 1 KiB). */
static const char* slurp(FILE* f, char* buf, size_t size) {
    size_t n;

    fflush(f);
    rewind(f);
    n = fread(buf, 1, size - 1, f);
    buf[n] = '\0';
    return buf;
}

/* WriteOutSoundSpec: the textual soundfx block of the special-volume edit-mode save format. */
static void test_write_out_sound_spec(void) {
    tSpecial_volume_soundfx_data spec;
    char buf[1024];
    FILE* f;

    memset(&spec, 0, sizeof(spec));
    f = tmpfile();
    if (f == NULL) {
        C2TestFail("tmpfile");
        return;
    }
    spec.periodicity = kSoundFxPeriodicity_None;
    WriteOutSoundSpec(f, &spec);
    ExpectStr("none", slurp(f, buf, sizeof(buf)), "NONE\t\t\t\t\t// sound time type\n");
    fclose(f);

    f = tmpfile();
    spec.periodicity = kSoundFxPeriodicity_Periodic;
    spec.period = 2500;
    spec.max_deviation = 32768;
    spec.count_sound_alternatives = 2;
    spec.sound_alternatives[0] = 4001;
    spec.sound_alternatives[1] = 4002;
    WriteOutSoundSpec(f, &spec);
    ExpectStr("periodic", slurp(f, buf, sizeof(buf)),
        "PERIODIC\t\t\t\t\t// sound time type\n"
        "2.50\t\t\t\t\t// period\n"
        "50\t\t\t\t\t// max deviation\n"
        "2\t\t\t\t\t// num sounds\n"
        "4001\t\t\t\t\t// sound ID\n"
        "4002\t\t\t\t\t// sound ID\n");
    fclose(f);

    f = tmpfile();
    memset(&spec, 0, sizeof(spec));
    spec.periodicity = kSoundFxPeriodicity_Random;
    spec.random.min_gap = 500;
    spec.random.max_gap = 1250;
    spec.count_sound_alternatives = 1;
    spec.sound_alternatives[0] = 77;
    WriteOutSoundSpec(f, &spec);
    ExpectStr("random", slurp(f, buf, sizeof(buf)),
        "RANDOM\t\t\t\t\t// sound time type\n"
        "0.50,1.25\t\t\t\t\t// min,max gap\n"
        "0\t\t\t\t\t// max deviation\n"
        "1\t\t\t\t\t// num sounds\n"
        "77\t\t\t\t\t// sound ID\n");
    fclose(f);

    f = tmpfile();
    memset(&spec, 0, sizeof(spec));
    spec.periodicity = kSoundFxPeriodicity_Continuous;
    WriteOutSoundSpec(f, &spec);
    ExpectStr("continuous", slurp(f, buf, sizeof(buf)),
        "CONTINUOUS\t\t\t\t\t// sound time type\n"
        "0\t\t\t\t\t// max deviation\n"
        "0\t\t\t\t\t// num sounds\n");
    fclose(f);
}

#if defined(_M_IX86) && defined(C2_HAVE_ASM_WAVE4_F_S3)
/* Original asm of the Batch 2 leaves (asm_wave4_f_s3.c, from regen_asm_wave4_f_batch2.sh). */
extern int CALL_ASM_S3CalculatePriority(int pPriority, int pVolumeFactor);
extern int CALL_ASM_S3GenerateTag(tS3_outlet* pOutlet);
extern tS3_channel* CALL_ASM_S3GetChannelForTag(int pTag);
extern void CALL_ASM_S3CalculateRandomizedFields(tS3_channel* chan, tS3_descriptor* desc);
extern int CALL_ASM_S3Calculate3D(tS3_channel* pChannel, int pAmbient);
extern void CALL_ASM_S3UpdateListenerVectors(void);
extern int CALL_ASM_S3IRandomBetween(int pMin, int pMax, int pDefault);
extern int CALL_ASM_S3IRandomBetweenLog(int pMin, int pMax, int pDefault);
extern void CALL_ASM_S3SoundBankReaderSkipWhitespace(tS3_soundbank_read_ctx* pContext);
extern void CALL_ASM_WriteOutSoundSpec(FILE* pF, tSpecial_volume_soundfx_data* pSpec);

/* C-vs-original-asm differential bench. Runs only in an x86 MSVC tree that has CARMA2_HW.EXE (see
 * regen_asm_wave4_f_batch2.sh); the portable 64-bit build and CI never compile it. */
static void test_asm_wave4_f_s3(void) {
    tS3_channel a;
    tS3_channel b;
    tS3_descriptor d;
    tS3_buffer_desc bd;
    tS3_outlet o;
    int i;
    int j;
    static const float xs[] = { 0.f, 0.3f, 3.f, 10.f, 77.7f, 149.f, 400.f };
    static const float vs[] = { 0.f, -20.f, 20.f, -1000.f, 1000.f, 0.1f };

    s3_reset();
    for (i = 0; i < 40; i++) {
        ExpectInt("asm priority", CALL_ASM_S3CalculatePriority(i - 5, i * 7 - 90), S3CalculatePriority(i - 5, i * 7 - 90));
    }
    memset(&o, 0, sizeof(o));
    o.id = 5;
    gS3_tag_seed = 0x300;
    i = CALL_ASM_S3GenerateTag(&o);
    gS3_tag_seed = 0x300;
    ExpectInt("asm tag", i, S3GenerateTag(&o));

    BrVector3Set(&gS3_listener_left_now, 0.6f, 0.f, 0.8f);
    BrVector3Set(&gS3_listener_position_now, 1.f, 2.f, 3.f);
    BrVector3Set(&gS3_listener_vel_now, 1.f, 0.f, 0.f);
    for (j = 0; j < 2; j++) {
        gS3_inside_cockpit = j;
        for (i = 0; i < (int)(sizeof(xs) / sizeof(xs[0])); i++) {
            int k;

            for (k = 0; k < (int)(sizeof(vs) / sizeof(vs[0])); k++) {
                int amb;

                for (amb = 0; amb < 2; amb++) {
                    memset(&a, 0, sizeof(a));
                    a.max_distance_squared = 22500.f;
                    a.source_volume = 200;
                    a.source_rate = 22050;
                    a.position.x = 1.f + xs[i];
                    a.position.y = 2.f - xs[i] / 3.f;
                    a.position.z = 3.f;
                    a.velocity.x = vs[k];
                    b = a;
                    ExpectInt("asm Calculate3D result", CALL_ASM_S3Calculate3D(&a, amb), S3Calculate3D(&b, amb));
                    ExpectInt("asm Calculate3D rate", a.rate, b.rate);
                    ExpectInt("asm Calculate3D volume", a.volume_multiplier, b.volume_multiplier);
                    ExpectNear("asm Calculate3D pan", a.field_0x28, b.field_0x28, 1e-4);
                }
            }
        }
    }

    gS3_delta_time = 37;
    BrVector3Set(&gS3_listener_position_now, 0.1f, 0.7f, -3.3f);
    BrVector3Set(&gS3_listener_position_old, 0.f, 0.2f, 1.f);
    CALL_ASM_S3UpdateListenerVectors();
    {
        br_vector3 vel_asm = gS3_listener_vel_now;
        br_vector3 left_asm = gS3_listener_left_now;

        BrVector3Set(&gS3_listener_position_old, 0.f, 0.2f, 1.f);
        S3UpdateListenerVectors();
        for (i = 0; i < 3; i++) {
            ExpectNear("asm listener velocity", vel_asm.v[i], gS3_listener_vel_now.v[i], 1e-4);
            ExpectNear("asm listener left", left_asm.v[i], gS3_listener_left_now.v[i], 1e-4);
        }
    }

    memset(&d, 0, sizeof(d));
    memset(&bd, 0, sizeof(bd));
    bd.sample_rate = 22050;
    d.buffer_description = &bd;
    d.min_volume = 10;
    d.max_volume = 90;
    d.min_pitch = 0x8000;
    d.max_pitch = 0x18000;
    for (i = 0; i < 50; i++) {
        memset(&a, 0, sizeof(a));
        a.field_0x28 = 0.5f;
        b = a;
        srand(i + 1);
        CALL_ASM_S3CalculateRandomizedFields(&a, &d);
        srand(i + 1);
        S3CalculateRandomizedFields(&b, &d);
        ExpectInt("asm randomized volume", a.source_volume, b.source_volume);
        ExpectInt("asm randomized rate", a.rate, b.rate);
        ExpectNear("asm randomized pan", a.field_0x28, b.field_0x28, 1e-4);
        srand(i + 1);
        j = CALL_ASM_S3IRandomBetween(5, 500, 9);
        srand(i + 1);
        ExpectInt("asm IRandomBetween", j, S3IRandomBetween(5, 500, 9));
        srand(i + 1);
        j = CALL_ASM_S3IRandomBetweenLog(0x10000, 0x40000, 1000);
        srand(i + 1);
        ExpectInt("asm IRandomBetweenLog", j, S3IRandomBetweenLog(0x10000, 0x40000, 1000));
    }
}
#endif

extern tS3_descriptor* C2_HOOK_FASTCALL S3GetDescriptorByID(int pSample_id);
extern int C2_HOOK_FASTCALL S3CheckWavHeader(tS3_wav_file* pWav_buffer, tS3_wav_chunk_info_header** pWav_format_info_header, void** pSamples, int* pSample_size);

extern int gAmbient_sound;

static void test_env_sound_off(void) {
    gAmbient_sound = 0;
    DoEnvSound(NULL, NULL, kSoundFx_Saturated, NULL, 0.f, NULL);
    gAmbient_sound = 1;
    DoEnvSound(NULL, NULL, kSoundFx_None, NULL, 0.f, NULL);
    gAmbient_sound = 0;
}

/* Invariant: FoundSoundSource parses 2-digit track generator indices from
 * actor->model->identifier, selects fx2_noncar when type==noncar && id[3]=='!',
 * and caps collection at 20 (0x14) entries. */
static void test_found_sound_source(void) {
    tTrackSoundGenerator generators[16];
    tEnvironment_sound_generator_info entries[22];
    tEnvironment_sound_generator_vector vec;
    tTrackSoundGenerator* saved_gens = gProgram_state.track_sound_generators;
    br_actor actor;
    br_model model;

    memset(generators, 0, sizeof(generators));
    memset(entries, 0, sizeof(entries));
    memset(&actor, 0, sizeof(actor));
    memset(&model, 0, sizeof(model));

    generators[12].type = kSoundGeneratorType_noncar;
    generators[12].fx.sound_alternatives[0] = 111;
    generators[12].fx2_noncar.sound_alternatives[0] = 222;
    generators[3].type = kSoundGeneratorType_actor;
    generators[3].fx.sound_alternatives[0] = 333;
    generators[3].fx2_noncar.sound_alternatives[0] = 444;

    gProgram_state.track_sound_generators = generators;
    vec.count = 0;
    vec.sources = entries;

    model.identifier = "&12SRC";
    actor.model = &model;
    actor.identifier = "SND_A";
    BrVector3Set(&actor.t.t.translate.t, 1.f, 2.f, 3.f);
    FoundSoundSource(&actor, &vec);
    ExpectInt("count incremented to 1", vec.count, 1);
    ExpectInt("noncar normal chooses fx", entries[0].soundfx.sound_alternatives[0], 111);
    ExpectNear("copied actor pos x", entries[0].pos.v[0], 1.f, 1e-4);

    actor.identifier = "SND!A";
    FoundSoundSource(&actor, &vec);
    ExpectInt("noncar '!' chooses fx2_noncar", entries[1].soundfx.sound_alternatives[0], 222);

    model.identifier = "&03SRC";
    actor.identifier = "SND!A";
    FoundSoundSource(&actor, &vec);
    ExpectInt("non-noncar '!' still chooses fx", entries[2].soundfx.sound_alternatives[0], 333);

    vec.count = 0x14;
    FoundSoundSource(&actor, &vec);
    ExpectInt("cap at 0x14 entries", vec.count, 0x14);

    gProgram_state.track_sound_generators = saved_gens;
}

/* Invariant: S3GetDescriptorByID walks descriptors and follows low_memory_alternative,
 * and S3CheckWavHeader validates RIFF/WAVE headers, skips non-fmt/data chunks, and
 * rejects truncated fmt or missing data chunks. */
static void test_s3_descriptor_and_wav_header(void) {
    tS3_state saved_state = gS3_state;
    tS3_descriptor d1;
    tS3_descriptor d2;
    tS3_descriptor d3;
    struct {
        tS3_riff_chunk_header riff_header;
        char wave_magic[4];
        tS3_riff_chunk_header fmt_hdr;
        tS3_wav_chunk_info_header fmt_body;
        tS3_riff_chunk_header junk_hdr;
        br_uint_8 junk_data[4];
        tS3_riff_chunk_header data_hdr;
        br_uint_8 samples[8];
    } wav;
    tS3_wav_chunk_info_header* out_fmt = NULL;
    void* out_samples = NULL;
    int out_size = 0;

    memset(&d1, 0, sizeof(d1));
    memset(&d2, 0, sizeof(d2));
    memset(&d3, 0, sizeof(d3));
    d1.sample_id = 10;
    d1.low_memory_alternative = -1;
    d1.next = &d2;
    d2.sample_id = 20;
    d2.low_memory_alternative = 30;
    d2.next = &d3;
    d3.sample_id = 30;
    d3.low_memory_alternative = -1;
    gS3_state.descriptors = &d1;

    ExpectInt("find direct descriptor", S3GetDescriptorByID(10) == &d1, 1);
    ExpectInt("follow low_memory_alternative", S3GetDescriptorByID(20) == &d3, 1);
    ExpectInt("missing descriptor returns NULL", S3GetDescriptorByID(999) == NULL, 1);

    memset(&wav, 0, sizeof(wav));
    memcpy(wav.riff_header.magic, "RIFF", 4);
    wav.riff_header.chunk_size = (br_uint_32)(sizeof(wav) - sizeof(tS3_riff_chunk_header));
    memcpy(wav.wave_magic, "WAVE", 4);
    memcpy(wav.fmt_hdr.magic, "fmt ", 4);
    wav.fmt_hdr.chunk_size = sizeof(tS3_wav_chunk_info_header);
    wav.fmt_body.type_format = 1;
    wav.fmt_body.number_of_channels = 2;
    wav.fmt_body.sample_rate = 22050;
    wav.fmt_body.bits_per_sample = 16;
    memcpy(wav.junk_hdr.magic, "JUNK", 4);
    wav.junk_hdr.chunk_size = sizeof(wav.junk_data);
    memcpy(wav.data_hdr.magic, "data", 4);
    wav.data_hdr.chunk_size = sizeof(wav.samples);

    ExpectInt("valid WAV header succeeds",
        S3CheckWavHeader((tS3_wav_file*)&wav, &out_fmt, &out_samples, &out_size), 1);
    ExpectInt("WAV fmt pointer", out_fmt == &wav.fmt_body, 1);
    ExpectInt("WAV samples pointer", out_samples == wav.samples, 1);
    ExpectInt("WAV sample size", out_size, (int)sizeof(wav.samples));

    /* Truncated fmt chunk fails. */
    wav.fmt_hdr.chunk_size = 8;
    ExpectInt("truncated fmt chunk fails",
        S3CheckWavHeader((tS3_wav_file*)&wav, &out_fmt, &out_samples, &out_size), 0);
    wav.fmt_hdr.chunk_size = sizeof(tS3_wav_chunk_info_header);

    /* Bad WAVE magic fails and clears outputs. */
    memcpy(wav.wave_magic, "NOPE", 4);
    ExpectInt("bad WAVE magic fails",
        S3CheckWavHeader((tS3_wav_file*)&wav, &out_fmt, &out_samples, &out_size), 0);
    ExpectInt("failed check clears fmt", out_fmt == NULL, 1);
    ExpectInt("failed check clears samples", out_samples == NULL, 1);
    ExpectInt("failed check clears size", out_size, 0);

    gS3_state = saved_state;
}

extern int gDisable_sound;
extern void C2_HOOK_FASTCALL ApplySound(tPipe_chunk** pChunk);

/* Invariant: a replay plays a recorded sound as it was: ApplySound (0x004c9370) starts one with a place there, and
 * one without a place with its volumes on the left and on the right. */
static void test_sound_in_a_replay(void) {
    static tU8 chunk_space[64];
    tPipe_chunk_sound* chunk = (tPipe_chunk_sound*)chunk_space;
    tPipe_chunk* pointer = (tPipe_chunk*)chunk;
    tS3_outlet* saved = gIndexed_outlets[1];
    int saved_enabled = gSound_enabled;
    tS3_outlet* o;
    tS3_channel* c;

    s3_reset();
    gSound_enabled = 1;
    gProgram_state.racing = 0; /* do not record it again */
    o = mk_outlet(1);
    mk_desc(5000, 0, 0, 1000);
    c = mk_channel(o);
    gIndexed_outlets[1] = o;
    memset(chunk_space, 0, sizeof(chunk_space));
    chunk->field_0x0 = 5000;
    chunk->field_0x4 = 0x10000;
    chunk->field_0x14 = 1;

    BrVector3Set((br_vector3*)&chunk->field_0x8, 4.f, 0.f, 3.f);
    chunk->field_0x16 = 200;
    ApplySound(&pointer);
    ExpectInt("with a place: a sound in the world", c->spatial_sound, 1);
    ExpectNear("its place", c->position.x, 4.0, 0.0);
    ExpectInt("its volume", c->source_volume, 200);

    c->active = 0;
    BrVector3Set((br_vector3*)&chunk->field_0x8, 0.f, 0.f, 0.f);
    chunk->field_0x16 = (90 << 8) | 60;
    ApplySound(&pointer);
    ExpectInt("without a place", c->spatial_sound, 0);
    ExpectInt("the mean of both volumes", c->volume_multiplier, 75);
    ExpectNear("more on the right", c->field_0x28, (90 - 60) / 255.0, 1e-6);

    gIndexed_outlets[1] = saved;
    gSound_enabled = saved_enabled;
    s3_reset();
}

extern tS3_outlet* gDriver_outlet;
extern tS3_outlet* gEngine_outlet;
extern tS3_outlet* gCar_outlet;
extern int gSound_available;
extern int gSound_sources_inited;
extern void C2_HOOK_FASTCALL DisposeSoundSources(void);

/* Invariant: at the end of a race DisposeSoundSources (0x00455de0) stops the outlet of the engines, and leaves the
 * one of the driver's own sounds alone. */
static void test_engines_stop_after_the_race(void) {
    tS3_outlet* saved[3];
    int saved_enabled = gSound_enabled;
    int saved_available = gSound_available;
    tS3_channel* driver;
    tS3_channel* engine;

    saved[0] = gIndexed_outlets[0];
    saved[1] = gEngine_outlet;
    saved[2] = gCar_outlet;
    s3_reset();
    gIndexed_outlets[0] = mk_outlet(1);
    gEngine_outlet = mk_outlet(2);
    gCar_outlet = mk_outlet(3);
    driver = mk_channel(gIndexed_outlets[0]);
    engine = mk_channel(gEngine_outlet);
    driver->active = engine->active = 1;
    driver->descriptor = engine->descriptor = mk_desc(100, 0, 0, 1000);
    driver->tag = 0x101;
    engine->tag = 0x202;
    gSound_available = gSound_enabled = gSound_sources_inited = 1;
    memset(&gProgram_state, 0, sizeof(gProgram_state));
    DisposeSoundSources();
    ExpectInt("the sources are gone", gSound_sources_inited, 0);
    ExpectInt("the engine stops", engine->termination_reason, eS3_tr_stopped);
    ExpectInt("the driver's sound goes on", driver->termination_reason, eS3_tr_natural);

    gIndexed_outlets[0] = saved[0];
    gEngine_outlet = saved[1];
    gCar_outlet = saved[2];
    gSound_enabled = saved_enabled;
    gSound_available = saved_available;
    s3_reset();
}

extern int gAmbient_sound;
extern tU32 gNext_sound_generator_munging;
extern int gCount_environmental_sound_sources;
extern tEnvironment_sound_generator_info gEnvironmental_sound_sources_buffer[2][20];
extern tU32 gLast_tick_count;
extern void C2_HOOK_FASTCALL MungeSoundGenerators(void);

/* Invariant: a sound that belongs to a place of the track plays when the camera is less than 100 away, and the list of such
 * sounds is not written past its end, as the original does (MungeSoundGenerators, 0x00456ea0). In the port it stopped at 10. */
static void test_sounds_of_places(void) {
    static tTrackSoundGenerator generators[30];
    static tTrack_square column[1];
    static tTrack_square* columns[1] = { column };
    tTrack_spec track = gProgram_state.track_spec;
    int i;

    for (i = 0; i < 3; i++) {
        generators[i].type = kSoundGeneratorType_point;
        generators[i].fx.periodicity = kSoundFxPeriodicity_Random;
        generators[i].fx.field_0xc = 0x7fffffff;
    }
    BrVector3Set(&generators[0].point, 0.f, 0.f, 99.f);
    BrVector3Set(&generators[1].point, 0.f, 101.f, 0.f);
    BrVector3Set(&generators[2].point, 5.f, 0.f, 0.f);
    BrMatrix34Identity(&gCamera_to_world);
    /* a track of one square without anything on it */
    gProgram_state.track_spec.origin_x = gProgram_state.track_spec.origin_z = -500.f;
    gProgram_state.track_spec.column_size_x = gProgram_state.track_spec.column_size_z = 1000.f;
    gProgram_state.track_spec.ncolumns_x = gProgram_state.track_spec.ncolumns_z = 1;
    gProgram_state.track_spec.columns = columns;
    gProgram_state.track_sound_generators = generators;
    gProgram_state.count_track_sound_generators = 3;
    gAmbient_sound = 1;
    gLast_tick_count = 100000;
    gNext_sound_generator_munging = 0;
    MungeSoundGenerators();
    ExpectInt("two are near enough", gCount_environmental_sound_sources, 2);

    for (i = 0; i < 30; i++) {
        generators[i] = generators[2];
    }
    gProgram_state.count_track_sound_generators = 30;
    MungeSoundGenerators();
    ExpectInt("no more than there is room for", gCount_environmental_sound_sources, 20);

    gCount_environmental_sound_sources = 0;
    gProgram_state.track_spec = track;
    gProgram_state.track_sound_generators = NULL;
    gProgram_state.count_track_sound_generators = 0;
    gAmbient_sound = 0;
    gLast_tick_count = 0;
    memset(gEnvironmental_sound_sources_buffer, 0, sizeof(gEnvironmental_sound_sources_buffer));
}

static const tC2_test g_tests[] = {
    C2_TEST(listener_vectors),
    C2_TEST(3d_environment),
    C2_TEST(calculate_3d),
    C2_TEST(priority_and_tags),
    C2_TEST(allocate_channel),
    C2_TEST(unbind_and_release_outlet),
    C2_TEST(sound_source_lifecycle),
    C2_TEST(random_ranges),
    C2_TEST(randomized_fields),
    C2_TEST(sample_and_descriptors),
    C2_TEST(soundbank_reader),
    C2_TEST(generated_test_soundbank_layout),
    C2_TEST(sample_filters),
    C2_TEST(bind_ambient),
    C2_TEST(update_sound_source),
    C2_TEST(3d_start_rate_scaling),
    C2_TEST(start_sound_failures),
    C2_TEST(outlet_controls),
    C2_TEST(service),
    C2_TEST(drs3_dispatch),
    C2_TEST(write_out_sound_spec),
#if defined(_M_IX86) && defined(C2_HAVE_ASM_WAVE4_F_S3)
    C2_TEST(asm_wave4_f_s3),
#endif
    C2_TEST(env_sound_off),
    C2_TEST(found_sound_source),
    C2_TEST(s3_descriptor_and_wav_header),
    C2_TEST(sound_in_a_replay),
    C2_TEST(engines_stop_after_the_race),
    C2_TEST(sounds_of_places),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("s3", g_tests, argc, argv, NULL);
}
