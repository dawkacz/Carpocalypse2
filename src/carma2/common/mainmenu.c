#include "mainmenu.h"

#include "frontend.h"
#include "flicplay.h"
#include "globvars.h"
#include "graphics.h"
#include "globvrpb.h"
#include "network.h"
#include "sound.h"
#include "mainmenu.h"

#include "interface.h"
#include "interface-main.h"
#include "globvars.h"
#include <string.h>
#include "platform.h"
#include "intrface.h"
#include "loading.h"
#include "structur.h"
#include "utility.h"

#ifdef CARPOCALYPSE2_MATCHING
#include "c2_hooks.h"
#endif

// QuitVerifyStart

// QuitVerifyDone

#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL ClearEntireScreen(void);
extern int C2_HOOK_FASTCALL DRS3StopOutletSound(tS3_outlet* pOutlet);
extern int C2_HOOK_FASTCALL DoInterfaceScreen(const tInterface_spec* pSpec, int pOptions, int pCurrent_choice);
extern void C2_HOOK_FASTCALL EndMouseCursor(void);
extern void C2_HOOK_FASTCALL FadePaletteDown(void);
extern void C2_HOOK_FASTCALL GoingBackToRaceFromInterface(void);
extern void C2_HOOK_FASTCALL GoingToInterfaceFromRace(void);
extern int C2_HOOK_FASTCALL IRandomBetween(int pA, int pB);
extern void C2_HOOK_FASTCALL LoadInterfaceStuff(int pWithin_race);
extern void C2_HOOK_FASTCALL RemoveTransientBitmaps(int pGraphically_remove_them);
extern void C2_HOOK_FASTCALL StartMouseCursor(void);
extern void C2_HOOK_FASTCALL TurnOffPanelFlics(void);
extern int gAusterity_mode;
extern tS3_outlet* gEffects_outlet;
extern int gMouse_started;
extern tProgram_state gProgram_state;
extern char g_source_exists[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_00659270[];
extern char gData_00659274[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_00659270[];
extern char gMatchData_00659274[];
#endif
// FUNCTION: CARMA2_HW 0x00494570
void C2_HOOK_FASTCALL DoOptionsMenu(void) {
    tPlayer_status player_status;

#ifdef CARPOCALYPSE2_FIX_BUGS
    player_status = ePlayer_status_unknown;
#endif

    if (gNet_mode != eNet_mode_none) {
        player_status = gNet_players[gThis_net_player_index].player_status;
        NetPlayerStatusChanged(ePlayer_status_main_menu);
    }
    if (FrontEndProcessMenus(kFrontend_menu_options) == 0) {
        gProgram_state.prog_status = eProg_quit;
    }
    if (gNet_mode != eNet_mode_none && gNet_players[gThis_net_player_index].player_status == ePlayer_status_main_menu) {
        NetPlayerStatusChanged(player_status);
    }
}
// GLOBAL: CARMA2_HW 0x0068c850
int gMouse_was_started__mainmenu;

// GLOBAL: CARMA2_HW 0x0068c854
int gReplace_background;

// FUNCTION: CARMA2_HW 0x00494400
int C2_HOOK_FASTCALL QuitVerifyDone(int pCurrent_choice, int pCurrent_mode, int pGo_ahead, int pEscaped, int pTimed_out) {
    (void)pCurrent_mode;
    (void)pGo_ahead;
    (void)pEscaped;
    (void)pTimed_out;

    FadePaletteDown();
    TurnOnPanelFlics();
    if (gMouse_was_started__mainmenu != 0) {
        RemoveTransientBitmaps(1);
    }
    if (gReplace_background != 0) {
        if (pCurrent_choice == 0) {
            ClearEntireScreen();
        }
        PDScreenBufferSwap(0);
        FadePaletteUp();
    }
    return pCurrent_choice == 0;
}

#ifndef CARPOCALYPSE2_MATCHING
/* Quit-confirmation screen start_proc (0x004943f0 is a bare jmp to it). */
static void C2_HOOK_FASTCALL QuitVerifyStart(void) {
    FadePaletteDown();
}

/* Buttons of the quit-confirmation screen: choice 0 = yes (right), 1 = no
 * (left).  Coordinates are {320x200, 640x480}, copied from 0x00659198.
 * Left/right move between them; up/down do nothing. */
static tFlicette gQuit_verify_flicker_on[2] = {
    { 43, { 181, 362 }, { 124, 298 } },
    { 43, { 84, 168 }, { 124, 298 } },
};
static tFlicette gQuit_verify_flicker_off[2] = {
    { 42, { 181, 362 }, { 124, 298 } },
    { 42, { 84, 168 }, { 124, 298 } },
};
static tFlicette gQuit_verify_pushed[2] = {
    { 135, { 181, 362 }, { 124, 298 } },
    { 45, { 84, 168 }, { 124, 298 } },
};
static tMouse_area gQuit_verify_mouse_areas[2] = {
    { { 181, 362 }, { 124, 298 }, { 244, 488 }, { 144, 346 }, 0, 0, 0, NULL },
    { { 84, 168 }, { 124, 298 }, { 147, 294 }, { 144, 346 }, 1, 0, 0, NULL },
};

/* Quit-confirmation interface spec (0x00659270 in the original).  Left/right
 * and up/down cycle the two buttons; first_opening_flic is set per call to
 * one of three random "are you sure" flics (0x82..0x84). */
static tInterface_spec gQuit_verify_spec = {
    0, 0, 0, 0, 0, 0, 0,                                  /* imode, flics */
    { -1, 0 }, { -1, 0 }, { 0, 0 }, { 1, 0 }, { NULL, NULL }, /* left */
    { -1, 0 }, { 1, 0 }, { 0, 0 }, { 1, 0 }, { NULL, NULL },  /* right */
    { -1, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { NULL, NULL },  /* up */
    { -1, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { NULL, NULL },  /* down */
    { 1, 1 }, { NULL, NULL },                             /* go ahead */
    { 1, 1 }, { NULL, NULL },                             /* escape */
    NULL, NULL, 0,                                        /* exit, draw, time_out */
    QuitVerifyStart, NULL, QuitVerifyDone,
    0, { 0, 0 }, NULL,                                    /* font, typeable, get string */
    1, 1,                                                 /* escape_code, dont_save_or_load */
    2, gQuit_verify_flicker_on, gQuit_verify_flicker_off, gQuit_verify_pushed,
    2, gQuit_verify_mouse_areas,
    0, NULL,
};
#endif

/* Shows the "really quit?" screen (from in-race or menus).  Leaves and
 * re-enters the race interface around it when called while racing, and
 * hides/restores the mouse cursor.  Returns non-zero when the player chose to
 * quit (choice 0); always quits without asking in austerity mode. */
// FUNCTION: CARMA2_HW 0x00494450
int C2_NAKED C2_HOOK_FASTCALL DoVerifyQuit(int pReplace_background) {
#ifndef CARPOCALYPSE2_MATCHING
    int was_racing;
    int result;

    was_racing = 0;
    if (gAusterity_mode) {
        return 1;
    }
    if (gProgram_state.racing) {
        FadePaletteDown();
        ClearEntireScreen();
        GoingToInterfaceFromRace();
        was_racing = 1;
        gProgram_state.racing = 0;
    }
    switch (IRandomBetween(1, 3)) {
    case 1:
        gQuit_verify_spec.first_opening_flic = 0x82;
        break;
    case 2:
        gQuit_verify_spec.first_opening_flic = 0x83;
        break;
    case 3:
        gQuit_verify_spec.first_opening_flic = 0x84;
        break;
    }
    gMouse_was_started__mainmenu = gMouse_started;
    if (gMouse_started) {
        RemoveTransientBitmaps(1);
        EndMouseCursor();
    }
    TurnOffPanelFlics();
    gReplace_background = pReplace_background;
    DRS3StopOutletSound(gEffects_outlet);
    LoadInterfaceStuff(was_racing);
    result = DoInterfaceScreen(&gQuit_verify_spec, 0, 0);
    if (gMouse_was_started__mainmenu) {
        LoadInterfaceStuff(was_racing);
        StartMouseCursor();
    }
    if (was_racing) {
        GoingBackToRaceFromInterface();
        gProgram_state.racing = 1;
    }
    return result;
#else
    __asm {
            mov eax, dword ptr [gAusterity_mode]
            push esi
            xor esi, esi
            push edi
            test eax, eax
            mov edi, ecx
            je L00494467
            mov eax, 1
            pop edi
            pop esi
            ret
    L00494467:
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L0049448e
            call FadePaletteDown
            call ClearEntireScreen
            call GoingToInterfaceFromRace
            mov esi, 1
            mov dword ptr [gProgram_state+0x28], 0
    L0049448e:
            mov edx, 3
            mov ecx, 1
            call IRandomBetween
            dec eax
            je L004944be
            dec eax
            je L004944b2
            dec eax
            jne L004944c8
            mov dword ptr [gMatchData_00659274], 0x84
            jmp L004944c8
    L004944b2:
            mov dword ptr [gMatchData_00659274], 0x83
            jmp L004944c8
    L004944be:
            mov dword ptr [gMatchData_00659274], 0x82
    L004944c8:
            mov eax, dword ptr [gMouse_started]
            test eax, eax
            mov dword ptr [gMouse_was_started__mainmenu], eax
            je L004944e5
            mov ecx, 1
            call RemoveTransientBitmaps
            call EndMouseCursor
    L004944e5:
            call TurnOffPanelFlics
            mov ecx, dword ptr [gEffects_outlet]
            mov dword ptr [gReplace_background], edi
            call DRS3StopOutletSound
            mov ecx, esi
            call LoadInterfaceStuff
            xor edx, edx
            mov ecx, offset gMatchData_00659270
            push 0
            call DoInterfaceScreen
            mov edi, eax
            mov eax, dword ptr [gMouse_was_started__mainmenu]
            test eax, eax
            je L00494527
            mov ecx, esi
            call LoadInterfaceStuff
            call StartMouseCursor
    L00494527:
            test esi, esi
            je L0049453a
            call GoingBackToRaceFromInterface
            mov dword ptr [gProgram_state+0x28], 1
    L0049453a:
            mov eax, edi
            pop edi
            pop esi
            ret
            nop
    }
#endif
}

#ifdef CARPOCALYPSE2_MATCHING
// FUNCTION: CARMA2_HW 0x00494540
int C2_HOOK_FASTCALL DoMainScreen(void) {
    int result;

    StartMusicTrack(0x270e);

    result = FrontEndProcessMenus(kFrontend_menu_main);

    switch (result) {
    case 0:
        gProgram_state.prog_status = eProg_quit;
        break;
    case 1:
        gProgram_state.prog_status = eProg_game_starting;
        break;
    }
}
#else
int C2_HOOK_FASTCALL DoMainScreen(void) {
    int result;

    result = FrontEndProcessMenus(kFrontend_menu_main);

    if (result < 0) {
        gProgram_state.prog_status = eProg_quit;
        return 0;
    }
    if (result > 0) {
        gProgram_state.prog_status = eProg_game_starting;
    }
    return 1;
}
#endif

// DoOptionsMenu