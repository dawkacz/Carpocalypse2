#include "network.h"

#include "controls.h"

#include "car.h"

#include "crush.h"

#include "crush2.h"

#include "pratcam.h"

#include "structur.h"

#include "smashing.h"

#include "smash.h"

#include "piping.h"

#include "displays.h"
#include "errors.h"

#include "explosions.h"

#include "font.h"

#include "globvrme.h"

#include "globvars.h"
#include "globvrpb.h"
#include "loading.h"
#include "netgame.h"
#include "newgame.h"

#include "oil.h"

#include "opponent.h"

#include "pedestrn.h"

#include "phil.h"
#include "platform.h"

#include "physics.h"

#include "powerups.h"

#include "replay.h"
#include "spark.h"
#include "timers.h"
#include "utility.h"
#include "world.h"

#include "win95net.h"

#include "polyfont.h"
#include "c2_fn.h"

#include "c2_string.h"

#include "c2_stdio.h"

#include "brender/brender.h"
#include "network.h"

#include "netgame.h"
#include "spark.h"
#include "controls.h"
#include "platform.h"
#include "globvars.h"
#include "globvrpb.h"

#include "carpocalypse2_macros.h"

#include <stdlib.h>

extern char* gCurrent_palette_pixels;
extern void C2_HOOK_FASTCALL FadePaletteDown(void);
extern void C2_HOOK_FASTCALL ClearEntireScreen(void);
extern void C2_HOOK_FASTCALL EnsureRenderPalette(void);
extern void C2_HOOK_FASTCALL EnsurePaletteUp(void);
extern void C2_HOOK_FASTCALL FadePaletteUp(void);

#define MIN_MESSAGES_CAPACITY 200
#define MID_MESSAGES_CAPACITY 200
#define MAX_MESSAGES_CAPACITY 200

#define MESSAGE_MAGIC_NUMBER 0x763a5059

#define MAX_GUARANTEED_MESSAGES 200
/* The kinds of chunks that this file sends itself; ReceivedMessage has a case for each of them. */
#define NET_MSG_LEAVE 0x08         /* to the host: the player leaves the game */
#define NET_MSG_HOST_LEAVES 0x09   /* to all players: the host ends the game */
#define NET_MSG_STATUS 0x0b        /* to the host: the status of the player */
#define NET_MSG_ALL_STATUSES 0x2e  /* to all players: everyone's status */
// GLOBAL: CARMA2_HW 0x0068d96c
extern int gNet_initialised;
// GLOBAL: CARMA2_HW 0x00690c48
extern tNet_message_memory* gDynamic_messages;
// GLOBAL: CARMA2_HW 0x00688b1c
int gNet_storage_space_initialized;

/* Points for the places in a network game, from the sixth (the first number) to the winner (the last one).
 * FIXME: only the winner's points are known. The five before them have to be read from CARMA2_HW.EXE at this address
 * (docs/deviations.md); until then the other places get none. */
// GLOBAL: CARMA2_HW 0x00659c18
int gScores_for_places[6] = { 0, 0, 0, 0, 0, 20 };

// GLOBAL: CARMA2_HW 0x00659d34
int gINT_00659d34 = -1;

// GLOBAL: CARMA2_HW 0x00659d38
int gRace_only_flags[52] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1,
    1, 1, 1, 1,
};

// GLOBAL: CARMA2_HW 0x0074a694
int gReceived_game_scores;

// GLOBAL: CARMA2_HW 0x0074a698
tReceived_message_cache_entry gReceived_message_cache[16];

// GLOBAL: CARMA2_HW 0x0068d968
int gINT_0068d968;

// GLOBAL: CARMA2_HW 0x00690c50
int gINT_00690c50;

// GLOBAL: CARMA2_HW 0x00690c6c
tU32 gUINT_00690c6c;

// GLOBAL: CARMA2_HW 0x00690c70
tU32 gUINT_00690c70;

// GLOBAL: CARMA2_HW 0x00690c74
tU32 gUINT_00690c74;

// GLOBAL: CARMA2_HW 0x00690c78
undefined4* gPTR_00690c78;

// GLOBAL: CARMA2_HW 0x00690c7c
undefined4* gPTR_00690c7c;

// GLOBAL: CARMA2_HW 0x00690c48
tNet_message_memory* gMessage_to_free;

// GLOBAL: CARMA2_HW 0x0068d990
tGuaranteed_message gGuarantee_list[200];

// GLOBAL: CARMA2_HW 0x0068d95c
int gJoin_poll_index;

// GLOBAL: CARMA2_HW 0x0068d978
int gBastard_has_answered;

// GLOBAL: CARMA2_HW 0x0068d984
tU32 gAsk_time;

// GLOBAL: CARMA2_HW 0x0068d98c
int gMessage_header_size;

// GLOBAL: CARMA2_HW 0x00690c80
tU32 gLast_status_broadcast;

// GLOBAL: CARMA2_HW 0x00690238
int gTime_for_next_one;

// GLOBAL: CARMA2_HW 0x00690c34
tNet_game_details* gCurrent_join_poll_game;

// GLOBAL: CARMA2_HW 0x00690c38
int gNet_service_disable;

// GLOBAL: CARMA2_HW 0x00690c3c
int gIn_net_service;

// GLOBAL: CARMA2_HW 0x00690c48
tNet_message_memory* gDynamic_messages;

// GLOBAL: CARMA2_HW 0x00690c4c
tU32 gLast_flush_message;

// GLOBAL: CARMA2_HW 0x00690c54
int gJoin_list_mode;

// GLOBAL: CARMA2_HW 0x0068d964
int gINT_0068d964;

// GLOBAL: CARMA2_HW 0x00690c40
tU32 gUINT_00690c40;

// GLOBAL: CARMA2_HW 0x00690230
tAddToJoinListProc* gAdd_proc;

// GLOBAL: CARMA2_HW 0x00690c30
int gINT_00690c30;

// GLOBAL: CARMA2_HW 0x0068d974
int gINT_0068d974;

// GLOBAL: CARMA2_HW 0x0068d988
int gINT_0068d988;

// GLOBAL: CARMA2_HW 0x00690234
int gINT_00690234;

// GLOBAL: CARMA2_HW 0x00690240
tNet_game_player_info gReceived_net_player_list[12];

/* 0x00762430 and 0x00763088 are inside gCurrent_race:
   number_of_racers and opponent_list[].net_player_index respectively. */

// GLOBAL: CARMA2_HW 0x0068d93c
int gNet_score_scene_initialised;

// GLOBAL: CARMA2_HW 0x0074a71c
br_actor* gNet_score_root;

// GLOBAL: CARMA2_HW 0x0074a720
br_material* gNet_score_materials[4];

// GLOBAL: CARMA2_HW 0x0074a730
br_actor* gNet_score_camera;

// GLOBAL: CARMA2_HW 0x0074a73c
br_model* gNet_score_model;

// GLOBAL: CARMA2_HW 0x0074a740
br_actor* gNet_score_actors[12];

// GLOBAL: CARMA2_HW 0x0068d968
int gINT_0068d968;

// GLOBAL: CARMA2_HW 0x0074b7dc
tPlayer_ID gLocal_net_ID;

// GLOBAL: CARMA2_HW 0x00690c44
int gOnly_receive_guarantee_replies;

// GLOBAL: CARMA2_HW 0x0068d97c
tMin_message* gMin_messages;

// GLOBAL: CARMA2_HW 0x0068d970
tMid_message* gMid_messages;

// GLOBAL: CARMA2_HW 0x0068d980
tMax_message* gMax_messages;

// GLOBAL: CARMA2_HW 0x0068d96c
int gNet_initialised;

// GLOBAL: CARMA2_HW 0x0068d960
int gDont_allow_joiners;

// GLOBAL: CARMA2_HW 0x0074a690
tU32 gUINT_0074a690;

// GLOBAL: CARMA2_HW 0x0074a718
tU32 gUINT_0074a718;

// GLOBAL: CARMA2_HW 0x00659d30
tU16 gGuarantee_number = 1;

// GLOBAL: CARMA2_HW 0x0068d958
int gNext_guarantee;

