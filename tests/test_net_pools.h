/* Memory for network messages, for tests that build and send them without NetInitialise. */
#ifndef TEST_NET_POOLS_H
#define TEST_NET_POOLS_H

#include "network.h"

#include <stdlib.h>

/* Hands the message allocator small private pools (the game builds them in NetInitialise). */
static void SetUpNetMessagePools(void) {
    int i;

    gMessage_header_size = 0;
    gMin_messages = calloc(MIN_MESSAGES_CAPACITY, sizeof(tMin_message));
    gMid_messages = calloc(MID_MESSAGES_CAPACITY, sizeof(tMid_message));
    gMax_messages = calloc(MAX_MESSAGES_CAPACITY, sizeof(tMax_message));
    for (i = 0; i < MIN_MESSAGES_CAPACITY; i++) {
        ((tNet_message*)gMin_messages[i].buffer)->contents.raw.header.type = eNetMsg_none;
    }
    for (i = 0; i < MID_MESSAGES_CAPACITY; i++) {
        ((tNet_message*)gMid_messages[i].buffer)->contents.raw.header.type = eNetMsg_none;
    }
    for (i = 0; i < MAX_MESSAGES_CAPACITY; i++) {
        ((tNet_message*)gMax_messages[i].buffer)->contents.raw.header.type = eNetMsg_none;
    }
}

static void TearDownNetMessagePools(void) {
    free(gMin_messages);
    free(gMid_messages);
    free(gMax_messages);
    gMin_messages = NULL;
    gMid_messages = NULL;
    gMax_messages = NULL;
}

#endif
