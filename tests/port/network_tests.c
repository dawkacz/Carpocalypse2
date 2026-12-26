/* Tests for what the game's network messages need on today's machines (src/port/network): where they begin in the packet
 * that waits for a player. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "globvars.h"
#include "globvrpb.h"
#include "netgame.h"
#include "network.h"

#include "test_harness.h"
#include "test_net_pools.h"

#include <string.h>

/* A game of three players, without a network: packets that leave are gone. This computer is the first player. */
static void SetUpPlayers(void) {
    int i;

    SetUpNetMessagePools();
    memset(gNet_players, 0, 3 * sizeof(gNet_players[0]));
    for (i = 0; i < 3; i++) {
        gNet_players[i].ID = 100 + i;
    }
    gNumber_of_net_players = 3;
    gThis_net_player_index = 0;
    gLocal_net_ID = 100;
    gNet_mode = eNet_mode_none;
    gNext_guarantee = 0;
}

static void TearDownPlayers(void) {
    memset(gNet_players, 0, 3 * sizeof(gNet_players[0]));
    gNumber_of_net_players = 0;
    gNext_guarantee = 0;
    TearDownNetMessagePools();
}

/* The messages in the packet that waits for a player: goes from one to the next by their lengths, as whoever receives it
 * does. Checks that each one that is not a receipt number (type 5) begins at a multiple of 4, and that the last one ends
 * where the packet does. Returns how many there are, and their types in pTypes. */
static int ReadPacket(const tNet_game_player_info* pPlayer, int* pTypes) {
    const tNet_message* packet = pPlayer->field_0xcc;
    const tU8* message = (const tU8*)packet + 0x18;
    int i;

    for (i = 0; i < packet->header.field_0x14; i++, message += message[0]) {
        pTypes[i] = message[1];
        if (message[1] != 5) {
            ExpectInt("begins at a multiple of 4", (int)((uintptr_t)message % 4), 0);
        }
    }
    ExpectInt("the lengths fill the packet", (int)(message - (const tU8*)packet), packet->header.field_0x16);
    return i;
}

/* Invariant: messages of any length may follow each other, and each begins at a multiple of 4 (NetGetToPlayerContentsSize,
 * 0x004a5140). The original begins them at any even address, where a 32-bit phone ends the program over the first float. */
static void test_messages_begin_at_a_multiple_of_four(void) {
    static const int kTypes[] = { 0x08, 0x2d, 0x0d, 0x2d, 0x27, 0x09, 0x0e, 0x17 };
    static const int kOptions[] = { 0, 0, 0, 0, 0x4a, 0, 0, 0 };
    int types[8];
    int i;

    SetUpPlayers();
    for (i = 0; i < 8; i++) {
        tNet_message_chunk* message = NetGetToPlayerContents((tNet_message_type)kTypes[i], kOptions[i], 101);
        int length = NetGetContentsSize((tU8)kTypes[i], kOptions[i]);

        ExpectInt("as long as the original's", message->raw.header.size, length);
        memset((tU8*)message + 2, 0xee, length - 2); /* no message reaches into the next one */
    }
    ExpectInt("all in one packet", ReadPacket(&gNet_players[1], types), 8);
    for (i = 0; i < 8; i++) {
        ExpectInt("in this order", types[i], kTypes[i]);
    }
    ExpectPtr("nothing for the others", gNet_players[2].field_0xcc, NULL);
    TearDownPlayers();
}

/* Invariant: the same holds for messages that are built first and copied into the packet, once (NetSendMessageToPlayer,
 * 0x0049ef20) or until the player confirms them (NetGuaranteedSendMessageToPlayer, 0x004a5e20). */
static void test_copied_messages_too(void) {
    int types[6];
    int i;
    static const int kExpected[] = { 0x08, 0x0a, 0x08, 0x0a, 5, 0x08 };

    SetUpPlayers();
    NetGetToPlayerContents((tNet_message_type)0x08, 0, 102);
    NetSendMessageToPlayer(NULL, NetBuildMessage(0x0a, 0), 102);
    NetGetToPlayerContents((tNet_message_type)0x08, 0, 102);
    NetGuaranteedSendMessageToPlayer(NULL, NetBuildGuaranteedMessage(0x0a, 0), 102, NULL);
    NetGetToPlayerContents((tNet_message_type)0x08, 0, 102);
    ExpectInt("all in one packet", ReadPacket(&gNet_players[2], types), 6);
    for (i = 0; i < 6; i++) {
        ExpectInt("in this order", types[i], kExpected[i]);
    }
    TearDownPlayers();
}

/* Invariant: a message of 254 bytes cannot get longer, as its length is one byte. It leaves with its packet, and the next
 * one begins a new packet. */
static void test_longest_message(void) {
    int types[2];

    SetUpPlayers();
    NetGetToPlayerContents((tNet_message_type)0x10, 0xfe, 101);
    NetGetToPlayerContents((tNet_message_type)0x2d, 0, 101);
    ExpectInt("a packet of its own", ReadPacket(&gNet_players[1], types), 1);
    ExpectInt("for the next message", types[0], 0x2d);
    TearDownPlayers();
}

static const tC2_test g_tests[] = {
    C2_TEST(messages_begin_at_a_multiple_of_four),
    C2_TEST(copied_messages_too),
    C2_TEST(longest_message),
};

int main(int argc, char** argv) {
    return C2_RUN_TESTS("network", g_tests, argc, argv, NULL);
}
