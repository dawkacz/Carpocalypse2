#include "powerup.h"

#include "car.h"
#include "displays.h"
#include "globvars.h"
#include "graphics1.h"
#include "loading.h"
#include "pedestrn.h"
#include "physics.h"
#include "piping.h"
#include "pratcam.h"
#include "spark.h"
#include "globvrpb.h"
#include "network.h" /* gLocal_net_ID */
#include "powerups.h"
#include "utility.h"
#include "carpocalypse2_macros.h"

#include "c2_string.h"
// GLOBAL: CARMA2_HW 0x006a0ad4
const char* gPowerup_txt_path;

// GLOBAL: CARMA2_HW 0x007059e0
tHeadup_icon gPickedup_powerups[20];

// GLOBAL: CARMA2_HW 0x00763480
tSlot_info gCost_APO;

// GLOBAL: CARMA2_HW 0x0075b900
tSlot_info gTrade_in_value_APO;

// GLOBAL: CARMA2_HW 0x0074d380
tSlot_info gSubstitution_value_APO;

// GLOBAL: CARMA2_HW 0x00761c60
tSlot_info gPotential_substitution_value_APO;

// GLOBAL: CARMA2_HW 0x0074d1a4
int gNet_powerup_time_replacement;

// GLOBAL: CARMA2_HW 0x007447d8
int gPickup_respawn_min_time_ms;

// GLOBAL: CARMA2_HW 0x007447e8
int gPickup_respawn_max_extra_time_ms;

// GLOBAL: CARMA2_HW 0x007059c0
int gCount_mutant_tail_parts;

// GLOBAL: CARMA2_HW 0x00705b70
tU32 gINT_00705b70;

// GLOBAL: CARMA2_HW 0x00705b78
float gMass_mutant_tail_link;

// GLOBAL: CARMA2_HW 0x00705b74
float gMass_mutant_tail_ball;

// GLOBAL: CARMA2_HW 0x0065ebbc
float gMass_mine = 1.0f;

// GLOBAL: CARMA2_HW 0x006a0454
int gCount_cloaked_cars;

// GLOBAL: CARMA2_HW 0x006a0910
tCar_spec* gCloaked_cars[12];

// GLOBAL: CARMA2_HW 0x006a0a54
tPowerup* gPowerup_array;

// GetNextGoodyTime

// DoPowerupTextHeadup

// QueueIconGoing

// QueueIconComing

// LosePowerupX

// LosePowerup

// LoseKeyboardPowerupN

// KeyboardPowerupFinished

// LoseAllSimilarPowerups (implemented in powerups.c)
extern int gNumber_of_powerups;

// ExcludedPowerup

