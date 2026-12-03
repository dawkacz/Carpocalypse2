#ifndef GUARD_WIN95NET_H
#define GUARD_WIN95NET_H

#include "c2_hooks.h"
#include "carpocalypse2_types.h"

// PDNetShutdown

// StartLookup

// PDNetStartProducingJoinList

// PDNetEndJoinList

// PDNetGetNextJoinGame

// CreateNBPAddress

extern int C2_HOOK_FASTCALL PDNetHostGame(tNet_game_details* pDetails, char* pHost_name, void** pHost_address);

// PDNetJoinGame

// PDNetLeaveGame

// PDNetHostFinishGame

tU32 C2_HOOK_FASTCALL PDNetExtractGameID(tNet_game_details* pDetails);

tPlayer_ID C2_HOOK_FASTCALL PDNetExtractPlayerID(tNet_game_details* pDetails);

/* Big-endian pack of 4 address bytes into a 32-bit ID (the GameID/PlayerID byte composition). */
tU32 C2_HOOK_FASTCALL PDNetPackAddressBytes(const tU8* pBytes);

/* Non-zero local player ID from a (possibly unknown, 0) packed local IPv4 address, the local port and a
 * per-process salt; deterministic, so repeated PDNetExtractPlayerID calls agree. */
tPlayer_ID C2_HOOK_FASTCALL PDNetMakeLocalPlayerID(tU32 pAddress_id, tU32 pPort, tU32 pSalt);

void C2_HOOK_FASTCALL PDNetSetPlayerSystemInfo(tNet_game_player_info* pPlayer, void* pSender_address);

// PDNetObtainSystemUserName

// PDNetSendMessageToAddress

// PDNetGetNextMessage

// SetForRecieve

// PDNetGetHeaderSize

#endif // GUARD_WIN95NET_H
