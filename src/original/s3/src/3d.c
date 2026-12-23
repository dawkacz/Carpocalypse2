#include "../include/s3/internal/3d.h"

#include "audio.h"
#include "../include/s3/internal/sample.h"

#include "platform.h"

#include "carpocalypse2_macros.h"

#include "c2_math.h"
#include <stddef.h>
#include "c2_string.h"


// GLOBAL: CARMA2_HW 0x006b2c6c
float gFLOAT_006b2c6c;

// GLOBAL: CARMA2_HW 0x006b2c4c
float gFLOAT_006b2c4c;

// GLOBAL: CARMA2_HW 0x006b2c68
float gFLOAT_006b2c68;

// GLOBAL: CARMA2_HW 0x006b2c20
br_vector3 gS3_listener_position_now;

// GLOBAL: CARMA2_HW 0x006b2c58
br_vector3 gS3_listener_vel_now;

// GLOBAL: CARMA2_HW 0x006b2c30
br_vector3 gS3_listener_left_now;

// GLOBAL: CARMA2_HW 0x006b2c50
int gS3_listener_pos_is_brender;

// GLOBAL: CARMA2_HW 0x006b2c70
br_vector3* gS3_listener_pos_ptr;

// GLOBAL: CARMA2_HW 0x006b2c40
br_vector3 gS3_listener_position_old;

// GLOBAL: CARMA2_HW 0x006b2c74
br_vector3* gS3_listener_vel_ptr;

// GLOBAL: CARMA2_HW 0x006b2c64
int gS3_listener_vel_is_brender;

// GLOBAL: CARMA2_HW 0x006b2c78
br_vector3* gS3_listener_left_ptr;

// GLOBAL: CARMA2_HW 0x006b2c54
int gS3_listener_left_is_brender;