#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL ARPowerupGot(tPowerup* pPowerup, tCar_spec* pCar);
extern void C2_HOOK_FASTCALL ARPowerupLose(tPowerup* pPowerup, tCar_spec* pCar);
extern br_actor* C2_HOOK_CDECL BrActorAllocate();
extern br_pixelmap* C2_HOOK_CDECL BrMapAdd();
extern br_material* C2_HOOK_CDECL BrMaterialAdd();
extern br_material* C2_HOOK_CDECL BrMaterialAllocate();
extern void C2_HOOK_CDECL BrMaterialUpdate();
extern void C2_HOOK_CDECL BrMatrix34Identity();
extern void C2_HOOK_CDECL BrMatrix34PostRotateZ();
extern void C2_HOOK_CDECL BrMatrix34Scale();
extern br_model* C2_HOOK_CDECL BrModelAdd();
extern br_model* C2_HOOK_CDECL BrModelAllocate();
extern int C2_HOOK_FASTCALL GetHowMuchBloodAndSnotToSmearAbout(void);
extern const char* C2_HOOK_FASTCALL GetMiscString(int pIndex);
extern int C2_HOOK_FASTCALL GetPedCount(void);
extern tU32 C2_HOOK_FASTCALL GetTotalTime(void);
extern int C2_HOOK_FASTCALL IsItOkayToFireHorribleBallsOfNastyNapalmDeathAtPerfectlyInnocentPassersByAndByInnocentIDoMeanInTheBiblicalSense(void);
extern int C2_HOOK_FASTCALL IsItReallyOKThatWeDontMakeAnyEffortToProtectAnySadFuckersOutThereThatDontWishToSeeInnocentPeopleBlownToBitsByHighExplosiveMinesAndShells(void);
extern tNet_message* C2_HOOK_FASTCALL NetBuildGuaranteedMessage(tU8 pNet_message_type, int pOption);
extern int C2_HOOK_FASTCALL NetGuaranteedSendMessageToAllPlayers(tNet_game_details* pDetails, tNet_message* pMessage, void* pNotifyFail);
extern int C2_HOOK_FASTCALL NewTextHeadupSlot(int pSlot_index, int pFlash_rate, int pLifetime, int pFont_index, const char* pText);
extern void C2_HOOK_FASTCALL PratcamEvent(int pIndex);
extern void C2_HOOK_FASTCALL QueueIconGoing(tPowerup* pPowerup, tHeadup_icon* pHeadup_icons, int* pCount_icons);
extern void C2_HOOK_FASTCALL RenderThisHeadup(br_actor* pActor);
extern void __cdecl _ftol();
extern char gCar_map_colours[];
extern char gConst_kangeroo_force_factor[];
extern tNet_game_details* gCurrent_net_game;
extern tRace_info gCurrent_race;
extern char gDefaultOpacity_TintedPoly[];
extern char gFLOAT_0058ac00[];
extern char gFLOAT_0058ac20[];
extern char gFizzle_in[];
extern int gFreeze_timer;
extern tFrontend_spec gFrontend_QUIT;
extern int gINT_006a0a5c;
extern int gINT_006a0a6c;
extern int gInventory[20];
extern int gInventory_selected;
extern tPlayer_ID gLocal_net_ID;
extern tNet_mode gNet_mode;
extern int gNumber_of_icons;
extern tProgram_state gProgram_state;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL SelectCrushNetwork(undefined4* pField, tPhysics_object* pObject, int pMode);
extern tU32 gPHIL_last_physics_tick;
extern tShit_mine gShit_mines[20];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_0065e8f8[];
extern char gData_0065ebec[];
extern char gData_007059c4[];
extern char gFloat_0058acd0[];
extern char gFloat_0058acd4[];
extern char gFloat_0058acd8[];
extern char gFloat_0058acdc[];
extern char gFloat_0058ace0[];
extern char gFloat_0058ace4[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_0065e8f8[];
extern char gMatchData_0065ebec[];
extern char gMatchFloat_0058acd0[];
extern char gMatchFloat_0058acd4[];
extern char gMatchFloat_0058acd8[];
extern char gMatchFloat_0058acdc[];
extern char gMatchFloat_0058ace0[];
extern char gMatchFloat_0058ace4[];
#endif
/**
 * Puts a freshly picked-up powerup's 3D HUD icon back into its initial state: the material's extra prims are
 * rewritten to the template {blend on, opacity 100} and the live opacity is then forced to fully opaque (255), the material is
 * flagged as changed, and the icon is set to BR_RSTYLE_NONE until the HUD code (which sets BR_RSTYLE_FACES every
 * frame it draws the icon) shows it. The original copies the first two prims from a constant table in the exe;
 * the table is {BRT_BLEND_B = 1, BRT_OPACITY_X = BR_FIXED_INT(100), terminator}.
 * The copy goes to the powerup's own material_prims, which is what icon_actor->material->extra_prim points at
 * (set in powerups.c when the powerup is loaded), so the opacity written through the material lands in the same array.
 *
 * @param pPowerup A powerup whose icon_actor is non-NULL (the caller guards; a powerup without an icon has none).
 */
void C2_HOOK_FASTCALL ResetPowerupIconMaterial(tPowerup* pPowerup) {
    br_actor* icon_actor;

    icon_actor = pPowerup->icon_actor;
    pPowerup->material_prims[0].t = BRT_BLEND_B;
    pPowerup->material_prims[0].v.b = 1;
    pPowerup->material_prims[1].t = BRT_OPACITY_X;
    pPowerup->material_prims[1].v.x = BR_FIXED_INT(100);
    pPowerup->material_prims[2].t = BR_NULL_TOKEN;
    icon_actor->material->extra_prim[1].v.x = BR_FIXED_INT(255);
    BrMaterialUpdate(icon_actor->material, BR_MATU_EXTRA_PRIM);
    icon_actor->render_style = BR_RSTYLE_NONE;
}

/* Is powerup pIndex unsuitable right now, so that it must be swapped for powerup 0? Shared by
 * GotPowerupX and GotPowerupEarwig (both inline the same checks in the original):
 *   - ped powerups (net_type & 0x40) when there are no pedestrians;
 *   - powerups marked unsuitable for net games (net_type & eNet_powerup_inappropriate), or 0x61
 *     in single player;
 *   - napalm (0x5b) / mines and shells (0x34, 0x60) / the blood ones (4, 0x39) when the gore and
 *     violence settings forbid them;
 *   - anything on the current race's exclusion list. */
static int PowerupNotAllowedHere(tPowerup* pPowerup, int pIndex) {
    tRace_list_spec* race = gCurrent_race.race_spec;
    int i;

    if (GetPedCount() < 1 && (pPowerup->net_type & 0x40)) {
        return 1;
    }
    if (gNet_mode != eNet_mode_none ? (pPowerup->net_type & eNet_powerup_inappropriate) != 0 : pIndex == 0x61) {
        return 1;
    }
    if (!IsItOkayToFireHorribleBallsOfNastyNapalmDeathAtPerfectlyInnocentPassersByAndByInnocentIDoMeanInTheBiblicalSense() && pIndex == 0x5b) {
        return 1;
    }
    if (!IsItReallyOKThatWeDontMakeAnyEffortToProtectAnySadFuckersOutThereThatDontWishToSeeInnocentPeopleBlownToBitsByHighExplosiveMinesAndShells() && (pIndex == 0x34 || pIndex == 0x60)) {
        return 1;
    }
    if (GetHowMuchBloodAndSnotToSmearAbout() > 0 && (pIndex == 4 || pIndex == 0x39)) {
        return 1;
    }
    for (i = 0; i < race->count_powerup_exclusions; i++) {
        if (race->powerup_exclusions[i] == pIndex) {
            return 1;
        }
    }
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/powerup/004d9150_GotPowerupX.c"
#else
// FUNCTION: CARMA2_C 0x004d9150
/* Make powerup pIndex take effect on pCar NOW. Called for ordinary pickups by GotPowerupEarwig,
 * and for consumables by MungeKeyboardPowerup when the use key goes down.
 *
 *   pArg3: 0 = single-player pickup / net copy (see pTime), 1 = the local player's own pickup in a
 *          net game (its full duration; the gain is broadcast to the other players)
 *   pMessage: 0 = silent, 1 = show the name, 2 = "<misc string 0xbe> <name>"
 *   pTime: in a net game with pArg3 == 0, the time left as reported by the other player
 * Returns the index of the powerup that was actually applied (got_proc may pick another one,
 * e.g. PickAtRandom), or -1.
 *
 * Fixed 2026-11 from the asm: the timed duration was taken from pTime in single player (always 0:
 * timed powerups ran out the moment they were picked up); the message and HUD icon were shown for
 * consumables too (each use re-announced it, and the icon showed the draining charge, whose
 * negative value overflowed DrawSinglePowerupIcon's text buffer); after got_proc the original
 * continues with the returned powerup; and an extra "driver <= 5: stop here" early return skipped
 * the timing for AI cars. */
int C2_HOOK_FASTCALL GotPowerupX(tCar_spec* pCar, int pIndex, int pArg3, int pMessage, tU32 pTime) {
    tPowerup* the_powerup;
    int requested_index;
    int result;
    int ps_power;
    int i;
    char s[256];
    char* text;

    if (pIndex >= gNumber_of_powerups || pIndex < 0) {
        return -1;
    }
    the_powerup = &gPowerup_array[pIndex];
    if (the_powerup->type == ePowerup_dummy) {
        return -1;
    }
    if (PowerupNotAllowedHere(the_powerup, pIndex)) {
        pIndex = 0;
        the_powerup = &gPowerup_array[0];
    }
    the_powerup->current_value = -1;
    LoseAllSimilarPowerups(the_powerup); /* only one powerup of each group at a time */
    /* in a net game, "time or power" pickups are handled (and announced) by the host */
    ps_power = gNet_mode != eNet_mode_none && the_powerup->got_proc == GotTimeOrPower;
    requested_index = pIndex;

    the_powerup->car = pCar;
    result = pIndex;
    if (the_powerup->got_proc != NULL) {
        result = the_powerup->got_proc(the_powerup, pCar);
    }
    if (result < 0) {
        return -1;
    }
    the_powerup = &gPowerup_array[result]; /* got_proc may have applied a different one */

    /* name on screen: ordinary powerups only (a consumable is announced when picked up) */
    if (the_powerup->message[0] != '\0' && pMessage != 0 && the_powerup->initial_value == 0 && !ps_power) {
        if (pMessage == 2) {
            sprintf(s, "%s %s", GetMiscString(0xbe), the_powerup->message);
        } else {
            strcpy(s, the_powerup->message);
        }
        text = s;
        if (the_powerup->got_proc == FreezeTimer) {
            text = strtok(s, "/"); /* "freeze/unfreeze": show the half that applies */
            if (gFreeze_timer) {
                text = strtok(NULL, "/");
            }
        }
        NewTextHeadupSlot(4, 0, 3000, -4, text);
    }
    /* action replay records powerups it is told about (net_type & 0x80) */
    if ((the_powerup->net_type & 0x80) && gProgram_state.current_car.powerups[result] == 0) {
        ARPowerupGot(the_powerup, pCar);
    }
    switch (the_powerup->type) {
    case ePowerup_timed:
        the_powerup->got_time = GetTotalTime();
        if (pArg3 == 0 && gNet_mode != eNet_mode_none) {
            the_powerup->lose_time = the_powerup->got_time + pTime; /* net copy: time left */
        } else {
            the_powerup->lose_time = the_powerup->got_time + the_powerup->duration;
        }
        gProgram_state.current_car.powerups[result] = the_powerup->lose_time;
        break;
    case ePowerup_whole_race:
        the_powerup->got_time = GetTotalTime();
        gProgram_state.current_car.powerups[result] = -1;
        break;
    default: /* instantaneous: nothing to time */
        break;
    }
    if (the_powerup->prat_cam_event >= 0) {
        PratcamEvent(the_powerup->prat_cam_event);
    }
    /* tell the other players about our own pickup (not repulsion: it acts on them directly) */
    if (gNet_mode != eNet_mode_none && pArg3 != 0 && requested_index == result && !ps_power
            && the_powerup->got_proc != RepulseOpponents) {
        tNet_message* message = NetBuildGuaranteedMessage(0x16, 0);

        message->contents.powerup.field_0x10 = 0;
        message->contents.powerup.player_id = gLocal_net_ID;
        message->contents.powerup.powerup_index = result;
        message->contents.powerup.time_remaining = the_powerup->type == ePowerup_timed ? the_powerup->duration : 0;
        NetGuaranteedSendMessageToAllPlayers(gCurrent_net_game, message, NULL);
    }
    /* HUD icon for ordinary non-instant powerups (consumables are drawn from the inventory) */
    if (the_powerup->type != ePowerup_instantaneous && the_powerup->icon != NULL && the_powerup->initial_value == 0) {
        for (i = 0; i < gNumber_of_icons; i++) {
            if (gPickedup_powerups[i].powerup == the_powerup) {
                gPickedup_powerups[i].fizzle_stage = 4; /* already shown: just keep it */
                return result;
            }
        }
        if (gNumber_of_icons == CARPOCALYPSE2_ASIZE(gPickedup_powerups)) {
            return result;
        }
        gPickedup_powerups[gNumber_of_icons].powerup = the_powerup;
        gPickedup_powerups[gNumber_of_icons].fizzle_stage = 0;
        gPickedup_powerups[gNumber_of_icons].fizzle_direction = 1;
        gPickedup_powerups[gNumber_of_icons].fizzle_start = GetTotalTime();
        gPickedup_powerups[gNumber_of_icons].icon_actor = the_powerup->icon_actor;
        if (the_powerup->icon_actor != NULL) {
            ResetPowerupIconMaterial(the_powerup);
            RenderThisHeadup(the_powerup->icon_actor);
        }
        gNumber_of_icons++;
    }
    return result;
}
#endif

// GotPowerupXX

// GotPowerupEarwig

#ifdef C2_USE_ASM
#include "asm/game/powerup/004d8d40_GotPowerupEarwig.c"
#else
// FUNCTION: CARMA2_C 0x004d8d40
/* Pick up powerup pIndex (from a pickup on the track, a cheat key, a net goody, ...).
 *
 * Carmageddon 2 has two kinds of powerups:
 *   - ordinary ones (initial_value == 0): take effect at once, through GotPowerupX, and run out
 *     by their own rules (timed / whole race / instantaneous);
 *   - CONSUMABLES (initial_value != 0, e.g. afterburner): go into the inventory (gInventory, 20
 *     slots, gInventory_selected = the one the use key acts on) and only work while the player uses
 *     them. initial_value > 0 is a charge in milliseconds (the data file's seconds * 1000), spent
 *     while the use key is held; initial_value < 0 is a number of uses (value counts up to 0).
 *     MungeKeyboardPowerup does the using: GotPowerupX when the key goes down, LosePowerup when
 *     it comes up, and drains `value` by the frame time meanwhile.
 * Picking up a consumable never activates it: it adds initial_value to the stored `value` (so a
 * second pickup tops the charge up) and puts it in the inventory.
 *
 * pMessage: 0 = silent, 1 = show the powerup's name, 2 = "<misc string 0xbe> <name>" (net goodies).
 * pSelect_inventory: make the picked-up consumable the selected inventory item.
 *
 * The port used to always call GotPowerupX (activate now), so consumables were on permanently and
 * never ran out. Ported from the assembly. */
void C2_HOOK_FASTCALL GotPowerupEarwig(tCar_spec* pCar, int pIndex, int pMessage, int pSelect_inventory) {
    tPowerup* powerup;
    char s[256];
    char* text;
    int slot;
    int i;
    int force_timed;

    if (pIndex >= gNumber_of_powerups) {
        return;
    }
    powerup = &gPowerup_array[pIndex];
    /* in a net game, powerups the local player's car (driver 8) gets use their full duration */
    force_timed = gNet_mode != eNet_mode_none && pCar != NULL && pCar->driver == 8;

    if (powerup->initial_value == 0) {
        /* ordinary powerup: takes effect now */
        GotPowerupX(pCar, pIndex, force_timed, pMessage, 0);
        return;
    }

    /* a consumable that is not allowed here is swapped for powerup 0 (activated at once) */
    if (PowerupNotAllowedHere(powerup, pIndex)) {
        GotPowerupX(pCar, 0, force_timed, pMessage, 0);
        return;
    }

    /* "picked up" message (FreezeTimer's text is "freeze/unfreeze": show the half that applies) */
    if (pMessage != 0) {
        if (pMessage == 2) {
            sprintf(s, "%s %s", GetMiscString(0xbe), powerup->message);
        } else {
            strcpy(s, powerup->message);
        }
        text = s;
        if (powerup->got_proc == FreezeTimer) {
            text = strtok(s, "/");
            if (gFreeze_timer) {
                text = strtok(NULL, "/");
            }
        }
        NewTextHeadupSlot(4, 0, 3000, -4, text);
    }

    /* its inventory slot: the one it already has, else the first free one (fresh charge) */
    slot = -1;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gInventory); i++) {
        if (gInventory[i] == pIndex) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gInventory); i++) {
            if (gInventory[i] < 0) {
                slot = i;
                powerup->value = 0;
                break;
            }
        }
        if (slot < 0) {
            return; /* inventory full: the pickup is lost */
        }
    }

    /* Switching away from another selected consumable: if it is in use right now (use key held,
     * gINT_006a0a6c) or is a counted one, switch it off first. gINT_006a0a5c = 1 makes
     * MungeKeyboardPowerup wait for the use key to be released before it acts again. */
    if (slot != gInventory_selected && gInventory_selected >= 0) {
        tPowerup* current = &gPowerup_array[gInventory[gInventory_selected]];

        if (current->initial_value < 0 || gINT_006a0a6c != 0) {
            LosePowerup(current);
        }
        gINT_006a0a5c = 1;
    }
    if (pSelect_inventory != 0 || gInventory_selected < 0) {
        gInventory_selected = slot;
    }
    /* add the charge (ms) or the uses, and store it; it is NOT activated here */
    powerup->value += powerup->initial_value;
    gInventory[slot] = pIndex;
}
#endif

