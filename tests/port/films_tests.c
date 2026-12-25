/* Tests of the film player (src/port/movie/smackw32.c), which does for the game what RAD's smackw32.dll did. The films
 * are written by the tests (test_film.h). How the game shows them is in software_tests.c. */
#include "c2_hooks.h"
#include "carpocalypse2_macros.h"
#include "smack.h"

#include "test_film.h"
#include "test_harness.h"

#include <SDL3/SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The game plays all sound tracks that there are. */
#define ALL_TRACKS SMACKTRACKS

/* Invariant: a film that is not there or is something else cannot be opened, which the game takes as no film. */
static void test_no_film(void) {
    static const char* const path = "c2_films_tests_none.smk";
    FILE* f;

    ExpectTrue("not there", SmackOpen(path, ALL_TRACKS, 0) == NULL);
    f = fopen(path, "wb");
    if (ExpectTrue("written", f != NULL)) {
        fprintf(f, "SMK2 and then nothing that makes sense");
        fclose(f);
        ExpectTrue("something else", SmackOpen(path, ALL_TRACKS, 0) == NULL);
        remove(path);
    }
}

/* Invariant: the game sees the size of the film, and frame by frame its picture, up to the last one, and its palette when
 * that is new. */
static void test_frames(void) {
    static const char* const path = "c2_films_tests_frames.smk";
    static const tTest_film film = { 16, 8, 6, 40, 0, 0 };
    unsigned char picture[8][16];
    HSMACK smack;
    int f, x, y, wrong;

    if (!WriteTestFilm(path, &film)) {
        return;
    }
    smack = SmackOpen(path, ALL_TRACKS, 0);
    if (ExpectTrue("opened", smack != NULL)) {
        ExpectInt("width", (int)smack->Width, 16);
        ExpectInt("height", (int)smack->Height, 8);
        ExpectInt("frames", (int)smack->Frames, 6);
        ExpectInt("ms per frame", (int)smack->MSPerFrame, 40);
        SmackToBuffer(smack, 0, 0, 16, 8, picture, 0);
        for (f = 0; f < 6; f++) {
            ExpectInt("frame number", (int)smack->FrameNum, f);
            ExpectInt("a new palette in every second one", smack->NewPalette != 0, f % 2 == 0);
            ExpectInt("red", smack->Palette[3], f / 2 == 0 ? 255 : 0);
            ExpectInt("green", smack->Palette[4], f / 2 == 1 ? 255 : 0);
            ExpectInt("blue", smack->Palette[5], f / 2 == 2 ? 255 : 0);
            memset(picture, 9, sizeof(picture));
            SmackDoFrame(smack);
            wrong = 0;
            for (y = 0; y < 8; y++) {
                for (x = 0; x < 16; x++) {
                    wrong += picture[y][x] != TestFilmPixel(x, y, f);
                }
            }
            ExpectInt("wrong pixels", wrong, 0);
            SmackNextFrame(smack);
        }
        SmackClose(smack);
    }
    remove(path);
}

/* Invariant: the picture is put where the game wants it, and what does not fit is left out. */
static void test_part_of_the_picture(void) {
    static const char* const path = "c2_films_tests_part.smk";
    static const tTest_film film = { 16, 8, 1, 40, 0, 0 };
    unsigned char buffer[8][12];
    HSMACK smack;
    int x, y, wrong = 0, touched = 0;

    if (!WriteTestFilm(path, &film)) {
        return;
    }
    smack = SmackOpen(path, ALL_TRACKS, 0);
    if (ExpectTrue("opened", smack != NULL)) {
        memset(buffer, 9, sizeof(buffer));
        SmackDoFrame(smack); /* nowhere yet */
        SmackToBuffer(smack, 4, 2, 12, 6, buffer, 0); /* two more rows of the array are not part of the buffer */
        SmackDoFrame(smack);
        for (y = 0; y < 8; y++) {
            for (x = 0; x < 12; x++) {
                if (x >= 4 && y >= 2 && y < 6) {
                    wrong += buffer[y][x] != TestFilmPixel(x - 4, y - 2, 0);
                } else {
                    touched += buffer[y][x] != 9;
                }
            }
        }
        ExpectInt("wrong pixels", wrong, 0);
        ExpectInt("pixels beside it", touched, 0);
        SmackToBuffer(smack, 12, 0, 12, 6, buffer, 0);
        SmackDoFrame(smack);
        ExpectInt("outside", buffer[1][0], 9);
        SmackClose(smack);
    }
    remove(path);
}

/* Invariant: time runs from the first picture. The next one is due after as long as the film says, however long it took
 * to open, and however many times the game asks. */