tNet_message_chunk* C2_HOOK_FASTCALL NetStartBroadcastContents(tNet_message_type pType, tU32 pSize_decider);
void C2_HOOK_FASTCALL NetBroadcastContents(tNet_message_chunk* pMessage);

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL AddPlayerToShapeStatusLists(int pPlayer_id, int pCount, tNet_game_player_info* pPlayers);
extern void* C2_HOOK_CDECL BrMemAllocate();
extern void C2_HOOK_CDECL BrMemFree();
extern void C2_HOOK_FASTCALL CheckForVampireWinner(void);
extern void C2_HOOK_FASTCALL FUN_004ddde0(tCar_spec* pCar);
extern void C2_NORETURN C2_HOOK_CDECL FatalError();
extern void C2_HOOK_FASTCALL ForceRebuildActiveCarList(void);
extern tCar_texturing_level C2_HOOK_FASTCALL GetCarTexturingLevel(void);
extern tU32 C2_HOOK_FASTCALL GetRaceTime(void);
extern int C2_HOOK_FASTCALL IRandomBetween(int pA, int pB);
extern void C2_HOOK_FASTCALL InitialiseCar(tCar_spec* pCar);
extern void C2_HOOK_FASTCALL LoadCar(const char* pCar_name, tDriver pDriver, tCar_spec* pCar_spec, int pOwner, const char* pDriver_name, tBrender_storage* pStorage_space);
extern tNet_message* C2_HOOK_FASTCALL NetAllocateMessage(int pSize);
extern int C2_HOOK_FASTCALL NetGetContentsSize(tU8 pType, int pOption);
extern int C2_HOOK_FASTCALL NetGuaranteedSendMessageToPlayer(tNet_game_details* pNet_game, tNet_message* pMessage, undefined4 pPlayer, void* pNotifyFail);
extern tU32 C2_HOOK_FASTCALL PDGetTotalTime(void);
extern void C2_HOOK_FASTCALL PDNetEndJoinList(void);
extern void C2_HOOK_FASTCALL PDNetHostFinishGame(void);
extern int C2_HOOK_FASTCALL PDNetInitClient(void);
extern void C2_HOOK_FASTCALL PDNetLeaveGame(void);
extern int C2_HOOK_FASTCALL PHILRemoveObject(tPhysics_object* pObject);
extern void C2_HOOK_FASTCALL RemoveCarsOilSlicks(tCar_spec* pCar);
extern void C2_HOOK_FASTCALL RemoveExplosions(tCar_spec* pCar_spec);
extern void C2_HOOK_FASTCALL RemoveFromCloakingList(tCar_spec* pCar);
extern void C2_HOOK_FASTCALL RemovePlayerFromShapeStatusLists(tPlayer_ID pPlayer_id, int pPlayer_count, tNet_game_player_info* pPlayers);
extern void C2_HOOK_FASTCALL RemoveRepulseLinksForCar(tCar_spec* pCar);
extern void C2_HOOK_FASTCALL SetCarStorageTexturingLevel(tBrender_storage* pStorage, tCar_texturing_level pNew, tCar_texturing_level pOld);
extern void C2_HOOK_FASTCALL SetUpNetCarPositions(void);
extern br_uint_8 bl;
extern tCar_detail_info gCar_details[60];
extern tNet_game_details* gCurrent_net_game;
extern tRace_info gCurrent_race;
extern int gINT_0074b780;
extern int gInitialised_grid;
extern int gIt_or_fox;
extern tBrender_storage gNet_cars_storage_space;
extern tNet_mode gNet_mode;
extern tNet_game_player_info gNet_players[12];
extern int gNumber_of_net_players;
extern tOpponent* gOpponents;
extern tProgram_state gProgram_state;
extern int gStart_race_sent;
extern int gSynch_race_start;
extern int gThis_net_player_index;
#endif
/* Defined later in this file; referenced from inline asm above it. */
void C2_HOOK_FASTCALL FUN_0049a410(void);
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL AddToGuaranteeList(tNet_message* pMessage, void* pAddress, tPlayer_ID pPlayer, void* pNotifyFail);
extern br_actor* C2_HOOK_CDECL BrActorAdd();
extern br_actor* C2_HOOK_CDECL BrActorAllocate();
extern C2_NORETURN void C2_HOOK_CDECL BrFailure();
extern br_pixelmap* C2_HOOK_CDECL BrMapAdd();
extern br_material* C2_HOOK_CDECL BrMaterialAdd();
extern br_material* C2_HOOK_CDECL BrMaterialAllocate();
extern br_model* C2_HOOK_CDECL BrModelAdd();
extern br_model* C2_HOOK_CDECL BrModelAllocate();
extern void C2_HOOK_FASTCALL CheckForDisappearees(void);
extern void C2_HOOK_FASTCALL CheckForNeedyEnvironmentRecipients(void);
extern void C2_HOOK_FASTCALL ClearOutStorageSpace(tBrender_storage* pStorage_space);
extern void C2_HOOK_FASTCALL DisableCar(tCar_spec* pCar);
extern void C2_HOOK_FASTCALL DisposeCarN(int pPlayer_index);
extern void C2_HOOK_FASTCALL EnableCar(tCar_spec* pCar);
extern const char* C2_HOOK_FASTCALL GetMiscString(int pIndex);
extern br_pixelmap* C2_HOOK_FASTCALL LoadPixelmap(const char* pPath_name);
extern tNet_message* C2_HOOK_FASTCALL NetGetNextMessage(tNet_game_details* pDetails, void** pSender_address);
extern void C2_HOOK_FASTCALL NetSendMessageStacks(void);
extern void C2_HOOK_FASTCALL NetService(int pIn_race);
extern int C2_HOOK_FASTCALL NewTextHeadupSlot(int pSlot_index, int pFlash_rate, int pLifetime, int pFont_index, const char* pText);
extern void C2_NORETURN C2_HOOK_FASTCALL PDFatalError(const char* pThe_str);
extern int C2_HOOK_FASTCALL PDGetMicroseconds(void);
extern void C2_HOOK_FASTCALL PDNetDisposePlayer(void);
extern int C2_HOOK_FASTCALL PDNetGetNextJoinGame(tNet_game_details* pGame, int pIndex);
extern tNet_message* C2_HOOK_FASTCALL PDNetGetNextMessage(tNet_game_details* pDetails, void** gRemote_addr);
extern int C2_HOOK_FASTCALL PDNetJoinGame(tNet_game_details* pGame_details, const char* pName);
extern int C2_HOOK_FASTCALL PDNetSendMessageToAddress(tNet_game_details* pDetails, tNet_message* pMessage, void* pAddress);
extern void C2_HOOK_FASTCALL PDNetSetPlayerSystemInfo(tNet_game_player_info* pPlayer, void* pSender_address);
extern void C2_HOOK_FASTCALL ResendGuaranteedMessages(void);
extern void C2_HOOK_FASTCALL SignalToStartRace(void);
extern void __cdecl _ftol();
extern void C2_HOOK_CDECL dr_dprintf();
extern char gCamera_incident_direction[];
extern char gCurrent_dropped_actor_index[];
extern char gFLOAT_0058a420[];
extern tBrender_storage gOur_car_storage_space;
extern br_pixelmap* gScreen;
extern tTimer gTimers[19];
extern int gTimers_max_index;
extern int gTimers_stack[19];
extern int gTimers_stack_size;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int gNet_score_flash_state;
extern tU32 gNet_score_last_flash;
extern br_actor* C2_HOOK_CDECL BrActorRemove();
extern void C2_HOOK_CDECL BrMaterialUpdate();
extern void C2_HOOK_CDECL BrMatrix34Translate();
extern void C2_HOOK_CDECL BrZbSceneRender();
extern void C2_HOOK_CDECL BrZbsSceneRender();
extern void C2_HOOK_FASTCALL BroadcastStatus(void);
extern void C2_HOOK_FASTCALL CancelPendingCunningStunt(void);
extern void C2_HOOK_FASTCALL CheckForPendingStartRace(void);
extern int C2_HOOK_FASTCALL DRTextWidth(const tDR_font* pFont, const char* pText);
extern void C2_HOOK_FASTCALL DeclareWinner(int pWinner_index);
extern void C2_HOOK_FASTCALL DoFancyHeadup(int pIndex);
extern void C2_HOOK_FASTCALL DoNextJoinPoll(void);
extern tNon_car_spec* C2_HOOK_FASTCALL DoPullActorFromWorld(br_actor* actor);
extern void C2_HOOK_FASTCALL ExpandMatrix34(br_matrix34* pMatrix, const tCompressed_matrix3* pCompressed, int pInactive);
extern void C2_HOOK_FASTCALL ExplodeMeCarUpMeOldMatey(tCar_spec* pCar);
extern void C2_HOOK_FASTCALL FUN_0043cd60(void* pPayload);
extern void C2_HOOK_FASTCALL FUN_0043d5f0(const tU8* pMessage);
extern void C2_HOOK_FASTCALL FUN_0043d810(tU8* pMessage);
extern void C2_HOOK_FASTCALL FUN_00497860(tNet_message* pMessage, void* pSender_address);
extern void C2_HOOK_FASTCALL FUN_004984c0(tNet_message_chunk_car_reposition* pContents);
extern void C2_HOOK_FASTCALL FUN_0049b7e0(tU32 pPlayer_id);
extern void C2_HOOK_FASTCALL FUN_0049bad0(void* pPayload, void* pMessage, int pReceive_time);
extern void C2_HOOK_FASTCALL FUN_004a48d0(void* pPayload, void* pMessage);
extern void C2_HOOK_FASTCALL FUN_004f6320(tSmashable_noncar_action* pAction);
extern void C2_HOOK_FASTCALL FillInThisPlayer(tNet_game_details* pGame, tNet_game_player_info* pPlayer, int pCar_index, int pHost);
extern int C2_HOOK_FASTCALL Flash(tU32 pPeriod, tU32* pLast_change, int* pCurrent_state);
extern tU32 C2_HOOK_FASTCALL GetTotalTime(void);
extern void C2_HOOK_FASTCALL InitNetworkShapesStuff(tCar_crush_spec* pCar_crush);
extern void C2_HOOK_FASTCALL InitialiseExternalCamera(void);
extern void C2_HOOK_FASTCALL NetLeaveGame(tNet_game_details* pNet_game);
extern void C2_HOOK_FASTCALL NetPlayersChanged(int pPlayer_count, tNet_game_player_info* pPlayers);
extern void C2_HOOK_FASTCALL NetReceiveAndProcessMessages(void);
extern int C2_HOOK_FASTCALL NewTextHeadupSlot2(int pSlot_index, int pFlash_rate, int pLifetime, int pFont_index, const char* pText, int pQueue_it);
extern int C2_HOOK_FASTCALL PDNetHostGame(tNet_game_details* pDetails, char* pHost_name, void** pHost_address);
extern int C2_HOOK_FASTCALL PickARandomCar(void);
extern void C2_HOOK_FASTCALL PolyFontText(const char *pText, int pX, int pY, int pFont, tJustification pJust, int pRender);
extern void C2_HOOK_FASTCALL PratcamEvent(int pIndex);
extern void C2_HOOK_FASTCALL QueueNetSmash(tQueued_net_smash* pSmash);
extern void C2_HOOK_FASTCALL RaceCompleted(tRace_over_reason pReason);
extern void C2_HOOK_FASTCALL ReceivedCarData(tNet_message_chunk_car_data* pContents);
extern void C2_HOOK_FASTCALL ReceivedCopInfo(void);
extern void C2_HOOK_FASTCALL ReceivedCrush(tU8* pContents);
extern void C2_HOOK_FASTCALL ReceivedCrushDetach(tU8* pContents);
extern void C2_HOOK_FASTCALL ReceivedCrushReattachBit(tNet_message_chunk_crush_reattach_bit* pContents);
extern void C2_HOOK_FASTCALL ReceivedCrushSync(tNet_message_chunk_car_crush_sync* pContents);
extern void C2_HOOK_FASTCALL ReceivedDetachedNonCarData(tU8* pMessage);
extern void C2_HOOK_FASTCALL ReceivedFullDetachBit(tU8* pParam);
extern void C2_HOOK_FASTCALL ReceivedNonCar(tNet_message_chunk_non_car* pContents);
extern void C2_HOOK_FASTCALL ReceivedNonCarPosition(tNet_message_chunk_non_car_position* pContents);
extern void C2_HOOK_FASTCALL ReceivedOilSpill(tNet_message_chunk* pContents);
extern void C2_HOOK_FASTCALL ReceivedPowerup(tNet_message_chunk_powerup* pMessage);
extern void C2_HOOK_FASTCALL ReceivedRecover(tNet_message_chunk_recover* pContents);
extern int C2_HOOK_FASTCALL ReceivedRepulseOpponents(tNet_message_chunk_powerup* pMessage);
extern void C2_HOOK_FASTCALL ReinitialiseCar(tCar_spec* pCar);
extern void C2_HOOK_FASTCALL ReceiveMineUpdate(tNet_message_chunk_mine_explode* pChunk);
extern void C2_HOOK_FASTCALL RemoveNetPlayer(tPlayer_ID pPlayer_id);
extern void C2_HOOK_FASTCALL SendCurrentPowerups(void);
extern void C2_HOOK_FASTCALL SetNetAvailability(tNet_game_options* pOptions);
extern int C2_HOOK_CDECL SortNetScoresAscending();
extern int C2_HOOK_CDECL SortNetScoresDescending();
extern void C2_HOOK_FASTCALL TimerString(tU32 pTime, char* pStr, undefined4 pArg3, int pFudge_colon, int pFloat);
extern void C2_HOOK_FASTCALL ToggleFlapsFromNetwork(tNet_message_chunk* pChunk);
extern br_pixelmap* gBack_screen;
extern tCar_icon gCar_icons[128];
extern br_actor* gCar_icons_model_actor;
extern tNet_game_options* gChosen_net_game_options;
extern br_pixelmap* gDepth_buffer;
extern int gInterface_within_race_mode;
extern int gNumber_of_racers;
extern int gPending_race;
extern tU32 gRace_finished;
extern tU32 gRace_start;
extern int gReceived_car_details;
extern br_pixelmap* gRender_screen;
extern br_pixelmap* gTexture_maps[1024];
extern tU32 gWait_for_it;
#endif
#ifdef CARPOCALYPSE2_MATCHING
const char gAsmString_0058f418[] = "%d";
const char gAsmString_0058fd6c[] = "%s %d";
const char gAsmString_0059101c[] = "%s";
const char gAsmString_00655b3c[] = "%d%%";
const char gAsmString_00659c74[] = "Net HUD Camera";
const char gAsmString_00659c84[] = "NetScore Material";
const char gAsmString_00659c98[] = "Cannot find headup graphic %s";
const char gAsmString_00659cb8[] = "NETBOX%i.PIX";
const char gAsmString_00659cc8[] = "NetScore Model";
const char gAsmString_00659cd8[] = "Out of memory for NetPlay";
const char gAsmString_00659cf4[] = "%s -%d-";
const char gAsmString_00659cfc[] = "%d-%d";
const char gAsmString_00659d04[] = "%d left";
const char gAsmString_0065a148[] = "Trying to send network message to self";
const char gAsmString_0065a170[] = "Broadcast stacks messed up";
const char gAsmString_0065a18c[] = "NetLeaveGame() Point 11";
const char gAsmString_0065a1a4[] = "NetLeaveGame() Point 10";
const char gAsmString_0065a1bc[] = "NetLeaveGame() Point 9";
const char gAsmString_0065a1d4[] = "NetLeaveGame() Point 8";
const char gAsmString_0065a1ec[] = "NetLeaveGame() Point 7";
const char gAsmString_0065a204[] = "NetLeaveGame() Point 6";
const char gAsmString_0065a21c[] = "NetLeaveGame() Point 5";
const char gAsmString_0065a234[] = "NetLeaveGame() Point 4";
const char gAsmString_0065a24c[] = "NetLeaveGame() Point 3";
const char gAsmString_0065a264[] = "NetLeaveGame() Point 2";
const char gAsmString_0065a27c[] = "NetLeaveGame() Point 1";
const char gAsmString_0065a294[] = "NetLeaveGame() START";
const char gAsmString_0065a2ac[] = "HOST";
// GLOBAL: CARMA2_HW 0x0065a2b4
const char gAsmString_0065a2b4[] = "!TEMP!";
const char gAsmString_0065a2bc[] = " type %d";
const char gAsmString_0065a2c8[] = "%s %s %s";
const char gAsmString_0065a2d4[] = "%s %s %s %s";
const char gAsmString_0065a2e0[] = "PLAYER";
const char gAsmString_0065a2e8[] = "Guarantee message not built proper";
const char gAsmString_0065a30c[] = "Guaranteed message not built correctly";
const char gAsmString_0065a334[] = "Guaranteed message not built properly";
const char gAsmString_0065a35c[] = "oops - guaranteed messages";
const char gAsmString_0065a378[] = "Dodgy message in guarantee list";
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_0065a2e8[];
extern char gData_0065a30c[];
extern char gData_0065a334[];
extern char gData_0065a35c[];
extern char gData_006b75dc[];
extern char gData_0074a770[];
extern char gDouble_0058a428[];
extern char gFloat_00659c84[];
extern char gFloat_00659c98[];
extern char gFloat_00659cd8[];
extern char gFloat_0065a18c[];
extern char gFloat_0065a1a4[];
extern char gFloat_0065a1bc[];
extern char gFloat_0065a1d4[];
extern char gFloat_0065a1ec[];
extern char gFloat_0065a204[];
extern char gFloat_0065a21c[];
extern char gFloat_0065a234[];
extern char gFloat_0065a24c[];
extern char gFloat_0065a264[];
extern char gFloat_0065a27c[];
extern char gFloat_0065a294[];
extern char gFloat_0065a378[];
extern char gString_0058fd6c[];
extern char gString_00655b3c[];
extern char gString_00659cb8[];
extern char gString_00659cc8[];
extern char gString_00659cf4[];
extern char gString_00659cfc[];
extern char gString_00659d04[];
extern char gString_0065a2ac[];
extern char gString_0065a2bc[];
extern char gString_0065a2c8[];
extern char gString_0065a2d4[];
extern char gString_0065a2e0[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_0065a2e8[];
extern char gMatchData_0065a30c[];
extern char gMatchData_0065a334[];
extern char gMatchData_0065a35c[];
extern char gMatchData_006b75dc[];
extern char gMatchData_0074a770[];
extern char gMatchDouble_0058a428[];
extern char gMatchFloat_00659c84[];
extern char gMatchFloat_00659c98[];
extern char gMatchFloat_00659cd8[];
extern char gMatchFloat_0065a18c[];
extern char gMatchFloat_0065a1a4[];
extern char gMatchFloat_0065a1bc[];
extern char gMatchFloat_0065a1d4[];
extern char gMatchFloat_0065a1ec[];
extern char gMatchFloat_0065a204[];
extern char gMatchFloat_0065a21c[];
extern char gMatchFloat_0065a234[];
extern char gMatchFloat_0065a24c[];
extern char gMatchFloat_0065a264[];
extern char gMatchFloat_0065a27c[];
extern char gMatchFloat_0065a294[];
extern char gMatchFloat_0065a378[];
extern char gMatchString_0058fd6c[];
extern char gMatchString_00655b3c[];
extern char gMatchString_00659cb8[];
extern char gMatchString_00659cc8[];
extern char gMatchString_00659cf4[];
extern char gMatchString_00659cfc[];
extern char gMatchString_00659d04[];
extern char gMatchString_0065a2ac[];
extern char gMatchString_0065a2bc[];
extern char gMatchString_0065a2c8[];
extern char gMatchString_0065a2d4[];
extern char gMatchString_0065a2e0[];
#endif
#ifdef C2_USE_ASM
#include "asm/game/network/0049d780_NetSendHeadupToEverybody.c"
#else
// FUNCTION: CARMA2_C 0x0049d780

void C2_HOOK_FASTCALL NetSendHeadupToEverybody(const char* pMessage) {
    tNet_message_chunk* chunk;

    if (gNet_mode == eNet_mode_none) {
        return;
    }
    if (gProgram_state.racing) {
        NewTextHeadupSlot(4, 0, 3000, -4, pMessage);
    }
    chunk = NetStartBroadcastContents(0xd, 0);
    if (chunk == NULL) {
        return;
    }
    strcpy((char*)chunk + sizeof(tNet_message_chunk_header), pMessage);
    NetBroadcastContents(chunk);
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/network/0049d430_NetSendHeadupToAllPlayers.c"
#else
// FUNCTION: CARMA2_C 0x0049d430
void C2_HOOK_FASTCALL NetSendHeadupToAllPlayers(char* pMessage) {
    tNet_message_chunk* chunk;

    if (gNet_mode == eNet_mode_none) {
        return;
    }
    chunk = NetStartBroadcastContents(0xd, 0);
    if (chunk == NULL) {
        return;
    }
    strcpy((char*)chunk + sizeof(tNet_message_chunk_header), pMessage);
    NetBroadcastContents(chunk);
}
#endif

// FUNCTION: CARMA2_HW 0x0049daf0
void C2_HOOK_FASTCALL NetSendHeadupToPlayer(const char* pMessage, tPlayer_ID pPlayer_id) {
    if (gNet_mode != eNet_mode_none) {
        if (pPlayer_id == gLocal_net_ID) {
            if (gProgram_state.racing) {
                NewTextHeadupSlot(4, 0, 3000, -4, pMessage);
                return;
            }
        } else {
            int size_headup;
            int size_guaranteed;
            int size_headup_again;
            int full_size;
            tNet_message* message;

            size_headup = NetGetContentsSize(0xd, 0);
            size_guaranteed = NetGetContentsSize(5, 0);
            size_headup_again = NetGetContentsSize(0xd, 0);
            full_size = size_headup_again + 0x18 + size_guaranteed;
            message = NetAllocateMessage(full_size);
            if (message != NULL) {
                message->contents.raw.header.size = (tU8)size_headup;
                message->header.field_0x14 = 0xff;
                message->header.field_0x16 = (tU16)full_size;
                message->contents.raw.header.type = 0xd;
                ((tU8*)message)[0x19 + (tU8)size_headup] = 5;
                ((tU8*)message)[0x18 + message->contents.raw.header.size] = (tU8)size_guaranteed;
            }
            strcpy((char*)message + 0x1a, pMessage);
            NetGuaranteedSendMessageToPlayer(gCurrent_net_game, message, pPlayer_id, 0);
        }
    }
}

void C2_HOOK_FASTCALL GetCheckSum(tNet_message* pMessage) {

}

// FUNCTION: CARMA2_HW 0x0049d3e0
void C2_HOOK_FASTCALL DisableNetService(void) {
    gNet_service_disable = 1;
}

// FUNCTION: CARMA2_HW 0x0049d3f0
void C2_HOOK_FASTCALL ReenableNetService(void) {
    gNet_service_disable = 0;
}

// FUNCTION: CARMA2_HW 0x004a69b0
tNet_game_player_info* C2_HOOK_FASTCALL NetPlayerFromCar(tCar_spec *pCar) {
    int i;

    for (i = 0; i < gNumber_of_net_players; i++) {
        if (gNet_players[i].car == pCar) {
            return &gNet_players[i];
        }
    }
    return NULL;
}

#ifdef C2_USE_ASM
#include "asm/game/network/004a5710_NetFinishRace.c"
#else
// FUNCTION: CARMA2_C 0x004a5710
void C2_HOOK_FASTCALL NetFinishRace(tNet_game_details* pDetails, tRace_over_reason pReason) {
    int i;
    int size_a;
    int size_b;
    int size_c;
    int total_size;
    int fill;
    int result;
    tNet_message* message;
    tNet_game_details* game;

    gSynch_race_start = 0;
    size_a = NetGetContentsSize(0xa, 0);
    size_b = NetGetContentsSize(5, 0);
    size_c = NetGetContentsSize(0xa, 0);
    total_size = size_c + size_b + sizeof(tNet_message_header);
    message = NetAllocateMessage(total_size);
    fill = 0xff;
    if (message != NULL) {
        size_a &= fill;
        message->header.field_0x14 = fill;
        message->header.field_0x16 = (tU16)total_size;
        message->contents.raw.header.size = (tU8)size_a;
        message->contents.raw.header.type = 0xa;
        ((tU8*)message)[0x19 + size_a] = 5;
        ((tU8*)message)[0x18 + message->contents.raw.header.size] = (tU8)size_b;
    }
    *(tU32*)&message->contents.raw.data[2] = pReason;
    game = gCurrent_net_game;
    result = 0;
    if (gNumber_of_net_players == 1) {
        ((tU8*)message)[0x19] = (tU8)fill;
        return;
    }
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (i != gThis_net_player_index) {
            result |= NetGuaranteedSendMessageToPlayer(game, message, gNet_players[i].ID, 0);
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004a0080
void C2_HOOK_FASTCALL NetFullScreenMessage(int pStr_index, int pLeave_it_up_there) {
    tU32 start_time;
    const char* s;
    int size;
    int restore_screen;
    char* pixels_copy;
    char* palette_copy;

    if (!(pLeave_it_up_there || (gProgram_state.racing && !gInterface_within_race_mode))) {
        size = gBack_screen->height * gBack_screen->row_bytes;
        pixels_copy = BrMemAllocate(size, 0xb0);
        palette_copy = BrMemAllocate(0x400, 0xb1);
        memcpy(pixels_copy, gBack_screen->pixels, size);
        memcpy(palette_copy, gCurrent_palette_pixels, 0x400);
        restore_screen = 1;
    } else {
        restore_screen = 0;
    }
    FadePaletteDown();
    LoadFont(4);
    ClearEntireScreen();
    s = GetMiscString(pStr_index);
    OoerrIveGotTextInMeBoxMissus(4, s, gBack_screen,
        gGraf_specs[gGraf_spec_index].total_width / 10,
        gGraf_specs[gGraf_spec_index].total_height / 2 - gFonts[4].height,
        gGraf_specs[gGraf_spec_index].total_width * 9 / 10,
        gGraf_specs[gGraf_spec_index].total_height - 64, 1);
    PDScreenBufferSwap(0);
    EnsureRenderPalette();
    EnsurePaletteUp();
    if (pLeave_it_up_there) {
    } else {
        start_time = PDGetTotalTime();
        while (PDGetTotalTime() - start_time < 3000) {
        }
        FadePaletteDown();
        if (restore_screen) {
            memcpy(gBack_screen->pixels, pixels_copy, size);
            memcpy(gCurrent_palette_pixels, palette_copy, 0x400);
            if (pixels_copy != NULL) {
                BrMemFree(pixels_copy);
            }
            if (palette_copy != NULL) {
                BrMemFree(palette_copy);
            }
            PDScreenBufferSwap(0);
            FadePaletteUp();
        } else {
            ClearEntireScreen();
        }
    }
}

#ifdef C2_USE_ASM
#include "asm/game/network/0049dc00_NetEndJoinList.c"
#else
// FUNCTION: CARMA2_C 0x0049dc00
void C2_HOOK_FASTCALL NetEndJoinList(void) {

    if (gJoin_list_mode) {
        gJoin_list_mode = 0;
        DisposeCurrentJoinPollGame();
        LeaveTempGame();
        PDNetEndJoinList();
    }
}
#endif

// FUNCTION: CARMA2_HW 0x0049dc80
void C2_HOOK_FASTCALL NetDisposeGameDetails(tNet_game_details* pDetails) {
    if (pDetails != NULL) {
        BrMemFree(pDetails);
    }
}

#ifdef C2_USE_ASM
#include "asm/game/network/0049e210_NetHostGame.c"
#else
// FUNCTION: CARMA2_C 0x0049e210
tNet_game_details* C2_HOOK_FASTCALL NetHostGame(tNet_game_type pNet_type, tNet_game_options* pOptions, int pRace_index, const char* pHost_name, int pCar_index) {
    tNet_game_details* game;
    void* host_address;
    tNet_game_player_info me;
    int i;

    game = NetAllocatePIDGameDetails();
    if (pHost_name[0] == '\0') {
        /* the caller's name buffer gets the default, as in the original */
        sprintf((char*)pHost_name, "%s", "HOST");
    }
    gNet_service_disable = 1;
    if (!PDNetHostGame(game, (char*)pHost_name, &host_address)) {
        if (game != NULL) {
            BrMemFree(game);
        }
        return NULL;
    }
    gCurrent_net_game = game;
    gSynch_race_start = 0;
    /* The host name lives after the 14-byte system address, see frontend_network.c. It goes on past pd_net_info, so its
     * place counts from the start of the game: from pd_net_info, a C library that checks sizes ends the program. */
    strcpy((char*)game + 14, pHost_name);
    game->host_ID = PDNetExtractPlayerID(game);
    game->num_players = 1;
    memcpy(&game->options, pOptions, sizeof(tNet_game_options));
    game->status.stage = eNet_game_stage0;
    game->type = pNet_type;
    game->start_race = pRace_index;
    game->no_races_yet = 1;
    gINT_00690c30 = 0;
    gINT_0068d968 = 0;
    gNumber_of_net_players = 0;
    gThis_net_player_index = 0;
    gLocal_net_ID = game->host_ID;
    FillInThisPlayer(game, &me, pCar_index, 1);
    PDNetSetPlayerSystemInfo(&me, host_address);
    NetPlayersChanged(1, &me);
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gNet_players); i++) {
        gNet_players[i].last_heard_from_him = PDGetTotalTime();
        gNet_players[i].player_status = ePlayer_status_loading;
    }
    gNet_mode = eNet_mode_host;
    InitNetworkShapesStuff(gNet_players[0].car->car_crush_spec);
    gDont_allow_joiners = 0;
    return game;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/network/0049e970_NetJoinGame.c"
#else
// FUNCTION: CARMA2_C 0x0049e970
int C2_HOOK_FASTCALL NetJoinGame(tNet_game_details *pGame_details,char *pPlayer_name,int pCar_index) {
    int result;
    int i;
    tU32 start_time;
    tNet_message* message;
    tNet_game_player_info me;

    result = PDNetJoinGame(pGame_details, pPlayer_name);
    if (result != 0) {
        return result;
    }
    gNet_service_disable = 1;
    gINT_00690c30 = 0;
    gNet_mode = eNet_mode_client;
    gCurrent_net_game = pGame_details;
    gLocal_net_ID = PDNetExtractPlayerID(pGame_details);
    gNumber_of_net_players = 0;
    gINT_0068d974 = 0;
    gINT_0068d988 = 0; /* join request denied */
    gINT_00690234 = 0; /* ...because our car was taken */
    gINT_0068d968 = 0;
    message = NetBuildGuaranteedMessage(2, 0);
    memset(&me, 0, sizeof(me));
    FillInThisPlayer(pGame_details, &me, pCar_index, 0);
    NetPlayerInfoToWire((tU8*)message + 0x1c, &me);
    gNet_service_disable = 0;
    NetGuaranteedSendMessageToAddress(pGame_details, message, pGame_details, NULL);
    start_time = PDGetTotalTime();
    do {
        NetService(0);
    } while (gNumber_of_net_players == 0 && PDGetTotalTime() - start_time < 30000
        && !gINT_0068d988 && !gINT_0068d968);
    gNet_service_disable = 1;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gNet_players); i++) {
        gNet_players[i].last_heard_from_him = PDGetTotalTime();
        gNet_players[i].player_status = ePlayer_status_loading;
    }
    if (gNumber_of_net_players != 0) {
        return result;
    }
    gNet_service_disable = 0;
    if (gINT_0068d988 && gINT_00690234) {
        return -4;
    }
    gNet_mode = eNet_mode_none;
    if (gCurrent_net_game != NULL) {
        BrMemFree(gCurrent_net_game);
    }
    gCurrent_net_game = NULL;
    return gINT_0068d988 ? -2 : -1;
}
#endif

// FUNCTION: CARMA2_HW 0x0049dbd0
void C2_HOOK_FASTCALL NetStartProducingJoinList(tAddToJoinListProc *pAdd_proc) {
    gAdd_proc = pAdd_proc;
    gJoin_list_mode = 1;
    gBastard_has_answered = 0;
    gTime_for_next_one = 1;
    gJoin_poll_index = 0;
    gCurrent_join_poll_game = NULL;
    PDNetStartProducingJoinList();
}

// FUNCTION: CARMA2_HW 0x00468750
void C2_HOOK_FASTCALL InitNetStorageSpace(void) {
    int i;

    for (i = 0; i < kMax_netplayers; i++) {
        gCurrent_race.opponent_list[i].car_spec = NULL;
    }
    gNet_storage_space_initialized = 1;
    InitialiseStorageSpace(0, &gNet_cars_storage_space, 2000, 50, 2000, 2000, 50);
}

void C2_HOOK_FASTCALL DisposeNetStorageSpace(void) {

    if (gNet_storage_space_initialized) {
        DisposeStorageSpace(&gNet_cars_storage_space);
    }
    gNet_storage_space_initialized = 0;
}

#ifdef C2_USE_ASM
#include "asm/game/network/0049f680_NetBuildGuaranteedMessage.c"
#else
// FUNCTION: CARMA2_C 0x0049f680
tNet_message* C2_HOOK_FASTCALL NetBuildGuaranteedMessage(tU8 pNet_message_type, int pOption) {
    tNet_message* the_message;
    tU32 contents_size;
    tU32 guarantee_size;
    tU32 the_size;

    C2_HOOK_BUG_ON(offsetof(tNet_message, contents) != 0x18);

    contents_size = NetGetContentsSize(pNet_message_type, pOption);
    guarantee_size = NetGetContentsSize(eNet_message_chunk_type_5, 0);
    the_size = NetGetContentsSize(pNet_message_type, pOption) + offsetof(tNet_message, contents) + guarantee_size;
    the_message = NetAllocateMessage(the_size);
    if (the_message != NULL) {
        the_message->contents.raw.header.size = (tU8)contents_size;
        the_message->header.field_0x14 = 0xff;
        the_message->header.field_0x16 = (tU16)the_size;
        the_message->contents.raw.header.type = pNet_message_type;
        ((tNet_message_guaranteed*)((tU8*)&the_message->contents + the_message->contents.raw.header.size))->header.type = 5;
        ((tNet_message_guaranteed*)((tU8*)&the_message->contents + the_message->contents.raw.header.size))->header.size = (tU8)guarantee_size;
    }
    return the_message;
}
#endif

// FUNCTION: CARMA2_HW 0x004a5c80
void C2_HOOK_FASTCALL NetGuaranteedSendMessageToHost(tNet_game_details* pDetails, tNet_message* pMessage, void* pNotifyFail) {
    NetGuaranteedSendMessageToPlayer(pDetails, pMessage, gNet_players[0].ID, pNotifyFail);
}

#ifdef C2_USE_ASM
#include "asm/game/network/0049ff70_NetGetNextMessage.c"
#else
// FUNCTION: CARMA2_C 0x0049ff70
tNet_message* C2_HOOK_FASTCALL NetGetNextMessage(tNet_game_details* pDetails, void** pSender_address) {
    tNet_message* message;

    Timers_Push(TIMER_LLR);
    message = PDNetGetNextMessage(pDetails, pSender_address);
    Timers_Pop(TIMER_LLR);
    return message;
}
#endif

extern void C2_HOOK_FASTCALL FUN_004a48d0(void* pPayload, void* pMessage);
extern void C2_HOOK_FASTCALL FUN_0049bad0(void* pPayload, void* pMessage, int pReceive_time);
extern void C2_HOOK_FASTCALL ReceivedRecover(tNet_message_chunk_recover* pContents);
extern void C2_HOOK_FASTCALL ReceivedCrush(tU8* pContents);
extern void C2_HOOK_FASTCALL FUN_0043c940(void* pPayload);
extern void C2_HOOK_FASTCALL FUN_0043cd60(void* pPayload);
extern void C2_HOOK_FASTCALL ReceiveMineUpdate(tNet_message_chunk_mine_explode* pChunk);
#ifndef C2_USE_ASM
/* Profiling timer the original pushed around each chunk type (0 = none). */
static const tU8 gReceive_chunk_timers[52] = {
    TIMER_MAN, TIMER_MAN, TIMER_MAN, TIMER_MAN, TIMER_GUA, TIMER_GUA, TIMER_MAN, TIMER_MAN,
    TIMER_MAN, TIMER_MAN, TIMER_MAN, TIMER_MAN, TIMER_MAN, TIMER_MAN, TIMER_MAN, TIMER_MAN,
    TIMER_PRC, TIMER_PRC, TIMER_MAN, TIMER_MAN, TIMER_MAN, TIMER_MAN, TIMER_MAN, TIMER_MAN,
    TIMER_MAN, TIMER_MAN, 0, TIMER_MAN, TIMER_PRC, TIMER_MAN, TIMER_MAN, TIMER_MAN,
    TIMER_CRC, TIMER_SRC, TIMER_SRC, TIMER_MAN, TIMER_CRC, TIMER_CRC, TIMER_CRC, TIMER_CRC,
    TIMER_CRC, TIMER_CRC, TIMER_CRC, TIMER_CRC, TIMER_CRC, TIMER_PRC, TIMER_MAN, TIMER_MAN,
    TIMER_PRC, TIMER_PRC, TIMER_MAN, TIMER_CRC,
};

#define RM_INT(P, O) (*(int*)((tU8*)(P) + (O)))
#define RM_U16(P, O) (*(tU16*)((tU8*)(P) + (O)))

/* Host side of a join request (chunk type 2). */
static void ReceivedJoin(tU8* pChunk, tNet_message* pMessage, void* pSender_address) {
    tNet_game_player_info* new_players;
    tNet_game_player_info* new_player;
    tNet_message* message;
    int count;
    int car_index;
    int i;
    int j;

    if (gNet_mode != eNet_mode_host || gCurrent_net_game == NULL) {
        return;
    }
    if (NetPlayerFromID(pMessage->header.field_0x8) != NULL) {
        return;
    }
    count = gNumber_of_net_players;
    new_players = BrMemAllocate((count + 1) * sizeof(tNet_game_player_info), 0xb8);
    memcpy(new_players, gNet_players, count * sizeof(tNet_game_player_info));
    if ((!gCurrent_net_game->options.open_game && gProgram_state.racing)
            || gCurrent_net_game->num_players >= 12 || gDont_allow_joiners) {
        BrMemFree(new_players);
        message = NetBuildMessage(3, 0);
        RM_INT(message, 0x1c) = 0; /* refused */
        NetSendMessageToAddress(gCurrent_net_game, message, pSender_address);
        return;
    }
    for (i = 0; i < count; i++) {
        if (new_players[i].ID == (tPlayer_ID)RM_INT(pChunk, 4 + offsetof(tNet_game_player_info, ID))) {
            BrMemFree(new_players);
            return;
        }
    }
    car_index = RM_INT(pChunk, 4 + offsetof(tNet_game_player_info, car_index));
    if (car_index >= 0) {
        for (i = 0; i < gNumber_of_net_players; i++) {
            if (gNet_players[i].car_index == car_index) {
                BrMemFree(new_players);
                message = NetBuildMessage(3, 0);
                RM_INT(message, 0x1c) = -1; /* refused: car taken */
                NetSendMessageToAddress(gCurrent_net_game, message, pSender_address);
                return;
            }
        }
    } else {
        car_index = PickARandomCar();
        RM_INT(pChunk, 4 + offsetof(tNet_game_player_info, car_index)) = car_index;
    }
    if (car_index >= 0) {
        gCar_details[car_index].ownership = eCar_owner_someone;
    }
    new_player = &new_players[count];
    NetPlayerInfoFromWire(new_player, pChunk + 4);
    new_player->player_status = ePlayer_status_loading;
    new_player->last_heard_from_him = PDGetTotalTime();
    new_player->grid_position_set = 0;
    new_player->field_0x58 = 0;
    if (new_player->player_name[0] == 0) {
        sprintf(new_player->player_name, "%s %d", "PLAYER", count);
    }
    PDNetSetPlayerSystemInfo(new_player, pSender_address);
    NetPlayersChanged(count + 1, new_players);
    BrMemFree(new_players);
    gCurrent_net_game->num_players = gNumber_of_net_players;
    /* send everyone the new player list, one guaranteed entry per player */
    for (i = 0; i < gNumber_of_net_players; i++) {
        message = NetBuildGuaranteedMessage(3, 1);
        RM_INT(message, 0x1c) = gNumber_of_net_players;
        RM_INT(message, 0x20) = i;
        RM_INT(message, 0x24) = gUINT_00690c40;
        NetPlayerInfoToWire((tU8*)message + 0x28, &gNet_players[i]);
        if (gNumber_of_net_players == 1) {
            /* shortcut: the original disables the lone message and never frees it; kept as is */
            ((tU8*)message)[0x19] = 0xff;
            continue;
        }
        for (j = 0; j < gNumber_of_net_players; j++) {
            if (j != gThis_net_player_index) {
                NetGuaranteedSendMessageToPlayer(gCurrent_net_game, message, gNet_players[j].ID, 0);
            }
        }
    }
    gUINT_00690c40++;
    if (gInitialised_grid) {
        SetUpNetCarPositions();
        if (gINT_0074b780) {
            gSynch_race_start = 1;
            for (i = 1; i < gNumber_of_net_players; i++) {
                gNet_players[i].awaiting_confirmation = 1;
            }
        }
    }
}

/* Chunk type 12. */
static void ReceivedStartRace(tU8* pChunk) {
    int i;
    int count;
    int index;
    tU8* car_entry;
    tCar_spec* car;

    count = (tS8)pChunk[2];
    if (gStart_race_sent) {
        for (i = 0, car_entry = pChunk + 6; i < count && i < gNumber_of_net_players; i++, car_entry += 0x14) {
            gNet_players[car_entry[0] & 0x7f].next_car_index = (tS8)car_entry[1];
        }
        return;
    }
    for (i = 0, car_entry = pChunk + 6; i < count && i < gNumber_of_net_players; i++, car_entry += 0x14) {
        index = car_entry[0] & 0x7f;
        gCurrent_race.number_of_racers = i + 1;
        gCurrent_race.opponent_list[i].index = -1;
        gCurrent_race.opponent_list[i].ranking = -1;
        car = gNet_players[index].car;
        gCurrent_race.opponent_list[i].car_spec = car;
        if (car == NULL) {
            if (!gINT_0068d968) {
                gINT_0068d968 = 1;
                NetFullScreenMessage(0x59, 0);
                gProgram_state.prog_status = eProg_idling;
            }
            return;
        }
        gCurrent_race.opponent_list[i].net_player_index = index;
        gNet_players[index].last_waste_message = 0;
        gNet_players[index].wasteage_attributed = 0;
        gNet_players[index].field_0x80 = 0;
        if (!gProgram_state.racing || car->driver != eDriver_local_human) {
            ExpandMatrix34(&car->car_master_actor->t.t.mat, (tCompressed_matrix3*)(car_entry + 2), car_entry[0] & 0x80);
            InitialiseCar(car);
        }
        gNet_players[index].next_car_index = (tS8)car_entry[1];
    }
    gPending_race = (tS8)pChunk[4];
    gCurrent_race.number_of_racers = i;
    gStart_race_sent = 1;
    gWait_for_it = (pChunk[3] && !gProgram_state.racing) ? 1000 : 0;
}

/* Chunk type 25: somebody got wasted. */
static void ReceivedWasted(tU8* pChunk) {
    tNet_game_player_info* victim;
    tNet_game_player_info* culprit;
    tPlayer_ID culprit_id;
    tU32 now;
    char s[256];

    victim = NetPlayerFromID(RM_INT(pChunk, 4));
    if (victim == NULL) {
        return;
    }
    victim->car->knackered = 1;
    if (gNet_mode != eNet_mode_host) {
        ExplodeMeCarUpMeOldMatey(victim->car);
    }
    if ((tPlayer_ID)RM_INT(pChunk, 4) == gLocal_net_ID) {
        if (gCurrent_net_game->type != eNet_game_type_fight_to_death) {
            now = PDGetTotalTime();
            gUINT_00690c6c = now;
            DoFancyHeadup(now - gUINT_00690c70 <= 1000 ? 0x19 : 0x18);
        } else {
            DoFancyHeadup(0x1c);
            gRace_finished = 1;
        }
    }
    culprit_id = RM_INT(pChunk, 8);
    if (culprit_id == (tPlayer_ID)-1) {
        if (victim->last_waste_message == 0) {
            victim->last_waste_message = GetTotalTime();
        }
        return;
    }
    if (victim->wasteage_attributed) {
        return;
    }
    culprit = culprit_id != (tPlayer_ID)-2 ? NetPlayerFromID(culprit_id) : NULL;
    if (culprit != NULL && gNet_mode == eNet_mode_host && gCurrent_net_game->type == eNet_game_type_1) {
        culprit->score2++;
        if (culprit->score2 >= gCurrent_net_game->options.starting_target) {
            DeclareWinner((int)(culprit - gNet_players));
        }
    }
    victim->last_waste_message = GetTotalTime();
    victim->wasteage_attributed = 1;
    if ((void*)victim == (void*)gPTR_00690c78 && (void*)culprit == (void*)gPTR_00690c7c && culprit != NULL
            && PDGetTotalTime() - gUINT_00690c74 < 1000) {
        /* they wasted each other */
        sprintf(s, "%s %s %s %s", victim->player_name, GetMiscString(0x7e), culprit->player_name, GetMiscString(0x7f));
    } else {
        sprintf(s, "%s %s %s", victim->player_name, GetMiscString(0xab),
            culprit != NULL ? culprit->player_name : GetMiscString(0xd8));
    }
    NewTextHeadupSlot2(4, 0, 3000, -4, s, 0);
    gUINT_00690c74 = PDGetTotalTime();
    gPTR_00690c78 = (undefined4*)culprit;
    gPTR_00690c7c = (undefined4*)victim;
    if ((tPlayer_ID)RM_INT(pChunk, 8) == gLocal_net_ID) {
        PratcamEvent(0x20);
        now = PDGetTotalTime();
        gUINT_00690c70 = now;
        DoFancyHeadup(now - gUINT_00690c6c <= 1000 ? 0x19 : 0x14);
    }
}

/* A player status changed: enable or disable their car to match. */
static void ApplyPlayerStatus(tNet_game_player_info* pPlayer) {

    if ((int)pPlayer->player_status < 6) {
        DisableCar(pPlayer->car);
    } else if (pPlayer->player_status != 8) {
        if (pPlayer->car->disabled) {
            SendCurrentPowerups();
        }
        EnableCar(pPlayer->car);
    }
}

/* Chunk type 46: the host's status broadcast for all players. */
static void ReceivedStatusReport(tU8* pChunk) {
    tU32 now;
    tU32 id_sum;
    int i;

    now = PDGetTotalTime();
    id_sum = 0;
    for (i = 0; i < gNumber_of_net_players; i++) {
        id_sum += gNet_players[i].ID;
    }
    if (id_sum != (tU32)RM_INT(pChunk, 4) || gNumber_of_net_players != pChunk[8]) {
        /* our player list is stale: just note that the host is alive */
        gNet_players[0].last_heard_from_him = now;
        gNet_players[0].player_status = pChunk[9];
        return;
    }
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (i == gThis_net_player_index) {
            continue;
        }
        gNet_players[i].player_status = pChunk[9 + i];
        if (gNet_players[i].player_status == 5) {
            continue;
        }
        gNet_players[i].last_heard_from_him = now;
        ApplyPlayerStatus(&gNet_players[i]);
    }
}