// AutoGoody

// GotPowerup

// DRMapFindMeAPixie


// LoadPowerups (implemented in powerups.c)

// InitRepulseEffects

// MungeBoxObject

// MungeShereObject

// InitTail

// ThisObjectHitAMineSoSpamItUpUsingThisPowerupsSettings

// InitMineShit

// InitPowerups (implemented in powerups.c)

// RemoveRepulseEffect

// ResetRepulseEffects

// EmptyInventory

// ResetPowerups

// CloseDownPowerUps (implemented in powerups.c)

// NewRepulseRay

// RemoveRepulsiveReferences

// MungeRepulseRays

// AdjustRepulseRay

// ResetRepulseRay

// DrawSinglePowerupIcon

// DrawPowerupIcons2

// DrawKeyPowerups

// ToggleInventory

// RightInventory

// LeftInventory

// DrawPowerups

// MungeKeyboardPowerup

// DoPowerupPeriodics

// CheckRespawnQueue

// MungePowerupStuff

// GotPowerupN

// GotPowerup0

// GotPowerup1

// GotPowerup2

// GotPowerup3

// GotPowerup4

// GotPowerup5

// GotPowerup6

// GotPowerup7

// GotPowerup8

// GotPowerup9

// GotCredits

// GainAPO2

// GainAPOPot2

