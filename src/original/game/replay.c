#include "replay.h"

#include "car.h"
#include "controls.h"
#include "displays.h"
#include "drone.h"
#include "finteray.h"
#include "globvars.h"
#include "globvrkm.h"
#include "globvrpb.h"
#include "grafdata.h"
#include "graphics.h"
#include "input.h"
#include "loading.h"
#include "main.h"
#include "mainloop.h"
#include "netgame.h"
#include "oil.h"
#include "opponent.h"
#include "pedestrn.h"
#include "piping.h"
#include "platform.h"
#include "powerups.h"
#include "replay_callbacks.h"
#include "movie.h"
#include "sound.h"
#include "spark.h"
#include "video.h"
#include "world.h"
#include "utility.h"

#include "c2_string.h"

#include "carpocalypse2_macros.h"
#include "replay.h"

/* Provided by the platform layer (win32_windows.c / sdl3.c); not part of the shared headers. */
extern void C2_HOOK_FASTCALL PDDisposeActionReplayBuffer(void);

// GLOBAL: CARMA2_HW 0x00679278
int gAction_replay_manual_camera_target_type;

// GLOBAL: CARMA2_HW 0x0067927c
br_vector3 gAction_replay_manual_camera_target_position;

// GLOBAL: CARMA2_HW 0x00679288
tCar_spec* gAction_replay_manual_camera_target_car;

// GLOBAL: CARMA2_HW 0x0067928c
tPedestrian* gAction_replay_manual_camera_target_pedestrian;

// GLOBAL: CARMA2_HW 0x00679290
br_actor* gAction_replay_manual_camera_target_character_actor;

// GLOBAL: CARMA2_HW 0x0058f600
tU8 gCamera_type_allowed_replay[9] = {
    1, 1, 1, 1, 1, 0, 0, 1, 1,
};

// GLOBAL: CARMA2_HW 0x0058f610
tU8 gCamera_type_allowed_gameplay[9] = {
    1, 0, 0, 0, 1, 0, 0, 1, 1,
};

// GLOBAL: CARMA2_HW 0x006a23c4
int gSingle_frame_mode;

extern int gDisable_sound;

void C2_HOOK_FASTCALL FUN_00403cc0(int pUnused, tARDoActionReplay_step_callback* pStep_callback, tARDoActionReplay_frame_callback* pFrame_start_callback, tARDoActionReplay_frame_callback* pFrame_end_callback);

// GLOBAL: CARMA2_HW 0x00589330
const br_scalar gFLOAT_00589330 = 0.0f;

// GLOBAL: CARMA2_HW 0x006a23d4
tU32 gLast_synch_time;

// GLOBAL: CARMA2_HW 0x006a2374
int gKey_down;

// GLOBAL: CARMA2_HW 0x006a2360
tU32 gUnk_006a2360;

// GLOBAL: CARMA2_HW 0x006a2364
tU32 gUnk_006a2364;

// GLOBAL: CARMA2_HW 0x006a2368
int gReplay_show_controls;

// GLOBAL: CARMA2_HW 0x0065fbe0
int gReplay_timeline_x1[2] = {240, 443};

// GLOBAL: CARMA2_HW 0x0065fbe8
int gReplay_timeline_x2[2] = {306, 612};

// GLOBAL: CARMA2_HW 0x0065fbf0
int gReplay_timeline_y[2] = {184, 446};

// GLOBAL: CARMA2_HW 0x0065fbf8
/* Key code a click on each on-screen replay button stands for (same order as gReplay_control_buttons):
 * step back, rewind, play backwards, pause, play, fast forward, step forward, camera, movie record. */
static const int gReplay_control_button_keys[9] = { 0x58, 0x55, 0x3b, 0x6a, 0x3a, 0x57, 0x5a, 0x4c, 0x4b };

// GLOBAL: CARMA2_HW 0x0065fc20
/* Screen rectangles of the replay buttons ([gReal_graf_data_index]: 320x200 and 640x480 layouts); a click hits
 * a button when left <= x < right and top <= y < bottom. Values copied from CARMA2_HW.EXE. */
static const tReplayControlButtonBounds gReplay_control_buttons[2][9] = {
    {
        { 268, 156, 278, 174 }, { 279, 150, 289, 160 }, { 279, 170, 289, 180 },
        { 281, 160, 298, 170 }, { 290, 170, 300, 180 }, { 290, 150, 300, 160 },
        { 301, 156, 311, 174 }, { 239, 168, 251, 180 }, { 254, 168, 266, 180 },
    },
    {
        { 519, 395, 543, 419 }, { 542, 372, 566, 396 }, { 545, 418, 569, 442 },
        { 555, 395, 579, 419 }, { 566, 418, 590, 442 }, { 569, 372, 593, 396 },
        { 595, 395, 619, 419 }, { 447, 415, 471, 439 }, { 481, 417, 505, 441 },
    },
};