/* Chunk type 48: a non-car was knocked into life on another machine. */
static void ReceivedNonCarActivation(tU8* pChunk) {
    br_actor* actor;
    tNon_car_spec* non_car;

    if ((tU32)RM_INT(pChunk, 4) >= (tU32)gProgram_state.track_spec.count_non_cars) {
        return;
    }
    actor = gProgram_state.track_spec.non_car_list[RM_U16(pChunk, 2)];
    if (actor == NULL) {
        return;
    }
    non_car = actor->type_data;
    if (non_car != NULL && (non_car->driver != eDriver_4 || (tU32)(tU16)non_car->car_ID != (tU32)RM_INT(pChunk, 4))) {
        non_car = NULL;
    }
    if (non_car == NULL) {
        if (actor->identifier[1] >= '0' && actor->identifier[1] <= '9') {
            DoPullActorFromWorld(actor);
        }
        non_car = actor->type_data;
    }
    if (non_car != NULL) {
        non_car->flags = (non_car->flags & ~0xfeu) | 1;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/network/004a0260_ReceivedMessage.c"
#else
// FUNCTION: CARMA2_C 0x004a0260
void C2_HOOK_FASTCALL ReceivedMessage(tNet_message* pMessage, void* pSender_address, tU32 pReceive_time) {
    tU8* chunk;
    tU8* prev_chunk;
    tU8* next_chunk;
    tNet_game_player_info* player;
    tNet_message* message;
    tU16 sequence;
    int found;
    int i;
    int j;
    int type;
    int timer;

    chunk = (tU8*)pMessage + sizeof(tNet_message_header);
    if (pMessage->header.field_0x14 == 0xff) {
        /* a guaranteed message: payload chunk plus its guarantee chunk */
        pMessage->header.field_0x14 = 2;
    }

    /* drop chunks whose guarantee we have already seen (resends) */
    Timers_Push(TIMER_GUA);
    prev_chunk = chunk;
    next_chunk = chunk + chunk[0];
    for (i = 1; i < pMessage->header.field_0x14; i++) {
        if (next_chunk[1] == 5) {
            sequence = RM_U16(next_chunk, 2);
            found = 0;
            for (j = 1; j < (int)CARPOCALYPSE2_ASIZE(gReceived_message_cache); j++) {
                if (gReceived_message_cache[j].sequence == sequence
                        && gReceived_message_cache[j].sender_id == (tPlayer_ID)pMessage->header.field_0x8
                        && gReceived_message_cache[j].type == prev_chunk[1]) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                prev_chunk[1] = 0xfe;
            } else {
                gINT_00690c50++;
                gReceived_message_cache[gINT_00690c50].sequence = sequence;
                gReceived_message_cache[gINT_00690c50].sender_id = pMessage->header.field_0x8;
                gReceived_message_cache[gINT_00690c50].type = prev_chunk[1];
                if (gINT_00690c50 >= 15) {
                    gINT_00690c50 = 0;
                }
            }
        }
        prev_chunk = next_chunk;
        next_chunk += next_chunk[0];
    }
    Timers_Pop(TIMER_GUA);

    for (i = 0; i < pMessage->header.field_0x14; i++, chunk += chunk[0]) {
        type = chunk[1];
        if (!gProgram_state.racing && type < (int)CARPOCALYPSE2_ASIZE(gRace_only_flags) && gRace_only_flags[type]) {
            continue;
        }
        if (gOnly_receive_guarantee_replies && type != 4) {
            continue;
        }
        if (type >= 8) {
            /* in-game chunks only count from players we know */
            player = NetPlayerFromID(pMessage->header.field_0x8);
            if (player == NULL) {
                continue;
            }
            player->last_heard_from_him = PDGetTotalTime();
        }
        if (type >= (int)CARPOCALYPSE2_ASIZE(gReceive_chunk_timers)) {
            continue;
        }
        timer = gReceive_chunk_timers[type];
        if (timer != 0) {
            Timers_Push(timer);
        }
        switch (type) {
        case 0: /* someone is looking for games: describe ours */
            if (!gDont_allow_joiners) {
                message = NetBuildMessage(1, 0);
                memcpy((tU8*)message + 0x2a, gCurrent_net_game->pd_net_info.addr + 14, 0x6a);
                NetSendMessageToAddress(gCurrent_net_game, message, pSender_address);
            }
            break;
        case 1: /* game details answering our join-list poll */
            if (gCurrent_join_poll_game != NULL) {
                gBastard_has_answered = 1;
                memcpy(gCurrent_join_poll_game->pd_net_info.addr + 14, chunk + 0x12, 0x6a);
            }
            break;
        case 2:
            ReceivedJoin(chunk, pMessage, pSender_address);
            break;
        case 3:
            FUN_004a48d0(chunk, pMessage);
            break;
        case 4: /* guarantee reply */
            for (j = 0; j < gNext_guarantee; j++) {
                if (gGuarantee_list[j].field_0x2c == RM_U16(chunk, 2)) {
                    gGuarantee_list[j].recieved = 1;
                }
            }
            break;
        case 5: { /* guarantee: acknowledge it */
            tU8* reply = NULL;

            if (NetPlayerFromID(pMessage->header.field_0x8) != NULL) {
                reply = (tU8*)NetGetToPlayerContents(4, 0, pMessage->header.field_0x8);
            }
            if (reply != NULL) {
                RM_U16(reply, 2) = RM_U16(chunk, 2);
            } else {
                message = NetBuildMessage(4, 0);
                RM_U16(message, 0x1a) = RM_U16(chunk, 2);
                NetSendMessageToAddress(gCurrent_net_game, message, pSender_address);
            }
            break;
        }
        case 6: /* car ownership query */
            message = NetBuildGuaranteedMessage(7, 0);
            RM_INT(message, 0x1c) = gNumber_of_net_players;
            for (j = 0; j < gNumber_of_net_players; j++) {
                tU8* entry = (tU8*)message + 0x20 + j * 0x14;

                RM_INT(entry, 0) = gNet_players[j].car_index;
                memcpy(entry + 4, gNet_players[j].player_name, 16);
                entry[0x13] = 0;
            }
            NetGuaranteedSendMessageToAddress(gCurrent_net_game, message, pSender_address, NULL);
            break;
        case 7: { /* car ownership answer */
            int car;

            SetNetAvailability(gChosen_net_game_options);
            for (car = 0; car < gNumber_of_racers; car++) {
                for (j = 0; j < RM_INT(chunk, 4); j++) {
                    tU8* entry = chunk + 8 + j * 0x14;

                    if (RM_INT(entry, 0) == car) {
                        gCar_details[car].ownership = eCar_owner_someone;
                        strcpy(gCar_details[car].name, (char*)entry + 4);
                    }
                }
            }
            gReceived_car_details = 1;
            break;
        }
        case 8: /* leave */
            RemoveNetPlayer(pMessage->header.field_0x8);
            break;
        case 9: /* host quit */
            if (!gINT_0068d968) {
                gINT_0068d968 = 1;
                NetFullScreenMessage(0x49, 0);
                gProgram_state.prog_status = eProg_idling;
            }
            break;
        case 10: /* race over */
            gRace_finished = 0;
            if (gProgram_state.racing && (gNet_mode == eNet_mode_client || RM_INT(chunk, 4) >= 8)) {
                RaceCompleted(RM_INT(chunk, 4));
            }
            break;
        case 11: /* a player's status */
            player = NetPlayerFromID(pMessage->header.field_0x8);
            if (player != NULL) {
                player->player_status = RM_U16(chunk, 2);
                player->last_heard_from_him = PDGetTotalTime();
                ApplyPlayerStatus(player);
            }
            break;
        case 12:
            ReceivedStartRace(chunk);
            break;
        case 13: /* text headup */
            if (gProgram_state.racing) {
                NewTextHeadupSlot(4, 0, 3000, -4, (char*)chunk + 2);
            }
            break;
        case 14: /* is a race running? */
            message = NetBuildGuaranteedMessage(0xf, 0);
            RM_INT(message, 0x1c) = gProgram_state.racing;
            RM_INT(message, 0x20) = gProgram_state.current_race_index;
            RM_INT(message, 0x24) = gPending_race;
            NetGuaranteedSendMessageToPlayer(gCurrent_net_game, message, pMessage->header.field_0x8, 0);
            if (gProgram_state.racing) {
                SignalToStartRace();
                player = NetPlayerFromID(pMessage->header.field_0x8);
                /* the original wrote through NULL for an unknown sender */
                if (player != NULL) {
                    player->field_0x58 = 1;
                }
            }
            break;
        case 15: /* answer to 14 */
            if (RM_INT(chunk, 8) != gProgram_state.current_race_index) {
                NetLeaveGame(gCurrent_net_game);
                NetFullScreenMessage(0x80, 0);
                gProgram_state.prog_status = eProg_idling;
            } else if (RM_INT(chunk, 4)) {
                if (!gCurrent_net_game->options.open_game) {
                    NetFullScreenMessage(0x59, 0);
                    gProgram_state.prog_status = eProg_idling;
                } else {
                    gPending_race = RM_INT(chunk, 0xc);
                }
            }
            break;
        case 16:
            ReceivedCarData((tNet_message_chunk_car_data*)chunk);
            break;
        case 17:
            ReceivedNonCar((tNet_message_chunk_non_car*)chunk);
            break;
        case 18: /* race-clock sync */
            if (pReceive_time + 10 < pMessage->header.field_0x10 - (tU32)RM_INT(chunk, 4)) {
                gRace_start += pReceive_time + RM_INT(chunk, 4) - pMessage->header.field_0x10;
            }
            break;
        case 19: /* confirmation */
            player = NetPlayerFromID(RM_INT(chunk, 4));
            if (player != NULL) {
                player->awaiting_confirmation = 0;
            }
            break;
        case 20:
        case 21:
            break;
        case 22:
            ReceivedPowerup((tNet_message_chunk_powerup*)chunk);
            break;
        case 23:
            ReceivedRecover((tNet_message_chunk_recover*)chunk);
            break;
        case 24: /* race scores */
            FUN_0049b7e0(RM_INT(chunk, 4));
            for (j = 0; j < gNumber_of_net_players; j++) {
                gNet_players[j].score2 = RM_INT(chunk, 8 + 4 * j);
            }
            break;
        case 25:
            ReceivedWasted(chunk);
            break;
        case 27:
            FUN_0049bad0(chunk, pMessage, pReceive_time);
            break;
        case 28:
            ReceivedNonCarPosition((tNet_message_chunk_non_car_position*)chunk);
            break;
        case 29:
            ReceivedCopInfo();
            break;
        case 30: /* game scores */
            gReceived_game_scores = 1;
            for (j = 0; j < gNumber_of_net_players; j++) {
                gNet_players[j].field_0x7c = RM_INT(chunk, 4 + 0xc * j);
                gNet_players[j].field_0x88 = RM_INT(chunk, 8 + 0xc * j);
                gNet_players[j].score = RM_INT(chunk, 0xc + 0xc * j);
            }
            break;
        case 31:
            ReceivedOilSpill((tNet_message_chunk*)chunk);
            break;
        case 32:
            ReceivedCrush(chunk);
            break;
        case 33:
            QueueNetSmash((tQueued_net_smash*)chunk);
            break;
        case 34:
            FUN_004f6320((tSmashable_noncar_action*)chunk);
            break;
        case 35:
            ReceivedRepulseOpponents((tNet_message_chunk_powerup*)chunk);
            break;
        case 36:
            FUN_0043c940(chunk);
            break;
        case 37:
            ReceivedFullDetachBit(chunk);
            break;
        case 38:
            FUN_0043cd60(chunk);
            break;
        case 39:
            ReceivedDetachedNonCarData(chunk);
            break;
        case 40:
            FUN_0043d5f0(chunk);
            break;
        case 41:
            FUN_0043d810(chunk);
            break;
        case 42:
            ReceivedCrushSync((tNet_message_chunk_car_crush_sync*)chunk);
            break;
        case 43:
            ReceivedCrushReattachBit((tNet_message_chunk_crush_reattach_bit*)chunk);
            break;
        case 44:
            ToggleFlapsFromNetwork((tNet_message_chunk*)chunk);
            break;
        case 45:
            FUN_004984c0((tNet_message_chunk_car_reposition*)chunk);
            break;
        case 46:
            ReceivedStatusReport(chunk);
            break;
        case 47:
            FUN_00497860((tNet_message*)chunk, pMessage);
            break;
        case 48:
            ReceivedNonCarActivation(chunk);
            break;
        case 49:
            ReceiveMineUpdate((tNet_message_chunk_mine_explode*)chunk);
            break;
        case 50: { /* a car got repositioned after a recovery */
            int index;

            if (!gProgram_state.racing) {
                break;
            }
            index = chunk[0xc];
            ExpandMatrix34(&gNet_players[index].car->car_master_actor->t.t.mat, (tCompressed_matrix3*)(chunk + 0xe), RM_INT(chunk, 8));
            ReinitialiseCar(gNet_players[index].car);
            if (index == gThis_net_player_index) {
                if (!gInterface_within_race_mode) {
                    FadePaletteDown();
                }
                CancelPendingCunningStunt();
                gProgram_state.credits = gCurrent_net_game->options.starting_credits;
                InitialiseExternalCamera();
            }
            gNet_players[index].last_waste_message = 0;
            gNet_players[index].wasteage_attributed = 0;
            break;
        }
        case 51:
            ReceivedCrushDetach(chunk);
            break;
        default:
            break;
        }
        if (timer != 0) {
            Timers_Pop(timer);
        }
    }
}
#endif

#undef true
#undef false

void C2_HOOK_FASTCALL CheckCheckSum(tNet_message* pMessage) {
}

void C2_HOOK_FASTCALL StatReceivePacket(void) {
}

void C2_HOOK_FASTCALL NetReallyDisposeMessage(tNet_game_details* pDetails, tNet_message* pMessage) {
    pMessage->contents.raw.header.type = eNetMsg_none;
}

#ifdef C2_USE_ASM
#include "asm/game/network/004a5b50_NetGuaranteedSendMessageToAllPlayers.c"
#else
// FUNCTION: CARMA2_C 0x004a5b50
int C2_HOOK_FASTCALL NetGuaranteedSendMessageToAllPlayers(tNet_game_details* pDetails, tNet_message* pMessage, void* pNotifyFail) {
    int i;
    int err;

    err = 0;
    if (gNumber_of_net_players == 1) {
        pMessage->contents.raw.header.type = eNetMsg_none;
        return err;
    }
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (gThis_net_player_index != i) {
            err |= NetGuaranteedSendMessageToPlayer(pDetails, pMessage, gNet_players[i].ID, pNotifyFail);
        }
    }
    return err;
}
#endif

// FUNCTION: CARMA2_HW 0x0049eea0
int C2_HOOK_FASTCALL NetReallySendMessageToPlayer(tNet_game_details* pNet_game, tNet_message* pMessage, tPlayer_ID pPlayer_id) {
    int i;

    if (gNet_mode == eNet_mode_none) {
        return -3;
    }
    pMessage->header.field_0x8 = gLocal_net_ID;
    pMessage->header.field_0x10 = PDGetTotalTime();
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (gNet_players[i].ID == pPlayer_id) {
            return PDNetSendMessageToAddress(pNet_game, pMessage, &gNet_players[i].pd_net_info);
        }
    }
    return -3;
}

