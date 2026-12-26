/* Messages of a network game begin at a multiple of 4.
 *
 * What the game tells a player waits in a packet, one message after the other. The original begins them at even
 * addresses, and many of them end at one that is not a multiple of 4. The game then reads and writes whole numbers and
 * floats across that. An x86 processor does not mind, but the 32-bit ones in phones end the program when a float is not
 * at a multiple of 4.
 *
 * So the message before gets longer by the two bytes that are missing. Whoever receives the packet goes from one message
 * to the next by the length in front of each, so nothing else has to know. */
#include "c2_fn.h"
#include "globvars.h"
#include "globvrpb.h"
#include "netgame.h"
#include "network.h"

#include <string.h>

extern int C2_HOOK_FASTCALL NetReallySendMessageToPlayer(tNet_game_details* pNet_game, tNet_message* pMessage, tPlayer_ID pPlayer_id);

/* Makes the packet that waits for a player end at a multiple of 4. A message that cannot get longer, since its length is one
 * byte, leaves with its packet, and the next one begins a new packet. */
static void FillUpPacket(tNet_game_player_info* pPlayer) {
    tNet_message* packet = pPlayer->field_0xcc;
    tU8* bytes = (tU8*)packet;
    int end;
    int missing;
    int last;
    int at;

    if (packet == NULL || packet->header.field_0x16 % 4 == 0) {
        return;
    }
    end = packet->header.field_0x16;
    missing = 4 - end % 4;
    last = at = sizeof(tNet_message_header);
    while (at < end && bytes[at] != 0) {
        last = at;
        at += bytes[at]; /* a message begins with its length */
    }
    if (at == end && bytes[last] + missing <= 0xff) {
        bytes[last] = (tU8)(bytes[last] + missing);
        memset(bytes + end, 0, missing);
        packet->header.field_0x16 = (tU16)(end + missing);
    } else {
        NetReallySendMessageToPlayer(gCurrent_net_game, packet, pPlayer->ID);
        pPlayer->field_0xcc = NULL;
    }
}

/* The same for the player with this ID, if there is one. */
static void FillUpPacketTo(tPlayer_ID pPlayer_id) {
    int i;

    for (i = 0; i < gNumber_of_net_players; i++) {
        if (gNet_players[i].ID == pPlayer_id) {
            FillUpPacket(&gNet_players[i]);
            return;
        }
    }
}

/* 0x004a5140: room for a message in the packet that waits for a player. */
tNet_message_chunk* C2_HOOK_FASTCALL NetGetToPlayerContentsSize(tNet_game_player_info* pPlayer, int pContents_size) {
    FillUpPacket(pPlayer);
    return C2_BY_PORT(NetGetToPlayerContentsSize)(pPlayer, pContents_size);
}

/* 0x0049ef20: copies a finished message into the packet that waits for a player. */
int C2_HOOK_FASTCALL NetSendMessageToPlayer(tNet_game_details* pNet_game, tNet_message* pMessage, tPlayer_ID pPlayer_id) {
    FillUpPacketTo(pPlayer_id);
    return C2_BY_PORT(NetSendMessageToPlayer)(pNet_game, pMessage, pPlayer_id);
}

/* 0x004a5e20: the same with a message that is repeated until the player confirms it. */
int C2_HOOK_FASTCALL NetGuaranteedSendMessageToPlayer(tNet_game_details* pNet_game, tNet_message* pMessage, undefined4 pPlayer, void* pNotifyFail) {
    FillUpPacketTo((tPlayer_ID)pPlayer);
    return C2_BY_PORT(NetGuaranteedSendMessageToPlayer)(pNet_game, pMessage, pPlayer, pNotifyFail);
}
