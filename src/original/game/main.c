#include "main.h"

#include "utility.h"

#include "carpocalypse2_types.h"

#include "controls.h"
#include "drmem.h"
#include "errors.h"
#include "globvars.h"
#include "globvrpb.h"
#include "graphics.h"
#include "init.h"
#include "input.h"
#include "loading.h"
#include "loadsave.h"
#include "network.h"
#include "physics.h"
#include "replay.h"
#include "sound.h"
#include "structur.h"
#include "timers.h"
#include "utility.h"
#include "video.h"
#include "world.h"

#include "platform.h"

#include <s3/s3.h>

#include "c2_stdlib.h"
#include "c2_string.h"
#include "main.h"

#include "globvars.h"
#include "globvrpb.h"
#include "platform.h"
#include "carpocalypse2_types.h"
#include "network.h"
#include "loading1.h"
#include "utility.h"
#include "errors.h"
#include "sound.h"
#include "init.h"
#include "structur.h"
#include "loading2.h"
#include "loadsave.h"
#include "movie.h"
#include "phil.h"
#include "world3.h"
#include "world1.h"
#include "graphics2.h"

#include <string.h>
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL AutoSaveAdditionalStuff(void);
extern void C2_HOOK_FASTCALL CheckKevKeys(void);
extern void C2_HOOK_FASTCALL CheckMemory(void);
extern void C2_HOOK_FASTCALL ClearEntireScreen(void);
extern void C2_HOOK_FASTCALL CloseDiagnostics(void);
extern br_error C2_HOOK_FASTCALL DRBrEnd(void);
extern void C2_HOOK_FASTCALL DRS3ShutDown(void);
extern void C2_HOOK_FASTCALL DoSaveGame(void);
extern int C2_HOOK_FASTCALL MovieStopRecordingIfNecessary(void);
extern void C2_HOOK_FASTCALL NetLeaveGame(tNet_game_details* pNet_game);
extern void C2_HOOK_FASTCALL NetService(int pIn_race);
extern int C2_HOOK_FASTCALL PDGetMicroseconds(void);
extern void C2_HOOK_FASTCALL PDRevertPalette(void);
extern int C2_HOOK_FASTCALL PDServiceSystem(tU32 pTime_since_last_call);
extern C2_NORETURN void C2_HOOK_FASTCALL PDShutdownSystem(void);
extern void C2_HOOK_FASTCALL PHILDisable(void);
extern void C2_HOOK_FASTCALL PollKeys(void);
extern int C2_HOOK_FASTCALL SaveOptions(void);
extern void C2_HOOK_FASTCALL ShutdownNetIfRequired(void);
extern void C2_HOOK_FASTCALL StopMusic(void);
extern void C2_HOOK_CDECL dr_dprintf();
extern br_actor* gAdditional_actors;
extern int gBr_initialized;
extern char gCurrent_dropped_actor_index[];
extern tNet_game_details* gCurrent_net_game;
extern tU32 gFrame_period;
extern tNet_mode gNet_mode;
extern tProgram_state gProgram_state;
extern int gSave_game_out_of_sync;
extern int gSound_available;
extern tTimer gTimers[19];
extern int gTimers_max_index;
extern int gTimers_stack[19];
extern int gTimers_stack_size;
extern char g_source_exists[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_006b75dc[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_006b75dc[];
#endif
// FUNCTION: CARMA2_HW 0x00492050
void C2_HOOK_FASTCALL ServiceTheGame(int pRacing) {

    CheckMemory();
    if (!pRacing) {
        CyclePollKeys();
    }
    PollKeys();
    rand();
    if (PDServiceSystem(gFrame_period)) {
        QuitGame();
    }
    if (!pRacing) {
        CheckSystemKeys(0);
    }
    if (!pRacing && gSound_enabled) {
        SoundService();
    }
    NetService(pRacing);
}

#ifdef C2_USE_ASM
#include "asm/game/main/004922a0_ServiceGameInRace.c"
#else
// FUNCTION: CARMA2_C 0x004922a0
void C2_HOOK_FASTCALL ServiceGameInRace(void) {

    Timers_Push(TIMER_SER);
    ServiceTheGame(1);
    CheckKevKeys();
    Timers_Pop(TIMER_SER);
}
#endif
// FUNCTION: CARMA2_HW 0x00491f70
C2_NORETURN void C2_HOOK_FASTCALL QuitGame(void) {
    SaveOptions();
    if (gSave_game_out_of_sync) {
        DoSaveGame();
    }
    MovieStopRecordingIfNecessary();
    PHILDisable();
    dr_dprintf("QuitGame() - Point 1");
    if (gProgram_state.racing && gAdditional_actors != NULL && gAdditional_actors->children != NULL) {
        dr_dprintf("QuitGame() - Point 2");
        AutoSaveAdditionalStuff();
        dr_dprintf("QuitGame() - Point 3");
    }
    gProgram_state.racing = 0;
    SaveOptions();
    if (gNet_mode != eNet_mode_none) {
        NetLeaveGame(gCurrent_net_game);
    }
    ShutdownNetIfRequired();
    if (gSound_available) {
        DRS3ShutDown();
    }
    if (gBr_initialized) {
        ClearEntireScreen();
    }
    PDRevertPalette();
    StopMusic();
    if (gBr_initialized) {
        DRBrEnd();
    }
    PDShutdownSystem();
    CloseDiagnostics();
    exit(0);
}

// ServiceTheGame

// FUNCTION: CARMA2_HW 0x00492180
void C2_HOOK_FASTCALL ServiceGame(void) {

    ServiceTheGame(0);
}

// ServiceGameInRace

// FUNCTION: CARMA2_HW 0x004924a0
void C2_HOOK_FASTCALL GameMain(int pArgc, const char** pArgv) {
    tPath_name location;

    PDSetFileVariables();
    PDBuildAppPath(gApplication_path);
    OpenDiagnostics();

    strcat(gApplication_path, "DATA");
    UsePathFileToDetermineIfFullInstallation();
    if (!gCD_fully_installed) {
        if (GetRegisterSourceLocation(location)) {
            if (!PDCheckDriveExists(location)) {
                PDInitialiseSystem();
                PDFatalError("Can't find the Carmageddon CD\n");
            }
        }
    }
    InitialiseDeathRace(pArgc, pArgv);
    DoProgram();
    QuitGame();
}