// FUNCTION: CARMA2_HW 0x004a5140
tNet_message_chunk* C2_HOOK_FASTCALL C2_FN(NetGetToPlayerContentsSize)(tNet_game_player_info* pPlayer, int pContents_size) {
    tNet_message* message;
    tNet_message_chunk* contents;

    if (pPlayer == &gNet_players[gThis_net_player_index]) {
        PDFatalError("Trying to send network message to self");
    }
    message = pPlayer->field_0xcc;
    if (message != NULL && (tS32)(message->header.field_0x16 + pContents_size) > NET_MAX_MESSAGE_CAPACITY) {
        NetReallySendMessageToPlayer(gCurrent_net_game, message, pPlayer->ID);
        pPlayer->field_0xcc = message = NULL;
    }
    if (message == NULL) {
        message = pPlayer->field_0xcc = NetAllocateMessage(NET_MAX_MESSAGE_CAPACITY);
        message->header.field_0x16 = (tU16)sizeof(tNet_message_header);
        message->header.field_0x14 = 0;
    }
    contents = (tNet_message_chunk*)((tU8*)message + message->header.field_0x16);
    message->header.field_0x16 += (tU16)pContents_size;
    message->header.field_0x14++;
    return contents;
}

// FUNCTION: CARMA2_HW 0x004a5b30
tPlayer_status C2_HOOK_FASTCALL NetGetPlayerStatus(void) {
    return gNet_players[gThis_net_player_index].player_status;
}

