#include "win95net.h"

#include "errors.h"

#include <string.h>

extern char gLocal_address[];

// PDNetShutdown

// StartLookup

// PDNetStartProducingJoinList

// PDNetEndJoinList

// PDNetGetNextJoinGame

// CreateNBPAddress

// FUNCTION: CARMA2_HW 0x0051a080
int C2_HOOK_FASTCALL PDNetHostGame(tNet_game_details* pDetails, char* pHost_name, void** pHost_address) {
    dr_dprintf("PDNetHostGame()");
    *pHost_address = &gLocal_address;
    return 1;
}

// PDNetJoinGame

// PDNetLeaveGame

// PDNetHostFinishGame

// PDNetExtractGameID

// PDNetExtractPlayerID

/*
 * Packs four address bytes into one 32-bit ID, first byte most significant.
 * This is the composition PDNetExtractGameID (0x0051a0d0) applies to bytes 8..11
 * of the system address (the low four bytes of the IPX node number) and that
 * PDNetExtractPlayerID applies to the local address.
 *
 * pBytes: four readable bytes, in network (big-endian) order.
 * Returns: (b0 << 24) | (b1 << 16) | (b2 << 8) | b3.
 */
tU32 C2_HOOK_FASTCALL PDNetPackAddressBytes(const tU8* pBytes) {
    return (((((tU32)pBytes[0] << 8) | pBytes[1]) << 8 | pBytes[2]) << 8) | pBytes[3];
}

/*
 * Local player ID for transports whose local address cannot identify the
 * machine by itself (the SDL3 UDP port binds the wildcard address 0.0.0.0 on an
 * ephemeral port). The ID only has to be non-zero and differ between the
 * players of one game, because the network layer uses it as the player key.
 *
 * pAddress_id: PDNetPackAddressBytes() of the local IPv4 address, or 0 when it is unknown.
 * pPort:       local UDP port in host order; separates several instances on one host.
 * pSalt:       per-process random value used instead of the address when it is unknown.
 * Returns: a non-zero, deterministic function of the three inputs.
 */
tPlayer_ID C2_HOOK_FASTCALL PDNetMakeLocalPlayerID(tU32 pAddress_id, tU32 pPort, tU32 pSalt) {
    tU32 id;

    id = (pAddress_id != 0 ? pAddress_id : pSalt) ^ (pPort * 0x9e3779b1u);
    if (id == 0) {
        id = 1;
    }
    return id;
}

// PDNetObtainSystemUserName

// PDNetSendMessageToAddress

// PDNetGetNextMessage

// SetForRecieve

// FUNCTION: CARMA2_HW 0x0051a5f0
void C2_HOOK_FASTCALL PDNetSetPlayerSystemInfo(tNet_game_player_info* pPlayer, void* pSender_address) {
    dr_dprintf("PDNetSetPlayerSystemInfo()");
    memcpy(pPlayer->pd_net_info.addr, pSender_address, 14);
}

// PDNetGetHeaderSize