// GainAPO

// GotTimeOrPower

// GainAPOPotential

// SetPedSpeed

// SetPedSize

// SetPedHeadSize

// SetPedExplode

// SetPedBrittle

// SetInvulnerability

// ResetInvulnerability

// SetFreeRepairs

// ResetFreeRepairs

// SetStupidPedestrians

// ResetStupidPedestrians

// FreezeTimer

// UnfreezeTimer

// DoInstantRepair

// ResetPedSpeed

// ResetPedSize

// ResetPedHeadSize

// ResetPedExplode

// ResetPedBrittle

// SetEngineFactor

// SetUnderwater

// TrashBodywork

// TakeDrugs

// PaletteFuckedUpByDrugs

// TheEffectsOfDrugs

// SetOpponentsSpeed

// SetCopsSpeed

// SetGravity

// SetPinball

// SetWallclimb

// SetBouncey

// SetSuspension

// SetTyreGrip

// SetImmortalPeds

// ResetImmortalPeds

// SetSuicidalPeds

// ResetSuicidalPeds

// SetDamageMultiplier

// FillInMine

// SendMines

extern tCar_spec* gActive_car_list[139];
extern int gNum_active_cars;

#ifdef C2_USE_ASM
#include "asm/game/powerup/004dd1b0_MinePreCollisionStuff.c"
#else
// FUNCTION: CARMA2_C 0x004dd1b0
void C2_HOOK_FASTCALL MinePreCollisionStuff(void) {
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gShit_mines); i++) {
        tPhysics_object* obj;

        if (!(gShit_mines[i].flags & 0x1)) {
            continue;
        }
        obj = gShit_mines[i].collision_info;
        if (obj->field_0x261 != 0x31 || obj->message_time != gPHIL_last_physics_tick) {
            continue;
        }
        obj->field_0xf0 = 1;
        SelectCrushNetwork(&obj->field_0x294, obj, 2);
        obj->field_0x261 = 0;
    }
}
#endif