// FUNCTION: CARMA2_HW 0x0049f9c0
tNet_message_chunk* C2_HOOK_FASTCALL NetStartBroadcastContents(tNet_message_type pType, tU32 pSize_decider) {
    int i;

    if (gINT_00659d34 >= 0) {
        PDFatalError("Broadcast stacks messed up");
    }
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (i != gThis_net_player_index) {
            gINT_00659d34 = i;
            return NetGetToPlayerContents(pType, pSize_decider, gNet_players[i].ID);
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x0049fb70
void C2_HOOK_FASTCALL NetBroadcastContents(tNet_message_chunk* pMessage) {
    tNet_message_chunk* contents;
    int i;

    for (i = 0; i < gNumber_of_net_players; i++) {
        if (i != gThis_net_player_index && i != gINT_00659d34) {
            contents = NetGetToPlayerContentsSize(&gNet_players[i], pMessage->raw.header.size);
            memcpy(contents, pMessage, pMessage->raw.header.size);
        }
    }
    gINT_00659d34 = -1;
}

#ifdef C2_USE_ASM
#include "asm/game/network/004a5bc0_NetGuaranteedSendMessageToEverybody.c"
#else
// FUNCTION: CARMA2_C 0x004a5bc0
int C2_HOOK_FASTCALL NetGuaranteedSendMessageToEverybody(tNet_game_details* pNet_game, tNet_message* pMessage, undefined4 pArg3) {
    int i;
    int result;

    pMessage->header.field_0x8 = gLocal_net_ID;
    pMessage->header.field_0x10 = PDGetTotalTime();
    if (pMessage->header.field_0x14 != 0xff) {
        PDFatalError("Guarantee message not built proper");
    }
    pMessage->header.field_0x14 = 1;
    ReceivedMessage(pMessage, &gNet_players[gThis_net_player_index], GetRaceTime());
    pMessage->header.field_0x14 = 0xff;
    if (gNumber_of_net_players == 1) {
        ((tU8*)pMessage)[0x19] = 0xff;
        return 0;
    }
    result = 0;
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (i != gThis_net_player_index) {
            result |= NetGuaranteedSendMessageToPlayer(pNet_game, pMessage, gNet_players[i].ID, (void*)(uintptr_t)pArg3);
        }
    }
    return result;
}
#endif

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/network/004a5e20_NetGuaranteedSendMessageToPlayer.c"
#else
// FUNCTION: CARMA2_C 0x004a5e20
int C2_HOOK_FASTCALL C2_FN(NetGuaranteedSendMessageToPlayer)(tNet_game_details* pNet_game, tNet_message* pMessage, undefined4 pPlayer, void* pNotifyFail) {
    int i;
    int idx;
    tNet_game_player_info* target;
    tNet_message* stack;
    tU8* src;
    tU8* dst;
    int total;
    int old_size;
    tU8* p;
    int k;

    if (pMessage->header.field_0x14 != 0xff) {
        PDFatalError("Guaranteed message not built properly");
    }
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (gNet_players[i].ID == (tPlayer_ID)pPlayer) {
            goto found;
        }
    }
    return -1;

found:
    idx = i;
    if ((tPlayer_ID)pPlayer == gLocal_net_ID) {
        pMessage->header.field_0x8 = gLocal_net_ID;
        pMessage->header.field_0x10 = PDGetTotalTime();
        pMessage->header.field_0x14 = 1;
        ReceivedMessage(pMessage, &gNet_players[idx], GetRaceTime());
        if (pMessage->header.field_0x14 != 0xff) {
            ((tU8*)pMessage)[0x19] = 0xff;
        }
        return 0;
    }
    AddToGuaranteeList(pMessage, NULL, (tPlayer_ID)pPlayer, pNotifyFail);
    src = (tU8*)pMessage + sizeof(tNet_message_header);
    total = 0;
    p = src;
    for (k = 0; k < 2; k++) {
        total += *p;
        p += *p;
    }
    target = &gNet_players[idx];
    if (target == &gNet_players[gThis_net_player_index]) {
        PDFatalError("Trying to send network message to self");
    }
    stack = target->field_0xcc;
    if (stack != NULL && stack->header.field_0x16 + total > 0x200) {
        tPlayer_ID tid = target->ID;
        tNet_game_details* game = gCurrent_net_game;

        if (gNet_mode != eNet_mode_none) {
            stack->header.field_0x8 = gLocal_net_ID;
            stack->header.field_0x10 = PDGetTotalTime();
            for (i = 0; i < gNumber_of_net_players; i++) {
                if (gNet_players[i].ID == tid) {
                    goto send_stack;
                }
            }
            goto clear_stack;

send_stack:
            PDNetSendMessageToAddress(game, stack, &gNet_players[i]);
        }
clear_stack:
        target->field_0xcc = stack = NULL;
    }
    if (stack == NULL) {
        stack = NetAllocateMessage(0x200);
        target->field_0xcc = stack;
        stack->header.field_0x16 = sizeof(tNet_message_header);
        stack->header.field_0x14 = 0;
    }
    old_size = stack->header.field_0x16;
    dst = (tU8*)stack + old_size;
    stack->header.field_0x14++;
    stack->header.field_0x16 = (tU16)(old_size + total);
    target->field_0xcc->header.field_0x14++;
    memcpy(dst, src, total);
    return 0;
}
#endif
#pragma auto_inline(on)
// FUNCTION: CARMA2_HW 0x0049d210
int C2_HOOK_FASTCALL NetInitialise(void) {
    int i;

    InitAbuseomatic();
    gNet_service_disable = 0;
    gIn_net_service = 0;
    gMessage_header_size = PDNetGetHeaderSize();
    gOnly_receive_guarantee_replies = 0;
    gMin_messages = BrMemAllocate(MIN_MESSAGES_CAPACITY * (gMessage_header_size + sizeof(tMin_message)), kMem_net_min_messages);
    gMid_messages = BrMemAllocate(MID_MESSAGES_CAPACITY * (gMessage_header_size + sizeof(tMid_message)), kMem_net_mid_messages);
    gMax_messages = BrMemAllocate(MAX_MESSAGES_CAPACITY * (gMessage_header_size + sizeof(tMax_message)), kMem_net_max_messages);

    for (i = 0; i < MIN_MESSAGES_CAPACITY; i++) {
        ((tNet_message*)((br_uint_8*)&gMin_messages[i] + gMessage_header_size))->contents.raw.header.type = eNetMsg_none;
    }
    for (i = 0; i < MID_MESSAGES_CAPACITY; i++) {
        ((tNet_message*)((br_uint_8*)&gMid_messages[i] + gMessage_header_size))->contents.raw.header.type = eNetMsg_none;
    }
    for (i = 0; i < MAX_MESSAGES_CAPACITY; i++) {
        ((tNet_message*)((br_uint_8*)&gMax_messages[i] + gMessage_header_size))->contents.raw.header.type = eNetMsg_none;
    }
    gNet_initialised = PDNetInitialise() == 0;
    if (gNet_initialised) {
        InitNetHeadups();
    }
    GenerateItFoxShadeTable();
    gDont_allow_joiners = 0;
    gUINT_0074a690 = PDGetTotalTime();
    gUINT_0074a718 = PDGetTotalTime();
    gNext_guarantee = 0;
    gDynamic_messages = NULL;
    gGuarantee_number = ((tU16)PDGetTotalTime() & 0x3ff) + 1;
    return !gNet_initialised;
}

int C2_HOOK_FASTCALL NetShutdown(void) {
    int err;

    err = PDNetShutdown();
    DisposeAbuseomatic();
    BrMemFree(gMin_messages);
    BrMemFree(gMid_messages);
    BrMemFree(gMax_messages);
    DisposeExcessMemory();
    DisposeNetHeadups();
    return err;
}

// FUNCTION: CARMA2_HW 0x0049d370
void C2_HOOK_FASTCALL ShutdownNetIfRequired(void) {
    if (gNet_initialised) {
        NetShutdown();
        gNet_initialised = 0;
    }
}

// DisableNetService

// ReenableNetService

// FUNCTION: CARMA2_HW 0x0049d400
int C2_HOOK_FASTCALL PermitNetServiceReentrancy(void) {
    if (gIn_net_service) {
        gIn_net_service = 0;
        return 1;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0049d420
void C2_HOOK_FASTCALL HaltNetServiceReentrancy(void) {
    gIn_net_service = 1;
}

// NetSendHeadupToAllPlayers

// NetSendHeadupToEverybody

// NetSendHeadupToPlayer

// InitialisePlayerStati

void C2_HOOK_FASTCALL LeaveTempGame(void) {

    if (gCurrent_join_poll_game != NULL) {
        NetLeaveGameLowLevel();
    }
    gTime_for_next_one = 1;
    gCurrent_join_poll_game = NULL;
}

void C2_HOOK_FASTCALL DisposeCurrentJoinPollGame(void) {

    if (gCurrent_join_poll_game != NULL) {
        BrMemFree(gCurrent_join_poll_game);
        gCurrent_join_poll_game = NULL;
    }
}

#ifdef C2_USE_ASM
#include "asm/game/network/0049ec70_DoNextJoinPoll.c"
#else
// FUNCTION: CARMA2_C 0x0049ec70
void C2_HOOK_FASTCALL DoNextJoinPoll(void) {

    if (gTime_for_next_one) {
        gCurrent_join_poll_game = NetAllocatePIDGameDetails();
        if (gCurrent_join_poll_game == NULL) {
            return;
        }
        if (PDNetGetNextJoinGame(gCurrent_join_poll_game, gJoin_poll_index)) {
            if (!NetJoinGameLowLevel(gCurrent_join_poll_game, "!TEMP!")) {
                tNet_message* message;
                gTime_for_next_one = 0;
                message = NetBuildMessage(0, 0);
                NetSendMessageToAddress(gCurrent_join_poll_game, message, &gCurrent_join_poll_game->pd_net_info);
                gBastard_has_answered = 0;
                gAsk_time = PDGetTotalTime();
            } else {
                DisposeCurrentJoinPollGame();
            }
            gJoin_poll_index += 1;
            return;
        } else {
            gJoin_poll_index = 0;
            DisposeCurrentJoinPollGame();
            return;
        }
    } else {
        if (gBastard_has_answered) {
            gAdd_proc(gCurrent_join_poll_game);
            LeaveTempGame();
        } else {
            if (PDGetTotalTime() - gAsk_time > 10000) {
                LeaveTempGame();
                DisposeCurrentJoinPollGame();
            }
        }
    }
}
#endif

// NetStartProducingJoinList

// NetEndJoinList

// FUNCTION: CARMA2_HW 0x0049dc70
void C2_HOOK_FASTCALL NetDisposePIDGameInfo(tNet_game_details* pDetails) {
    if (pDetails != NULL) {
        BrMemFree(pDetails);
    }
}

// NetDisposeGameDetails

tNet_game_details* C2_HOOK_FASTCALL NetAllocatePIDGameDetails(void) {

    C2_HOOK_BUG_ON(sizeof(tNet_game_details) != 0x78);

    return BrMemAllocate(sizeof(tNet_game_details), kMem_net_pid_details);
}

void C2_HOOK_FASTCALL NetLeaveGameLowLevel(void) {

    if (gNet_mode == eNet_mode_host) {
        PDNetHostFinishGame();
    } else {
        PDNetLeaveGame();
    }
}

#ifdef C2_USE_ASM
#include "asm/game/network/0049dc90_NetLeaveGame.c"
#else
// FUNCTION: CARMA2_C 0x0049dc90
/* Tells the others that this player leaves, waits until they have confirmed it, 5 seconds at most, and leaves.
 * pNet_game: the game, which stays with the caller. */
void C2_HOOK_FASTCALL NetLeaveGame(tNet_game_details* pNet_game) {
    char s[256];
    tNet_message* message;
    int in_net_service;
    tU32 start;
    int i;

    if (gNet_mode == eNet_mode_none) {
        return;
    }
    gOnly_receive_guarantee_replies = 1;
    if (gNet_mode == eNet_mode_host) {
        gDont_allow_joiners = 1;
        NetSendMessageStacks();
        message = NetBuildGuaranteedMessage(NET_MSG_HOST_LEAVES, 0);
        in_net_service = gIn_net_service;
        gIn_net_service = 0;
        NetGuaranteedSendMessageToAllPlayers(pNet_game, message, NULL);
        gIn_net_service = in_net_service;
    } else if (!gINT_0068d968) {
        message = NetBuildGuaranteedMessage(NET_MSG_LEAVE, 0);
        NetGuaranteedSendMessageToPlayer(pNet_game, message, gNet_players[0].ID, NULL);
        strcpy(s, gProgram_state.player_name);
        strcat(s, " ");
        strcat(s, GetMiscString(0x4a));
        NetSendHeadupToAllPlayers(s);
    }
    for (i = 0; i < gNumber_of_net_players; i++) {
        DisposeCarN(i);
    }
    ClearOutStorageSpace(&gOur_car_storage_space);
    ClearOutStorageSpace(&gNet_cars_storage_space);
    in_net_service = gIn_net_service;
    gIn_net_service = 0;
    NetSendMessageStacks();
    start = PDGetTotalTime();
    while (gNext_guarantee != 0 && PDGetTotalTime() - start < 5000) {
        NetService(0);
    }
    NetLeaveGameLowLevel();
    gIn_net_service = in_net_service;
    gCurrent_net_game = NULL;
    gNet_mode = eNet_mode_none;
    gNumber_of_net_players = 0;
    gProgram_state.prog_status = eProg_idling;
    gOnly_receive_guarantee_replies = 0;
}
#endif

// NetSetPlayerSystemInfo

#ifdef C2_USE_ASM
#include "asm/game/network/0049e3a0_FillInThisPlayer.c"
#else
// FUNCTION: CARMA2_C 0x0049e3a0
void C2_HOOK_FASTCALL FillInThisPlayer(tNet_game_details* pGame, tNet_game_player_info* pPlayer, int pCar_index, int pHost) {
    int car_choice;

    pPlayer->host = pHost;
    pPlayer->ID = PDNetExtractPlayerID(pGame);
    strcpy(pPlayer->player_name, gProgram_state.player_name);
    pPlayer->this_players_time_stamp = PDGetTotalTime();
    pPlayer->car_index = pCar_index;
    pPlayer->reposition_time = 0;
    pPlayer->last_waste_message = 0;
    pPlayer->wasteage_attributed = 0;
    pPlayer->field_0x58 = 0;
    pPlayer->name_not_clipped = 1;
    pPlayer->field_0x7c = 0;
    pPlayer->field_0x88 = 0;
    pPlayer->score = 0;
    pPlayer->field_0x80 = 0;
    pPlayer->field_0x84 = 0;
    pPlayer->field_0xcc = 0;
    pPlayer->field_0xd0 = 0;
    car_choice = pGame->options.car_choice;
    if (car_choice == eNet_car_all || car_choice == eNet_car_novelty) {
        pPlayer->next_car_index = -1;
    }
    InitialisePlayerScore(pPlayer);
}
#endif

// FUNCTION: CARMA2_HW 0x0049e100
void C2_HOOK_FASTCALL DisposeCarN(int pPlayer_index) {
    int i;
    int j;

    if (gNet_players[pPlayer_index].car != NULL) {
        for (i = 0; i < gCurrent_race.number_of_racers; i++) {
            if (gCurrent_race.opponent_list[i].car_spec == gNet_players[pPlayer_index].car) {
                gCurrent_race.number_of_racers--;
                for (j = i; j < gCurrent_race.number_of_racers; j++) {
                    gCurrent_race.opponent_list[j] = gCurrent_race.opponent_list[j + 1];
                }
            }
        }
        PHILRemoveObject(gNet_players[pPlayer_index].car->collision_info);
        if (gProgram_state.racing != 0) {
            RemoveCarFromEffects(gNet_players[pPlayer_index].car);
        }
        DisposeCar(gNet_players[pPlayer_index].car, gNet_players[pPlayer_index].car_index);
        if (pPlayer_index != gThis_net_player_index) {
            BrMemFree(gNet_players[pPlayer_index].car);
            gNet_players[pPlayer_index].car = NULL;
        }
        if (gAction_replay_mode != 0) {
            ToggleReplay(NULL, NULL);
        }
        ARResetPiping();
    }
}

/**
 * Clears every reference a car holds to a car that has left the game, so nothing dangles once the leaver's
 * tCar_spec is freed. These are the five "who did what to me" links that NetPlayersChanged cleared through raw
 * x86 offsets (+0x1560, +0x1564, +0xc8, +0x13ec, +0x13f0); they are pointers, so on x64 they sit at other offsets.
 *
 * @param pCar     a surviving car whose links are scrubbed (may be NULL: nothing to do).
 * @param pRemoved the car that is leaving; links equal to it are set to NULL, all other links are left alone.
 */
void C2_HOOK_FASTCALL NetClearCarReferencesTo(tCar_spec* pCar, tCar_spec* pRemoved) {
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, last_person_to_hit_us, 0x1560);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, last_person_we_hit, 0x1564);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, field_0xc8, 0xc8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, last_hit_by, 0x13ec);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, field_0x13f0, 0x13f0);

    if (pCar == NULL) {
        return;
    }
    if (pCar->last_person_to_hit_us == pRemoved) {
        pCar->last_person_to_hit_us = NULL;
    }
    if (pCar->last_person_we_hit == pRemoved) {
        pCar->last_person_we_hit = NULL;
    }
    /* field_0xc8 and field_0x13f0 are declared as untyped pointers in the (shared) type header but hold car
     * pointers, see crush.c / car.c where they are cast to tCar_spec*. */
    if (pCar->field_0xc8 == (undefined*)pRemoved) {
        pCar->field_0xc8 = NULL;
    }
    if (pCar->last_hit_by == pRemoved) {
        pCar->last_hit_by = NULL;
    }
    if (pCar->field_0x13f0 == (undefined*)pRemoved) {
        pCar->field_0x13f0 = NULL;
    }
}

/**
 * The player-info record travels over the wire as the 32-bit memory image of tNet_game_player_info: 0xd4 bytes
 * (see NetGetContentsSize types 2 and 3). The two pointer members (car, field_0xcc) are meaningless to a remote
 * machine and are 8 bytes wide on x64, so a plain sizeof()/memcpy of the in-memory struct would overrun the
 * 0xd4-byte message slot. These helpers copy the pointer-free prefix and the trailing player id, and zero the
 * pointer slots. NetPlayersChanged re-binds `car` from the local player table, and `field_0xcc` is the sender's
 * send-stack pointer, which must never be adopted.
 */
void C2_HOOK_FASTCALL NetPlayerInfoToWire(void* pDst, const tNet_game_player_info* pSrc) {
    tU8* wire = (tU8*)pDst;

    memset(wire, 0, NET_PLAYER_INFO_WIRE_SIZE);
    memcpy(wire, pSrc, offsetof(tNet_game_player_info, car));
    memcpy(wire + NET_PLAYER_INFO_WIRE_ID_OFFSET, &pSrc->field_0xd0, sizeof(pSrc->field_0xd0));
}

/** Inverse of NetPlayerInfoToWire: pointer members of pDst are set to NULL, everything else comes from the wire. */
void C2_HOOK_FASTCALL NetPlayerInfoFromWire(tNet_game_player_info* pDst, const void* pSrc) {
    const tU8* wire = (const tU8*)pSrc;

    memset(pDst, 0, sizeof(*pDst));
    memcpy(pDst, wire, offsetof(tNet_game_player_info, car));
    memcpy(&pDst->field_0xd0, wire + NET_PLAYER_INFO_WIRE_ID_OFFSET, sizeof(pDst->field_0xd0));
}

