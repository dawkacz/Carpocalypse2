/* What the port asks of the device it runs on (src/port/sdl3/host.h), answered for the Nintendo 3DS. */
#include "sdl3/host.h"

#include "race_panel.h"

#include <3ds.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/* libctru reads this when the program starts. Its own answer is 32 kB: the game keeps whole texture pages and path tables on
 * the stack. */
u32 __stacksize__ = 0x100000;

/* Where the game's DATA is on the SD card. */
#define GAME_DIRECTORY "sdmc:/3ds/carpocalypse2"

/* The console has no environment variables, which is where the port's settings are elsewhere. This file has them, one
 * NAME=VALUE on a line; # starts a comment. */
#define SETTINGS_FILE "SETTINGS.TXT"

const tHost gHost = {
    /* The screen shows 60 pictures a second, and the driver waits for them. */
    .frame_cap = 60,
    .touch_controls = 1,
    /* The SD card does not tell upper from lower case. */
    .match_path_case = 0,
};

static void ReadSettings(void) {
    char line[256];
    FILE* f = fopen(SETTINGS_FILE, "r");

    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char* value = strchr(line, '=');

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] != '#' && value != NULL) {
            *value = '\0';
            setenv(line, value + 1, 1);
        }
    }
    fclose(f);
}

/* Messages go to a debugger, or to the log of an emulator. */
static void Log(void* userdata, int category, SDL_LogPriority priority, const char* message) {
    (void)userdata;
    (void)category;
    (void)priority;
    svcOutputDebugString(message, (s32)strlen(message));
}

/* Without a copy of the console's sound firmware on the SD card (programs that make one: DSP1), there is no sound. SDL
 * notices that only at the first try, and waits for ever when the game stops the next one. */
static void PrepareSound(void) {
    SDL_AudioSpec spec = { SDL_AUDIO_S16, 2, 32728 };

    if (R_FAILED(ndspInit())) {
        SDL_Log("No sound: sdmc:/3ds/dspfirm.cdc is missing");
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");
        SDL_InitSubSystem(SDL_INIT_AUDIO);
    }
    /* Stays open. Otherwise SDL starts the sound chip and a thread for each sound that begins in silence. The rate is the
     * chip's own. */
    SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec);
}

/* The circle pad steers, and is all that the game gets to know of SDL's gamepad: controls.c reads the buttons, and
 * otherwise each would count twice. Pushing the pad up or down does nothing, because a thumb that steers does that too. */
static void PrepareCirclePad(void) {
    int count = 0;
    SDL_JoystickID* ids = SDL_GetJoysticks(&count);
    char guid[64];
    char mapping[128];
    int i;

    for (i = 0; i < count; i++) {
        SDL_GUIDToString(SDL_GetJoystickGUIDForID(ids[i]), guid, sizeof(guid));
        SDL_snprintf(mapping, sizeof(mapping), "%s,Circle Pad,leftx:a0,", guid);
        if (!SDL_SetGamepadMapping(ids[i], mapping)) {
            SDL_Log("Circle pad: %s", SDL_GetError());
        }
    }
    SDL_free(ids);
}

int Host_PrepareData(void) {
    struct stat info;

    SDL_SetLogOutputFunction(Log, NULL);

    /* On a New 3DS: the faster clock, and the larger cache. */
    osSetSpeedupEnable(true);
    mkdir("sdmc:/3ds", 0777);
    mkdir(GAME_DIRECTORY, 0777);
    if (chdir(GAME_DIRECTORY) != 0 || stat("DATA", &info) != 0) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "carpocalypse2",
            "The game's files are not on the SD card.\n\nCopy the DATA folder of\nCarmageddon II to\n/3ds/carpocalypse2/DATA", NULL);
        return 0;
    }
    ReadSettings();
    PrepareSound();
    PrepareCirclePad();
    return 1;
}

/* The whole upper screen. */
void Host_LaunchWindow(int* pWidth, int* pHeight, SDL_WindowFlags* pFlags) {
    *pWidth = 400;
    *pHeight = 240;
    *pFlags |= SDL_WINDOW_FULLSCREEN;
}

void Host_WindowCreated(SDL_Window* pWindow) {
    (void)pWindow;
}

int Host_ShowsRacePanel(void) {
    return RacePanel_IsUp();
}