// ActivateMine

// PositionMine

// MineSound

// ReceivedMine

// ShitMine

// MineExplode

// TiggerMineToExplode

// HitAShatOutMine

// ClearMineReferencesToCar

// MungeShatMines

// FUNCTION: CARMA2_HW 0x004de000
void C2_HOOK_FASTCALL ARDoShitMine(br_actor* pActor, const br_vector3* pUnused) {
    if (pActor->parent == NULL) {
        BrActorAdd(gNon_track_actor, pActor);
    }
    pActor->render_style = BR_RSTYLE_FACES;
}

// FUNCTION: CARMA2_HW 0x004de020
void C2_HOOK_FASTCALL ARUndoShitMine(br_actor* pActor, const br_vector3* pUnused) {
    if (pActor->parent != NULL) {
        BrActorRemove(pActor);
    }
    pActor->render_style = BR_RSTYLE_NONE;
}

// PissOutOil

// KangerooJump

// AnnihilatePeds

// NapalmPeds

// RepulseOpponents2

// RepulseOpponents

// RepulsePedestrians

// ReceivedRepulse

// ResetEngineFactor

// ResetUnderwater

// PukeDrugsBackUp

// ResetOpponentsSpeed

// ResetCopsSpeed

// ResetGravity

// ResetPinball