#ifdef C2_USE_ASM
#include "asm/game/network/0049e450_NetPlayersChanged.c"
#else
// FUNCTION: CARMA2_C 0x0049e450
void C2_HOOK_FASTCALL NetPlayersChanged(int pPlayer_count, tNet_game_player_info* pPlayers) {
    int i;
    int j;
    int k;
    int found;
    int opponent_index;
    tCar_spec* car;
    tCar_spec* other_car;
    tNet_game_player_info* player;
    tPlayer_ID it_player_id;

    gNet_service_disable = 1;
    if (gCurrent_net_game->type == 7) {
        it_player_id = gNet_players[gIt_or_fox].ID;
    }
    for (i = 0; i < pPlayer_count; i++) {
        player = &pPlayers[i];
        found = 0;
        for (j = 0; j < gNumber_of_net_players; j++) {
            if (player->ID == gNet_players[j].ID) {
                found = 1;
                player->last_waste_message = gNet_players[j].last_waste_message;
                player->player_status = gNet_players[j].player_status;
                player->car_index = gNet_players[j].car_index;
                player->score2 = gNet_players[j].score2;
                player->credits = gNet_players[j].credits;
                player->wasted = gNet_players[j].wasted;
                player->wasteage_attributed = gNet_players[j].wasteage_attributed;
                player->field_0x58 = gNet_players[j].field_0x58;
                player->next_car_index = gNet_players[j].next_car_index;
                player->car = gNet_players[j].car;
                break;
            }
        }
        if (!found) {
            if (player->ID == gLocal_net_ID) {
                car = &gProgram_state.current_car;
                LoadCar(gOpponents[player->car_index].car_file_name,
                    eDriver_local_human,
                    car,
                    player->car_index,
                    player->player_name,
                    &gNet_cars_storage_space);
                player->car = car;
                if (player->player_status < 6) {
                    car->disabled = 1;
                }
            } else {
                car = BrMemAllocate(sizeof(tCar_spec), kMem_net_car_spec);
                player->car = car;
                LoadCar(gOpponents[player->car_index].car_file_name,
                    eDriver_net_human,
                    car,
                    player->car_index,
                    player->player_name,
                    &gNet_cars_storage_space);
                InitialiseCar(car);
                if (player->player_status < 6) {
                    car->disabled = 1;
                }
            }
            SetCarStorageTexturingLevel(&gNet_cars_storage_space, GetCarTexturingLevel(), eCTL_full);
            player->opponent_list_index = i;
            gCurrent_race.opponent_list[i].index = -1;
            gCurrent_race.opponent_list[i].net_player_index = i;
            gCurrent_race.opponent_list[i].ranking = IRandomBetween(0, 99);
            gCurrent_race.opponent_list[i].car_spec = player->car;
            gCurrent_race.number_of_racers = pPlayer_count;
            if (gNet_mode == 2) {
                AddPlayerToShapeStatusLists(player->ID, pPlayer_count, pPlayers);
            }
        }
    }

    for (i = 0; i < gNumber_of_net_players; i++) {
        found = 0;
        for (j = 0; j < pPlayer_count; j++) {
            if (gNet_players[i].ID == pPlayers[j].ID) {
                found = 1;
                break;
            }
        }
        if (!found) {
            opponent_index = gNumber_of_net_players;
            for (j = 0; j < gNumber_of_net_players; j++) {
                if (gCurrent_race.opponent_list[j].net_player_index == i) {
                    opponent_index = j;
                    break;
                }
            }
            if (opponent_index < gNumber_of_net_players) {
                for (k = opponent_index; k < gNumber_of_net_players - 1; k++) {
                    gCurrent_race.opponent_list[k] = gCurrent_race.opponent_list[k + 1];
                }
            }
            for (j = 0; j < pPlayer_count; j++) {
                if (pPlayers[j].opponent_list_index > opponent_index) {
                    pPlayers[j].opponent_list_index--;
                }
            }

            car = gNet_players[i].car;
            if (car != NULL) {
                for (j = 0; j < gNumber_of_net_players; j++) {
                    other_car = gNet_players[j].car;
                    if (other_car != NULL) {
                        NetClearCarReferencesTo(other_car, car);
                    }
                }
                RemoveFromCloakingList(car);
                PHILRemoveObject(car->collision_info);
                RemoveCarsOilSlicks(car);
                RemoveExplosions(car);
                FUN_004ddde0(car);
                RemoveRepulseLinksForCar(car);
            }

            if (gCurrent_net_game->options.car_choice == eNet_car_all || gCurrent_net_game->options.car_choice == eNet_car_novelty) {
                if (gNet_players[i].car_index >= 0) {
                    gCar_details[gNet_players[i].car_index].ownership = eCar_owner_none;
                }
                if (gNet_players[i].next_car_index >= 0) {
                    gCar_details[gNet_players[i].next_car_index].ownership = eCar_owner_none;
                }
            }
            DisposeCarN(i);
            if (gInitialised_grid != 0) {
                for (i = 0; i < pPlayer_count; i++) {
                    opponent_index = pPlayers[i].opponent_list_index;
                    gCurrent_race.opponent_list[opponent_index].net_player_index = i;
                }
            }
            if (gNet_mode == 2) {
                RemovePlayerFromShapeStatusLists(pPlayers[i].ID, pPlayer_count, pPlayers);
            }
        }
    }

    gNumber_of_net_players = pPlayer_count;
    memcpy(gNet_players, pPlayers, pPlayer_count * sizeof(tNet_game_player_info));
    for (i = 0; i < gNumber_of_net_players; i++) {
        gNet_players[i].last_heard_from_him = PDGetTotalTime();
    }
    ForceRebuildActiveCarList();
    if (gCurrent_net_game->type == 7) {
        gIt_or_fox = -1;
        for (i = 0; i < gNumber_of_net_players; i++) {
            if (it_player_id == gNet_players[i].ID) {
                gIt_or_fox = i;
                gNet_service_disable = 0;
                return;
            }
        }
    } else if (gCurrent_net_game->type == 6) {
        CheckForVampireWinner();
    }
    gNet_service_disable = 0;
}
#endif

// LoadCarN

// DisposeCarN

// PlayerHasLeft

// RemoveReferencesToCar

// NetPlayersChanged

// NetHostGame

int C2_HOOK_FASTCALL NetJoinGameLowLevel(tNet_game_details* pGame_details, const char* pName) {

    return PDNetJoinGame(pGame_details, pName);
}

// NetJoinGame

// FUNCTION: CARMA2_HW 0x0049ee20
void C2_HOOK_FASTCALL NetObtainSystemUserName(char* pName, int pMax_length) {

    PDNetObtainSystemUserName(pName, pMax_length);
    pName[9] = '\0';
}

// NetExtractGameID
tU32 C2_HOOK_FASTCALL NetExtractGameID(tNet_game_details* pDetails) {

    return PDNetExtractGameID(pDetails);
}

// NetExtractPlayerID
tPlayer_ID C2_HOOK_FASTCALL NetExtractPlayerID(tNet_game_details* pDetails) {

    return PDNetExtractPlayerID(pDetails);
}

// FUNCTION: CARMA2_HW 0x0049ee50
int C2_HOOK_FASTCALL NetSendMessageToAddress(tNet_game_details* pDetails, tNet_message* pMessage, void* pAddress) {
    if (gNet_mode == eNet_mode_none && !gJoin_list_mode) {
        return -3;
    }
    pMessage->header.field_0x8 = gLocal_net_ID;
    pMessage->header.field_0x10 = PDGetTotalTime();
    return PDNetSendMessageToAddress(pDetails, pMessage, pAddress);
}

// NetReallySendMessageToPlayer

#ifdef C2_USE_ASM
#include "asm/game/network/0049ef20_NetSendMessageToPlayer.c"
#else
// FUNCTION: CARMA2_C 0x0049ef20
int C2_HOOK_FASTCALL C2_FN(NetSendMessageToPlayer)(tNet_game_details* pNet_game, tNet_message* pMessage, tPlayer_ID pPlayer_id) {
    int i;
    int contents_size;
    tNet_message* message;
    tU8* destination;

    for (i = 0; i < gNumber_of_net_players; i++) {
        if (gNet_players[i].ID != pPlayer_id) {
            continue;
        }
        contents_size = pMessage->header.field_0x16 - sizeof(tNet_message_header);
        pMessage->contents.raw.header.size = (tU8)contents_size;
        if (&gNet_players[i] == &gNet_players[gThis_net_player_index]) {
            PDFatalError("Trying to send network message to self");
        }
        message = gNet_players[i].field_0xcc;
        if (message != NULL && message->header.field_0x16 + contents_size > 0x200) {
            NetReallySendMessageToPlayer(pNet_game, message, gNet_players[i].ID);
            gNet_players[i].field_0xcc = message = NULL;
        }
        if (message == NULL) {
            message = NetAllocateMessage(0x200);
            gNet_players[i].field_0xcc = message;
            message->header.field_0x16 = (tU16)sizeof(tNet_message_header);
            message->header.field_0x14 = 0;
        }
        destination = (tU8*)message + message->header.field_0x16;
        message->header.field_0x14++;
        message->header.field_0x16 += (tU16)contents_size;
        memcpy(destination, (tU8*)pMessage + sizeof(tNet_message_header), contents_size);
        if (pMessage->header.field_0x14 != 0xff) {
            pMessage->contents.raw.header.type = 0xff;
        }
        return 0;
    }
    if (pMessage->header.field_0x14 != 0xff) {
        pMessage->contents.raw.header.type = 0xff;
    }
    return -3;
}
#endif

// FUNCTION: CARMA2_HW 0x0049f0d0
int C2_HOOK_FASTCALL NetSendMessageToHost(tNet_game_details* pDetails, tNet_message* pMessage) {

    if (gNet_mode != eNet_mode_none) {
        pMessage->header.field_0x8 = gLocal_net_ID;
        pMessage->header.field_0x10 = PDGetTotalTime();
        return PDNetSendMessageToAddress(pDetails, pMessage, &pDetails->pd_net_info);
    } else {
        return -3;
    }
}

// FUNCTION: CARMA2_HW 0x0049f2c0
int C2_HOOK_FASTCALL NetSendMessageToAllPlayers(tNet_game_details* pNet_game, tNet_message* pMessage) {
    int i;
    int size;
    void* contents;

    C2_HOOK_BUG_ON(sizeof(tNet_message_header) != 0x18);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message, contents, 0x18);

    size = pMessage->header.field_0x16 - sizeof(tNet_message_header);
    pMessage->contents.raw.header.size = size;
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (i != gThis_net_player_index) {
            contents = NetGetToPlayerContentsSize(&gNet_players[i], size);
            if (contents != NULL) {
                memcpy(contents, &pMessage->contents, size);
            }
        }
    }
    NetDisposeMessage(pNet_game, pMessage);
    return 0;
}

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/network/0049f440_NetGetContentsSize.c"
#else
// FUNCTION: CARMA2_C 0x0049f440
int C2_HOOK_FASTCALL NetGetContentsSize(tU8 pType, int pOption) {
    unsigned int size;
    char buf[256];

    switch (pType) {
    case 0x01:
        size = 0x7c;
        break;
    case 0x02:
        size = 0xd8;
        break;
    case 0x03:
        size = 0xe4;
        break;
    case 0x0c:
        size = 0xf6;
        break;
    case 0x05:
        size = pOption + 4;
        break;
    case 0x0d:
        size = 0x82;
        break;
    case 0x1a:
        switch (pOption) {
        case 0:
            size = 0x18;
            break;
        case 1:
            size = 0x24;
            break;
        case 2:
            size = 0x3c;
            break;
        default:
            size = *(int*)&pType;
            break;
        }
        break;
    case 0x1b:
        /* Gameplay message (SendGameplay*): its jump-table slot reuses the "option 0" arm of type 0x1a.
         * Without this case it fell through to the default size of 4, so the five ints SendGameplay writes
         * at message + 0x1c..0x2f overran the allocated message. */
        size = 0x18;
        break;
    case 0x1c:
        size = 0x40;
        break;
    case 0x1d:
        size = 0x68;
        break;
    case 0x00:
    case 0x06:
    case 0x08:
    case 0x09:
    case 0x0e:
        size = 2;
        break;
    case 0x07:
        size = 0xf8;
        break;
    case 0x1e:
        size = 0x94;
        break;
    case 0x18:
    case 0x21:
        size = 0x38;
        break;
    case 0x22:
        size = 0x64;
        break;
    case 0x33:
        size = 0x1c;
        break;
    case 0x20:
    case 0x24:
    case 0x25:
        size = 0x30;
        break;
    case 0x0f:
    case 0x26:
        size = 0x10;
        break;
    case 0x28:
        size = 0x3c;
        break;
    case 0x17:
    case 0x19:
    case 0x23:
    case 0x2b:
        size = 0xc;
        break;
    case 0x16:
    case 0x1f:
    case 0x2d:
        size = 0x14;
        break;
    case 0x2e:
        size = pOption + 0xc;
        break;
    case 0x0a:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x2c:
    case 0x2f:
        size = 8;
        break;
    case 0x10:
    case 0x11:
    case 0x27:
    case 0x29:
    case 0x2a:
    case 0x31:
        size = pOption;
        break;
    case 0x32:
        size = 0x20;
        break;
    default:
        size = 4;
        break;
    }
    size += size & 1;
    if (size > 0xff) {
        sprintf(buf, " type %d", pType);
        FatalError(0x72, buf);
    }
    return size;
}
#endif
#pragma auto_inline(on)

// NetGetMessageSize

// FUNCTION: CARMA2_HW 0x0049f650
tNet_message* C2_HOOK_FASTCALL NetBuildMessage(undefined pArg1, undefined4 pArg2) {
    int size;
    tNet_message* message;

    size = NetGetContentsSize(pArg1, pArg2) + sizeof(tNet_message_header);
    message = NetAllocateMessage(size);
    if (message != NULL) {
        message->header.field_0x14 = 1;
        message->header.field_0x16 = (tU16)size;
        message->contents.raw.header.type = pArg1;
    }
    return message;
}

// NetBuildGuaranteedMessage

// NetGetToPlayerContentsSize

