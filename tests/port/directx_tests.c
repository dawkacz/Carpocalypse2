/* Tests of what the original did through DirectX and the SDL3 platform does in its place (src/port/sdl3): force feedback,
 * which there is none of (force_feedback.c), and playing a sound (sdl3_audio.c), on SDL's pretend sound card. Joysticks
 * have their own suite, joysticks_tests.c. */
#include "c2_dinput.h"
#include "carpocalypse2_macros.h"
#include "controls.h"
#include "displays.h"
#include "joystick.h"
#include "platform.h"

#include "test_harness.h"

#include <SDL3/SDL.h>
#include <s3/internal/sample.h>
#include <s3/s3.h>

#include <stdlib.h>
#include <string.h>

/* controls.c */
extern void C2_HOOK_FASTCALL FUN_0045c5d0(void);

/* Before each test: no effect plays. */
static void Reset(size_t pIndex) {
    (void)pIndex;
    gCurrent_ffb_effect_index = -1;
}

/* Invariant: a power-up that shakes the joystick starts no effect, so there is none that has to be stopped. */
static void test_no_force_feedback(void) {
    ExpectInt("not available", gForceFeedbackAvailable, 0);
    ExpectInt("no such effect", PDFindJoystickEffect("Flamer"), -1);
    PlayExclusiveFFBEffect("Flamer", 0);
    PlayExclusiveFFBEffect("Afterburner", 1);
    ExpectInt("none is playing", gCurrent_ffb_effect_index, -1);
}

/* Invariant: 0x0045c5d0 forgets the current effect, and leaves the colour of the accent on the letters alone. The C had
 * the one for the other: they are neighbours in the original's memory. */
static void test_forget_effect(void) {
    br_token_value accent = gAccent_poly_prims[2];

    gAccent_poly_prims[2].v.i32 = 7;
    gCurrent_ffb_effect_index = 3;
    FUN_0045c5d0();
    ExpectInt("effect", gCurrent_ffb_effect_index, -1);
    ExpectInt("accent", (int)gAccent_poly_prims[2].v.i32, 7);
    gAccent_poly_prims[2] = accent;
}

/* The SDL stream on which a channel plays, or NULL. It is the first thing in the channel's voice (sdl3_audio.c). */
static SDL_AudioStream* Stream(const tS3_channel* pChannel) {
    return pChannel->type_struct_sample != NULL ? *(SDL_AudioStream**)pChannel->type_struct_sample : NULL;
}

/* Invariant: S3PlaySample is the port's, which starts the sound with the volume and speed of its channel. One sound can
 * play on two channels, a repeated one goes on until it is stopped, and without a sound card nothing happens. */
static void test_play_sound(void) {
    static tU8 samples[2000];
    tS3_wav_chunk_info_header format;
    tS3_wav_info wav;
    tS3_descriptor sound;
    tS3_outlet outlet;
    tS3_channel channels[2];
    int i;

    memset(&format, 0, sizeof(format));
    format.type_format = 1;
    format.number_of_channels = 1;
    format.sample_rate = 11025;
    format.bits_per_sample = 8;
    memset(samples, 0x80, sizeof(samples));
    wav.sample_size = sizeof(samples);
    wav.wav_info_header = &format;
    wav.samples = samples;
    memset(&sound, 0, sizeof(sound));
    sound.pd_handle = PDS3CreateSoundBuffer(&wav, NULL);
    if (!ExpectTrue("sound", sound.pd_handle != NULL)) {
        return;
    }
    memset(&outlet, 0, sizeof(outlet));
    outlet.volume = 255;
    memset(channels, 0, sizeof(channels));
    for (i = 0; i < 2; i++) {
        channels[i].owner_outlet = &outlet;
        channels[i].descriptor = &sound;
        channels[i].volume_multiplier = 255;
        channels[i].rate = 11025;
    }
    channels[0].repetitions = 1;
    channels[1].volume_multiplier = 51;
    channels[1].rate = 22050;

    ExpectInt("no sound card", S3PlaySample(&channels[0], &sound), 1);
    ExpectTrue("nothing plays", Stream(&channels[0]) == NULL);
    ExpectInt("it is over", PDS3IsSamplePlaying(&channels[0]), 0);

    SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");
    if (ExpectTrue("pretend sound card", SDL_InitSubSystem(SDL_INIT_AUDIO))) {
        ExpectInt("once", S3PlaySample(&channels[0], &sound), 1);
        ExpectInt("repeated", S3PlaySample(&channels[1], &sound), 1);
        if (ExpectTrue("both play", Stream(&channels[0]) != NULL && Stream(&channels[1]) != NULL)) {
            ExpectTrue("each on its own", Stream(&channels[0]) != Stream(&channels[1]));
            ExpectNear("full volume", SDL_GetAudioStreamGain(Stream(&channels[0])), 1.0f, 0.001f);
            ExpectNear("a fifth", SDL_GetAudioStreamGain(Stream(&channels[1])), 0.2f, 0.001f);
            ExpectNear("as recorded", SDL_GetAudioStreamFrequencyRatio(Stream(&channels[0])), 1.0f, 0.001f);
            ExpectNear("twice as fast", SDL_GetAudioStreamFrequencyRatio(Stream(&channels[1])), 2.0f, 0.001f);
        }
        /* Both have played all there is: only the repeated one gets the sound once more. */
        for (i = 0; i < 2; i++) {
            SDL_ClearAudioStream(Stream(&channels[i]));
            ExpectInt("still on", PDS3IsSamplePlaying(&channels[i]), 1);
        }
        ExpectInt("once is once", SDL_GetAudioStreamQueued(Stream(&channels[0])), 0);
        ExpectTrue("it goes on", SDL_GetAudioStreamQueued(Stream(&channels[1])) > 0);
        for (i = 0; i < 2; i++) {
            PDS3StopSampleChannel(&channels[i]);
            ExpectTrue("stopped", Stream(&channels[i]) == NULL);
        }
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
    for (i = 0; i < 2; i++) {
        free(channels[i].type_struct_sample);
    }
    PDS3ReleaseSound(&sound);
}

static const tC2_test g_tests[] = {
    C2_TEST(no_force_feedback),
    C2_TEST(forget_effect),
    C2_TEST(play_sound),
};

int main(int argc, char** argv) {
    static const tC2_test_hooks hooks = { Reset };
    return C2_RUN_TESTS("directx", g_tests, argc, argv, &hooks);
}