// ResetWallclimb

// ResetBouncey

// ResetSuspension

// ResetDamageMultiplier

// ResetTyreGrip

// PickAtRandom

// GotVouchers

// MungeVouchers

// SetInstantHandbrake

// ResetInstantHandbrake

// SetDancingPeds

// SetPanickingPeds

// SetLowGravityPeds

// SetPissedPeds

// SetGhostPeds

// ResetDancingPeds

// ResetPanickingPeds

// ResetLowGravityPeds

// ResetPissedPeds

// ResetGhostPeds

// DoBouncey

// HitMine

// SetMassMultiplier

// ResetMassMultiplier

// ShowPedestrians

// HidePedestrians

// SetElectroBastard

// ResetElectroBastard

// SetMutantCorpses

// ResetMutantCorpses

// ReceivedPowerup

// SendCurrentPowerups

// LoseAllLocalPowerups

// LoseDodgyPowerups

// GetPowerupCount

// GetPowerupPosition

// ARPowerupGot

// ARPowerupLose

// SetPissed

// ResetPissed

// PissedEffect

// RenderSpinningPowerup

// RenderChangingPowerup

// SetSpinningPowerup

// DuplicateModel

// SetChangingPowerup

// PedValium

// PowerupCancel

// GrowATail

// CutOffTail

// RemoveTail (implemented in powerups.c)

// FUNCTION: CARMA2_HW 0x004e0710
void C2_HOOK_FASTCALL DoInitialTail(void) {
    tPhysics_object* collision_info;

    for (collision_info = gMutant_tail_first_collision_info; collision_info != NULL; collision_info = collision_info->child) {
        collision_info->actor->render_style = BR_RSTYLE_FACES;
    }
}

// FUNCTION: CARMA2_HW 0x004e0730
void C2_HOOK_FASTCALL UndoInitialTail(void) {
    tPhysics_object* collision_info;

    for (collision_info = gMutant_tail_first_collision_info; collision_info != NULL; collision_info = collision_info->child) {
        collision_info->actor->render_style = BR_RSTYLE_NONE;
    }
}

// MayQueuePowerupRespawn