#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern tS3_channel* C2_HOOK_FASTCALL S3AllocateChannel(tS3_outlet* pOutlet, int pPriority);
extern int C2_HOOK_FASTCALL S3Calculate3D(tS3_channel* pChannel, int pAmbient);
extern int C2_HOOK_FASTCALL S3CalculatePriority(int pPriority, int pVolumeFactor);
extern int C2_HOOK_FASTCALL S3ExecuteSampleFilterFuncs(tS3_channel* pChannel);
extern int C2_HOOK_FASTCALL S3GenerateTag(tS3_outlet* outlet);
extern tS3_descriptor* C2_HOOK_FASTCALL S3GetDescriptorByID(int pSample_id);
extern int C2_HOOK_FASTCALL S3IRandomBetweenLog(int pMin, int pMax, int pDefault);
extern int C2_HOOK_FASTCALL S3IRandomBetween__dup(int pMin, int pMax, int pDefault);
extern tS3_error_codes C2_HOOK_FASTCALL S3LoadSample(int pSample_id);
extern int C2_HOOK_FASTCALL S3PlaySample(tS3_channel* pChannel, tS3_descriptor* pDescriptor);
extern int C2_HOOK_FASTCALL S3StopChannel(tS3_channel* pChannel);
extern void __cdecl _ftol();
extern tS3_channel gS3_channel_template;
extern int gS3_enabled;
extern tS3_error_codes gS3_last_error;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int gS3_delta_time;
extern int gS3_inside_cockpit;
extern char rendererStateStoredDispatch[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_0058d4e4[];
extern char gData_0058d4e8[];
extern char gDouble_0058d4f0[];
extern char gDouble_0058d500[];
extern char gFloat_0058d4e0[];
extern char gFloat_0058d4f8[];
extern char gFloat_0058d508[];
extern char gFloat_0058d50c[];
extern char gFloat_0058d510[];
extern char gFloat_0058d514[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_0058d4e4[];
extern char gMatchData_0058d4e8[];
extern char gMatchDouble_0058d4f0[];
extern char gMatchDouble_0058d500[];
extern char gMatchFloat_0058d4e0[];
extern char gMatchFloat_0058d4f8[];
extern char gMatchFloat_0058d508[];
extern char gMatchFloat_0058d50c[];
extern char gMatchFloat_0058d510[];
extern char gMatchFloat_0058d514[];
#endif
/* Scales an integer sample rate by a 16.16 fixed-point pitch/speed factor and truncates toward zero.
 * The original x87 code multiplies (double)ldexp(fixed, -16) by the (exactly converted) integer rate and
 * truncates with _ftol, i.e. the product is never rounded to single precision. Using double here keeps the
 * truncated result identical for every rate below 2^24 (the float conversion the original also performs). */
static int S3ScaleRateByFixed(int pRate, int pFixed) {
    return (int)(ldexp((double)pFixed, -16) * (double)pRate);
}

/* Differentiates a position over the last service interval: (now - old) * delta_ms / 1000, in units/second.
 * The original evaluates the subtract, int multiply and divide on the x87 stack and rounds to float only when
 * storing, so the intermediate is kept in double here instead of rounding to float after every operation. */
static float S3VelocityComponent(float pNow, float pOld, int pDelta_ms) {
    return (float)(((double)pNow - (double)pOld) * (double)pDelta_ms / 1000.0);
}

/* Normalises a 3-vector exactly like the inlined BrVector3Normalise copies in S3Calculate3D: length is the
 * single-precision square root of the (extended precision) sum of squares, the reciprocal is rounded to float
 * and every component is multiplied by it (the original multiplies by 1/len rather than dividing by len).
 * Vectors no longer than 2^-22 (BR_SCALAR_EPSILON * 2) collapse to the +X unit vector. */
static void S3NormaliseVector3(float pVec[3]) {
    float len;

    len = (float)sqrt((double)pVec[0] * pVec[0] + (double)pVec[1] * pVec[1] + (double)pVec[2] * pVec[2]);
    if (len > 2.3841858e-7f) {
        float scale;

        scale = (float)(1.0 / (double)len);
        pVec[0] = pVec[0] * scale;
        pVec[1] = pVec[1] * scale;
        pVec[2] = pVec[2] * scale;
    } else {
        pVec[0] = 1.f;
        pVec[1] = 0.f;
        pVec[2] = 0.f;
    }
}

// FUNCTION: CARMA2_HW 0x00567ab8
void C2_HOOK_FASTCALL S3StopSoundSource(tS3_sound_source* src) {
    if (gS3_enabled) {
        if (src == NULL) {
            return;
        }
        if (src->channel != NULL && src->tag != 0 && src->channel->tag == src->tag) {
            src->channel->termination_reason = eS3_tr_stopped;
            src->channel->spatial_sound = 0;
            S3StopChannel(src->channel);
            src->channel->sound_source_ptr = NULL;
        }
        src->ambient = 0;
    }
}

/* Updates (and, if needed, restarts or stops) the sound bound to an ambient source. Passing -1 (-1.0f for the
 * distance) for any pMax_distance_squared/pPeriod/pAmbient_repeats/pVolume/pPitch/pSpeed leaves that field alone;
 * pVolume == 0 (as S3Service passes) silences the source and stops its channel; pSpeed/pPitch <= 0 reset to 1.0
 * (0x10000, 16.16 fixed point); pVolume is clamped to [0, 255].
 * Original quirk kept: when a (re)bound sample must be loaded on demand, S3LoadSample() == eS3_error_none (success)
 * aborts the update, because the original tests the return value the wrong way round. */
#ifdef C2_USE_ASM
#include "asm/s3/src/3d/00567875_S3UpdateSoundSource.c"
#else
// FUNCTION: CARMA2_C 0x00567875
void C2_HOOK_FASTCALL S3UpdateSoundSource(tS3_outlet* outlet, tS3_sound_tag tag, tS3_sound_source* src, float pMax_distance_squared, int pPeriod, tS3_repeats pAmbient_repeats, tS3_volume pVolume, int pPitch, tS3_speed pSpeed) {
    tS3_channel* channel;
    int is_sample;

    is_sample = 0;
    if (!gS3_enabled) {
        return;
    }
    if (src == NULL) {
        return;
    }
    channel = src->channel;
    if (tag != -1 && src->sound_id != tag) {
        tS3_descriptor* desc = S3GetDescriptorByID(tag);
        if (desc == NULL) {
            return;
        }
        if (desc->type == 0) {
            src->sound_id = tag;
            if (desc->buffer_description == NULL || (desc->flags & 0x2)) {
                if (S3LoadSample(tag) == eS3_error_none) {
                    return;
                }
            }
            is_sample = 1;
        }
    }
    if (pSpeed != -1) {
        if (pSpeed <= 0) {
            pSpeed = 0x10000;
        }
        src->speed = pSpeed;
    }
    if (pPitch != -1) {
        if (pPitch <= 0) {
            pPitch = 0x10000;
        }
        src->pitch = pPitch;
        if (channel != NULL && channel->descriptor != NULL && channel->descriptor->type == 0) {
            C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_channel, source_rate, 0x54);

            channel->source_rate = S3IRandomBetweenLog(channel->descriptor->min_pitch, channel->descriptor->max_pitch, channel->descriptor->buffer_description->sample_rate);
            channel->source_rate = S3ScaleRateByFixed(channel->source_rate, src->pitch);
        }
    }
    if (pAmbient_repeats != -1) {
        src->ambient_repeats = MAX(0, pAmbient_repeats);
        if (channel != NULL) {
            channel->repetitions = src->ambient_repeats;
        }
    }

    if (pMax_distance_squared != -1.0f) {
        src->max_distance_sq = pMax_distance_squared;
        if (channel != NULL) {
            C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_channel, max_distance_squared, 0x58);

            channel->max_distance_squared = pMax_distance_squared;
        }
    }
    if (pPeriod != -1) {
        src->period = pPeriod;
    }
    if (pVolume != -1) {
        if (pVolume > 255) {
            pVolume = 255;
        }
        if (pVolume < 0) {
            pVolume = 0;
        }
        if (src->volume != pVolume) {
            src->volume = pVolume;
        }
        if (channel != NULL) {
            channel->volume_multiplier = pVolume;
        }
    }
    if (channel != NULL) {
        if (channel->sound_source_ptr != src) {
            S3StopChannel(channel);
        }
        if (pVolume == 0 || is_sample) {
            channel->spatial_sound = 0;
            channel->needs_service = 1;
            S3StopChannel(channel);
            src->channel = NULL;
            src->tag = 0;
        }
    }
}
#endif