static void test_time(void) {
    static const char* const path = "c2_films_tests_time.smk";
    tTest_film film = { 8, 8, 3, 60000, 0, 0 };
    unsigned int wait;
    HSMACK smack;

    if (!WriteTestFilm(path, &film)) {
        return;
    }
    smack = SmackOpen(path, ALL_TRACKS, 0);
    if (ExpectTrue("a slow film", smack != NULL)) {
        ExpectInt("the first picture is due at once", (int)SmackWait(smack), 0);
        SmackDoFrame(smack);
        SmackNextFrame(smack);
        wait = SmackWait(smack);
        ExpectTrue("a minute for the second", wait > 50000 && wait <= 60000);
        SmackDoFrame(smack);
        wait = SmackWait(smack);
        ExpectTrue("two for the third", wait > 110000 && wait <= 120000);
        SmackClose(smack);
    }
    film.rate = -250; /* 2.5 ms */
    if (WriteTestFilm(path, &film)) {
        smack = SmackOpen(path, ALL_TRACKS, 0);
        if (ExpectTrue("a fast film", smack != NULL)) {
            ExpectInt("ms per frame", (int)smack->MSPerFrame, 2);
            SmackDoFrame(smack);
            SDL_Delay(5);
            ExpectInt("the second is due", (int)SmackWait(smack), 0);
            SmackClose(smack);
        }
    }
    remove(path);
}

/* Shows all of a film as the game does, without looking at it. Returns whether SDL's sound was in use. */
static int Play(const char* pPath, unsigned int pFlags) {
    HSMACK smack = SmackOpen(pPath, pFlags, 0);
    unsigned int i;
    int sound;

    if (!ExpectTrue("opened", smack != NULL)) {
        return 0;
    }
    for (i = 0; i < smack->Frames; i++) {
        SmackDoFrame(smack);
        SmackNextFrame(smack);
        while (SmackWait(smack) != 0) {
        }
    }
    sound = SDL_WasInit(SDL_INIT_AUDIO) != 0;
    SmackClose(smack);
    ExpectTrue("sound no longer in use", SDL_WasInit(SDL_INIT_AUDIO) == 0);
    return sound;
}

/* Invariant: the sound plays with the picture, in one piece. SDL's "disk" sound card writes to a file what would be heard:
 * silence, then the sound of each frame after that of the one before, each as long as its frame. Without a sound card,
 * or when the game wants no sound track, a film is silent. */
static void test_sound(void) {
    static const char* const path = "c2_films_tests_sound.smk";
    static const char* const heard = "c2_films_tests_sound.raw";
    static const tTest_film film = { 8, 8, 6, 50, 22050, 22050 / 20 };
    int length[7], begin[7]; /* of the sound of each frame, which frame 0 has at 1; 0 is silence */
    int one_frame;
    SDL_AudioSpec card;
    Sint16 as_int;
    float as_float;
    int level, i;
    FILE* f;

    if (!WriteTestFilm(path, &film)) {
        return;
    }
    SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "no such driver");
    ExpectInt("no sound card", Play(path, ALL_TRACKS), 0);
    SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "disk");
    SDL_SetHint(SDL_HINT_AUDIO_DISK_OUTPUT_FILE, heard);
    ExpectInt("no track wanted", Play(path, 0), 0);
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        printf("     this SDL cannot write its sound to a file: not looked at\n");
        remove(path);
        return;
    }
    SDL_GetAudioDeviceFormat(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &card, NULL);
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
    ExpectInt("sound", Play(path, ALL_TRACKS), 1);

    memset(length, 0, sizeof(length));
    f = fopen(heard, "rb");
    if (ExpectTrue("something was heard", f != NULL)) {
        for (i = 0;; i++) {
            if (card.format == SDL_AUDIO_F32) {
                if (fread(&as_float, sizeof(as_float), 1, f) != 1) {
                    break;
                }
                level = (int)(as_float * 32.768f + .5f);
            } else {
                if (fread(&as_int, sizeof(as_int), 1, f) != 1) {
                    break;
                }
                level = (as_int + 500) / 1000;
            }
            if (level >= 0 && level < 7) {
                begin[level] = length[level] == 0 ? i : begin[level];
                length[level]++;
            }
        }
        fclose(f);
        one_frame = card.freq * card.channels / 20;
        /* The game stops with the picture, which can cut the end. */
        for (level = 1; level < 5; level++) {
            ExpectTrue("as long as its frame", length[level] > one_frame * 9 / 10 && length[level] < one_frame * 11 / 10);
            ExpectTrue("after the one before", length[level + 1] == 0 || begin[level + 1] > begin[level]);
        }
    }
    remove(heard);
    remove(path);
}

static const tC2_test g_tests[] = {
    C2_TEST(no_film),
    C2_TEST(frames),
    C2_TEST(part_of_the_picture),
    C2_TEST(time),
    C2_TEST(sound),
};

int main(int argc, char** argv) {
    return C2_RUN_TESTS("films", g_tests, argc, argv, NULL);
}