// FUNCTION: CARMA2_HW 0x004e07d0
void C2_HOOK_FASTCALL ARDoPowerupRespawn(br_actor* pActor, int pUnused) {
    pActor->render_style = BR_RSTYLE_FACES;
}

// FUNCTION: CARMA2_HW 0x004e07e0
void C2_HOOK_FASTCALL ARUndoPowerupRespawn(br_actor* pActor, int pUnused) {
    pActor->render_style = BR_RSTYLE_NONE;
}

#ifdef C2_USE_ASM
#include "asm/game/powerup/004e07f0_PrintPowerupIconIn3D.c"
#else
// FUNCTION: CARMA2_C 0x004e07f0
void C2_HOOK_FASTCALL PrintPowerupIconIn3D(int pX, int pY, tHeadup_icon* pIcon, tPowerup* pPowerup, int pScale, tU32 pTime) {
    float f;
    float scale;
    br_fixed_ls prev_opacity;

    if (pIcon == NULL) {
        if (pPowerup->icon_actor == NULL) {
            return;
        }
        pPowerup->icon_actor->render_style = BR_RSTYLE_FACES;
        BrVector3Set(&pPowerup->icon_actor->t.t.translate.t, (float)pX + 16.0f, (float)-(pY + 16), 0.0f);
        RenderThisHeadup(pPowerup->icon_actor);
        return;
    }
    if (pIcon->icon_actor != NULL) {
        pIcon->icon_actor->render_style = BR_RSTYLE_FACES;
        if (pScale != 0) {
            f = (float)(pTime - pIcon->fizzle_start) / 600.0f;
            if (pIcon->fizzle_direction > 0) {
                f = 1.0f - f;
                scale = 1.0f + 5.0f * f;
                BrMatrix34Scale(&pIcon->icon_actor->t.t.mat, scale, scale, 1.0f);
            } else {
                BrMatrix34Scale(&pIcon->icon_actor->t.t.mat, 1.01f - f, 1.01f - f, 1.0f);
            }
            BrMatrix34PostRotateZ(&pIcon->icon_actor->t.t.mat, (br_angle)((1.0f - f / 2.0f) * 65536.0f));
            pIcon->icon_actor->material->extra_prim[1].v.x = BR_FIXED_INT((1.0f - f) * 255.0f);
            BrMaterialUpdate(pIcon->icon_actor->material, BR_MATU_EXTRA_PRIM);
        } else {
            prev_opacity = pIcon->icon_actor->material->extra_prim[1].v.x;
            pIcon->icon_actor->material->extra_prim[1].v.x = BR_FIXED_INT(255);
            if (prev_opacity != pIcon->icon_actor->material->extra_prim[1].v.x) {
                BrMaterialUpdate(pIcon->icon_actor->material, BR_MATU_EXTRA_PRIM);
            }
            BrMatrix34Identity(&pIcon->icon_actor->t.t.mat);
        }
        BrVector3Set(&pIcon->icon_actor->t.t.translate.t, (float)pX + 16.0f, (float)-(pY + 16), 0.0f);
        RenderThisHeadup(pIcon->icon_actor);
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/powerup/004e09d0_CreateBillBoard.c"
#else
// FUNCTION: CARMA2_C 0x004e09d0
br_actor* C2_HOOK_FASTCALL CreateBillBoard(br_pixelmap* pTexture) {
    br_actor* actor;
    br_material* material;
    br_model* model;
    int width;
    int height;
    br_scalar left;
    br_scalar right;
    br_scalar top;
    br_scalar bottom;

    width = pTexture->width;
    height = pTexture->height;
    model = BrModelAllocate("Billboard Model", 4, 2);
    material = BrMaterialAllocate("Billboard Material");
    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    actor->identifier = "Billboard Actor";
    actor->model = model;
    actor->material = material;
    actor->render_style = BR_RSTYLE_FACES;
    model->faces[0].vertices[0] = 0;
    model->faces[0].vertices[1] = 1;
    model->faces[0].vertices[2] = 2;
    model->faces[1].vertices[0] = 2;
    model->faces[1].vertices[1] = 3;
    model->faces[1].vertices[2] = 0;
    model->faces[0].material = NULL;
    model->faces[1].material = NULL;
    left = (float)-(width / 2);
    top = (float)+(height / 2);
    BrVector3Set(&model->vertices[0].p, left,  top, -2.0f);
    bottom = (float)-(height / 2);
    BrVector3Set(&model->vertices[1].p, left, bottom, -2.0f);
    right = (float)+(width / 2);
    BrVector3Set(&model->vertices[2].p, right, bottom, -2.0f);
    BrVector3Set(&model->vertices[3].p, right,  top, -2.0f);
    BrVector2Set(&model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&model->vertices[3].map, 1.0f, 0.0f);
    material->colour = 0;
    material->colour_map = pTexture;
    material->flags = BR_MATF_ALWAYS_VISIBLE | BR_MATF_FORCE_FRONT;
    model->flags |= BR_MODF_KEEP_ORIGINAL;
    BrMapAdd(pTexture);
    BrMaterialAdd(material);
    BrModelAdd(model);
    return actor;
}
#endif

// FUNCTION: CARMA2_HW 0x004e0c00
void C2_HOOK_FASTCALL SetDefaultPowerupFilename(void) {
    gPowerup_txt_path = "POWERUP.TXT";
}

// FUNCTION: CARMA2_HW 0x004e0c40
int C2_HOOK_FASTCALL TurnOnCloaking(tPowerup* pPowerup, tCar_spec* pCar) {

    if (gNet_mode != eNet_mode_none && !IsCarCloaked(pCar)) {
        BlendifyCar(pCar);
        MasterDisableCarFunks(pCar);
        gCloaked_cars[gCount_cloaked_cars++] = pCar;
    }
    return pPowerup - gPowerup_array;
}

// FUNCTION: CARMA2_HW 0x004e0cb0
void C2_HOOK_FASTCALL RemoveFromCloakingList(tCar_spec* pCar) {
    int i;

    if (gNet_mode != eNet_mode_none) {
        for (i = 0; i < gCount_cloaked_cars; i++) {

            if (gCloaked_cars[i] == pCar) {
#ifdef CARPOCALYPSE2_FIX_BUGS
                memmove(&gCloaked_cars[i], &gCloaked_cars[i + 1], (gCount_cloaked_cars - i - 1) * sizeof(tCar_spec*));
#else
                memcpy(&gCloaked_cars[i], &gCloaked_cars[i + 1], (CARPOCALYPSE2_ASIZE(gCloaked_cars) - i - 1) * sizeof(tCar_spec*));
#endif
                gCount_cloaked_cars -= 1;
                break;
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004e0d10
int C2_HOOK_FASTCALL IsCarCloaked(tCar_spec* pCar) {
    int i;

    if (gNet_mode != eNet_mode_none) {
        for (i = 0; i < gCount_cloaked_cars; i++) {
            if (gCloaked_cars[i] == pCar) {
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004e0d50
void C2_HOOK_FASTCALL TurnOffCloaking(tPowerup* pPowerup, tCar_spec* pCar) {

    if (gNet_mode != eNet_mode_none) {
        UnBlendifyCar(pCar);
        RemoveFromCloakingList(pCar);
        MasterEnableCarFunks(pCar);
        RestoreCarPixelmaps(pCar);
    }
}

// FUNCTION: CARMA2_HW 0x004df200
void C2_HOOK_FASTCALL FUN_004df200(tPowerup* pPowerup, tCar_spec* pCar) {

    if (pPowerup->got_proc != NULL) {
        ((void (C2_HOOK_FASTCALL *)(tPowerup*, tCar_spec*))pPowerup->got_proc)(pPowerup, pCar);
    }
}

// FUNCTION: CARMA2_HW 0x004df210
void C2_HOOK_FASTCALL FUN_004df210(tPowerup* pPowerup, tCar_spec* pCar) {
    if (pPowerup->lose_proc != NULL) {
        pPowerup->lose_proc(pPowerup, pCar);
    }
}

// FUNCTION: CARMA2_HW 0x004d9670
void C2_HOOK_FASTCALL QueueIconGoing(tPowerup* pPowerup, tHeadup_icon* pHeadup_icons, int* pCount_icons) {
    int i;

    for (i = 0; i < *pCount_icons; i++) {
        if (pPowerup == pHeadup_icons[i].powerup) {
            pHeadup_icons[i].fizzle_stage = 3;
            pHeadup_icons[i].fizzle_direction = -1;
            pHeadup_icons[i].fizzle_start = GetTotalTime();
            break;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004e0ba0
void C2_HOOK_FASTCALL DisposeBillBoard(br_actor* pActor) {

    if (pActor != NULL) {
        if (pActor->material != NULL) {
            BrMaterialRemove(pActor->material);
            BrMaterialFree(pActor->material);
        }
        if (pActor->model != NULL) {
            BrModelRemove(pActor->model);
            BrModelFree(pActor->model);
        }
        if (pActor->parent != NULL) {
            BrActorRemove(pActor);
        }
        BrActorFree(pActor);
    }
}

// FUNCTION: CARMA2_HW 0x004e0e20
void C2_HOOK_FASTCALL FUN_004e0e20(void) {

    // empty
}