#define S3_FUN_00565e39_MACRO(A1, A2, A3) \
    if (A1 == -1.f) { \
        A1 = .25f; \
    } \
    if (A2 == -1.f) { \
        A2 = 1.2f; \
    } \
    if (A3 == -1.f) { \
        A3 = 130000.f; \
    } \
    gFLOAT_006b2c6c = A1; \
    gFLOAT_006b2c4c = (float)sqrt(A3 / A2); \
    gFLOAT_006b2c68 = gFLOAT_006b2c4c * gFLOAT_006b2c6c;

// FUNCTION: CARMA2_HW 0x00565e39
int C2_HOOK_STDCALL FUN_00565e39(float a1, float a2, float a3) {
    S3_FUN_00565e39_MACRO(a1, a2, a3);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00565d70
int C2_HOOK_STDCALL S3Set3DSoundEnvironment(float a1, float a2, float a3) {
    S3_FUN_00565e39_MACRO(a1, a2, a3);
    gS3_listener_position_now.v[0] = gS3_listener_position_now.v[1] = gS3_listener_position_now.v[2] = 0.0f;
    gS3_listener_vel_now.v[0] =  gS3_listener_vel_now.v[1] = gS3_listener_vel_now.v[2] = 0.0f;
    gS3_listener_left_now.v[0] = gS3_listener_left_now.v[1] = gS3_listener_left_now.v[2] = 0.0f;
    return 0;
}

// FUNCTION: CARMA2_HW 0x00565ec7
void C2_HOOK_FASTCALL S3CopyBrVector3(br_vector3* pDest, br_vector3* pSrc) {
    pDest->v[0] = pSrc->v[0];
    pDest->v[1] = pSrc->v[1];
    pDest->v[2] = pSrc->v[2];
}

// FUNCTION: CARMA2_HW 0x0056770a
void C2_HOOK_FASTCALL S3CopyS3Vector3(tS3_vector3* pDest, tS3_vector3* pSrc) {
    pDest->x = pSrc->x;
    pDest->y = pSrc->y;
    pDest->z = pSrc->z;
}

// FUNCTION: CARMA2_HW 0x00565faa
void C2_HOOK_FASTCALL S3BindListenerPositionBRender(br_vector3* pos) {
    gS3_listener_pos_ptr = pos;
    gS3_listener_pos_is_brender = 1;
    S3CopyBrVector3(&gS3_listener_position_old, pos);
}

// FUNCTION: CARMA2_HW 0x00565ff1
void C2_HOOK_FASTCALL S3BindListenerVelocityBRender(br_vector3* vel) {
    gS3_listener_vel_ptr = vel;
    gS3_listener_vel_is_brender = 1;
}

// FUNCTION: CARMA2_HW 0x0056602b
void C2_HOOK_FASTCALL S3BindListenerLeftBRender(br_vector3* left) {
    gS3_listener_left_ptr = left;
    gS3_listener_left_is_brender = 1;
}

/* Starts a one-shot positional sound on pOutlet; returns the new channel tag, or 0 on failure/out of range.
 * pPitch/pSpeed are 16.16 fixed point (-1 = 1.0), pVolume 0-255 (negative = random within the descriptor range),
 * pRepeats <= 0 plays once. Departures/quirks vs. a "natural" reading, all matching the original asm:
 * the speed scale is applied to the already pitch-truncated integer rate; S3CalculatePriority is called with
 * (volume_multiplier, descriptor priority) i.e. the arguments swapped relative to S3AllocateChannel's use; and an
 * on-demand S3LoadSample() success (== 0) is reported as eS3_error_load_sound. */
#ifdef C2_USE_ASM
#include "asm/s3/src/3d/00566048_S3StartSound3D.c"
#else
// FUNCTION: CARMA2_C 0x00566048
int C2_HOOK_FASTCALL S3StartSound3D(tS3_outlet *pOutlet, int pSound, const br_vector3* pInitial_position, const br_vector3* pInitial_velocity, int pRepeats, int pVolume, int pPitch, int pSpeed) {
    tS3_descriptor* descriptor;
    tS3_channel* channel;

    if (gS3_enabled) {
        descriptor = S3GetDescriptorByID(pSound);
        if (descriptor == NULL) {
            gS3_last_error = eS3_error_bad_id;
            return 0;
        }
        if (descriptor->type != 0) {
            return 0;
        }
        if (descriptor->buffer_description == NULL || (descriptor->flags & 0x2)) {
            if (!S3LoadSample(pSound)) {
                gS3_last_error = eS3_error_load_sound;
                return 0;
            }
        }
        if (pVolume > 255) {
            pVolume = 255;
        }
        if (pVolume < 0) {
            pVolume = S3IRandomBetween__dup(descriptor->min_volume, descriptor->max_volume, 128);
        }
        memset(&gS3_channel_template, 0, sizeof(gS3_channel_template));
        gS3_channel_template.sound_source_ptr = NULL;
        gS3_channel_template.max_distance_squared = 150.0f;
        gS3_channel_template.volume_multiplier = pVolume;
        gS3_channel_template.source_volume = pVolume;
        gS3_channel_template.rate = S3IRandomBetweenLog(descriptor->min_pitch,descriptor->max_pitch,
        descriptor->buffer_description->sample_rate);
        if (pPitch == -1) {
            pPitch = BR_FIXED_INT(1);
        }
        if (pSpeed == -1) {
            pSpeed = BR_FIXED_INT(1);
        }
        /* The speed scale is applied to the already pitch-truncated integer rate (not the untruncated product). */
        gS3_channel_template.rate = S3ScaleRateByFixed(gS3_channel_template.rate, pPitch);
        if (!pOutlet->independent_pitch) {
            gS3_channel_template.rate = S3ScaleRateByFixed(gS3_channel_template.rate, pSpeed);
        }
        gS3_channel_template.field_0x28 = 0.0f;
        gS3_channel_template.source_rate = gS3_channel_template.rate;
        gS3_channel_template.position.x = pInitial_position->v[0];
        gS3_channel_template.position.y = pInitial_position->v[1];
        gS3_channel_template.position.z = pInitial_position->v[2];
        gS3_channel_template.velocity.x = pInitial_velocity->v[0];
        gS3_channel_template.velocity.y = pInitial_velocity->v[1];
        gS3_channel_template.velocity.z = pInitial_velocity->v[2];
        if (S3Calculate3D(&gS3_channel_template, 0)) {
            channel = S3AllocateChannel(pOutlet, S3CalculatePriority(gS3_channel_template.volume_multiplier, descriptor->priority));
            if (channel == NULL) {
                gS3_last_error = eS3_error_channel_alloc;
                return 0;
            }
            channel->volume_multiplier = gS3_channel_template.volume_multiplier;
            channel->field_0x28 = gS3_channel_template.field_0x28;
            channel->rate = gS3_channel_template.rate;
            channel->spatial_sound = 1;
            channel->sound_source_ptr = NULL;
            channel->descriptor = descriptor;
            channel->needs_service = 0;
            channel->termination_reason = 0;
            channel->position.x = gS3_channel_template.position.x;
            channel->position.y = gS3_channel_template.position.y;
            channel->position.z = gS3_channel_template.position.z;
            channel->prev_position.x = gS3_channel_template.prev_position.x;
            channel->prev_position.y = gS3_channel_template.prev_position.y;
            channel->prev_position.z = gS3_channel_template.prev_position.z;
            channel->velocity.x = gS3_channel_template.velocity.x;
            channel->velocity.y = gS3_channel_template.velocity.y;
            channel->velocity.z = gS3_channel_template.velocity.z;
            channel->repetitions = (pRepeats <= 0) ? 0 : pRepeats;
            channel->tag = S3GenerateTag(pOutlet);
            channel->source_volume = gS3_channel_template.source_volume;
            channel->source_rate = gS3_channel_template.source_rate;
            channel->max_distance_squared = gS3_channel_template.max_distance_squared;
            S3ExecuteSampleFilterFuncs(channel);
            if (!S3PlaySample(channel, channel->descriptor)) {
                channel->needs_service = 1;
                gS3_last_error = eS3_error_start_sound;
                return 0;
            }
            return channel->tag;
        }
    }
    return 0;
}
#endif

/* Binds an ambient (looping/periodic) sound to a sound source on pOutlet. pMax_distance is a squared distance.
 * pVolume is clamped to [0, 255] (negative = 128), negative pPitch/pSpeed mean 1.0 (0x10000), pRepeats <= 0 means 0.
 * Returns an error code (0 on success, or for non-sample descriptors). As in the original, an on-demand
 * S3LoadSample() success (== eS3_error_none) is reported as eS3_error_load_sound. */
#ifdef C2_USE_ASM
#include "asm/s3/src/3d/0056773c_S3BindAmbientSoundToOutlet.c"
#else
// FUNCTION: CARMA2_C 0x0056773c
int C2_HOOK_FASTCALL S3BindAmbientSoundToOutlet(tS3_outlet* pOutlet, int pSound, tS3_sound_source* source, float pMax_distance, int pPeriod, int pRepeats, int pVolume, int pPitch, int pSpeed) {
    tS3_descriptor* desc;

    if (gS3_enabled) {
        if (source == NULL) {
            return eS3_error_nonexistant_source;
        }
        desc = S3GetDescriptorByID(pSound);
        if (desc == NULL) {
            return eS3_error_bad_id;
        }
        if (desc->type == 0) {
            if ((desc->buffer_description == NULL || (desc->flags & 2) != 0) && S3LoadSample(pSound) == eS3_error_none) {
                return eS3_error_load_sound;
            }
            if (pVolume > 255) {
                pVolume = 255;
            }
            if (pVolume < 0) {
                pVolume = 128;
            }
            if (pPitch < 0) {
                pPitch = BR_FIXED_INT(1);
            }
            if (pSpeed < 0) {
                pSpeed = BR_FIXED_INT(1);
            }
            source->bound_outlet = pOutlet;
            source->sound_id = pSound;
            source->volume = pVolume;
            source->max_distance_sq = pMax_distance;
            source->period = pPeriod;
            source->pitch = pPitch;
            source->speed = pSpeed;
            source->ambient = 1;

            source->ambient_repeats = pRepeats <= 0 ? 0 : pRepeats;
            source->time_since_last_played = pPeriod;
            source->channel = NULL;
            source->tag = 0;
        }
    }
    return eS3_error_none;
}
#endif

// FUNCTION: CARMA2_HW 0x005676da
void C2_HOOK_FASTCALL S3CopyVector3(void* pDest, void* pSrc, int pIs_BRender) {
    if (pIs_BRender) {
        S3CopyBrVector3(pDest, pSrc);
    } else {
        S3CopyS3Vector3(pDest, pSrc);
    }
}

/* Refreshes the listener's position/velocity/left vectors from their bound pointers. An unbound velocity is derived
 * from the position change since the last call over gS3_delta_time ms (units/second); an unbound left vector is
 * position - (1, 0, 0). Called once per S3Service when things moved. */
#ifdef C2_USE_ASM
#include "asm/s3/src/3d/005675ce_S3UpdateListenerVectors.c"
#else
// FUNCTION: CARMA2_C 0x005675ce
void C2_HOOK_FASTCALL S3UpdateListenerVectors(void) {

    if (gS3_listener_pos_ptr != NULL) {
        S3CopyVector3(&gS3_listener_position_now, gS3_listener_pos_ptr, gS3_listener_pos_is_brender);
    }
    if (gS3_listener_vel_ptr != NULL) {
        S3CopyVector3(&gS3_listener_vel_now, gS3_listener_vel_ptr, gS3_listener_vel_is_brender);
    } else {
        gS3_listener_vel_now.v[0] = S3VelocityComponent(gS3_listener_position_now.v[0], gS3_listener_position_old.v[0], gS3_delta_time);
        gS3_listener_vel_now.v[1] = S3VelocityComponent(gS3_listener_position_now.v[1], gS3_listener_position_old.v[1], gS3_delta_time);
        gS3_listener_vel_now.v[2] = S3VelocityComponent(gS3_listener_position_now.v[2], gS3_listener_position_old.v[2], gS3_delta_time);
        BrVector3Copy(&gS3_listener_position_old, &gS3_listener_position_now);
    }
    if (gS3_listener_left_ptr != NULL) {
        S3CopyVector3(&gS3_listener_left_now, gS3_listener_left_ptr, gS3_listener_left_is_brender);
    } else {
        gS3_listener_left_now.v[0] = gS3_listener_position_now.v[0] - 1.f;
        gS3_listener_left_now.v[1] = gS3_listener_position_now.v[1];
        gS3_listener_left_now.v[2] = gS3_listener_position_now.v[2];
    }
}
#endif

/* (Re)starts the sound of an ambient source on a free channel; returns the channel tag or 0 when nothing started.
 * On the rate: pitch then speed (unless the outlet has independent pitch) scale the randomised sample rate in
 * 16.16 fixed point, each truncating to int, exactly as the original's double-precision x87 sequence does. */
#ifdef C2_USE_ASM
#include "asm/s3/src/3d/00567b2d_S3UpdateSourcePosition.c"
#else
// FUNCTION: CARMA2_C 0x00567b2d
int C2_HOOK_FASTCALL S3UpdateSourcePosition(tS3_sound_source *pSource) {
    if (pSource == NULL) {
        return 0;
    }
    if (gS3_enabled && pSource->ambient) {
        tS3_outlet* outlet;
        tS3_descriptor* descriptor;

        outlet = pSource->bound_outlet;
        descriptor = S3GetDescriptorByID(pSource->sound_id);
        if (descriptor == NULL) {
            gS3_last_error = eS3_error_bad_id;
            return eS3_error_none;
        }
        if (descriptor->buffer_description == NULL) {
            return eS3_error_nonexistant_source;
        }
        if (descriptor->type != 0) {
            return eS3_error_none;
        }
        memset(&gS3_channel_template, 0, sizeof(tS3_channel));
        gS3_channel_template.source_volume = pSource->volume;
        gS3_channel_template.rate = S3IRandomBetweenLog(descriptor->min_pitch,
                descriptor->max_pitch,
                descriptor->buffer_description->sample_rate);
        if (pSource->pitch < 0) {
            pSource->pitch = BR_FIXED_INT(1);
        }
        if (pSource->speed < 0) {
            pSource->speed = BR_FIXED_INT(1);
        }
        gS3_channel_template.rate = S3ScaleRateByFixed(gS3_channel_template.rate, pSource->pitch);
        if (!outlet->independent_pitch) {
            gS3_channel_template.rate = S3ScaleRateByFixed(gS3_channel_template.rate, pSource->speed);
        }
        gS3_channel_template.source_rate = gS3_channel_template.rate;
        gS3_channel_template.sound_source_ptr = pSource;
        if (pSource->velocity_ptr == NULL) {
            S3CopyVector3(&gS3_channel_template.prev_position, pSource->position_ptr, pSource->brender_vector);
        }
        gS3_channel_template.max_distance_squared = pSource->max_distance_sq;
        if (S3Calculate3D(&gS3_channel_template, 1) != 0) {
            tS3_channel* channel;

            channel = S3AllocateChannel(outlet, S3CalculatePriority(gS3_channel_template.volume_multiplier, descriptor->priority));
            if (channel == NULL) {
                gS3_last_error = eS3_error_channel_alloc;
                pSource->tag = 0;
                pSource->channel = NULL;
                return eS3_error_none;
            }
            if ((descriptor->buffer_description == NULL || (descriptor->flags & 0x2)) && S3LoadSample(pSource->sound_id) == 0) {
                gS3_last_error = eS3_error_load_sound;
                channel->needs_service = 1;
                return eS3_error_none;
            }
            channel->volume_multiplier = gS3_channel_template.volume_multiplier;
            channel->field_0x28 = gS3_channel_template.field_0x28;
            channel->rate = gS3_channel_template.rate;
            channel->position.x = gS3_channel_template.position.x;
            channel->position.y = gS3_channel_template.position.y;
            channel->position.z = gS3_channel_template.position.z;
            channel->velocity.x = gS3_channel_template.velocity.x;
            channel->velocity.y = gS3_channel_template.velocity.y;
            channel->velocity.z = gS3_channel_template.velocity.z;
            channel->prev_position.x = gS3_channel_template.prev_position.x;
            channel->prev_position.y = gS3_channel_template.prev_position.y;
            channel->prev_position.z = gS3_channel_template.prev_position.z;
            channel->source_volume = gS3_channel_template.source_volume;
            channel->source_rate = gS3_channel_template.source_rate;
            channel->max_distance_squared = gS3_channel_template.max_distance_squared;
            channel->spatial_sound = 2;
            channel->sound_source_ptr = pSource;
            channel->descriptor = descriptor;
            channel->tag = S3GenerateTag(outlet);
            channel->repetitions = pSource->ambient_repeats;
            channel->needs_service = 0;
            channel->termination_reason = 0;
            S3ExecuteSampleFilterFuncs(channel);
            if (S3PlaySample(channel, channel->descriptor) == 0) {
                channel->needs_service = 1;
                gS3_last_error = eS3_error_start_sound;
                return 0;
            }
            pSource->tag = channel->tag;
            pSource->channel = channel;
            return channel->tag;
        }
    }
    pSource->tag = 0;
    pSource->channel = NULL;
    return eS3_error_none;
}
#endif

// FUNCTION: CARMA2_HW 0x00567ea5
int C2_HOOK_FASTCALL S3UpdateSourceVectors(void) {
    tS3_sound_source* source;

    source = gS3_state.sources;
    while (source != NULL) {
        if (source->ambient) {
            if (source->period > 0) {
                source->time_since_last_played += gS3_delta_time;
            }
            if (source->channel != NULL && source->tag != source->channel->tag) {
                S3StopChannel(source->channel);
                source->channel = NULL;
                source->tag = 0;
            }
            if (source->channel == NULL) {
                if (source->time_since_last_played > source->period && source->period != 0 && source->tag == 0) {
                    if (source->volume > 0) {
                        if (S3UpdateSourcePosition(source) == 0) {
                            source->channel = NULL;
                            source->tag = 0;
                        }
                    }
                    source->time_since_last_played = 0;
                } else if ((!source->ambient_repeats || source->period == 0) && source->tag == 0) {
                    if (source->volume > 0) {
                        if (S3UpdateSourcePosition(source) == 0) {
                            source->channel = NULL;
                            source->tag = 0;
                        }
                    }
                    source->time_since_last_played = 0;
                }
            }
        }
        source = source->next;
    }
    return 0;
}

/* Recomputes a channel's 3D mix state relative to the listener.
 * pChannel: channel whose position/velocity (bound source, if any) are refreshed; on success its rate (doppler,
 * ambient sources only), pan (field_0x28 = -dot(left, to-source), range [-1, 1]) and volume_multiplier (0-255,
 * inverse-distance falloff, boosted by 1.3 outside the cockpit) are written.
 * pAmbient: non-zero to apply doppler to the rate.
 * Returns 0 (leaving the mix fields untouched) when the squared distance exceeds pChannel->max_distance_squared,
 * otherwise 1. Units are world units, milliseconds for gS3_delta_time. */
#ifdef C2_USE_ASM
#include "asm/s3/src/3d/0056711c_S3Calculate3D.c"
#else
// FUNCTION: CARMA2_C 0x0056711c
int C2_HOOK_FASTCALL S3Calculate3D(tS3_channel* pChannel, int pAmbient) {
    float dist_squared;
    float dist;
    float sound_volume_factor;
    double pos_delta[3];
    float dir_pos_listener[3];
    float dir_left[3];

    if (pChannel->sound_source_ptr != NULL) {
        tS3_sound_source* sound_source = pChannel->sound_source_ptr;

        if (sound_source->position_ptr != NULL) {
            S3CopyVector3(&pChannel->position, sound_source->position_ptr, sound_source->brender_vector);
        }
        if (sound_source->velocity_ptr != NULL) {
            S3CopyVector3(&pChannel->velocity, sound_source->velocity_ptr, sound_source->brender_vector);
        } else {
            pChannel->velocity.x = S3VelocityComponent(pChannel->position.x, pChannel->prev_position.x, gS3_delta_time);
            pChannel->velocity.y = S3VelocityComponent(pChannel->position.y, pChannel->prev_position.y, gS3_delta_time);
            pChannel->velocity.z = S3VelocityComponent(pChannel->position.z, pChannel->prev_position.z, gS3_delta_time);
            pChannel->prev_position.x = pChannel->position.x;
            pChannel->prev_position.y = pChannel->position.y;
            pChannel->prev_position.z = pChannel->position.z;
        }
    }
    /* The original evaluates everything below on the x87 stack and only rounds to float where a value is stored
     * to a local (dist_squared, dist, the doppler factor, the volume factor and the direction vectors), so the
     * intermediates are kept in double rather than being rounded to float after each operation. */
    pos_delta[0] = (double)pChannel->position.x - (double)gS3_listener_position_now.v[0];
    pos_delta[1] = (double)pChannel->position.y - (double)gS3_listener_position_now.v[1];
    pos_delta[2] = (double)pChannel->position.z - (double)gS3_listener_position_now.v[2];
    dist_squared = (float)(pos_delta[0] * pos_delta[0] + pos_delta[1] * pos_delta[1] + pos_delta[2] * pos_delta[2]);

    if (dist_squared < 0.f) {
        dist_squared = -dist_squared;
    }
    if (dist_squared > pChannel->max_distance_squared) {
        return 0;
    }
    dist = dist_squared != 0.f ? (float)sqrt((double)dist_squared) : 0.f;
    if (pAmbient && dist != 0.f) {
        double doppler_exact;
        float doppler;

        doppler_exact = 1.0 -
                (pos_delta[0] * ((double)pChannel->velocity.x - (double)gS3_listener_vel_now.v[0])
                + pos_delta[1] * ((double)pChannel->velocity.y - (double)gS3_listener_vel_now.v[1])
                + pos_delta[2] * ((double)pChannel->velocity.z - (double)gS3_listener_vel_now.v[2])) / (double)dist / (double)gFLOAT_006b2c68;
        /* The upper clamp tests the unrounded value, the lower clamp the value already stored as a float. */
        doppler = (float)doppler_exact;
        if (doppler_exact > 2.0) {
            doppler = 2.f;
        } else if (doppler < .5f) {
            doppler = .5f;
        }
        pChannel->rate = (int)((double)pChannel->source_rate * (double)doppler);
    } else {
        pChannel->rate = pChannel->source_rate;
    }
    sound_volume_factor = (float)(1.0 / ((double)dist / 6.0 + 1.0));
    if (!gS3_inside_cockpit) {
        sound_volume_factor *= 1.3f;
    }
    dir_pos_listener[0] = (float)pos_delta[0];
    dir_pos_listener[1] = (float)pos_delta[1];
    dir_pos_listener[2] = (float)pos_delta[2];
    dir_left[0] = gS3_listener_left_now.v[0];
    dir_left[1] = gS3_listener_left_now.v[1];
    dir_left[2] = gS3_listener_left_now.v[2];
    S3NormaliseVector3(dir_left);
    S3NormaliseVector3(dir_pos_listener);
    pChannel->field_0x28 = (float)-((double)dir_left[0] * dir_pos_listener[0] + (double)dir_left[1] * dir_pos_listener[1] + (double)dir_left[2] * dir_pos_listener[2]);
    pChannel->volume_multiplier = (int)((double)pChannel->source_volume * (double)sound_volume_factor);
    if (pChannel->volume_multiplier < 0) {
        pChannel->volume_multiplier = 0;
    }
    if (pChannel->volume_multiplier > 255) {
        pChannel->volume_multiplier = 255;
    }
    return 1;
}
#endif

// FUNCTION: CARMA2_HW 0x00567575
int C2_HOOK_FASTCALL S3Service3D(tS3_channel* pChannel) {
    int updated;

    updated = S3Calculate3D(pChannel, pChannel->sound_source_ptr != NULL && !!pChannel->sound_source_ptr->ambient);
    if (updated) {
        PDS3UpdateChannelVolume(pChannel);
        PDS3UpdateChannelFrequency(pChannel);
    }
    return updated;
}

// FUNCTION: CARMA2_HW 0x00565ea0
void C2_HOOK_FASTCALL S3SetVector3(tS3_vector3* pVec, float pX, float pY, float pZ) {
    pVec->x = pX;
    pVec->y = pY;
    pVec->z = pZ;
}

// FUNCTION: CARMA2_HW 0x00565ef9
void C2_HOOK_FASTCALL S3SetListenerPositionNow(br_vector3* pPos) {
    gS3_listener_position_now.v[0] = pPos->v[0];
    gS3_listener_position_now.v[1] = pPos->v[1];
    gS3_listener_position_now.v[2] = pPos->v[2];
}

// FUNCTION: CARMA2_HW 0x00565f26
void C2_HOOK_FASTCALL FUN_00565f26(br_vector3* pVec) {
    gS3_listener_vel_now.v[0] = pVec->v[0];
    gS3_listener_vel_now.v[1] = pVec->v[1];
    gS3_listener_vel_now.v[2] = pVec->v[2];
}

// FUNCTION: CARMA2_HW 0x00565f53
void C2_HOOK_FASTCALL S3SetListenerLeftNow(br_vector3* pLeft) {
    gS3_listener_left_now.v[0] = pLeft->v[0];
    gS3_listener_left_now.v[1] = pLeft->v[1];
    gS3_listener_left_now.v[2] = pLeft->v[2];
}

// FUNCTION: CARMA2_HW 0x00565f80
void C2_HOOK_FASTCALL S3BindListenerPosition(tS3_vector3* pos) {
    gS3_listener_pos_ptr = (br_vector3*)pos;
    gS3_listener_pos_is_brender = 0;
    S3CopyS3Vector3((tS3_vector3*)&gS3_listener_position_old, pos);
}

// FUNCTION: CARMA2_HW 0x00565fd4
void C2_HOOK_FASTCALL S3BindListenerVelocity(br_vector3* vel) {
    gS3_listener_vel_ptr = vel;
    gS3_listener_vel_is_brender = 0;
}

// FUNCTION: CARMA2_HW 0x0056600e
void C2_HOOK_FASTCALL S3BindListenerLeft(br_vector3* left) {
    gS3_listener_left_ptr = left;
    gS3_listener_left_is_brender = 0;
}