// GLOBAL: CARMA2_HW 0x006a2388
tReplay_headup_graphics gReplay_headup_graphics;

// GLOBAL: CARMA2_HW 0x006a2378
float gUnk_006a2378; /* replay rate held back for one frame while the direction flips */

// GLOBAL: CARMA2_HW 0x006a237c
tU32 gUnk_006a237c;

// GLOBAL: CARMA2_HW 0x006a23c8
tU32 gUnk_006a23c8;

// GLOBAL: CARMA2_HW 0x006a2380
tU32 gTime_of_last_zappy_headups;

// GLOBAL: CARMA2_HW 0x006a2388
/* gReplay_pixelmaps is the same storage as gReplay_headup_graphics (see replay.h): a separate array left the
 * heads-up pixelmaps NULL, and opening the action replay crashed in DRPixelmapBlit. */

// GLOBAL: CARMA2_HW 0x0065fbb0
const char* gReplay_pixie_names[11] = {
    "REPLAY.PIX",
    "RBUTTONS.PIX",
    "REWSTART.PIX",
    "REW.PIX",
    "REVPLAY.PIX",
    "PAUSE.PIX",
    "PLAY.PIX",
    "FFWD.PIX",
    "FWDEND.PIX",
    "CAMERA.PIX",
    "RECORD.PIX",
};

// GLOBAL: CARMA2_HW 0x0058f620
int gAR_camera_type = 2;

// GLOBAL: CARMA2_HW 0x0058f6a4
int gCar_to_car_collisions = 1;

// SetCameraType

