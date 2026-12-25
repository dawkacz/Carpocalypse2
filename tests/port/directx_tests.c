/* Tests of what the original did through DirectX and the SDL3 platform does in its place (src/port/sdl3): the table of
 * joysticks and their names (joysticks.c), force feedback, which there is none of (force_feedback.c), and playing a sound
 * (sdl3_audio.c). They need no joystick, and play on SDL's pretend sound card. */
#include "c2_dinput.h"
#include "carpocalypse2_macros.h"
#include "controls.h"
#include "displays.h"
#include "joystick.h"
#include "platform.h"
#include "sdl3/joysticks.h"

#include "test_harness.h"

#include <SDL3/SDL.h>
#include <s3/internal/sample.h>
#include <s3/s3.h>

#include <stdlib.h>
#include <string.h>

/* controls.c */
extern void C2_HOOK_FASTCALL FUN_0045c5d0(void);

/* Before each test: no joystick, the game's joysticks are off, and no text waits to be shown. */
static void Reset(size_t pIndex) {
    (void)pIndex;
    while (g_Count_Joystick_infos != 0) {
        Joysticks_Remove(g_Joystick_infos[0].which);
    }
    gJoystick_index = -1;
    gQueued_headup_count = 0;
    gCurrent_ffb_effect_index = -1;
}

/* Invariant: the original's table has the gamepads in the order they were plugged in, and those after an unplugged one
 * move up with their names. */
static void test_table(void) {
    Joysticks_Add(11, "First pad");
    Joysticks_Add(22, "Second pad");
    Joysticks_Add(33, NULL);
    ExpectInt("three", g_Count_Joystick_infos, 3);
    ExpectInt("place of the second", Joysticks_Find(22), 1);
    ExpectInt("place of a stranger", Joysticks_Find(44), -1);
    ExpectTrue("there is a third", gDirectInputJoystickDevices[2] != NULL);
    ExpectTrue("there is no fourth", gDirectInputJoystickDevices[3] == NULL);
    ExpectStr("no name", gDirectInputJoystickInfos[2].productName, "");

    g_Joystick_infos[1].buttons = 5;
    g_Joystick_infos[2].buttons = 6;
    Joysticks_Remove(44);
    ExpectInt("still three", g_Count_Joystick_infos, 3);
    Joysticks_Remove(11);
    ExpectInt("two are left", g_Count_Joystick_infos, 2);
    ExpectInt("the second is the first now", Joysticks_Find(22), 0);
    ExpectInt("with its buttons", (int)g_Joystick_infos[0].buttons, 5);
    ExpectStr("and its name", gDirectInputJoystickInfos[0].productName, "Second pad");
    ExpectTrue("there is a second", gDirectInputJoystickDevices[1] != NULL);
    ExpectTrue("there is no third", gDirectInputJoystickDevices[2] == NULL);

    Joysticks_Add(55, "Late pad");
    ExpectInt("a new one has no buttons down", (int)g_Joystick_infos[2].buttons, 0);
}

/* Invariant: the table keeps to its 16 places, and a name to its 79 characters. */
static void test_table_limits(void) {
    char name[100];
    int i;

    memset(name, 'x', sizeof(name) - 1);
    name[sizeof(name) - 1] = '\0';
    for (i = 0; i < 16; i++) {
        Joysticks_Add(100 + i, name);
    }
    ExpectInt("length of a name", (int)strlen(gDirectInputJoystickInfos[3].productName), 79);
    Joysticks_Add(200, "One too many");
    ExpectInt("sixteen", g_Count_Joystick_infos, 16);
    ExpectInt("the 17th is ignored", Joysticks_Find(200), -1);
    ExpectInt("the 16th is as it was", Joysticks_Find(115), 15);
    Joysticks_Remove(100);
    ExpectTrue("the last place is free", gDirectInputJoystickDevices[15] == NULL);
}

/* Invariant: cycling visits every attached gamepad once and wraps to 0; a disabled joystick (-1)
 * or an empty device list is never switched on or changed by cycling. */
static void test_next(void) {
    int i;
    int index;

    ExpectInt("0 of 3", Joysticks_Next(0, 3), 1);
    ExpectInt("1 of 3", Joysticks_Next(1, 3), 2);
    ExpectInt("2 of 3 wraps", Joysticks_Next(2, 3), 0);
    ExpectInt("a single pad wraps to itself", Joysticks_Next(0, 1), 0);
    ExpectInt("disabled stays disabled", Joysticks_Next(-1, 3), -1);
    ExpectInt("no devices keeps index", Joysticks_Next(0, 0), 0);
    ExpectInt("no devices, disabled", Joysticks_Next(-1, 0), -1);
    ExpectInt("unplugged pad restarts at 0", Joysticks_Next(4, 2), 0);
    /* the original tables hold 16 devices: slot 15 always wraps */
    ExpectInt("slot 14 of 20", Joysticks_Next(14, 20), 15);
    ExpectInt("slot 15 of 20 wraps", Joysticks_Next(15, 20), 0);

    index = 0;
    for (i = 0; i < 5; i++) {
        index = Joysticks_Next(index, 5);
    }
    ExpectInt("full cycle of 5 returns to start", index, 0);
}

/* Invariant: the key for it (ShowCurrentJoystickName, 0x004599f0) shows the current joystick, by its number and name and
 * whether it has force feedback; without one it shows nothing. */
static void test_name_on_screen(void) {
    ShowCurrentJoystickName();
    ExpectInt("joysticks are off", gQueued_headup_count, 0);
    gJoystick_index = 0;
    ShowCurrentJoystickName();
    ExpectInt("there is none", gQueued_headup_count, 0);
    ExpectStr("no name", GetCurrentJoystickName(), "");

    Joysticks_Add(11, "First pad");
    Joysticks_Add(22, "Second pad");
    gJoystick_index = 1;
    ShowCurrentJoystickName();
    if (ExpectInt("one text", gQueued_headup_count, 1)) {
        ExpectStr("text", gQueued_headups[0].text, "Joystick 1: Second pad 0");
    }
    ExpectStr("its name", GetCurrentJoystickName(), "Second pad");
    gJoystick_index = 2;
    ExpectStr("no such joystick", GetCurrentJoystickName(), "");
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
    C2_TEST(table),
    C2_TEST(table_limits),
    C2_TEST(next),
    C2_TEST(name_on_screen),
    C2_TEST(no_force_feedback),
    C2_TEST(forget_effect),
    C2_TEST(play_sound),
};

int main(int argc, char** argv) {
    static const tC2_test_hooks hooks = { Reset };
    return C2_RUN_TESTS("directx", g_tests, argc, argv, &hooks);
}