// FUNCTION: CARMA2_HW 0x0049f6f0
tNet_message_chunk* C2_HOOK_FASTCALL NetGetToPlayerContents(tNet_message_type pType, tU32 pSize_decider, tPlayer_ID pPlayer) {
    tNet_message_chunk* contents;
    tU32 content_size;
    int i;

    C2_HOOK_BUG_ON(sizeof(tNet_message_header) != 0x18);
    C2_HOOK_BUG_ON(sizeof(tMax_message) != NET_MAX_MESSAGE_CAPACITY + 4);

    content_size = NetGetContentsSize(pType, pSize_decider);
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (gNet_players[i].ID == pPlayer) {
            contents = NetGetToPlayerContentsSize(&gNet_players[i], content_size);
            contents->raw.header.type = pType;
            contents->raw.header.size = (tU8)content_size;
            return contents;
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x0049f860
tNet_message_chunk* C2_HOOK_FASTCALL NetGetToHostContents(tNet_message_type pType, tU32 pSize_decider) {

    return NetGetToPlayerContents(pType, pSize_decider, gNet_players[0].ID);
}

// NetStartBroadcastContents

// NetBroadcastContents

// FUNCTION: CARMA2_HW 0x0049fcf0
void C2_HOOK_FASTCALL NetSendMessageStacks(void) {
    int i;

    gLast_flush_message = PDGetTotalTime();
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (gNet_players[i].field_0xcc != NULL) {
            NetReallySendMessageToPlayer(gCurrent_net_game, gNet_players[i].field_0xcc, gNet_players[i].ID);
            gNet_players[i].field_0xcc = NULL;
        }
    }
}

// GLOBAL: CARMA2_HW 0x00690c60
static int rr_min;

// GLOBAL: CARMA2_HW 0x00690c64
static int rr_mid;

// GLOBAL: CARMA2_HW 0x00690c68
static int rr_max;

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x0049fdb0
tNet_message* C2_HOOK_FASTCALL NetAllocateMessage(int pSize) {
    void* pointer;
    tNet_message_memory* new_message;
    tNet_message_memory* last_message;
    tNet_message* message;
    tU8* test;
    int i;

    C2_HOOK_BUG_ON(sizeof(tMin_message) != NET_MIN_MESSAGE_CAPACITY + 4);
    C2_HOOK_BUG_ON(sizeof(tMid_message) != NET_MID_MESSAGE_CAPACITY + 4);
    C2_HOOK_BUG_ON(sizeof(tMax_message) != NET_MAX_MESSAGE_CAPACITY + 4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_memory, message, 0x4);

    pointer = NULL;
    if (pSize <= NET_MIN_MESSAGE_CAPACITY) {
        for (i = 0; i < MIN_MESSAGES_CAPACITY; i++) {
            test = gMin_messages[rr_min].buffer;
            test += gMessage_header_size;
            if (((tNet_message*)test)->contents.raw.header.type == eNetMsg_none) {
                pointer = &gMin_messages[rr_min];
                break;
            }
            rr_min++;
            if (rr_min >= MIN_MESSAGES_CAPACITY) {
                rr_min = 0;
            }
        }
    }
    if (pointer == NULL && pSize <= NET_MID_MESSAGE_CAPACITY) {
        for (i = 0; i < MID_MESSAGES_CAPACITY; i++) {
            test = gMid_messages[rr_mid].buffer;
            test += gMessage_header_size;
            if (((tNet_message*)test)->contents.raw.header.type == eNetMsg_none) {
                pointer = &gMid_messages[rr_mid];
                break;
            }
            rr_mid++;
            if (rr_mid >= MID_MESSAGES_CAPACITY) {
                rr_mid = 0;
            }
        }
    }
    if (pointer == NULL && pSize <= NET_MAX_MESSAGE_CAPACITY) {
        for (i = 0; i < MAX_MESSAGES_CAPACITY; i++) {
            test = gMax_messages[rr_max].buffer;
            test += gMessage_header_size;
            if (((tNet_message*)test)->contents.raw.header.type == eNetMsg_none) {
                pointer = &gMax_messages[rr_max];
                break;
            }
            rr_max++;
            if (rr_max >= MAX_MESSAGES_CAPACITY) {
                rr_max = 0;
            }
        }
    }
    if (pointer == NULL) {
        pointer = new_message = BrMemAllocate(pSize + offsetof(tNet_message_memory, message) + gMessage_header_size, kMem_dynamic_message);
        if (new_message != NULL) {
            new_message->next = NULL;
            if (gDynamic_messages != NULL) {
                for (last_message = gDynamic_messages; last_message->next != NULL; last_message = last_message->next) {
                }
                last_message->next = new_message;
            } else {
                gDynamic_messages = new_message;
            }
            pointer = &new_message->message;
        }
    }
    if (pointer != NULL) {
        message = (tNet_message*)((tU8*)pointer + gMessage_header_size);
        message->header.field_0xc = 1;
        message->header.field_0x4 = MESSAGE_MAGIC_NUMBER;
        return message;
    } else {
        return NULL;
    }
}
#pragma auto_inline(on)

void C2_HOOK_FASTCALL NetFreeExcessMemory(void) {

    while (gDynamic_messages != NULL && *(&gDynamic_messages->message.contents.raw.header.type + gMessage_header_size) == eNetMsg_none) {
        tNet_message_memory* next = gDynamic_messages->next;
        BrMemFree(gDynamic_messages);
        gDynamic_messages = next;
    }
}

void C2_HOOK_FASTCALL DisposeExcessMemory(void) {
    tNet_message_memory* next;

    while (gDynamic_messages != NULL) {
        next = gDynamic_messages->next;
        BrMemFree(gDynamic_messages);
        gDynamic_messages = next;
    }
}

// FUNCTION: CARMA2_HW 0x0049ff50
int C2_HOOK_FASTCALL NetDisposeMessage(tNet_game_details* pDetails, tNet_message* pMessage) {
    if (pMessage->header.field_0x14 == 0xff) {
        return -1;
    }
    pMessage->contents.raw.header.type = eNetMsg_none;
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/network/004a4660_RemoveNetPlayer.c"
#else
// FUNCTION: CARMA2_C 0x004a4660
void C2_HOOK_FASTCALL RemoveNetPlayer(register tPlayer_ID pPlayer_id) {
    int player_count;
    int player_index;
    int i;
    int move_count;
    int message_size;
    int contents_size;
    int guarantee_size;
    int trailing_contents_size;
    tNet_game_player_info* volatile player_list;
    tNet_game_player_info* player;
    tNet_message* message;
    tNet_game_details* volatile current_game;
    tU8* message_bytes;

    player_count = gNumber_of_net_players;
    player_list = BrMemAllocate(player_count * sizeof(tNet_game_player_info), kMem_player_list_leave);
    memcpy(player_list, gNet_players, player_count * sizeof(tNet_game_player_info));
    player = player_list;
    player_index = 0;
    if (player_count > 0) {
        do {
            if (pPlayer_id == player->ID) {
                if (player->car_index >= 0) {
                    gCar_details[player->car_index].ownership = 0;
                }
                if (player->next_car_index >= 0
                        && (gCurrent_net_game->options.car_choice == eNet_car_all
                            || gCurrent_net_game->options.car_choice == eNet_car_novelty)) {
                    gCar_details[player->next_car_index].ownership = 0;
                }
                player_count--;
                if (player_index < player_count) {
                    move_count = player_count - player_index;
                    /* close the gap left by the leaver: slide the following records down one slot */
                    memmove(player, player + 1, move_count * sizeof(tNet_game_player_info));
                }
                break;
            }
            player++;
            player_index++;
        } while (player_index < player_count);
    }
    NetPlayersChanged(player_count, player_list);
    BrMemFree(player_list);
    i = 0;
    gCurrent_net_game->num_players = gNumber_of_net_players;
    if (gNumber_of_net_players > 0) {
        player = gNet_players;
        do {
            contents_size = NetGetContentsSize(3, 1);
            guarantee_size = NetGetContentsSize(5, 0);
            trailing_contents_size = NetGetContentsSize(3, 1);
            message_size = trailing_contents_size + 0x18 + guarantee_size;
            message = NetAllocateMessage(message_size);
            if (message != NULL) {
                message_bytes = (tU8*)message;
                message->contents.raw.header.size = (tU8)contents_size;
                message->header.field_0x14 = 0xff;
                message->header.field_0x16 = (tU16)message_size;
                message->contents.raw.header.type = 3;
                message_bytes[0x19 + (tU8)contents_size] = 5;
                message_bytes[0x18 + message->contents.raw.header.size] = (tU8)guarantee_size;
            }
            message_bytes = (tU8*)message;
            *(int*)(message_bytes + 0x1c) = gNumber_of_net_players;
            *(int*)(message_bytes + 0x20) = i;
            *(int*)(message_bytes + 0x24) = gUINT_00690c40;
            NetPlayerInfoToWire(message_bytes + 0x28, player);
            current_game = gCurrent_net_game;
            if (gNumber_of_net_players == 1) {
                message->contents.raw.header.type = 0xff;
            } else {
                int recipient;

                for (recipient = 0; recipient < gNumber_of_net_players; recipient++) {
                    if (recipient != gThis_net_player_index) {
                        NetGuaranteedSendMessageToPlayer(current_game, message, gNet_players[recipient].ID, 0);
                    }
                }
            }
            i++;
            player++;
        } while (i < gNumber_of_net_players);
    }
    gUINT_00690c40++;
    if (gInitialised_grid != 0) {
        SetUpNetCarPositions();
        if (gINT_0074b780 != 0) {
            gSynch_race_start = 1;
            player = &gNet_players[1];
            for (i = 1; i < gNumber_of_net_players; i++, player++) {
                player->awaiting_confirmation = 1;
            }
        }
    }
}
#endif

// NetReallyDisposeMessage

// NetGetNextMessage

// ReceivedSendMeDetails

// ReceivedDetails

// SendOutPlayerList

// ReceivedJoin

// KickPlayerOut

// ReceivedLeave

// NetFullScreenMessage

// HostHasBittenTheDust

// ReceivedHosticide

// ReceivedNewPlayerList

// ReceivedRaceOver

// ReceivedStatusReport

// ReceivedGroupStatus

// ReceivedRepositionCar

// ReceivedStartRace

// ReceivedGuaranteeReply

// ReceivedHeadup

// ReceivedHostQuery

// ReceivedHostReply

// ReceivedGuaranteedMessage

// PlayerIsInList

// ReceivedTimeSync

// ReceivedConfirm

// ReceivedDisableCar

// ReceivedEnableCar

// ReceivedActivateLift

// ReceivedScores

// ReceivedWasted

// ReceivedCarDetailsReq

// ReceivedCarDetails

// ReceivedGameScores

// ProcessGuaranteeStuff

// ReceivedMessage

#ifdef C2_USE_ASM
#include "asm/game/network/004a4a40_NetReceiveAndProcessMessages.c"
#else
// FUNCTION: CARMA2_C 0x004a4a40
void C2_HOOK_FASTCALL NetReceiveAndProcessMessages(void) {
#pragma inline_depth(0)
    int old_net_service;

    if (gNet_mode != eNet_mode_none || gJoin_list_mode) {
        old_net_service = gIn_net_service;
        gIn_net_service = 1;
        for (;;) {
            tNet_message* message;
            void* sender_address;

            message = NetGetNextMessage(gCurrent_net_game, &sender_address);
            if (message == NULL) {
                break;
            }
            if (message->header.field_0x14 != 0) {
                tU32 receive_time;

                receive_time = GetRaceTime();
                if (message->header.field_0x4 == 0x763a5059) {
                    ReceivedMessage(message, sender_address, receive_time);
                }
                ((tU8*)message)[0x19] = 0xff;
            }
        }
        gIn_net_service = old_net_service;
    }
#pragma inline_depth()
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/network/004a4ac0_BroadcastStatus.c"
#else
// FUNCTION: CARMA2_C 0x004a4ac0
/* A player tells the host their status. The host tells all players everyone's. */
void C2_HOOK_FASTCALL BroadcastStatus(void) {
    tNet_message* message;
    tU8* chunk;
    int i;

    if (gNet_mode == eNet_mode_host) {
        message = NetBuildMessage(NET_MSG_ALL_STATUSES, gNumber_of_net_players);
        chunk = (tU8*)&message->contents;
        /* The sum of the IDs tells a player that their list of players is out of date. */
        RM_INT(chunk, 4) = 0;
        chunk[8] = (tU8)gNumber_of_net_players;
        for (i = 0; i < gNumber_of_net_players; i++) {
            RM_INT(chunk, 4) += gNet_players[i].ID;
            chunk[9 + i] = (tU8)gNet_players[i].player_status;
        }
        NetSendMessageToAllPlayers(gCurrent_net_game, message);
    } else if (gNet_mode == eNet_mode_client) {
        message = NetBuildMessage(NET_MSG_STATUS, 0);
        RM_U16(&message->contents, 2) = (tU16)gNet_players[gThis_net_player_index].player_status;
        NetSendMessageToHost(gCurrent_net_game, message);
    }
    NetSendMessageStacks();
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/network/004a4da0_CheckForDisappearees.c"
#else
// FUNCTION: CARMA2_C 0x004a4da0
/* The host removes players that were silent for a minute. A player leaves when the host was. */
void C2_HOOK_FASTCALL CheckForDisappearees(void) {
    char s[256];
    tU32 now;
    int i;

    now = PDGetTotalTime();
    if (gNet_mode == eNet_mode_host) {
        for (i = 0; i < gNumber_of_net_players; i++) {
            if (!gNet_players[i].host && gNet_players[i].last_heard_from_him != 0
                    && (int)(now - gNet_players[i].last_heard_from_him) >= 60000) {
                strcpy(s, gNet_players[i].player_name);
                strcat(s, " ");
                strcat(s, GetMiscString(0x5a));
                NetSendHeadupToAllPlayers(s);
                RemoveNetPlayer(gNet_players[i].ID);
                if (gProgram_state.racing) {
                    NewTextHeadupSlot(4, 0, 3000, -4, s);
                }
            }
        }
    } else if (!gINT_0068d968 && gNumber_of_net_players != 0 && gNet_players[0].last_heard_from_him != 0
            && (int)(now - gNet_players[0].last_heard_from_him) >= 60000) {
        gINT_0068d968 = 1;
        NetFullScreenMessage(0x5b, 0);
        gProgram_state.prog_status = eProg_idling;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004a5240
void C2_HOOK_FASTCALL CheckForPendingStartRace(void) {
    int i;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_game_player_info, awaiting_confirmation, 0x60);

    if (gSynch_race_start) {
        for (i = 1; i < gNumber_of_net_players; i++) {
            if (gNet_players[i].awaiting_confirmation) {
                return;
            }
        }
        SignalToStartRace();
    }
}

#ifdef C2_USE_ASM
#include "asm/game/network/004a5280_NetService.c"
#else
// FUNCTION: CARMA2_C 0x004a5280
void C2_HOOK_FASTCALL NetService(int pIn_race) {
    tU32 time;

    if (gIn_net_service || gNet_service_disable) {
        return;
    }
    time = PDGetTotalTime();
    gIn_net_service = 1;
    if (gJoin_list_mode) {
        NetFreeExcessMemory();
        DoNextJoinPoll();
        NetReceiveAndProcessMessages();
    } else {
        if (gNet_mode != eNet_mode_none) {
            NetFreeExcessMemory();
            if (!pIn_race) {
                NetReceiveAndProcessMessages();
            }
            if (time - gLast_status_broadcast > 1000) {
                gLast_status_broadcast = PDGetTotalTime();
                BroadcastStatus();
            }
            CheckForDisappearees();
            if (gNet_mode == eNet_mode_host) {
                CheckForPendingStartRace();
                CheckForNeedyEnvironmentRecipients();
            }
        }
    }
    if (gJoin_list_mode || gNet_mode != eNet_mode_none) {
        ResendGuaranteedMessages();
        if (time > gLast_flush_message + 200u || !gProgram_state.racing) {
            NetSendMessageStacks();
        }
    }
    gIn_net_service = 0;
}
#endif

// NetFinishRace

#ifdef C2_USE_ASM
#include "asm/game/network/004a57e0_NetPlayerStatusChanged.c"
#else
// FUNCTION: CARMA2_C 0x004a57e0
/* This player's status changes: the others hear of it, and the car takes part in the race or not. */
void C2_HOOK_FASTCALL NetPlayerStatusChanged(tPlayer_status pNew_status) {
    if (gNet_mode == eNet_mode_none) {
        return;
    }
    if (gNet_players[gThis_net_player_index].player_status == pNew_status) {
        return;
    }
    gNet_players[gThis_net_player_index].player_status = pNew_status;
    BroadcastStatus();
    if (gProgram_state.current_car.disabled) {
        if ((int)pNew_status >= 6 && (int)pNew_status != 8) {
            EnableCar(&gProgram_state.current_car);
        }
    } else if ((int)pNew_status < 6) {
        DisableCar(&gProgram_state.current_car);
    }
}
#endif

// NetGetPlayerStatus

// NetGuaranteedSendMessageToAllPlayers

// NetGuaranteedSendMessageToEverybody

// NetGuaranteedSendMessageToHost

// AddToGuaranteeList
#ifdef C2_USE_ASM
#include "asm/game/network/004a5ca0_AddToGuaranteeList.c"
#else
// FUNCTION: CARMA2_C 0x004a5ca0
void C2_HOOK_FASTCALL AddToGuaranteeList(tNet_message* pMessage, void* pAddress, tPlayer_ID pPlayer, void* pNotifyFail) {
    int i;

    if (pMessage->header.field_0x14 != 0xff) {
        PDFatalError("Guaranteed message not built correctly");
    }
    if (gNext_guarantee >= 200) {
        for (i = 0; i < 10; i++) {
            NetReallyDisposeMessage(NULL, gGuarantee_list[i].message);
        }
        /* Bound first: the original compared list[i - 1] with list[i] before testing i, reading one entry past
         * the end of the list when every tail entry shared a message. */
        while (i < 200 && gGuarantee_list[i - 1].message == gGuarantee_list[i].message) {
            i++;
        }
        memmove(gGuarantee_list, &gGuarantee_list[i], (200 - i) * sizeof(gGuarantee_list[0]));
        gNext_guarantee -= i;
    }
    if (gNext_guarantee < 200) {
        *(tU16*)&pMessage->contents.raw.data[pMessage->contents.raw.header.size] = gGuarantee_number;
        gGuarantee_list[gNext_guarantee].field_0x2c = gGuarantee_number;
        gGuarantee_number++;
        if (gGuarantee_number == 0) {
            gGuarantee_number = 1;
        }
        gGuarantee_list[gNext_guarantee].message = pMessage;
        gGuarantee_list[gNext_guarantee].send_time = PDGetTotalTime();
        gGuarantee_list[gNext_guarantee].next_resend_time = gGuarantee_list[gNext_guarantee].send_time + 100;
        gGuarantee_list[gNext_guarantee].resend_period = 100;
        if (pAddress != NULL) {
            memcpy(gGuarantee_list[gNext_guarantee].pd_address, pAddress, 14);
            gGuarantee_list[gNext_guarantee].field_0x30 = 1;
        } else {
            gGuarantee_list[gNext_guarantee].field_0x30 = 0;
        }
        gGuarantee_list[gNext_guarantee].local_id = pPlayer;
        gGuarantee_list[gNext_guarantee].NotifyFail = pNotifyFail;
        gGuarantee_list[gNext_guarantee].recieved = 0;
        gNext_guarantee++;
    }
}
#endif

// NetGuaranteedSendMessageToPlayer

// FUNCTION: CARMA2_HW 0x004a6020
int C2_HOOK_FASTCALL NetGuaranteedSendMessageToAddress(tNet_game_details* pDetails, tNet_message* pMessage, void* pAddress, void* pNotifyFail) {
    if (gNet_mode == eNet_mode_none && !gJoin_list_mode) {
        return -3;
    }
    pMessage->header.field_0x8 = gLocal_net_ID;
    pMessage->header.field_0x10 = PDGetTotalTime();
    AddToGuaranteeList(pMessage, pAddress, 0, pNotifyFail);
    return PDNetSendMessageToAddress(pDetails, pMessage, pAddress);
}

#ifdef C2_USE_ASM
#include "asm/game/network/004a6080_ResendGuaranteedMessages.c"
#else
// FUNCTION: CARMA2_C 0x004a6080
void C2_HOOK_FASTCALL ResendGuaranteedMessages(void) {
    int i;
    int j;
    tU32 time;

    C2_HOOK_BUG_ON(sizeof(tGuaranteed_message) != 0x34);

    i = 0;
    time = PDGetTotalTime();
    for (j = 0; j < gNext_guarantee; j++) {
        if (i != j) {
            memcpy(&gGuarantee_list[i], &gGuarantee_list[j], sizeof(tGuaranteed_message));
        }
        if (!gGuarantee_list[i].recieved) {
            if (gGuarantee_list[i].message->header.field_0x14 != 0xff) {
                PDFatalError("Dodgy message in guarantee list");
            }
            if (gGuarantee_list[i].NotifyFail != NULL) {
                gGuarantee_list[i].recieved |= gGuarantee_list[i].NotifyFail(time - gGuarantee_list[i].send_time, gGuarantee_list[i].message);
            } else {
                if (time - gGuarantee_list[i].send_time > 10000) {
                    gGuarantee_list[i].recieved = 1;
                }
            }
        }
        if (!gGuarantee_list[i].recieved) {
            if (time > gGuarantee_list[i].next_resend_time) {
                /* guarantee number is appended to message (and not part of the header) */
                *(tU16*)(&gGuarantee_list[i].message->contents.raw.data[gGuarantee_list[i].message->contents.raw.header.size]) = gGuarantee_list[i].field_0x2c;
                if (gGuarantee_list[i].field_0x30 == 1) {
                    GetCheckSum(gGuarantee_list[i].message);
                    PDNetSendMessageToAddress(gCurrent_net_game, gGuarantee_list[i].message, &gGuarantee_list[i].pd_address);
                } else if (!gGuarantee_list[i].field_0x30) {
                    int k;

                    for (k = 0; k < gNumber_of_net_players; k++) {
                        if (gNet_players[k].ID == gGuarantee_list[i].local_id) {
                            break;
                        }
                    }
                    if (k != gNumber_of_net_players) {
                        int guarantee_size = 0;
                        int chunk;
                        void* message_data;
                        tNet_message_chunk_header* message_chunk;

                        message_chunk = &gGuarantee_list[i].message->contents.raw.header;
                        for (chunk = 0; chunk < 2; chunk++) {
                            guarantee_size += message_chunk->size;
                            message_chunk = (tNet_message_chunk_header*)((tU8*)message_chunk + message_chunk->size);
                        }
                        message_data = NetGetToPlayerContentsSize(&gNet_players[k], guarantee_size);
                        memcpy(message_data, &gGuarantee_list[i].message->contents, guarantee_size);
                        /* These are two: the message, and the number by which the player confirms it. */
                        gNet_players[k].field_0xcc->header.field_0x14++;
                    } else {
                        /* The player has gone: the next pass drops the message. */
                        gGuarantee_list[i].recieved = 1;
                        i++;
                        continue;
                    }
                } else {
                    PDFatalError("oops - guaranteed messages");
                }
                gGuarantee_list[i].resend_period = (tU32)(gGuarantee_list[i].resend_period * 1.2f);
                gGuarantee_list[i].next_resend_time += gGuarantee_list[i].resend_period;
            }
            i++;
        } else if ((i <= 0 || gGuarantee_list[i - 1].message != gGuarantee_list[i].message)
                   && (gNext_guarantee <= j + 1 || gGuarantee_list[j + 1].message != gGuarantee_list[i].message)) {
            gGuarantee_list[i].message->header.field_0x14 = 0;
            NetDisposeMessage(gCurrent_net_game, gGuarantee_list[i].message);
        }
    }
    gNext_guarantee = i;
}
#endif

// NetWaitForGuaranteeReplies

// FUNCTION: CARMA2_HW 0x004a6920
tNet_game_player_info* C2_HOOK_FASTCALL NetPlayerFromID(tPlayer_ID pPlayer) {
    int i;

    for (i = 0; i < gNumber_of_net_players; i++) {
        if (gNet_players[i].ID == pPlayer) {
            return &gNet_players[i];
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x004a6960
tCar_spec* C2_HOOK_FASTCALL NetCarFromPlayerID(tPlayer_ID pPlayer) {
    tNet_game_player_info* player;

    player = NetPlayerFromID(pPlayer);
    if (player != NULL) {
        return player->car;
    } else {
        return NULL;
    }
}

// NetPlayerFromCar

// GetCheckSum

// CheckCheckSum

// StatReceivePacket

// StatSendPacket
typedef struct tNet_score_entry {
    int player_index;
    int score;
    int out_of_game;
} tNet_score_entry;

int C2_HOOK_CDECL SortNetScoresAscending(const void* pFirst, const void* pSecond);
int C2_HOOK_CDECL SortNetScoresDescending(const void* pFirst, const void* pSecond);
extern tU32 gNet_score_last_flash;
extern int gNet_score_flash_state;

#ifdef C2_USE_ASM
#include "asm/game/network/00499a00_DoNetScores2.c"
#else
// FUNCTION: CARMA2_C 0x00499a00
void C2_HOOK_FASTCALL DoNetScores2(int pOnly_sort_scores) {
    tNet_score_entry scores[12];
    tNet_game_player_info* player;
    br_actor** actor_ptr;
    br_actor* actor;
    int ascending;
    int i;
    int index;
    int my_position;
    int score;
    int font;
    int text_y;
    int icon_y;
    char rank_str[2];
    char s[256];

    ascending = gCurrent_net_game->type == eNet_game_type_checkpoint || gCurrent_net_game->type == eNet_game_type_6;
    Flash(200, &gNet_score_last_flash, &gNet_score_flash_state);
    for (i = 0; i < gNumber_of_net_players; i++) {
        player = &gNet_players[i];
        if (player->player_status >= 6) {
            scores[i].player_index = i;
            scores[i].score = player->score2;
            if (abs(player->score2) != 1000000 && (player->score2 >= 0 || gCurrent_net_game->type == eNet_game_type_1)) {
                scores[i].out_of_game = 0;
            } else {
                scores[i].out_of_game = player->last_score_index + 1;
            }
        } else {
            scores[i].player_index = -1;
            scores[i].score = ascending ? 1000001 : -1000001;
            scores[i].out_of_game = 1000;
        }
    }
    for (; i < (int)CARPOCALYPSE2_ASIZE(scores); i++) {
        scores[i].player_index = -1;
        scores[i].score = ascending ? 1000001 : -1000001;
        scores[i].out_of_game = 1000;
    }
    qsort(scores, CARPOCALYPSE2_ASIZE(scores), sizeof(scores[0]), ascending ? SortNetScoresAscending : SortNetScoresDescending);
    my_position = -1;
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (scores[i].player_index == gThis_net_player_index) {
            my_position = i;
            break;
        }
    }

    actor_ptr = gNet_score_actors;
    text_y = 1;
    icon_y = -1;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(scores); i++) {
        index = scores[i].player_index;
        if (index >= 0) {
            gNet_players[index].last_score_index = i;
        }
        if (pOnly_sort_scores || index < 0) {
            continue;
        }
        player = &gNet_players[index];

        /* score box: highlighted for the local player */
        if (!gNet_score_scene_initialised) {
            FUN_0049a410();
        }
        if (gNet_score_scene_initialised) {
            actor = *actor_ptr;
            actor->material = gNet_score_materials[i == my_position ? 1 : 0];
            actor->model = gNet_score_model;
            BrMatrix34Translate(&actor->t.t.mat, 220.f, (float)(icon_y + 240), 0.f);
            BrActorAdd(gNet_score_root, actor);
            BrZbSceneRender(gNet_score_root, gNet_score_camera, gRender_screen, gDepth_buffer);
            BrActorRemove(actor);
        }
        font = i == my_position ? 0x13 : 0x12;

        /* the fox's name blinks */
        if (gNet_score_flash_state || gCurrent_net_game->type != eNet_game_type_foxy || index != gIt_or_fox) {
            if (player->name_not_clipped) {
                while (DRTextWidth(&gFonts[6], player->player_name) > 77) {
                    player->player_name[strlen(player->player_name) - 1] = '\0';
                }
                player->name_not_clipped = 0;
            }
            PolyFontText(player->player_name, 0x223, text_y + 4, font, 0, 0);
        }

        score = player->score2;
        s[0] = '\0';
        if (abs(score) == 1000000) {
            if (gNet_score_flash_state) {
                strcpy(s, GetMiscString(0xad));
            }
        } else {
            switch (gCurrent_net_game->type) {
            case eNet_game_type_fight_to_death:
                sprintf(s, "%d%%", score);
                break;
            case eNet_game_type_1:
            case eNet_game_type_2:
                sprintf(s, "%d", score);
                break;
            case eNet_game_type_checkpoint:
                sprintf(s, "%d left", score >> 16);
                break;
            case eNet_game_type_4:
                if (score >= 0) {
                    sprintf(s, "%s -%d-", GetMiscString(0x5c), score);
                } else if (gNet_score_flash_state) {
                    sprintf(s, "%s", GetMiscString(0x5d));
                }
                break;
            case eNet_game_type_5:
                sprintf(s, "%d-%d", score / gCurrent_race.check_point_count + 1, score % gCurrent_race.check_point_count + 1);
                break;
            case eNet_game_type_6:
                if (score == 0) {
                    sprintf(s, "%s", GetMiscString(0xc0));
                } else if (gNet_score_flash_state) {
                    sprintf(s, "%s", GetMiscString(0xc1));
                }
                break;
            case eNet_game_type_foxy:
                if (index != gIt_or_fox || gNet_score_flash_state) {
                    TimerString(score, s, 0, 1, 0);
                }
                break;
            default:
                break;
            }
        }

        rank_str[0] = (char)('0' + i);
        rank_str[1] = '\0';
        PolyFontText(rank_str, 0x270, text_y + 3, 0x19, 0, 0);

        gCar_icons_model_actor->material->colour_map = gTexture_maps[gCar_icons[player->car_index].index];
        BrMatrix34Translate(&gCar_icons_model_actor->t.t.mat, 610.f, (float)(icon_y - 20), 0.f);
        BrMaterialUpdate(gCar_icons_model_actor->material, BR_MATU_COLOURMAP);
        gCar_icons_model_actor->model = gCar_icons[player->car_index].model;
        BrActorAdd(gNet_score_camera, gCar_icons_model_actor);
        BrZbsSceneRender(gNet_score_camera, gNet_score_camera, gBack_screen, gDepth_buffer);
        BrActorRemove(gCar_icons_model_actor);

        PolyFontText(s, 0x223, text_y + 0x12, font, 0, 0);
        icon_y -= 40;
        text_y += 40;
        actor_ptr++;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/network/0049a410_FUN_0049a410.c"
#else
// FUNCTION: CARMA2_C 0x0049a410
void C2_HOOK_FASTCALL FUN_0049a410(void) {
    int actor_index;
    br_camera* camera;
    br_material* material;
    br_pixelmap* pixelmap;
    int material_index;
    char name_buffer[32];

    gNet_score_root = BrActorAllocate(0, NULL);
    for (actor_index = 0; actor_index < 12; actor_index++) {
        gNet_score_actors[actor_index] = BrActorAllocate(1, NULL);
        if (gNet_score_actors[actor_index] == NULL) {
            BrFailure("Out of memory for NetPlay");
        }
        gNet_score_actors[actor_index]->render_style = 4;
    }

    gNet_score_model = BrModelAllocate("NetScore Model", 4, 2);
    gNet_score_model->faces[0].vertices[0] = 0;
    gNet_score_model->faces[0].vertices[1] = 1;
    gNet_score_model->faces[0].vertices[2] = 2;
    gNet_score_model->faces[1].vertices[0] = 1;
    gNet_score_model->faces[1].vertices[1] = 3;
    gNet_score_model->faces[1].vertices[2] = 2;
    gNet_score_model->faces[0].material = NULL;
    gNet_score_model->faces[1].material = NULL;
    gNet_score_model->vertices[0].p.v[0] = 0.0f;
    gNet_score_model->vertices[0].p.v[1] = 0.0f;
    gNet_score_model->vertices[0].p.v[2] = -2.0f;
    gNet_score_model->vertices[1].p.v[0] = 100.0f;
    gNet_score_model->vertices[1].p.v[1] = 0.0f;
    gNet_score_model->vertices[1].p.v[2] = -2.0f;
    gNet_score_model->vertices[2].p.v[0] = 0.0f;
    gNet_score_model->vertices[2].p.v[1] = -38.0f;
    gNet_score_model->vertices[2].p.v[2] = -2.0f;
    gNet_score_model->vertices[3].p.v[0] = 100.0f;
    gNet_score_model->vertices[3].p.v[1] = -38.0f;
    gNet_score_model->vertices[3].p.v[2] = -2.0f;
    gNet_score_model->vertices[0].map.v[0] = 0.0f;
    gNet_score_model->vertices[0].map.v[1] = 0.0f;
    gNet_score_model->vertices[1].map.v[0] = 0.78125f;
    gNet_score_model->vertices[1].map.v[1] = 0.0f;
    gNet_score_model->vertices[2].map.v[0] = 0.0f;
    gNet_score_model->vertices[2].map.v[1] = 0.296875f;
    gNet_score_model->vertices[3].map.v[0] = 0.78125f;
    gNet_score_model->vertices[3].map.v[1] = 0.296875f;
    gNet_score_model->flags |= 2;
    BrModelAdd(gNet_score_model);

    for (material_index = 0; material_index < 4; material_index++) {
        sprintf(name_buffer, "NETBOX%i.PIX", material_index + 1);
        pixelmap = LoadPixelmap(name_buffer);
        if (pixelmap == NULL) {
            BrFailure("Cannot find headup graphic %s", name_buffer);
        }
        BrMapAdd(pixelmap);
        material = BrMaterialAllocate("NetScore Material");
        material->colour = 0;
        material->colour_map = pixelmap;
        material->flags = 0x2800;
        BrMaterialAdd(material);
        gNet_score_materials[material_index] = material;
    }

    gNet_score_camera = BrActorAllocate(3, NULL);
    gNet_score_camera->identifier = "Net HUD Camera";
    camera = (br_camera*)gNet_score_camera->type_data;
    camera->type = 0;
    camera->hither_z = 1.0f;
    camera->yon_z = 3.0f;
    camera->width = (float)gScreen->width;
    camera->height = (float)gScreen->height;
    BrActorAdd(gNet_score_root, gNet_score_camera);
    gNet_score_scene_initialised = 1;
}
#endif

#include <limits.h>

extern void C2_HOOK_FASTCALL DisposeCarN(int pPlayer_index);
extern char* gCurrent_palette_pixels;
extern void C2_HOOK_FASTCALL FadePaletteDown(void);
extern void C2_HOOK_FASTCALL ClearEntireScreen(void);
extern void C2_HOOK_FASTCALL EnsureRenderPalette(void);
extern void C2_HOOK_FASTCALL EnsurePaletteUp(void);
extern void C2_HOOK_FASTCALL FadePaletteUp(void);
extern void C2_HOOK_FASTCALL FUN_004a48d0(void* pPayload, void* pMessage);
extern void C2_HOOK_FASTCALL FUN_0049bad0(void* pPayload, void* pMessage, int pReceive_time);
extern void C2_HOOK_FASTCALL ReceivedRecover(tNet_message_chunk_recover* pContents);
extern void C2_HOOK_FASTCALL ReceivedCrush(tU8* pContents);
extern void C2_HOOK_FASTCALL FUN_00498bb0(void);
extern void C2_HOOK_FASTCALL FUN_0043c940(void* pPayload);
extern void C2_HOOK_FASTCALL FUN_0043cd60(void* pPayload);
extern void C2_HOOK_FASTCALL ReceiveMineUpdate(tNet_message_chunk_mine_explode* pChunk);

// GLOBAL: CARMA2_HW 0x0068d94c
tU32 gNet_score_last_flash;

// GLOBAL: CARMA2_HW 0x0068d950
int gNet_score_flash_state;

#ifdef C2_USE_ASM
#include "asm/game/network/0049a330_SortNetScoresAscending.c"
#else
// FUNCTION: CARMA2_C 0x0049a330
int C2_HOOK_CDECL SortNetScoresAscending(const void* pFirst, const void* pSecond) {
    const tNet_score_entry* first;
    const tNet_score_entry* second;

    first = (const tNet_score_entry*)pFirst;
    second = (const tNet_score_entry*)pSecond;
    if (first->out_of_game != 0) {
        if (second->out_of_game != 0) {
            return first->out_of_game - second->out_of_game;
        }
        return INT_MAX;
    }
    if (second->out_of_game != 0) {
        return INT_MIN + 1;
    }
    if (first->score != second->score) {
        return first->score - second->score;
    }
    return gNet_players[first->player_index].last_score_index - gNet_players[second->player_index].last_score_index;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/network/0049a3a0_SortNetScoresDescending.c"
#else
// FUNCTION: CARMA2_C 0x0049a3a0
int C2_HOOK_CDECL SortNetScoresDescending(const void* pFirst, const void* pSecond) {
    const tNet_score_entry* first;
    const tNet_score_entry* second;

    first = (const tNet_score_entry*)pFirst;
    second = (const tNet_score_entry*)pSecond;
    if (first->out_of_game != 0) {
        if (second->out_of_game != 0) {
            return first->out_of_game - second->out_of_game;
        }
        return INT_MAX;
    }
    if (second->out_of_game != 0) {
        return INT_MIN + 1;
    }
    if (first->score != second->score) {
        return second->score - first->score;
    }
    return gNet_players[first->player_index].last_score_index - gNet_players[second->player_index].last_score_index;
}
#endif

void C2_HOOK_FASTCALL FUN_0049a410(void);

// FUNCTION: CARMA2_HW 0x004a64b0
int C2_HOOK_FASTCALL FUN_004a64b0(unsigned int pArg) {
    return pArg >= 10000;
}

// FUNCTION: CARMA2_HW 0x004a69f0
void C2_HOOK_FASTCALL NetworkNoOp(void) {
}

/* Chunk type 3: one record of the host's player list. A list is sent as one guaranteed message per player;
 * list_stamp identifies the list generation. Every member before `player` is a pointer-free int, so this layout
 * is the same on 32-bit and 64-bit targets. `player` is a wire record (NetPlayerInfoFromWire), not a
 * tNet_game_player_info, because the in-memory struct widens with its pointers on x64. */
typedef struct {
    tNet_message_chunk_header header;
    tU8 field_0x2[2];
    int player_count; /* 0x4: number of players in the list; <= 0 means the join was refused */
    int player_index; /* 0x8: slot this record fills */
    int list_stamp;   /* 0xc */
    tU8 player[NET_PLAYER_INFO_WIRE_SIZE]; /* 0x10 */
} tNet_message_chunk_player_list;

#ifdef C2_USE_ASM
#include "asm/game/network/004a48d0_FUN_004a48d0.c"
#else
// FUNCTION: CARMA2_C 0x004a48d0
void C2_HOOK_FASTCALL FUN_004a48d0(void* pPayload, void* pMessage) {
    const tNet_message_chunk_player_list* chunk = (const tNet_message_chunk_player_list*)pPayload;
    const tNet_message* message = (const tNet_message*)pMessage;
    int i;
    int iVar3;
    int iVar4;
    int record_count;
    tNet_game_player_info* player;

    if (gCurrent_net_game != NULL) {
        iVar3 = gINT_0068d964;
        record_count = chunk->player_count;
        while (1) {
            if (record_count <= 0) {
                gINT_0068d988 = 1;
                if (record_count >= 0) {
                    return;
                }
                gINT_00690234 = 1;
                return;
            }
            if (iVar3 > chunk->list_stamp) {
                return;
            }
            if (gINT_00690c30 == 0) {
                gINT_0068d974 = message->header.field_0x10;
                for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gReceived_net_player_list); i++) {
                    gReceived_net_player_list[i].car_index = -1;
                }
                gINT_00690c30 = 1;
                iVar3 = chunk->list_stamp;
                gINT_0068d964 = iVar3;
            }
            if (iVar3 >= chunk->list_stamp) {
                break;
            }
            gINT_00690c30 = 0;
        }
        /* The record count and slot index come off the network: the original trusted them, but a slot outside
         * gReceived_net_player_list would write past the array. */
        if (record_count > (int)CARPOCALYPSE2_ASIZE(gReceived_net_player_list)
                || chunk->player_index < 0 || chunk->player_index >= (int)CARPOCALYPSE2_ASIZE(gReceived_net_player_list)) {
            return;
        }
        NetPlayerInfoFromWire(&gReceived_net_player_list[chunk->player_index], chunk->player);
        for (i = 0; i < record_count; i++) {
            if (gReceived_net_player_list[i].car_index < 0) {
                return;
            }
        }
        gINT_00690c30 = 0;
        NetPlayersChanged(record_count, gReceived_net_player_list);
        gThis_net_player_index = -1;
        iVar4 = 0;
        if (0 < gNumber_of_net_players) {
            player = gNet_players;
            do {
                if (player->ID == gLocal_net_ID) {
                    gThis_net_player_index = iVar4;
                    break;
                }
                iVar4++;
                player++;
            } while (iVar4 < gNumber_of_net_players);
        }
        if (gThis_net_player_index < 0) {
            FatalError(0x69);
        }
        gNet_players[0].last_heard_from_him = PDGetTotalTime();
        gCurrent_race.number_of_racers = gNumber_of_net_players;
        if (gStart_race_sent != 0) {
            for (i = 0; i < gNumber_of_net_players; i++) {
                gCurrent_race.opponent_list[gNet_players[i].opponent_list_index].net_player_index = i;
            }
        }
    }
}
#endif

/* Rebuild after the Timers_Pop stack index correction. */