int C2_HOOK_FASTCALL IsCameraTypeAllowed(tActionReplayCameraMode pCamera_type) {

    if (gAction_replay_mode && !gCamera_type_allowed_replay[pCamera_type]) {
        return 0;
    }
    if (!gAction_replay_mode && !gCamera_type_allowed_gameplay[pCamera_type]) {
        return 0;
    }
    if (pCamera_type > 8) {
        return 0;
    }
    if (pCamera_type == kActionReplayCameraMode_Drone && !OKToViewDrones()) {
        return 0;
    }
    if (pCamera_type == kActionReplayCameraMode_Peds && gPed_count == 0) {
        return 0;
    }
    return 1;
}

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL ARDoSingleVariedSession();
extern void C2_HOOK_FASTCALL BRPM_convert(br_pixelmap* pMap, int pPixel_type);
extern br_pixelmap* C2_HOOK_CDECL BrMapAdd();
extern br_pixelmap* C2_HOOK_FASTCALL LoadPixelmap(const char* pPath_name);
extern br_pixelmap* gBack_screen;
extern volatile br_scalar gUNK_0069410c;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL ARGetReplayDirection(void);
extern float C2_HOOK_FASTCALL ARGetReplayRate(void);
extern int C2_HOOK_FASTCALL ARGoBackwards(void);
extern int C2_HOOK_FASTCALL ARGoForwards(void);
extern int C2_HOOK_FASTCALL ARReplayPauseState(void);
extern void C2_HOOK_FASTCALL ARSetPause(int pPause);
extern void C2_HOOK_FASTCALL ARSetReplayDirection(float pDirection);
extern void C2_HOOK_FASTCALL ARSetReplayRate(float rate);
extern int C2_HOOK_FASTCALL ARToggleReplay(tTurn_on_AR_callback* pTurn_on_AR_cb, tTurn_off_AR_callback* pTurn_off_AR_cb, tAfter_AR_callback* pAfter_AR_cb, tZappy_AR_callback* pZappy_AR_cb, tPreprocess_AR_callback* pPreprocess_cb, tPostProcess_AR_callback* pPostProcess_cb, int* pArg7, int* pArg8);
extern void C2_HOOK_FASTCALL AfterActionReplay(void);
extern br_pixelmap* C2_HOOK_CDECL BrMapRemove();
extern void C2_HOOK_CDECL BrPixelmapFree();
extern void C2_HOOK_FASTCALL ChangeCameraType(void);
extern int C2_HOOK_FASTCALL DRS3StopAllOutletSoundsExceptCDA(void);
extern void C2_HOOK_FASTCALL EdgeTriggerModeOff(void);
extern int C2_HOOK_FASTCALL EitherMouseButtonDown(void);
extern void C2_HOOK_FASTCALL FUN_00403210(tARDoActionReplay_step_callback* pStep_callback, tARDoActionReplay_frame_callback* pFrame_start_callback, tARDoActionReplay_frame_callback* pFrame_end_callback);
extern void C2_HOOK_FASTCALL FUN_00403c70(tARDoActionReplay_step_callback* pStep_callback, tARDoActionReplay_frame_callback* pFrame_start_callback, tARDoActionReplay_frame_callback* pFrame_end_callback);
extern const char* C2_HOOK_FASTCALL GetMiscString(int pIndex);
extern void C2_HOOK_FASTCALL GetMousePosition(int *pX, int *pY);
extern int C2_HOOK_FASTCALL GetNextReplayRecordState(void);
extern void C2_HOOK_FASTCALL GrooveThoseDelics(void);
extern int C2_HOOK_FASTCALL KeyIsDown(int pKey_index);
extern void C2_HOOK_FASTCALL MovieRecordButtonPressed(void);
extern void C2_HOOK_FASTCALL MungeCarGraphics(tU32 pFrame_period);
extern int C2_HOOK_FASTCALL NewTextHeadupSlot(int pSlot_index, int pFlash_rate, int pLifetime, int pFont_index, const char* pText);
extern int C2_HOOK_FASTCALL PDAnyKeyDown(void);
extern tU32 C2_HOOK_FASTCALL PDGetTotalTime(void);
extern void C2_HOOK_FASTCALL PickActionReplayManualCameraTarget(int pCursor_x, int pCursor_y, float pArg3);
extern void C2_HOOK_FASTCALL RenderAFrame(int pDepth_mask_on);
extern void C2_HOOK_FASTCALL ServiceGameInRace(void);
extern void C2_HOOK_FASTCALL TurnOffActionReplay(void);
extern void C2_HOOK_FASTCALL TurnOnActionReplay(void);
extern void __cdecl _ftol();
extern char gConst_kangeroo_force_factor[];
extern tU32 gFrame_period;
extern int gMouse_in_use;
extern int gNoTransients;
extern int gPed_676914;
extern int gReal_graf_data_index;
extern int gRecording_mouse_disabled;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL CheckDisablePlingMaterials(tCar_spec* pCar);
extern void C2_HOOK_FASTCALL EnablePlingMaterials(void);
extern void C2_HOOK_FASTCALL FrozenCamera(tCar_spec* pCar, tU32 pTime_difference);
extern void C2_HOOK_FASTCALL GeneralisedPositionExternalCamera(tCar_spec* pCar, br_matrix34* pMat, br_vector3* pPos, float pSpeed, float pSpeedo_speed, br_vector3* pDirection, br_vector3* pOmega, tU32 pTime_difference);
extern br_matrix34* C2_HOOK_FASTCALL GetCharacterMatrixPtr(tPed_character_instance *pCharacter);
extern br_vector3* C2_HOOK_FASTCALL GetCurrentViewDroneDirection(void);
extern br_matrix34* C2_HOOK_FASTCALL GetCurrentViewDroneMat(void);
extern tCar_spec* C2_HOOK_FASTCALL GetRaceLeader(void);
extern tU32 C2_HOOK_FASTCALL GetRaceTime(void);
extern tPed_character_instance* C2_HOOK_FASTCALL GetTestPed(void);
extern int C2_HOOK_FASTCALL IncidentCam(tCar_spec* c, tU32 pTime);
extern int C2_HOOK_FASTCALL OKToViewDrones(void);
extern void C2_HOOK_FASTCALL PanningExternalCamera(tCar_spec* c, tU32 pTime);
extern void C2_HOOK_FASTCALL PositionCarMountedCamera(tCar_spec* pCar, tU32 pTime);
extern void C2_HOOK_FASTCALL SetCameraType(tActionReplayCameraMode pCamPos);
extern void C2_HOOK_FASTCALL SetUpPanningCamera(tCar_spec* c);
extern int C2_HOOK_FASTCALL TestForNan(const float* f);
extern void C2_HOOK_FASTCALL ViewNetPlayer(void);
extern tActionReplayCameraMode gAction_replay_camera_mode;
extern br_actor* gCamera;
extern float gCamera_angle;
extern float gCamera_cockpit_hither;
extern br_scalar gCamera_hither;
extern int gCamera_type;
extern tCar_spec* gCar_to_view;
extern tNet_game_details* gCurrent_net_game;
extern char gDegreesToAngle_00589400[];
extern tNet_mode gNet_mode;
extern int gNet_player_to_view_index;
extern int gNumber_of_net_players;
extern int gOpponent_viewing_mode;
extern br_angle gPanning_camera_angle;
extern int gPed_count;
extern tU32 gRace_finished;
extern tRace_over_reason gRace_over_reason;
extern br_vector3 gZero_v__car;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_0065fbf8[];
extern char gData_0065fc24[];
extern char gData_006a23b4[];
extern char gData_006a23cc[];
extern char gData_006a23d0[];
extern char gDouble_00589408[];
extern char gDouble_0058adc8[];
extern char gDouble_0058add0[];
extern char gDouble_0058ade0[];
extern char gDouble_0058ade8[];
extern char gFloat_005893f8[];
extern char gFloat_0058add8[];
extern char gFloat_0058adf0[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_0065fbf8[];
extern char gMatchData_0065fc24[];
extern char gMatchData_006a23b4[];
extern char gMatchData_006a23cc[];
extern char gMatchData_006a23d0[];
extern char gMatchDouble_00589408[];
extern char gMatchDouble_0058adc8[];
extern char gMatchDouble_0058add0[];
extern char gMatchDouble_0058ade0[];
extern char gMatchDouble_0058ade8[];
extern char gMatchFloat_005893f8[];
extern char gMatchFloat_0058add8[];
extern char gMatchFloat_0058adf0[];
#endif
#ifdef C2_USE_ASM
#include "asm/game/replay/0040ea30_PositionExternalCamera.c"
#else
// FUNCTION: CARMA2_C 0x0040ea30
void C2_HOOK_FASTCALL PositionExternalCamera(tCar_spec* pCar_spec, tU32 pTime) {
    br_camera* camera;
    // GLOBAL: CARMA2_HW 0x0058f62c
    static tActionReplayCameraMode old_camera_mode = kActionReplayCameraMode_Invalid;

    camera = gCamera->type_data;
    CheckCameraHither();
    if (!IsCameraTypeAllowed(gAction_replay_camera_mode)) {
        ChangeCameraType();
    }
    AmIGettingBoredWatchingCameraSpin();
    if (!gProgram_state.cockpit_on) {
        tCar_spec* c;

        if (gOpponent_viewing_mode && gAction_replay_mode) {
            c = &gProgram_state.current_car;
        } else {
            c = gCar_to_view;
        }
        if (c->car_master_actor->t.t.translate.t.v[0] <= 500.f) {
            if (old_camera_mode != gAction_replay_camera_mode) {
                camera->field_of_view = BR_ANGLE_DEG(gCamera_angle);
            }
            camera->hither_z = gCamera_hither;
            switch (gAction_replay_camera_mode) {
            case kActionReplayCameraMode_Standard:
            case kActionReplayCameraMode_Rigid:
            case kActionReplayCameraMode_Reversing:
                NormalPositionExternalCamera(c, pTime);
                break;
            case kActionReplayCameraMode_Panning:
                CheckDisablePlingMaterials(c);
                SetPanningFieldOfView();
                if (old_camera_mode != kActionReplayCameraMode_Panning) {
                    SetUpPanningCamera(c);
                }
                PanningExternalCamera(c, pTime);
                EnablePlingMaterials();
                break;
            case kActionReplayCameraMode_ActionTracking:
                CheckDisablePlingMaterials(c);
                SetPanningFieldOfView();
                if (!IncidentCam(c, pTime)) {
                    if (old_camera_mode != gAction_replay_camera_mode) {
                        SetUpPanningCamera(c);
                    }
                    PanningExternalCamera(c, pTime);
                    EnablePlingMaterials();
                }
                break;
            case kActionReplayCameraMode_Manual:
                FrozenCamera(c, pTime);
                break;
            case kActionReplayCameraMode_Peds:
                PositionPedCam(GetTestPed(), pTime);
                break;
            case kActionReplayCameraMode_Drone:
                PositionDroneCam(pTime);
                break;
            case kActionReplayCameraMode_Internal:
                camera->hither_z = gCamera_cockpit_hither;
                PositionCarMountedCamera(c, pTime);
                break;
#ifdef CARPOCALYPSE2_FIX_BUGS
            default:
                abort();
#endif
            }
            old_camera_mode = gAction_replay_camera_mode;
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x00403d40
void C2_HOOK_FASTCALL ARMainLoopStart(void) {
    gAction_replay_mode = 0;
    gLast_replay_frame_time = PDGetTotalTime();
}

// FUNCTION: CARMA2_HW 0x00403d30
void C2_HOOK_FASTCALL ARService(void) {
}

// FUNCTION: CARMA2_HW 0x004e71c0
void C2_HOOK_FASTCALL TurnOnActionReplay(void) {
#pragma inline_depth(0)

    SavePedStuff();
    if (gMap_view == 2) {
        ToggleMap();
    }
    if (gNet_mode == eNet_mode_host) {
        SendGameplayToAllPlayers(eNet_gameplay_host_paused, 0, 0, 0, 0);
    }
    gUnk_006a237c = PDGetTotalTime();
    gUnk_006a2360 = ARGetStartTime();
    LoadInterfaceStuff(1);
    StartMouseCursor();
    gKey_down = 0x34;
    gUnk_006a2378 = 0;
    gUnk_006a23c8 = PDGetTotalTime();
    gUnk_006a2364 = GetTotalTime();
    if (gRace_finished == 0) {
        SaveCameraPosition(0);
    }
    gCamera_type = gAction_replay_camera_mode;
    SetCameraType(gAR_camera_type);
    InitReplaySplashes();
#pragma inline_depth()
}

// FUNCTION: CARMA2_HW 0x004e7270
void C2_HOOK_FASTCALL TurnOffActionReplay(void) {
    UnlockInterfaceStuff();
    AssertThisTimeAsCurrentTime();
    if (gRace_finished == 0) {
        RestoreCameraPosition(0);
    }
    if (gNet_mode == eNet_mode_host) {
        SendGameplayToAllPlayers(eNet_gameplay_host_unpaused, 0, 0, 0, 0);
    }
    gAR_camera_type = gAction_replay_camera_mode;
    SetCameraType(gCamera_type);
    ComparePedStuff();
    EndMouseCursor();
}

// FUNCTION: CARMA2_HW 0x004e72d0
void C2_HOOK_FASTCALL AfterActionReplay(void) {
    ForceRebuildActiveCarList();
}

// FUNCTION: CARMA2_HW 0x004e6900
void C2_HOOK_FASTCALL DoZappyActionReplayHeadups(int pFrame_number) {
    tU32 time = PDGetTotalTime();

    if (abs(pFrame_number) > 0x2710 &&
        time - gTime_of_last_zappy_headups > 0x32) {
        ActualActionReplayHeadups(pFrame_number);
        gTime_of_last_zappy_headups = time;
        PDScreenBufferSwap(0);
        RemoveTransientBitmaps(1);
    }
}

// FUNCTION: CARMA2_HW 0x004e6950
/* Frame-start callback of the replay loop (tARDoActionReplay_frame_callback): pFrame_period is the frame time in ms. */
void C2_HOOK_FASTCALL PreProcess(tU32 pFrame_period) {
    UpdateFramePeriod(&gCamera_period);
    if (ARGetReplayRate() < 0.0f) {
        ((void (C2_HOOK_FASTCALL *)(int))MungePedestrians)((int)pFrame_period);
    }
}

// FUNCTION: CARMA2_HW 0x004e6980
/* Frame-end callback of the replay loop (tARDoActionReplay_frame_callback): pFrame_period is the frame time in ms. */
void C2_HOOK_FASTCALL PostProcess(tU32 pFrame_period) {
    ProcessOilSpills(pFrame_period);
    if (ARGetReplayRate() >= 0.0f) {
        ((void (C2_HOOK_FASTCALL *)(int))MungePedestrians)((int)pFrame_period);
    }
    MungePowerupStuff(pFrame_period);
}

// FUNCTION: CARMA2_HW 0x004e72e0
void C2_HOOK_FASTCALL ToggleReplay(int* pArg1, int* pArg2) {
    if (gPed_676914) {
        RenderAFrame(1);
        RenderAFrame(1);
    }
    if (!ARToggleReplay(TurnOnActionReplay, TurnOffActionReplay, AfterActionReplay,
            DoZappyActionReplayHeadups, PreProcess, PostProcess, pArg1, pArg2)) {
        NewTextHeadupSlot(4, 0, 1000, -4, GetMiscString(eMiscString_action_replay_unavailable));
    }
}

// FUNCTION: CARMA2_HW 0x004c6bf0
void C2_HOOK_FASTCALL InitialiseActionReplay(void) {
    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gReplay_callbacks) != 70);

    ARInitialise(!gAusterity_mode && gNet_mode == eNet_mode_none, CARPOCALYPSE2_ASIZE(gReplay_callbacks), gReplay_callbacks);
    if (!gAusterity_mode && gNet_mode == eNet_mode_none) {
        gCrush_space = BrMemAllocate(0x4000, kMem_pipe_model_geometry);
        gSmudge_space = (tPipe_smudge_data*)gCrush_space;
        return;
    }
    gCrush_space = NULL;
    gSmudge_space = NULL;
}

// FUNCTION: CARMA2_HW 0x004c6c60
void C2_HOOK_FASTCALL DisposeActionReplay(void) {
#ifndef CARPOCALYPSE2_MATCHING
    if (gLocal_buffer != NULL) {
        BrMemFree(gLocal_buffer);
        gLocal_buffer = NULL;
    }
    PDDisposeActionReplayBuffer();
    gPipe_buffer_start = NULL;
    gPipe_buffer_phys_end = NULL;
    gPipe_buffer_working_end = NULL;
    gPipe_buffer_oldest = NULL;
    gPipe_record_ptr = NULL;
    gPipe_buffer_size = 0;
#else
    DisposePiping();
    if (gCrush_space != NULL) {
        BrMemFree(gCrush_space);
        gCrush_space = NULL;
    }
#endif
}

// FUNCTION: CARMA2_HW 0x004e6ff0
void C2_HOOK_FASTCALL CheckReplayTurnOn(void) {
    if (!gAction_replay_mode) {
        if (!KeyIsDown(58) || gEntering_message) {
            gKey_down = -1;
        } else if (gKey_down == -1) {
            ToggleReplay(NULL, NULL);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004e68e0
void C2_HOOK_FASTCALL DoActionReplay(tU32 pFrame_period) {
    gTime_of_last_zappy_headups = 0;
    FUN_00403cc0(pFrame_period, DoZappyActionReplayHeadups, PreProcess, PostProcess);
}

#ifdef C2_USE_ASM
#include "asm/game/replay/004e69b0_PollActionReplayControls.c"
#else
// FUNCTION: CARMA2_C 0x004e69b0
void C2_HOOK_FASTCALL PollActionReplayControls(tU32 *pFrame_period, tU32* pAverage_frame_period) {
    static int mouse_was_down;      /* 0x006a23cc */
    static tU32 rate_change_time;   /* 0x006a23d0 */
    tU32 real_time;
    float old_replay_rate;
    int old_key_down;
    int fresh_press;
    int x_coord;
    int y_coord;

    EdgeTriggerModeOff();
    real_time = PDGetTotalTime();
    old_replay_rate = ARGetReplayRate();
    old_key_down = gKey_down;
    gKey_down = PDAnyKeyDown();
    fresh_press = old_key_down == -1 || old_key_down == 4;
    if (fresh_press && KeyIsDown(0x3a)) {
        DRS3StopAllOutletSoundsExceptCDA();
        ToggleReplay((int*)pFrame_period, (int*)pAverage_frame_period);
        return;
    }
    if (gKey_down != -1) {
        gMouse_in_use = 0;
    } else if ((fresh_press || old_key_down == 0x55 || old_key_down == 0x57 || old_key_down == 0x4c)
            && EitherMouseButtonDown()) {
        const tReplayControlButtonBounds* button;
        int b;

        GetMousePosition(&x_coord, &y_coord);
        /* A click on a replay button acts as its key (held while the button is held); anywhere else picks
         * the manual camera's target, once per press. */
        for (b = 0; b < 9; b++) {
            button = &gReplay_control_buttons[gReal_graf_data_index][b];
            if (x_coord >= button->left && y_coord >= button->top && x_coord < button->right && y_coord < button->bottom) {
                gKey_down = gReplay_control_button_keys[b];
                break;
            }
        }
        if (b == 9 && !mouse_was_down) {
            PickActionReplayManualCameraTarget(x_coord, y_coord, 0.f);
        }
        mouse_was_down = 1;
    } else {
        mouse_was_down = 0;
    }

    if (gKey_down == 0x4b && fresh_press) {
        MovieRecordButtonPressed();
    } else if (gKey_down == 0x4c) {
        gReplay_show_controls = 1;
        if (old_key_down != 0x4c) {
            ChangeCameraType();
            gUnk_006a23c8 = PDGetTotalTime();
        }
    } else {
        gReplay_show_controls = 0;
    }

    if ((gKey_down == 0x56 || gKey_down == 0x6a) && fresh_press) {
        ARSetPause(!ARReplayPauseState());
    } else if ((gKey_down == 0x51 || gKey_down == 0x32) && fresh_press) {
        ARSetReplayDirection((float)-ARGetReplayDirection());
        if (ARReplayPauseState()) {
            ARSetPause(0);
        }
    }

    if (gKey_down == 0x52 && fresh_press) {
        ARSetReplayRate(-1.f);
        ARSetReplayDirection(-1.f);
        gSingle_frame_mode = 1;
    } else if (gKey_down == 0x54 && fresh_press) {
        ARSetReplayRate(1.f);
        ARSetReplayDirection(1.f);
        gSingle_frame_mode = 1;
    } else if (gKey_down == 0x55 || gKey_down == 0x44) {
        /* fast rewind: start at -1.2x, accelerate while held, cap at -8x */
        if (ARGetReplayRate() > -1.2) {
            ARSetReplayRate(-1.2f);
        }
        if (rate_change_time != 0) {
            ARSetReplayRate((float)(ARGetReplayRate() - (real_time - rate_change_time) * 0.002));
        }
        if (ARGetReplayRate() < -8.f) {
            ARSetReplayRate(-8.f);
        }
    } else if (gKey_down == 0x57 || gKey_down == 0x45) {
        /* fast forward: start at 1.2x, accelerate while held, cap at 8x */
        if (ARGetReplayRate() < 1.2) {
            ARSetReplayRate(1.2f);
        }
        if (rate_change_time != 0) {
            ARSetReplayRate((float)(ARGetReplayRate() - (real_time - rate_change_time) * -0.002));
        }
        if (ARGetReplayRate() > 8.f) {
            ARSetReplayRate(8.f);
        }
    } else if (gKey_down == 0x3b) {
        ARSetReplayRate(-1.f);
        ARSetReplayDirection(-1.f);
        ARSetPause(0);
    } else if (gKey_down == 0x3a) {
        ARSetReplayRate(1.f);
        ARSetReplayDirection(1.f);
        ARSetPause(0);
    } else if (ARReplayPauseState()) {
        ARSetReplayRate(0.f);
    } else {
        ARSetReplayRate((float)ARGetReplayDirection());
    }

    if ((gKey_down == 0x58 || gKey_down == 0x42) && fresh_press) {
        gTime_of_last_zappy_headups = 0;
        if (gNoTransients) {
            gRecording_mouse_disabled = 1;
        }
        RenderAFrame(1);
        RenderAFrame(1);
        FUN_00403c70(DoZappyActionReplayHeadups, PreProcess, PostProcess);
        if (gNoTransients) {
            gRecording_mouse_disabled = 0;
        }
        ARSetReplayRate(1.f);
        MungeCarGraphics(gFrame_period);
        GrooveThoseDelics();
        ARSetReplayRate(0.f);
        ARSetReplayDirection(1.f);
        ARSetPause(1);
    } else if ((gKey_down == 0x5a || gKey_down == 0x43) && fresh_press) {
        gTime_of_last_zappy_headups = 0;
        if (gNoTransients) {
            gRecording_mouse_disabled = 1;
        }
        RenderAFrame(1);
        RenderAFrame(1);
        FUN_00403210(DoZappyActionReplayHeadups, PreProcess, PostProcess);
        if (gNoTransients && !GetNextReplayRecordState()) {
            gRecording_mouse_disabled = 0;
        }
        ARSetReplayRate(-1.f);
        MungeCarGraphics(gFrame_period);
        GrooveThoseDelics();
        ARSetReplayRate(0.f);
        ARSetReplayDirection(-1.f);
        ARSetPause(1);
    }

    if (gUnk_006a2378 != 0.f) {
        ARSetReplayRate(gUnk_006a2378);
        gUnk_006a2378 = 0.f;
    }
    if (ARGetReplayRate() * old_replay_rate < 0.f) {
        /* direction flipped: show one still frame before running the other way */
        gUnk_006a2378 = ARGetReplayRate();
        ARSetReplayRate(0.f);
    } else {
        gUnk_006a2378 = 0.f;
    }
    if (old_replay_rate != 0.f) {
        gFrame_period = (tU32)(int)(ARGetReplayRate() / old_replay_rate * (int)gFrame_period);
    }
    if (fabs(ARGetReplayRate()) < 1.2) {
        rate_change_time = 0;
    } else {
        rate_change_time = real_time;
    }
    if (old_replay_rate <= 0.f && ARGetReplayRate() > 0.f) {
        ARGoForwards();
    } else if (old_replay_rate >= 0.f && ARGetReplayRate() < 0.f) {
        ARGoBackwards();
    }
}
#endif

// FUNCTION: CARMA2_HW 0x00402360
int C2_HOOK_FASTCALL ARReplayIsReallyPaused(void) {
    return gReplay_rate == gFLOAT_00589330;
}

#ifdef C2_USE_ASM
#include "asm/game/replay/004c80b0_PipeSingleGrooveStop.c"
#else
// FUNCTION: CARMA2_C 0x004c80b0
void C2_HOOK_FASTCALL PipeSingleGrooveStop(int pGroove_index, br_matrix34* pMatrix, int pPath_interrupt, int pObject_interrupt, float pPath_resumption, float pObject_resumption) {

    gUNK_0069410c = *(tU32*)&pPath_resumption;
    ARDoSingleVariedSession(0xd, pGroove_index, 5,
        4, 0, pObject_interrupt,
        4, 4, pObject_interrupt,
        4, 8, *(tU32*)&pPath_resumption,
        4, 0xc, *(tU32*)&pPath_resumption,
        0x30, 0x10, pMatrix);
}
#endif

// ActualActionReplayHeadups

// FUNCTION: CARMA2_HW 0x004e6270
void C2_HOOK_FASTCALL DoActionReplayHeadups(void) {
    ActualActionReplayHeadups(0);
}

// FUNCTION: CARMA2_HW 0x004023a0
void C2_HOOK_FASTCALL ARSetReplayRate(float rate) {
    gReplay_rate = rate;
}

#ifdef C2_USE_ASM
#include "asm/game/replay/004e7110_SynchronizeActionReplay.c"
#else
// FUNCTION: CARMA2_C 0x004e7110
void C2_HOOK_FASTCALL SynchronizeActionReplay(void) {

    while (ARGetReplayRate() != 0.f && (float)(PDGetTotalTime() - gLast_synch_time) < (float)gFrame_period / fabsf(ARGetReplayRate())) {
        ServiceGameInRace();
    }
    gLast_synch_time = PDGetTotalTime();
    if (gSingle_frame_mode) {
        ARSetReplayRate(0.f);
        gSingle_frame_mode = 0;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004e6260
void C2_HOOK_FASTCALL DoActionReplayPostSwap(void) {
    RemoveTransientBitmaps(1);
}
// ActualActionReplayHeadups

// DoActionReplayPostSwap

// DoZappyActionReplayHeadups

// DoActionReplayHeadups

// PreProcess

// PostProcess

// DoActionReplay

// MoveToEndOfReplay

// MoveToStartOfReplay

// PollActionReplayControls

// CheckReplayTurnOn

// InitializeActionReplayPix

// FreeActionReplayPix

// SynchronizeActionReplay

// TurnOnActionReplay

// TurnOffActionReplay

// AfterActionReplay

// ToggleReplay

// DisplayMovieStatusPanel

// FUNCTION: CARMA2_HW 0x004022e0
void C2_HOOK_FASTCALL ApplyTime(tU32 pTime) {
    gLast_replay_frame_time = pTime;
}

// FUNCTION: CARMA2_HW 0x004022f0
void C2_HOOK_FASTCALL ARSetPause(int pPause) {
    gReplay_pause_state = pPause;
}

#ifdef C2_USE_ASM
#include "asm/game/replay/004e7090_InitializeActionReplayPix.c"
#else
// FUNCTION: CARMA2_C 0x004e7090
void C2_HOOK_FASTCALL InitializeActionReplayPix(void) {
    int i;

    for (i = 0; i < 11; i++) {
        gReplay_pixelmaps[i] = LoadPixelmap(gReplay_pixie_names[i]);
        BRPM_convert(gReplay_pixelmaps[i], gBack_screen->type);
        BrMapAdd(gReplay_pixelmaps[i]);
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/replay/004e70d0_DisposeReplayPixelmaps.c"
#else
// FUNCTION: CARMA2_C 0x004e70d0
void C2_HOOK_FASTCALL DisposeReplayPixelmaps(void) {
    int i;

    for (i = 0; i < 11; i++) {
        if (gReplay_pixelmaps[i] != NULL) {
            BrMapRemove(gReplay_pixelmaps[i]);
            BrPixelmapFree(gReplay_pixelmaps[i]);
            gReplay_pixelmaps[i] = NULL;
        }
    }
}
#endif

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x00403cc0
void C2_HOOK_FASTCALL FUN_00403cc0(int pUnused, tARDoActionReplay_step_callback* pStep_callback, tARDoActionReplay_frame_callback* pFrame_start_callback, tARDoActionReplay_frame_callback* pFrame_end_callback) {
    if (gReplay_rate != gFLOAT_00589330) {
        ARDoActionReplay((int)gReplay_rate, pStep_callback, pFrame_start_callback, pFrame_end_callback);
    }
}
#pragma auto_inline(on)

// FUNCTION: CARMA2_HW 0x00403c70
void C2_HOOK_FASTCALL FUN_00403c70(tARDoActionReplay_step_callback* pStep_callback, tARDoActionReplay_frame_callback* pFrame_start_callback, tARDoActionReplay_frame_callback* pFrame_end_callback) {
    float saved_replay_rate;

    saved_replay_rate = gReplay_rate;
    gDisable_sound = 1;
    gReplay_rate = -100.0f;
    ARDoActionReplay(-2147483647, pStep_callback, pFrame_start_callback, pFrame_end_callback);
    gDisable_sound = 0;
    gReplay_rate = saved_replay_rate;
}