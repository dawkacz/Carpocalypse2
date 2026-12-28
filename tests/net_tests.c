/* Network subsystem tests (network.c, netgame.c, win95net.c): wire-message layouts and sizes, guaranteed-message
 * building and ack handling, score sorting, player-list bookkeeping and the network car-state unpack, plus (on
 * 32-bit x86) the C-vs-asm bench of the network leaves (asm_net_leaves.c).
 * Runs without game data, a window or a renderer. The tests of what is sent (C2_TEST_SOCKETS, not on Windows) use two
 * sockets of this computer, and are skipped where there are none. */
#include "car.h"
#include "carpocalypse2_macros.h"
#include "drmem.h"
#include "globvars.h"
#include "globvrpb.h"
#include "netgame.h"
#include "network.h"
#include "opponent.h"
#include "platform.h"
#include "win95net.h"

#include "test_harness.h"
#include "test_net_pools.h"

#include <brender/brender.h>

#include <float.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef C2_TEST_SOCKETS
#include <SDL3/SDL.h>

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

extern int gSocket;                            /* sdl3_net.c */
extern bool gPerformanceCounterInitialized;    /* sdl3.c: false, and the clock stands still */
extern Uint64 gPerformanceCounterFrequency_ms; /* sdl3.c: ticks of the computer's clock in a millisecond of the game's */
extern int gINT_0068d968;                      /* network.c: the host has gone */
extern int gIn_net_service;
extern char* gMisc_strings[300];
#endif

/* Invariant: the packed ID is the big-endian composition of the four address bytes (the
 * GameID/PlayerID layout) and the local player ID is non-zero, deterministic and separates
 * instances by port and by salt when no local address is known. */
static void test_net_player_id(void) {
    static const tU8 node[6] = { 0x00, 0xa0, 0x24, 0x0f, 0x9f, 0xac };
    static const tU8 zero[4] = { 0, 0, 0, 0 };
    tU32 packed;
    tPlayer_ID a;
    tPlayer_ID b;

    packed = PDNetPackAddressBytes(&node[2]);
    ExpectInt("net pack node bytes 2..5", (int)packed, 0x240f9fac);
    ExpectInt("net pack zero", (int)PDNetPackAddressBytes(zero), 0);

    a = PDNetMakeLocalPlayerID(packed, 4000, 0x1234);
    ExpectInt("net id deterministic", (int)PDNetMakeLocalPlayerID(packed, 4000, 0x1234), (int)a);
    ExpectInt("net id ignores salt when address known", (int)PDNetMakeLocalPlayerID(packed, 4000, 0x9999), (int)a);
    b = PDNetMakeLocalPlayerID(packed, 4001, 0x1234);
    ExpectInt("net id differs by port", a != b, 1);
    a = PDNetMakeLocalPlayerID(0, 4000, 0x1234);
    b = PDNetMakeLocalPlayerID(0, 4000, 0x5678);
    ExpectInt("net id differs by salt without address", a != b, 1);
    ExpectInt("net id never zero", PDNetMakeLocalPlayerID(0, 0, 0) != 0, 1);
    ExpectInt("net id xor-to-zero guard", PDNetMakeLocalPlayerID(0x9e3779b1u, 1, 0), 1);
}

/* ---- network.c: wire sizes, guaranteed-message building and score sorting (WS-P3-E) ----
 * These routines are C2_NAKED: the game runs the C body, while the original asm only exists for the
 * matching build. The expectations below were read out of the original asm (the jump table at
 * 0x49f580 for NetGetContentsSize, the compare chains for the score sorts and for AddToGuaranteeList),
 * not out of the C. See also the C-vs-asm bench (test_asm_net_leaves, x86 only, needs asm_net_replay.c). */

extern int C2_HOOK_CDECL SortNetScoresAscending(const void* pFirst, const void* pSecond);
extern int C2_HOOK_CDECL SortNetScoresDescending(const void* pFirst, const void* pSecond);

typedef enum {
    NCS_CONST,       /* size is a constant */
    NCS_OPTION,      /* size is pOption */
    NCS_OPTION_PLUS, /* size is pOption + value */
    NCS_BY_OPTION,   /* type 0x1a: 0x18 / 0x24 / 0x3c for option 0 / 1 / 2 */
} tNcsKind;

/* Message type -> contents size, decoded from the original's jump table (CARMA2_HW 0x0049f580,
 * regenerable with the decoder in .agents/skills/carpocalypse2-port-verification). Types above 0x33 and
 * the holes (0x04, 0x0b, 0x30) take the default of 4. The result is then rounded up to even. */
static const struct {
    tNcsKind kind;
    int value;
} gNet_contents_size_table[0x34] = {
    /* 0x00 */ { NCS_CONST, 2 },
    /* 0x01 */ { NCS_CONST, 0x7c },
    /* 0x02 */ { NCS_CONST, 0xd8 },
    /* 0x03 */ { NCS_CONST, 0xe4 },
    /* 0x04 */ { NCS_CONST, 4 },
    /* 0x05 */ { NCS_OPTION_PLUS, 4 },
    /* 0x06 */ { NCS_CONST, 2 },
    /* 0x07 */ { NCS_CONST, 0xf8 },
    /* 0x08 */ { NCS_CONST, 2 },
    /* 0x09 */ { NCS_CONST, 2 },
    /* 0x0a */ { NCS_CONST, 8 },
    /* 0x0b */ { NCS_CONST, 4 },
    /* 0x0c */ { NCS_CONST, 0xf6 },
    /* 0x0d */ { NCS_CONST, 0x82 },
    /* 0x0e */ { NCS_CONST, 2 },
    /* 0x0f */ { NCS_CONST, 0x10 },
    /* 0x10 */ { NCS_OPTION, 0 },
    /* 0x11 */ { NCS_OPTION, 0 },
    /* 0x12 */ { NCS_CONST, 8 },
    /* 0x13 */ { NCS_CONST, 8 },
    /* 0x14 */ { NCS_CONST, 8 },
    /* 0x15 */ { NCS_CONST, 8 },
    /* 0x16 */ { NCS_CONST, 0x14 },
    /* 0x17 */ { NCS_CONST, 0xc },
    /* 0x18 */ { NCS_CONST, 0x38 },
    /* 0x19 */ { NCS_CONST, 0xc },
    /* 0x1a */ { NCS_BY_OPTION, 0 },
    /* 0x1b */ { NCS_CONST, 0x18 },
    /* 0x1c */ { NCS_CONST, 0x40 },
    /* 0x1d */ { NCS_CONST, 0x68 },
    /* 0x1e */ { NCS_CONST, 0x94 },
    /* 0x1f */ { NCS_CONST, 0x14 },
    /* 0x20 */ { NCS_CONST, 0x30 },
    /* 0x21 */ { NCS_CONST, 0x38 },
    /* 0x22 */ { NCS_CONST, 0x64 },
    /* 0x23 */ { NCS_CONST, 0xc },
    /* 0x24 */ { NCS_CONST, 0x30 },
    /* 0x25 */ { NCS_CONST, 0x30 },
    /* 0x26 */ { NCS_CONST, 0x10 },
    /* 0x27 */ { NCS_OPTION, 0 },
    /* 0x28 */ { NCS_CONST, 0x3c },
    /* 0x29 */ { NCS_OPTION, 0 },
    /* 0x2a */ { NCS_OPTION, 0 },
    /* 0x2b */ { NCS_CONST, 0xc },
    /* 0x2c */ { NCS_CONST, 8 },
    /* 0x2d */ { NCS_CONST, 0x14 },
    /* 0x2e */ { NCS_OPTION_PLUS, 0xc },
    /* 0x2f */ { NCS_CONST, 8 },
    /* 0x30 */ { NCS_CONST, 4 },
    /* 0x31 */ { NCS_OPTION, 0 },
    /* 0x32 */ { NCS_CONST, 0x20 },
    /* 0x33 */ { NCS_CONST, 0x1c },
};

/* Invariant: NetGetContentsSize matches the original's jump table for every message type and for
 * option values that exercise the "+ option" and odd-size rounding paths. The gameplay message
 * (type 0x1b) used to fall through to 4 bytes although SendGameplay* write 0x18 bytes of contents. */
static void test_net_get_contents_size_matches_jump_table(void) {
    static const int options[] = { 0, 1, 2, 6, 0x21 };
    int type;
    size_t o;
    char name[64];

    for (type = 0; type < 0x34; type++) {
        for (o = 0; o < sizeof(options) / sizeof(options[0]); o++) {
            int option = options[o];
            int want;

            switch (gNet_contents_size_table[type].kind) {
            case NCS_OPTION:
                want = option;
                break;
            case NCS_OPTION_PLUS:
                want = option + gNet_contents_size_table[type].value;
                break;
            case NCS_BY_OPTION:
                if (option > 2) {
                    continue; /* the original reads an uninitialised stack byte here */
                }
                want = option == 0 ? 0x18 : (option == 1 ? 0x24 : 0x3c);
                break;
            default:
                want = gNet_contents_size_table[type].value;
                break;
            }
            want += want & 1;
            snprintf(name, sizeof(name), "NetGetContentsSize(0x%02x, %d)", type, option);
            ExpectInt(name, NetGetContentsSize((tU8)type, option), want);
        }
    }
    ExpectInt("NetGetContentsSize(0x34) default", NetGetContentsSize(0x34, 0), 4);
    ExpectInt("NetGetContentsSize(0xff) default", NetGetContentsSize(0xff, 99), 4);
}

/* Invariant: a guaranteed message is "contents, then a type-5 trailer": the allocation covers the
 * header (0x18), the contents and the 4-byte trailer, the header carries the 0xff guarantee marker, and
 * the trailer sits straight after the contents. The five ints SendGameplay stores at message + 0x1c
 * .. 0x2f must fit inside the allocation (type 0x1b used to be sized 4, a heap overflow). */
static void test_net_build_guaranteed_message(void) {
    static const struct {
        tU8 type;
        int option;
        int contents;
    } cases[] = { { 0x1b, 0, 0x18 }, { 0x0c, 0, 0xf6 }, { 0x16, 0, 0x14 }, { 0x10, 40, 40 }, { 0x1a, 2, 0x3c } };
    size_t c;
    char name[64];

    SetUpNetMessagePools();
    for (c = 0; c < sizeof(cases) / sizeof(cases[0]); c++) {
        tNet_message* m = NetBuildGuaranteedMessage(cases[c].type, cases[c].option);
        tU8* contents;
        int total;

        snprintf(name, sizeof(name), "build type 0x%02x", cases[c].type);
        ExpectInt(name, m != NULL, 1);
        if (m == NULL) {
            continue;
        }
        contents = (tU8*)&m->contents;
        total = 0x18 + cases[c].contents + 4;
        ExpectInt("guarantee marker", m->header.field_0x14, 0xff);
        ExpectInt("total size", m->header.field_0x16, total);
        ExpectInt("contents size byte", contents[0], cases[c].contents);
        ExpectInt("contents type byte", contents[1], cases[c].type);
        ExpectInt("trailer size byte", contents[cases[c].contents], 4);
        ExpectInt("trailer type byte", contents[cases[c].contents + 1], 5);
    }

    /* The gameplay chunk's last int ends at message + 0x30, inside the 0x34 byte allocation. */
    {
        tNet_message* m = NetBuildGuaranteedMessage(0x1b, 0);

        ExpectInt("gameplay message holds its five ints", m != NULL && m->header.field_0x16 >= 0x30, 1);
        if (m != NULL) {
            ExpectInt("gameplay total size", m->header.field_0x16, 0x34);
        }
    }
    TearDownNetMessagePools();
}

/* Invariant: both sorts put players still in the game before those who left, and break score ties by
 * last_score_index (the first player to reach the score wins). Left players order by out_of_game.
 * Ascending sorts by score up, descending by score down. */
static void test_net_sort_net_scores(void) {
    struct {
        int player_index;
        int score;
        int out_of_game;
    } e[6];
    int i;
    int saved_index[12];

    for (i = 0; i < 12; i++) {
        saved_index[i] = gNet_players[i].last_score_index;
        gNet_players[i].last_score_index = 100 - i;
    }
    /* [0] in game, score 5 ; [1] in game, score 9 ; [2] in game, score 5 (same as [0]) ;
     * [3] left at 10 ; [4] left at 20 ; [5] in game, score -3 */
    e[0].player_index = 0; e[0].score = 5;  e[0].out_of_game = 0;
    e[1].player_index = 1; e[1].score = 9;  e[1].out_of_game = 0;
    e[2].player_index = 2; e[2].score = 5;  e[2].out_of_game = 0;
    e[3].player_index = 3; e[3].score = 50; e[3].out_of_game = 10;
    e[4].player_index = 4; e[4].score = 60; e[4].out_of_game = 20;
    e[5].player_index = 5; e[5].score = -3; e[5].out_of_game = 0;

    ExpectInt("asc: lower score first", SortNetScoresAscending(&e[5], &e[0]) < 0, 1);
    ExpectInt("asc: higher score last", SortNetScoresAscending(&e[1], &e[0]) > 0, 1);
    ExpectInt("desc: higher score first", SortNetScoresDescending(&e[1], &e[0]) < 0, 1);
    ExpectInt("desc: lower score last", SortNetScoresDescending(&e[5], &e[0]) > 0, 1);
    ExpectInt("asc: score 5 tie by last_score_index (0 has the larger index)", SortNetScoresAscending(&e[0], &e[2]),
        gNet_players[0].last_score_index - gNet_players[2].last_score_index);
    ExpectInt("desc: same tie rule", SortNetScoresDescending(&e[0], &e[2]),
        gNet_players[0].last_score_index - gNet_players[2].last_score_index);
    ExpectInt("asc: in game before left", SortNetScoresAscending(&e[1], &e[3]), -2147483647);
    ExpectInt("asc: left after in game", SortNetScoresAscending(&e[3], &e[1]), 0x7fffffff);
    ExpectInt("desc: in game before left", SortNetScoresDescending(&e[1], &e[3]), -2147483647);
    ExpectInt("desc: left after in game", SortNetScoresDescending(&e[3], &e[1]), 0x7fffffff);
    ExpectInt("both left: earlier departure first", SortNetScoresAscending(&e[3], &e[4]), -10);
    ExpectInt("both left: same for descending", SortNetScoresDescending(&e[4], &e[3]), 10);

    qsort(e, 6, sizeof(e[0]), SortNetScoresDescending);
    ExpectInt("desc order [0] best", e[0].player_index, 1);
    ExpectInt("desc order [3] lowest in game", e[3].player_index, 5);
    ExpectInt("desc order [4] first to leave", e[4].player_index, 3);
    ExpectInt("desc order [5] last to leave", e[5].player_index, 4);
    qsort(e, 6, sizeof(e[0]), SortNetScoresAscending);
    ExpectInt("asc order [0] lowest", e[0].player_index, 5);
    ExpectInt("asc order [3] best in game", e[3].player_index, 1);
    ExpectInt("asc order [4] first to leave", e[4].player_index, 3);

    for (i = 0; i < 12; i++) {
        gNet_players[i].last_score_index = saved_index[i];
    }
}

/* Invariant: AddToGuaranteeList stamps the guarantee number after the message contents, numbers
 * entries from 1 (0 is skipped when the counter wraps), copies the 14-byte transport address, and when the
 * list is full it recycles the oldest 10 entries plus any run of entries sharing the tenth's message,
 * shifting the rest down. The recycled messages are marked free (type 0xff). */
static void test_net_add_to_guarantee_list(void) {
    static const tU8 address[14] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 };
    tNet_message* a;
    tNet_message* many[40];
    tGuaranteed_message saved[200];
    int saved_next = gNext_guarantee;
    tU16 saved_number = gGuarantee_number;
    int i;

    memcpy(saved, gGuarantee_list, sizeof(saved));
    SetUpNetMessagePools();

    gNext_guarantee = 0;
    gGuarantee_number = 0xffff;
    a = NetBuildGuaranteedMessage(0x0c, 0);
    AddToGuaranteeList(a, (void*)address, 77, NULL);
    ExpectInt("entry added", gNext_guarantee, 1);
    ExpectPtr("entry message", gGuarantee_list[0].message, a);
    ExpectInt("entry number stored after contents",
        *(tU16*)((tU8*)&a->contents + ((tU8*)&a->contents)[0] + 2), 0xffff);
    ExpectInt("entry number field", gGuarantee_list[0].field_0x2c, 0xffff);
    ExpectInt("counter wraps past 0 to 1", gGuarantee_number, 1);
    ExpectInt("entry resend period", (int)gGuarantee_list[0].resend_period, 100);
    ExpectInt("entry resend time is send + 100", (int)(gGuarantee_list[0].next_resend_time - gGuarantee_list[0].send_time), 100);
    ExpectInt("entry has address", gGuarantee_list[0].field_0x30, 1);
    ExpectInt("entry address copied", memcmp(gGuarantee_list[0].pd_address, address, 14), 0);
    ExpectInt("entry local id", (int)gGuarantee_list[0].local_id, 77);
    ExpectInt("entry not yet received", (int)gGuarantee_list[0].recieved, 0);

    AddToGuaranteeList(NetBuildGuaranteedMessage(0x0c, 0), NULL, 5, NULL);
    ExpectInt("second entry added", gNext_guarantee, 2);
    ExpectInt("second entry has no address", gGuarantee_list[1].field_0x30, 0);
    ExpectInt("second entry number", gGuarantee_list[1].field_0x2c, 1);

    /* Full list, all messages distinct: the oldest 10 are recycled. */
    for (i = 0; i < 40; i++) {
        many[i] = NetBuildGuaranteedMessage(0x0c, 0);
    }
    memset(gGuarantee_list, 0, sizeof(gGuarantee_list));
    for (i = 0; i < 200; i++) {
        gGuarantee_list[i].message = many[i % 40];
        gGuarantee_list[i].field_0x2c = (undefined2)(1000 + i);
    }
    /* Make every entry's message distinct from its neighbours (i % 40 differs for adjacent i). */
    gNext_guarantee = 200;
    {
        tNet_message* last = NetBuildGuaranteedMessage(0x0c, 0);

        AddToGuaranteeList(last, NULL, 9, NULL);
        ExpectInt("full list: 10 recycled, 1 added", gNext_guarantee, 191);
        for (i = 0; i < 10; i++) {
            ExpectInt("full list: recycled message is marked free", ((tU8*)&many[i]->contents)[1], eNetMsg_none);
        }
        ExpectInt("full list: survivor message untouched", ((tU8*)&many[10]->contents)[1], 0x0c);
        ExpectInt("full list: entry 10 moved to front", gGuarantee_list[0].field_0x2c, 1010);
        ExpectPtr("full list: new entry last", gGuarantee_list[190].message, last);
    }
    {
        /* Entries 9..13 share one message: all of them go (the run is consumed up to its last element). */
        tNet_message* shared = many[0];
        tNet_message* tenth;

        memset(gGuarantee_list, 0, sizeof(gGuarantee_list));
        for (i = 0; i < 200; i++) {
            gGuarantee_list[i].message = many[1 + (i % 39)];
            gGuarantee_list[i].field_0x2c = (undefined2)(2000 + i);
        }
        for (i = 9; i <= 13; i++) {
            gGuarantee_list[i].message = shared;
        }
        gNext_guarantee = 200;
        tenth = NetBuildGuaranteedMessage(0x0c, 0);
        AddToGuaranteeList(tenth, NULL, 9, NULL);
        ExpectInt("shared-message run recycled with the oldest ten", gNext_guarantee, 200 - 14 + 1);
        ExpectInt("shared-message run: next survivor moved to front", gGuarantee_list[0].field_0x2c, 2014);
    }
    {
        /* Every entry shares a message: the whole list goes, and the scan must not read past entry 199. */
        tNet_message* only = NetBuildGuaranteedMessage(0x0c, 0);
        tNet_message* fresh;

        for (i = 0; i < 200; i++) {
            gGuarantee_list[i].message = only;
        }
        gNext_guarantee = 200;
        fresh = NetBuildGuaranteedMessage(0x0c, 0);
        AddToGuaranteeList(fresh, NULL, 9, NULL);
        ExpectInt("all-shared list is emptied then refilled", gNext_guarantee, 1);
        ExpectPtr("all-shared list new entry", gGuarantee_list[0].message, fresh);
    }

    memcpy(gGuarantee_list, saved, sizeof(saved));
    gNext_guarantee = saved_next;
    gGuarantee_number = saved_number;
    TearDownNetMessagePools();
}

#if defined(_M_IX86) && defined(C2_HAVE_ASM_NET_LEAVES)
/* ---- C-vs-asm bench for the network leaves (asm_net_leaves.c from regen_asm_net_leaves.sh) ----
 * NOT RUN in CI: needs an x86 MSVC build and the original CARMA2_HW.EXE to generate asm_net_leaves.c. The portable
 * companion tests above run everywhere. */
extern int ASM_RelocateJumpTables(void);
extern int CALL_ASM_NetGetContentsSize(int pType, int pOption);
extern int CALL_ASM_SortNetScoresAscending(int pUnused1, int pUnused2, const void* pFirst, const void* pSecond);
extern int CALL_ASM_SortNetScoresDescending(int pUnused1, int pUnused2, const void* pFirst, const void* pSecond);

/* Invariant: the C NetGetContentsSize returns exactly the original's size for every message type and
 * option, and both score comparators return the original's value (not just its sign) for random
 * in-game / left-the-game mixes. */
static void test_asm_net_leaves(void) {
    static const int options[] = { 0, 1, 2, 3, 4, 5, 9, 100 };
    typedef struct {
        int player_index;
        int score;
        int out_of_game;
    } tEntry;
    int type;
    int o;
    int i;
    int saved_index[12];

    ExpectInt("jump tables relocated", ASM_RelocateJumpTables(), 0);

    for (type = 0; type <= 0x33; type++) {
        for (o = 0; o < (int)(sizeof(options) / sizeof(options[0])); o++) {
            int option = options[o];
            char name[48];

            /* option arms of 0x1a only define 0..2 (the original aborts otherwise) */
            if (type == 0x1a && option > 2) {
                continue;
            }
            snprintf(name, sizeof(name), "NetGetContentsSize(0x%x, %d)", type, option);
            ExpectInt(name, NetGetContentsSize((tU8)type, option), CALL_ASM_NetGetContentsSize(type, option));
        }
    }

    for (i = 0; i < 12; i++) {
        saved_index[i] = gNet_players[i].last_score_index;
        gNet_players[i].last_score_index = (i * 7) % 5;
    }
    srand(99);
    for (i = 0; i < 20000; i++) {
        tEntry a;
        tEntry b;

        a.player_index = rand() % 12;
        b.player_index = rand() % 12;
        a.score = rand() % 7 - 3;
        b.score = rand() % 7 - 3;
        a.out_of_game = (rand() % 3 == 0) ? rand() % 5 + 1 : 0;
        b.out_of_game = (rand() % 3 == 0) ? rand() % 5 + 1 : 0;
        ExpectInt("SortNetScoresAscending", SortNetScoresAscending(&a, &b), CALL_ASM_SortNetScoresAscending(0, 0, &a, &b));
        ExpectInt("SortNetScoresDescending", SortNetScoresDescending(&a, &b), CALL_ASM_SortNetScoresDescending(0, 0, &a, &b));
    }
    for (i = 0; i < 12; i++) {
        gNet_players[i].last_score_index = saved_index[i];
    }
}

#endif

/* Allocates a zeroed tCar_spec (6500 bytes on x86; larger on x64, where the pointer members widen). */
static tCar_spec* NewCar(void) {
    tCar_spec* car = (tCar_spec*)calloc(1, sizeof(tCar_spec));

    ExpectTrue("allocated car spec", car != NULL);
    return car;
}

/* Regression: NetPlayersChanged scrubbed a leaver's car out of the survivors' "who hit whom" links through raw
 * x86 offsets (+0x1560/0x1564/0xc8/0x13ec/0x13f0). Those are pointers, so on x64 the offsets hit the wrong
 * fields. Invariant: exactly the five links equal to the removed car are cleared, every other pointer survives
 * whole (the survivor pointers are > 32 bits on x64 so any truncation would show). */
static void test_net_clear_car_references(void) {
    tCar_spec* survivor = NewCar();
    tCar_spec* removed = NewCar();
    tCar_spec* third = NewCar();

    if (survivor == NULL || removed == NULL || third == NULL) {
        return;
    }
    survivor->last_person_to_hit_us = removed;
    survivor->last_person_we_hit = removed;
    survivor->field_0xc8 = (undefined*)removed;
    survivor->last_hit_by = removed;
    survivor->field_0x13f0 = (undefined*)removed;
    NetClearCarReferencesTo(survivor, removed);
    ExpectPtr("last_person_to_hit_us cleared", survivor->last_person_to_hit_us, NULL);
    ExpectPtr("last_person_we_hit cleared", survivor->last_person_we_hit, NULL);
    ExpectPtr("field_0xc8 cleared", survivor->field_0xc8, NULL);
    ExpectPtr("last_hit_by cleared", survivor->last_hit_by, NULL);
    ExpectPtr("field_0x13f0 cleared", survivor->field_0x13f0, NULL);

    survivor->last_person_to_hit_us = third;
    survivor->last_person_we_hit = third;
    survivor->field_0xc8 = (undefined*)third;
    survivor->last_hit_by = third;
    survivor->field_0x13f0 = (undefined*)third;
    survivor->collision_info = (tPhysics_object*)C2TestHighPointer(3);
    NetClearCarReferencesTo(survivor, removed);
    ExpectPtr("link to another car kept (to_hit_us)", survivor->last_person_to_hit_us, third);
    ExpectPtr("link to another car kept (we_hit)", survivor->last_person_we_hit, third);
    ExpectPtr("link to another car kept (0xc8)", survivor->field_0xc8, (undefined*)third);
    ExpectPtr("link to another car kept (hit_by)", survivor->last_hit_by, third);
    ExpectPtr("link to another car kept (0x13f0)", survivor->field_0x13f0, (undefined*)third);
    ExpectPtr("unrelated pointer member untouched", survivor->collision_info, C2TestHighPointer(3));

    survivor->last_hit_by = removed;
    NetClearCarReferencesTo(survivor, removed);
    ExpectPtr("a single matching link is cleared alone", survivor->last_hit_by, NULL);
    ExpectPtr("its neighbours are untouched", survivor->last_person_we_hit, third);
    NetClearCarReferencesTo(NULL, removed);

#if UINTPTR_MAX == 0xffffffffu
    ExpectInt("tCar_spec size", (int)sizeof(tCar_spec), 0x1964);
    ExpectInt("last_person_to_hit_us offset", (int)offsetof(tCar_spec, last_person_to_hit_us), 0x1560);
    ExpectInt("last_person_we_hit offset", (int)offsetof(tCar_spec, last_person_we_hit), 0x1564);
    ExpectInt("field_0xc8 offset", (int)offsetof(tCar_spec, field_0xc8), 0xc8);
    ExpectInt("last_hit_by offset", (int)offsetof(tCar_spec, last_hit_by), 0x13ec);
    ExpectInt("field_0x13f0 offset", (int)offsetof(tCar_spec, field_0x13f0), 0x13f0);
    ExpectInt("invulnerable_no_damage offset", (int)offsetof(tCar_spec, invulnerable_no_damage), 0x1b8);
    ExpectInt("invulnerable_no_wastage offset", (int)offsetof(tCar_spec, invulnerable_no_wastage), 0x1bc);
    ExpectInt("power_up_levels offset", (int)offsetof(tCar_spec, power_up_levels), 0x18a8);
    ExpectInt("power_up_slots offset", (int)offsetof(tCar_spec, power_up_slots), 0x18b4);
    ExpectInt("tNet_game_player_info size", (int)sizeof(tNet_game_player_info), 0xd4);
#endif
    free(survivor);
    free(removed);
    free(third);
}

/* Regression: the player-info record crosses the wire as its 0xd4-byte 32-bit memory image. On x64 sizeof() is
 * larger, so copying whole structs overran the wire slot and shifted every following record. Invariant: the wire
 * helpers touch exactly NET_PLAYER_INFO_WIRE_SIZE bytes, carry the id at wire offset 0xd0, never transmit the
 * pointer members, and a round trip preserves every pointer-free field. */
static void test_net_player_info_wire(void) {
    tNet_game_player_info src;
    tNet_game_player_info dst;
    tU8 wire[NET_PLAYER_INFO_WIRE_SIZE + 16];
    tU32 wire_id;

    memset(&src, 0, sizeof(src));
    src.ID = 0x1234;
    strcpy(src.player_name, "wire player");
    src.player_status = (tPlayer_status)3;
    src.car_index = 17;
    src.score2 = -42;
    src.credits = 9000;
    src.next_car_index = 5;
    src.field_0xd0 = 0x5a5a;
    src.car = (tCar_spec*)C2TestHighPointer(1);
    src.field_0xcc = (tNet_message*)C2TestHighPointer(2);

    memset(wire, 0xee, sizeof(wire));
    NetPlayerInfoToWire(wire, &src);
    ExpectTrue("slot after the record is untouched", wire[NET_PLAYER_INFO_WIRE_SIZE] == 0xee && wire[sizeof(wire) - 1] == 0xee);
    ExpectTrue("sender's pointer members are never transmitted", memchr(wire, 0x7f, NET_PLAYER_INFO_WIRE_SIZE) == NULL);
    memcpy(&wire_id, wire + NET_PLAYER_INFO_WIRE_ID_OFFSET, sizeof(wire_id));
    ExpectInt("id travels at the 32-bit offset 0xd0", (int)wire_id, 0x5a5a);

    memset(&dst, 0xcc, sizeof(dst));
    NetPlayerInfoFromWire(&dst, wire);
    ExpectInt("ID round trips", (int)dst.ID, 0x1234);
    ExpectTrue("name round trips", strcmp(dst.player_name, "wire player") == 0);
    ExpectInt("status round trips", (int)dst.player_status, 3);
    ExpectInt("car_index round trips", dst.car_index, 17);
    ExpectInt("score2 round trips", dst.score2, -42);
    ExpectInt("credits round trips", dst.credits, 9000);
    ExpectInt("next_car_index round trips", dst.next_car_index, 5);
    ExpectInt("field_0xd0 round trips", (int)dst.field_0xd0, 0x5a5a);
    ExpectPtr("car pointer is rebound locally, not received", dst.car, NULL);
    ExpectPtr("message stack pointer is not received", dst.field_0xcc, NULL);

#if UINTPTR_MAX == 0xffffffffu
    ExpectInt("record size is the wire size on x86", (int)sizeof(tNet_game_player_info), NET_PLAYER_INFO_WIRE_SIZE);
    ExpectInt("car offset", (int)offsetof(tNet_game_player_info, car), 0xc8);
    ExpectInt("field_0xcc offset", (int)offsetof(tNet_game_player_info, field_0xcc), 0xcc);
    ExpectInt("field_0xd0 offset", (int)offsetof(tNet_game_player_info, field_0xd0), 0xd0);
#endif
}

static tNet_game_details g_test_net_game;

/* Allocates the three message pools exactly as NetInitialise does, minus the platform bring-up. */
static void NetTestInitMessagePools(void) {
    int i;

    gMessage_header_size = 0;
    gMin_messages = (tMin_message*)calloc(200, sizeof(tMin_message));
    gMid_messages = (tMid_message*)calloc(200, sizeof(tMid_message));
    gMax_messages = (tMax_message*)calloc(200, sizeof(tMax_message));
    for (i = 0; i < 200; i++) {
        ((tNet_message*)&gMin_messages[i])->contents.raw.header.type = eNetMsg_none;
        ((tNet_message*)&gMid_messages[i])->contents.raw.header.type = eNetMsg_none;
        ((tNet_message*)&gMax_messages[i])->contents.raw.header.type = eNetMsg_none;
    }
    gNext_guarantee = 0;
}

static void NetTestFreeMessagePools(void) {
    free(gMin_messages);
    free(gMid_messages);
    free(gMax_messages);
    gMin_messages = NULL;
    gMid_messages = NULL;
    gMax_messages = NULL;
}

/* Returns the guarantee-list slot that holds pMessage, or -1. */
static int FindGuarantee(const tNet_message* pMessage) {
    int i;

    for (i = 0; i < gNext_guarantee; i++) {
        if (gGuarantee_list[i].message == pMessage) {
            return i;
        }
    }
    return -1;
}

/* Regression: the pNotifyFail callback pointer of NetGuaranteedSendMessageToPlayer / ToHost / ToAllPlayers
 * travelled through 32-bit parameters (and an int cast) and was truncated on x64 before reaching the guarantee
 * list, so a failed send would call a garbage address. Invariant: the pointer stored with the queued guaranteed
 * message is bit-identical to the one passed in. */
static void test_net_guaranteed_send_notify_fail(void) {
    tNet_message* message;
    int slot;
    void* notify = C2TestHighPointer(40);
    tNet_message* stack;
    int err;

    NetTestInitMessagePools();
    memset(gNet_players, 0, sizeof(gNet_players));
    gNumber_of_net_players = 3;
    gThis_net_player_index = 1;
    gLocal_net_ID = 0x100;
    gNet_players[0].ID = 0x200;
    gNet_players[1].ID = 0x100;
    gNet_players[2].ID = 0x300;
    gCurrent_net_game = &g_test_net_game;

    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_5, 0);
    ExpectTrue("guaranteed message built", message != NULL);
    if (message == NULL) {
        NetTestFreeMessagePools();
        return;
    }
    err = NetGuaranteedSendMessageToPlayer(&g_test_net_game, message, 0x300, notify);
    ExpectInt("send to a known remote player succeeds", err, 0);
    slot = FindGuarantee(message);
    ExpectTrue("message queued for resend", slot >= 0);
    if (slot >= 0) {
        ExpectPtr("notify-fail pointer kept whole (player)", (void*)gGuarantee_list[slot].NotifyFail, notify);
        ExpectInt("guarantee targets the player", (int)gGuarantee_list[slot].local_id, 0x300);
    }
    stack = gNet_players[2].field_0xcc;
    ExpectTrue("message stacked for the player", stack != NULL);
    ExpectInt("unknown player id is refused", NetGuaranteedSendMessageToPlayer(&g_test_net_game, message, 0x999, notify), -1);

    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_5, 0);
    if (message != NULL) {
        notify = C2TestHighPointer(41);
        gNet_players[0].ID = 0x200;
        gCurrent_net_game->host_ID = 0x200;
        NetGuaranteedSendMessageToHost(&g_test_net_game, message, notify);
        slot = FindGuarantee(message);
        ExpectTrue("host message queued", slot >= 0);
        if (slot >= 0) {
            ExpectPtr("notify-fail pointer kept whole (host)", (void*)gGuarantee_list[slot].NotifyFail, notify);
        }
    }

    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_5, 0);
    if (message != NULL) {
        notify = C2TestHighPointer(42);
        NetGuaranteedSendMessageToAllPlayers(&g_test_net_game, message, notify);
        slot = FindGuarantee(message);
        ExpectTrue("broadcast message queued", slot >= 0);
        if (slot >= 0) {
            ExpectPtr("notify-fail pointer kept whole (all players)", (void*)gGuarantee_list[slot].NotifyFail, notify);
        }
    }

    ExpectInt("pool capacity matches sizeof(tMin_message)", NET_MIN_MESSAGE_CAPACITY, (int)sizeof(tMin_message) - 4);
    ExpectInt("pool capacity matches sizeof(tMid_message)", NET_MID_MESSAGE_CAPACITY, (int)sizeof(tMid_message) - 4);
    ExpectInt("pool capacity matches sizeof(tMax_message)", NET_MAX_MESSAGE_CAPACITY, (int)sizeof(tMax_message) - 4);

    NetTestFreeMessagePools();
    gCurrent_net_game = NULL;
    gNumber_of_net_players = 0;
}

/* Puts one message for the player with pPlayer_id on the stack that waits to be sent. */
static void NetTestStackMessage(tPlayer_ID pPlayer_id) {
    ExpectTrue("a message can be stacked", NetGetToPlayerContents(eNet_message_chunk_type_5, 0, pPlayer_id) != NULL);
}

/* NetService sends the stacked messages five times a second in a race, as the original does: NetSendMessageStacks
 * notes when it last did (0x0049fcf0). Invariant: a message that is stacked right after that waits for the next turn.
 * Regression: the port did not note the time, so it sent a packet per frame. */
static void test_net_stacks_wait_for_their_turn(void) {
    tU32 before;
    int i;

    PDInitTimer();
    NetTestInitMessagePools();
    memset(gNet_players, 0, sizeof(gNet_players));
    gNumber_of_net_players = 3;
    gThis_net_player_index = 1;
    gLocal_net_ID = 0x100;
    before = PDGetTotalTime();
    for (i = 0; i < 3; i++) {
        gNet_players[i].ID = 0x200 + i;
        gNet_players[i].last_heard_from_him = before;
    }
    gCurrent_net_game = &g_test_net_game;
    gNet_mode = eNet_mode_client;
    gNet_service_disable = 0;
    gIn_net_service = 0;
    gLast_status_broadcast = before;
    gProgram_state.racing = 1;

    NetTestStackMessage(0x200);
    NetTestStackMessage(0x202);
    gLast_flush_message = before - 201;
    NetService(1);
    ExpectPtr("the first player's stack is sent", gNet_players[0].field_0xcc, NULL);
    ExpectPtr("the third player's stack is sent", gNet_players[2].field_0xcc, NULL);
    ExpectTrue("the time of it is noted", gLast_flush_message - before <= PDGetTotalTime() - before);

    NetTestStackMessage(0x200);
    gLast_flush_message = PDGetTotalTime() + 1000;
    NetService(1);
    ExpectTrue("the next message waits for its turn", gNet_players[0].field_0xcc != NULL);

    gProgram_state.racing = 0;
    NetService(1);
    ExpectPtr("nothing waits outside a race", gNet_players[0].field_0xcc, NULL);

    NetTestFreeMessagePools();
    memset(gNet_players, 0, sizeof(gNet_players));
    gNumber_of_net_players = 0;
    gNet_mode = eNet_mode_none;
    gCurrent_net_game = NULL;
}

/* NetPlayersChanged with an unchanged roster: every record the host sends is matched to the known player by id,
 * the per-player state (including the car pointer) is carried over, and the table is replaced with a copy of the
 * whole array. Invariant: with sizeof(tNet_game_player_info) differing on x64, record N must still land at
 * gNet_players[N] and the car pointers must survive untruncated. */
static void test_net_players_changed_same_roster(void) {
    tNet_game_player_info incoming[3];
    int i;

    memset(gNet_players, 0, sizeof(gNet_players));
    memset(incoming, 0, sizeof(incoming));
    gCurrent_net_game = &g_test_net_game;
    g_test_net_game.type = (tNet_game_type)1;
    gNet_mode = eNet_mode_host;
    for (i = 0; i < 3; i++) {
        gNet_players[i].ID = 0x10 + i;
        gNet_players[i].car = (tCar_spec*)C2TestHighPointer(60 + i);
        gNet_players[i].car_index = 100 + i;
        gNet_players[i].score2 = 1000 + i;
        gNet_players[i].credits = 2000 + i;
        gNet_players[i].wasted = 3 + i;
        gNet_players[i].next_car_index = 50 + i;
        gNet_players[i].player_status = (tPlayer_status)(2 + i);
        incoming[i].ID = 0x10 + i;
        incoming[i].car_index = -1;
        incoming[i].score2 = -1;
        incoming[i].player_status = (tPlayer_status)0;
        strcpy(incoming[i].player_name, i == 0 ? "a" : i == 1 ? "b" : "c");
    }
    gNumber_of_net_players = 3;

    NetPlayersChanged(3, incoming);

    ExpectInt("player count kept", gNumber_of_net_players, 3);
    for (i = 0; i < 3; i++) {
        ExpectInt("id in place", (int)gNet_players[i].ID, 0x10 + i);
        ExpectPtr("car pointer carried over whole", gNet_players[i].car, C2TestHighPointer(60 + i));
        ExpectInt("car_index carried over", gNet_players[i].car_index, 100 + i);
        ExpectInt("score2 carried over", gNet_players[i].score2, 1000 + i);
        ExpectInt("credits carried over", gNet_players[i].credits, 2000 + i);
        ExpectInt("wasted carried over", gNet_players[i].wasted, 3 + i);
        ExpectInt("next_car_index carried over", gNet_players[i].next_car_index, 50 + i);
        ExpectInt("status carried over", (int)gNet_players[i].player_status, 2 + i);
    }
    ExpectTrue("incoming names copied record by record",
        strcmp(gNet_players[0].player_name, "a") == 0 && strcmp(gNet_players[1].player_name, "b") == 0 && strcmp(gNet_players[2].player_name, "c") == 0);
    ExpectInt("service re-enabled on return", gNet_service_disable, 0);
    memset(gNet_players, 0, sizeof(gNet_players));
    gNumber_of_net_players = 0;
    gCurrent_net_game = NULL;
    gNet_mode = eNet_mode_none;
}

/* Regression: the "race board" (GetCarSpec for net players, GetRaceLeader, CalcPlayerScores, ViewOpponent, the
 * net leader camera) was read through a tRace_board_entry view starting at gNet_players[0].last_score_index.
 * On x64 that view put car 56 bytes past last_score_index while gNet_players[i].car is 52 bytes past it, so
 * every race-board car read returned half of car glued to half of field_0xcc. Invariant: those readers return
 * exactly gNet_players[i].car (full pointer) and rank by gNet_players[i].last_score_index. */
static void test_race_board_reads_net_players(void) {
    int i;

    memset(gNet_players, 0, sizeof(gNet_players));
    for (i = 0; i < 4; i++) {
        gNet_players[i].car = (tCar_spec*)C2TestHighPointer(80 + i);
        /* Poison the neighbour a misaligned read would have pulled bytes from. */
        gNet_players[i].field_0xcc = (tNet_message*)C2TestHighPointer(90 + i);
    }
    gNet_players[0].last_score_index = 5;
    gNet_players[1].last_score_index = 3;
    gNet_players[2].last_score_index = 1;
    gNet_players[3].last_score_index = 4;
    gNumber_of_net_players = 4;
    gThis_net_player_index = 1;

    /* Net-player vehicle indices skip the local player: 0 -> player 0, 1 -> player 2, 2 -> player 3. */
    ExpectPtr("GetCarSpec net 0", GetCarSpec(eVehicle_net_player, 0), C2TestHighPointer(80));
    ExpectPtr("GetCarSpec net 1 skips self", GetCarSpec(eVehicle_net_player, 1), C2TestHighPointer(82));
    ExpectPtr("GetCarSpec net 2", GetCarSpec(eVehicle_net_player, 2), C2TestHighPointer(83));

    gCurrent_net_game = &g_test_net_game;
    g_test_net_game.type = eNet_game_type_fight_to_death;
    gIt_or_fox = -1;
    ExpectPtr("leader is lowest meter", GetRaceLeader(), C2TestHighPointer(82));
    g_test_net_game.type = eNet_game_type_foxy;
    gIt_or_fox = 3;
    ExpectPtr("foxy leader is the fox", GetRaceLeader(), C2TestHighPointer(83));

    memset(gNet_players, 0, sizeof(gNet_players));
    gNumber_of_net_players = 0;
    gThis_net_player_index = 0;
    gIt_or_fox = -1;
    gCurrent_net_game = NULL;
}

/* Regression: FUN_00498ab0 copied the compressed physics state to tPhysics_object+0x260/0x294/0x2fc/0x481/0x484/
 * 0x48c by raw offset. tPhysics_object starts with pointers, so on x64 those offsets land in other fields.
 * Invariant: the fields are addressed by name and the 0x34-byte run starting at field_0x260 is contiguous up to
 * field_0x294 on every pointer width; flags 8/2/4 select the optional blocks. */
static void test_net_car_physics_state_unpack(void) {
    tCar_spec* car = NewCar();
    tPhysics_object* phys = (tPhysics_object*)calloc(1, sizeof(tPhysics_object));
    tU8 src[0x34 + 0xc + 16 + 3 + 8 + 8];
    tU8* p;
    float f[4] = { 1.5f, -2.5f, 3.25f, 4.0f };
    int i;

    ExpectInt("physics state run is 0x34 bytes", (int)(offsetof(tPhysics_object, field_0x294) - offsetof(tPhysics_object, field_0x260)), NET_CAR_PHYS_STATE_SIZE);
    ExpectInt("flags byte is the 0x32nd byte of the run", (int)(offsetof(tPhysics_object, field_0x292) - offsetof(tPhysics_object, field_0x260)), 0x32);
    ExpectInt("message_time is the 8th byte of the run", (int)(offsetof(tPhysics_object, message_time) - offsetof(tPhysics_object, field_0x260)), 8);
    if (car == NULL || phys == NULL) {
        free(car);
        free(phys);
        return;
    }
    car->collision_info = phys;

    memset(src, 0, sizeof(src));
    for (i = 0; i < 0x34; i++) {
        src[i] = (tU8)(0x40 + i);
    }
    src[0x32] = 8 | 2 | 4;
    p = src + 0x34;
    p[0] = 0x01; /* network data type 1: 0xc bytes, no continuation */
    for (i = 1; i < 0xc; i++) {
        p[i] = (tU8)(0x90 + i);
    }
    p += 0xc;
    memcpy(p, f, sizeof(f));
    p += sizeof(f);
    p[0] = 0x77;
    p[1] = 0x34;
    p[2] = 0x12;
    p += 3;
    for (i = 0; i < 8; i++) {
        p[i] = (tU8)(0xa0 + i);
    }

    for (i = 0; i < 4; i++) {
        phys->field_0x48c[i] = 99.f;
    }
    FUN_00498ab0(car, src);
    ExpectInt("flags byte lands in field_0x292", phys->field_0x292, 8 | 2 | 4);
    ExpectInt("message_time lands in place", (int)phys->message_time, 0x48 | 0x49 << 8 | 0x4a << 16 | 0x4b << 24);
    ExpectInt("first run byte lands in field_0x260", *(tU8*)&phys->field_0x260, 0x40);
    ExpectInt("network data lands in field_0x294", (int)*(tU8*)&phys->field_0x294, 0x01);
    for (i = 0; i < 4; i++) {
        ExpectNear("field_0x48c unpacked", phys->field_0x48c[i], f[i], 0.0);
    }
    ExpectInt("field_0x481 unpacked", phys->field_0x481, 0x77);
    ExpectInt("field_0x482 unpacked", phys->field_0x482, 0x1234);
    ExpectInt("field_0x484 starts the 8-byte vector block", *(tU8*)&phys->field_0x484, 0xa0);
    ExpectInt("field_0x48a ends the 8-byte vector block", (int)phys->field_0x48a, 0xa6 | 0xa7 << 8);

    src[0x32] = 0;
    FUN_00498ab0(car, src);
    for (i = 0; i < 4; i++) {
        ExpectNear("without flag 8 the 0x48c block is zeroed", phys->field_0x48c[i], 0.0, 0.0);
    }
    free(car);
    free(phys);
}

/* Layout of the powerup net message chunk: the original code poked message + 0x1c/0x20/0x24/0x28 directly;
 * the named union fields must stay on those x86 offsets (relative to the 0x18 byte header). */
static void test_net_message_powerup_chunk_layout(void) {
    ExpectInt("contents offset", (int)offsetof(tNet_message, contents), 0x18);
    ExpectInt("powerup.player_id", (int)offsetof(tNet_message, contents.powerup.player_id), 0x1c);
    ExpectInt("powerup.powerup_index", (int)offsetof(tNet_message, contents.powerup.powerup_index), 0x20);
    ExpectInt("powerup.time_remaining", (int)offsetof(tNet_message, contents.powerup.time_remaining), 0x24);
    ExpectInt("powerup.field_0x10", (int)offsetof(tNet_message, contents.powerup.field_0x10), 0x28);
}

/* Layout of the shrapnel-spawns-non-car message (type 0x22) built by WorkerShrapnelShower: offsets are the
 * ones the original poked and the size is the 0x64 bytes network.c allocates for the message. */
static void test_net_message_shrapnel_non_car_layout(void) {
    ExpectInt("seed", (int)offsetof(tNet_message, contents.shrapnel_non_car.seed), 0x1c);
    ExpectInt("non_car_index", (int)offsetof(tNet_message, contents.shrapnel_non_car.non_car_index), 0x20);
    ExpectInt("actor_id", (int)offsetof(tNet_message, contents.shrapnel_non_car.actor_id), 0x22);
    ExpectInt("velocity", (int)offsetof(tNet_message, contents.shrapnel_non_car.velocity), 0x24);
    ExpectInt("omega", (int)offsetof(tNet_message, contents.shrapnel_non_car.omega), 0x30);
    ExpectInt("probability_fire", (int)offsetof(tNet_message, contents.shrapnel_non_car.probability_fire), 0x6c);
    ExpectInt("count_fire_columns", (int)offsetof(tNet_message, contents.shrapnel_non_car.count_fire_columns), 0x70);
    ExpectInt("min_smokiness", (int)offsetof(tNet_message, contents.shrapnel_non_car.min_smokiness), 0x74);
    ExpectInt("max_smokiness", (int)offsetof(tNet_message, contents.shrapnel_non_car.max_smokiness), 0x78);
    ExpectInt("chunk size", (int)sizeof(tNet_message_chunk_shrapnel_non_car), 0x64);
}

/* Network chunk layouts that structur.c, controls.c and world.c now address through named
 * fields instead of x86 message offsets. None of these structs hold pointers, so the offsets are
 * the same on 32- and 64-bit. */
static void test_net_message_chunk_offsets(void) {
    ExpectInt("tNet_message header size", (int)sizeof(tNet_message_header), 0x18);
    ExpectInt("message contents start (x86 message+0x18)", (int)offsetof(tNet_message, contents), 0x18);
    ExpectInt("guaranteed body start", (int)offsetof(tNet_message, guaranteed), 0x18);
    ExpectInt("powerup.player_id (message+0x1c)",
        (int)(offsetof(tNet_message, contents) + offsetof(tNet_message_chunk_powerup, player_id)), 0x1c);
    ExpectInt("powerup.powerup_index (message+0x20)",
        (int)(offsetof(tNet_message, contents) + offsetof(tNet_message_chunk_powerup, powerup_index)), 0x20);
    ExpectInt("powerup.field_0x10 (message+0x28)",
        (int)(offsetof(tNet_message, contents) + offsetof(tNet_message_chunk_powerup, field_0x10)), 0x28);
    ExpectInt("view_car.player (message+0x1c)",
        (int)(offsetof(tNet_message, contents) + offsetof(tNet_message_chunk_view_car, player)), 0x1c);
    ExpectInt("tStored_smash is a whole smash chunk", (int)sizeof(tStored_smash), 0x38);
    ExpectInt("tStored_smash.field_0x34 (message+0x4c)",
        (int)(offsetof(tNet_message, guaranteed) + offsetof(tStored_smash, field_0x34)), 0x4c);
}

#ifdef C2_TEST_SOCKETS
/* ---- What the game sends: tests with a socket on this computer ----
 * The game sends from one socket to the other, and the test reads what arrives. */
static int g_test_sockets[2];

/* Opens the sockets, and makes a game of three players: the host (0), this player or another one (1), and one more (2),
 * who all get their messages on the test's socket. pMode: the part that this computer plays. False without a network. */
static int SetUpNetGame(tNet_mode pMode, tNet_game_details* pGame, tCar_spec* pCars) {
    struct sockaddr_in address;
    socklen_t length = sizeof(address);
    int i;

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    for (i = 0; i < 2; i++) {
        g_test_sockets[i] = socket(AF_INET, SOCK_DGRAM, 0);
        address.sin_port = 0;
        if (g_test_sockets[i] < 0 || bind(g_test_sockets[i], (struct sockaddr*)&address, sizeof(address)) != 0) {
            printf("skipped: no socket on this computer\n");
            return 0;
        }
        fcntl(g_test_sockets[i], F_SETFL, O_NONBLOCK);
    }
    getsockname(g_test_sockets[1], (struct sockaddr*)&address, &length);
    gSocket = g_test_sockets[0];

    SetUpNetMessagePools();
    memset(pGame, 0, sizeof(*pGame));
    memset(pCars, 0, 3 * sizeof(*pCars));
    memset(gNet_players, 0, 3 * sizeof(gNet_players[0]));
    memcpy(&pGame->pd_net_info, &address, sizeof(struct sockaddr));
    for (i = 0; i < 3; i++) {
        memcpy(&gNet_players[i].pd_net_info, &address, sizeof(struct sockaddr));
        gNet_players[i].ID = 100 + i;
        gNet_players[i].car = &pCars[i];
        sprintf(gNet_players[i].player_name, "PLAYER %d", i);
    }
    gNet_players[0].host = 1;
    gCurrent_net_game = pGame;
    gNet_mode = pMode;
    gNumber_of_net_players = 3;
    gThis_net_player_index = pMode == eNet_mode_host ? 0 : 1;
    gLocal_net_ID = gNet_players[gThis_net_player_index].ID;
    gNext_guarantee = 0;
    gINT_0068d968 = 0;
    gProgram_state.racing = 0;
    gProgram_state.current_car.disabled = 0;
    gProgram_state.current_car.driver_name[0] = '\0';
    gMisc_strings[0x4a] = "HAS LEFT THE GAME";
    gMisc_strings[0x5a] = "HAS DISAPPEARED";
    return 1;
}

static void TearDownNetGame(void) {
    int i;

    for (i = 0; i < 2; i++) {
        if (g_test_sockets[i] >= 0) {
            close(g_test_sockets[i]);
        }
    }
    memset(gNet_players, 0, 3 * sizeof(gNet_players[0]));
    gSocket = -1;
    gCurrent_net_game = NULL;
    gNet_mode = eNet_mode_none;
    gNumber_of_net_players = 0;
    gThis_net_player_index = 0;
    gNext_guarantee = 0;
    gINT_0068d968 = 0;
    gProgram_state.prog_status = 0;
    TearDownNetMessagePools();
}

/* The next message that the game has sent, or NULL. */
static tNet_message* NextSentMessage(void) {
    static union {
        tNet_message message;
        tU8 bytes[0x400];
    } buffer;

    memset(&buffer, 0, sizeof(buffer));
    return recv(g_test_sockets[1], &buffer, sizeof(buffer), 0) > 0 ? &buffer.message : NULL;
}

/* The first chunk of a kind in everything that was sent, or NULL; pCount: how many there were. */
static const tU8* SentChunk(int pType, int* pCount) {
    static tU8 found[0x100];
    const tNet_message* message;

    *pCount = 0;
    while ((message = NextSentMessage()) != NULL) {
        const tU8* chunk = (const tU8*)&message->contents;
        const tU8* end = (const tU8*)message + message->header.field_0x16;

        while (chunk < end) {
            if (chunk[1] == pType && ++*pCount == 1) {
                memcpy(found, chunk, chunk[0]);
            }
            if (chunk[0] == 0) {
                break; /* A message straight to the host has one chunk, without its size. */
            }
            chunk += chunk[0];
        }
    }
    return *pCount != 0 ? found : NULL;
}

/* What the child of the next test ends with when it has come as far as the host's car. */
static void SawTheHostsCar(int pSignal) {
    (void)pSignal;
    _exit(strcmp((char*)gCurrent_net_game + 14, "A HOST WITH A LONG NAME") == 0 ? 42 : 43);
}

/* Invariant: a game can be hosted. Its name is 14 bytes after its start, as the other players get it, and runs over the end
 * of the address there. C libraries that check sizes took that for a mistake and ended the program (NetHostGame,
 * 0x0049e210). The host's car comes next, for which a test has no files: a child process goes as far as that. */
static void test_hosting_a_game(void) {
    static tNet_game_options options;
    int status = 0;
    pid_t child;

    fflush(NULL);
    child = fork();
    if (child == 0) {
        gOpponents = NULL; /* where NetPlayersChanged reads the name of the car's file */
        signal(SIGSEGV, SawTheHostsCar);
        signal(SIGBUS, SawTheHostsCar);
        NetHostGame(eNet_game_type_1, &options, 0, "A HOST WITH A LONG NAME", 0);
        _exit(44);
    }
    if (ExpectTrue("child", child > 0) && ExpectTrue("waited", waitpid(child, &status, 0) == child)) {
        ExpectTrue("came to an end by itself", WIFEXITED(status));
        ExpectInt("the name was in its place", WEXITSTATUS(status), 42);
    }
}

/* Invariant: a player tells the host the own status in a chunk of kind 0x0b, and the host tells all others everyone's in one
 * of kind 0x2e (BroadcastStatus, 0x004a4ac0), and each side understands what the other one sends. They were sent as kind 5,
 * which is only the end of a guaranteed message, so nobody heard of them. */
static void test_statuses_are_told(void) {
    static tNet_game_details game;
    static tCar_spec cars[3];
    tNet_message report;
    tNet_message* message;
    const tU8* chunk;
    int count;
    int sum;

    if (SetUpNetGame(eNet_mode_client, &game, cars)) {
        gNet_players[1].player_status = ePlayer_status_racing;
        BroadcastStatus();
        message = NextSentMessage();
        ExpectTrue("the player tells the host", message != NULL);
        if (message != NULL) {
            memcpy(&report, message, sizeof(report) < 0x100 ? sizeof(report) : 0x100);
            ExpectInt("kind", message->contents.raw.header.type, 0x0b);
            ExpectInt("who", (int)message->header.field_0x8, 101);

            /* the host reads it */
            gNet_mode = eNet_mode_host;
            gThis_net_player_index = 0;
            gNet_players[1].player_status = ePlayer_status_loading;
            ReceivedMessage(&report, &gNet_players[1].pd_net_info, 0);
            ExpectInt("the host knows it", gNet_players[1].player_status, ePlayer_status_racing);
        }
        TearDownNetGame();
    }
    if (SetUpNetGame(eNet_mode_host, &game, cars)) {
        gNet_players[0].player_status = ePlayer_status_racing;
        gNet_players[1].player_status = ePlayer_status_recovering;
        gNet_players[2].player_status = ePlayer_status_wrecks_gallery;
        BroadcastStatus();
        message = NextSentMessage();
        ExpectTrue("the host tells the players", message != NULL);
        if (message != NULL) {
            chunk = (const tU8*)&message->contents;
            memcpy(&sum, chunk + 4, sizeof(sum));
            ExpectInt("kind", chunk[1], 0x2e);
            ExpectInt("sum of the IDs", sum, 303);
            ExpectInt("number of players", chunk[8], 3);

            /* player 1 reads it */
            gNet_mode = eNet_mode_client;
            gThis_net_player_index = 1;
            gNet_players[0].player_status = ePlayer_status_loading;
            gNet_players[2].player_status = ePlayer_status_loading;
            ReceivedMessage(message, &gNet_players[0].pd_net_info, 0);
            ExpectInt("the host's status", gNet_players[0].player_status, ePlayer_status_racing);
            ExpectInt("the own one stays", gNet_players[1].player_status, ePlayer_status_recovering);
            ExpectInt("the third player's status", gNet_players[2].player_status, ePlayer_status_wrecks_gallery);
        }
        SentChunk(0x2e, &count);
        ExpectInt("the other players get it as well", count, 1);
        TearDownNetGame();
    }
}

/* Invariant: a player whose status changes tells the others at once, and the car is out of the race while the player is not
 * in it (NetPlayerStatusChanged, 0x004a57e0). */
static void test_status_changes_the_car(void) {
    static tNet_game_details game;
    static tCar_spec cars[3];
    static br_actor actor;
    tCar_spec* car = &gProgram_state.current_car;
    int count;

    if (!SetUpNetGame(eNet_mode_client, &game, cars)) {
        return;
    }
    memset(&actor, 0, sizeof(actor));
    car->car_master_actor = &actor;
    strcpy(car->driver_name, "MAX");
    gNet_players[1].player_status = ePlayer_status_racing;

    NetPlayerStatusChanged(ePlayer_status_wrecks_gallery);
    ExpectInt("status", gNet_players[1].player_status, ePlayer_status_wrecks_gallery);
    ExpectInt("the car is out of the race", car->disabled, 1);
    SentChunk(0x0b, &count);
    ExpectInt("the host hears of it", count, 1);

    NetPlayerStatusChanged(ePlayer_status_wrecks_gallery);
    SentChunk(0x0b, &count);
    ExpectInt("the same status is no news", count, 0);

    NetPlayerStatusChanged(ePlayer_status_recovering);
    ExpectInt("still out while it is put back", car->disabled, 1);
    NetPlayerStatusChanged(ePlayer_status_racing);
    ExpectInt("back in the race", car->disabled, 0);

    car->driver_name[0] = '\0';
    car->car_master_actor = NULL;
    TearDownNetGame();
}

/* The game's clock runs from the computer's, pFaster times as fast; 0 puts it back to standing still. */
static void RunClock(int pFaster) {
    if (pFaster == 0) {
        gPerformanceCounterInitialized = false;
        return;
    }
    gPerformanceCounterFrequency_ms = SDL_GetPerformanceFrequency() / 1000 / pFaster;
    gPerformanceCounterInitialized = true;
}

/* Invariant: who leaves a game says so in a guaranteed message, the host with kind 9 to everyone and a player with kind 8 to
 * the host, waits 5 seconds at most for the answer, and is in no game afterwards (NetLeaveGame, 0x0049dc90). Kind 0x0b,
 * a player's status, was sent before, so that the others kept the player. */
static void test_leaving_a_game(void) {
    static tNet_game_details game;
    static tCar_spec cars[3];
    const tU8* chunk;
    int count;
    int host;

    for (host = 0; host < 2; host++) {
        if (!SetUpNetGame(host ? eNet_mode_host : eNet_mode_client, &game, cars)) {
            continue;
        }
        gNet_players[0].car = gNet_players[1].car = gNet_players[2].car = NULL;
        gProgram_state.prog_status = eProg_game_ongoing;
        strcpy(gProgram_state.player_name, "MAX");
        RunClock(1000);
        NetLeaveGame(&game);
        RunClock(0);
        ExpectInt("no game", gNet_mode, eNet_mode_none);
        ExpectPtr("no game details", gCurrent_net_game, NULL);
        ExpectInt("no players", gNumber_of_net_players, 0);
        ExpectInt("back to the menus", gProgram_state.prog_status, eProg_idling);
        chunk = SentChunk(host ? 9 : 8, &count);
        ExpectTrue(host ? "the host ends the game" : "the player leaves", chunk != NULL);
        /* it is repeated while nobody answers */
        ExpectTrue("sent to everyone it is for", count >= (host ? 2 : 1));
        TearDownNetGame();
    }
}

/* Invariant: the host takes a player out of the game who was silent for a minute, and a player leaves whose host was
 * (CheckForDisappearees, 0x004a4da0). */
static void test_silent_players_disappear(void) {
    static tNet_game_details game;
    static tCar_spec cars[3];
    tU32 now;

    RunClock(1);
    now = PDGetTotalTime();
    if (now > 61000 && SetUpNetGame(eNet_mode_host, &game, cars)) {
        gNet_players[1].car = gNet_players[2].car = NULL;
        gNet_players[1].last_heard_from_him = now - 59000;
        gNet_players[2].last_heard_from_him = now - 61000;
        CheckForDisappearees();
        ExpectInt("one is gone", gNumber_of_net_players, 2);
        ExpectInt("the other one stays", (int)gNet_players[1].ID, 101);
        TearDownNetGame();
    }
    RunClock(0);
}

/* Invariant: a guaranteed message goes to its player again until it is confirmed, with the others in the player's next
 * packet, and is dropped when that player is not in the game any more (ResendGuaranteedMessages, 0x004a6080). It went to
 * the player before that one, and one for a player who had left stayed in the list for ever. */
static void test_guaranteed_messages_are_repeated(void) {
    static tNet_game_details game;
    static tCar_spec cars[3];

    RunClock(1);
    if (PDGetTotalTime() > 100 && SetUpNetGame(eNet_mode_host, &game, cars)) {
        tNet_message* message = NetBuildGuaranteedMessage(0x0e, 0);

        NetGuaranteedSendMessageToPlayer(&game, message, 102, NULL);
        ExpectInt("in the list", gNext_guarantee, 1);
        gNet_players[0].field_0xcc = gNet_players[1].field_0xcc = gNet_players[2].field_0xcc = NULL;
        gGuarantee_list[0].next_resend_time = 0;
        ResendGuaranteedMessages();
        ExpectTrue("again to its player", gNet_players[2].field_0xcc != NULL);
        /* Without the count of two the player never sees the number, never confirms the message, and acts on it again
         * and again. */
        ExpectInt("the message and its number", gNet_players[2].field_0xcc->header.field_0x14, 2);
        ExpectPtr("and to nobody else", gNet_players[1].field_0xcc, NULL);
        ExpectInt("still in the list", gNext_guarantee, 1);

        gGuarantee_list[0].next_resend_time = 0;
        gNet_players[2].ID = 5;
        ResendGuaranteedMessages();
        ResendGuaranteedMessages();
        ExpectInt("dropped without its player", gNext_guarantee, 0);
        TearDownNetGame();
    }
    RunClock(0);
}

extern void C2_HOOK_FASTCALL CalcPlayerScores(void);

/* Invariant: in a fight to the death a wasted player gets the points for the place that they came to (CalcPlayerScores,
 * 0x0049abf0). The port put them where the next lines write the state of the car, and
 * read them from whatever variable stood before the winner's points. */
static void test_points_for_a_place(void) {
    static tNet_game_details game;
    static tCar_spec cars[3];

    RunClock(1);
    if (SetUpNetGame(eNet_mode_host, &game, cars)) {
        int* points = &gScores_for_places[3];
        int saved = *points;

        *points = 30;
        game.type = eNet_game_type_fight_to_death;
        gNet_players[1].score = 5;
        cars[0].driver = eDriver_local_human;
        cars[1].driver = cars[2].driver = eDriver_net_human;
        cars[1].knackered = 1;
        CalcPlayerScores();
        ExpectInt("wasted", gNet_players[1].wasted, 1);
        ExpectInt("points for the third place", gNet_players[1].score, 35);
        ExpectInt("behind all others", gNet_players[1].score2, -1000000);
        ExpectInt("nothing for the others", gNet_players[0].score, 0);
        CalcPlayerScores();
        ExpectInt("only once", gNet_players[1].score, 35);
        *points = saved;
        TearDownNetGame();
    }
    RunClock(0);
}
#endif

extern char* gMisc_strings[300];
extern tHeadup gHeadups[37];
extern int gNet_cash_headup;
extern int gNet_ped_headup;
extern int gHeadup_detail_level;
extern int gINT_0068d920;

/* What a network game shows at the top of the screen: the credits, and what the race is about. Each type of game has its
 * own case of a switch in DoNetworkHeadups (0x00499360), with a jump table that reccmp's score of the C does not cover. */
static void test_headups_of_network_games(void) {
    static const struct {
        int type;
        const char* text;
    } games[] = {
        { 0, "" },
        { 1, "TARGET \xf8" "25\xfa" },
        { 2, "PEDS LEFT \xf8" "42\xfa" },
        { 3, "" },
        { 4, "" },
        { 5, "\xf8" "25\xfa LAPS" },
        { 6, "" },
        { 7, "TARGET TIME \xf8" "0:25\xfa" },
    };
    size_t i;

    memset(&g_test_net_game, 0, sizeof(g_test_net_game));
    gCurrent_net_game = &g_test_net_game;
    gMisc_strings[94] = "CREDITS";
    gMisc_strings[180] = "PEDS LEFT";
    gMisc_strings[181] = "TARGET";
    gMisc_strings[182] = "TARGET TIME";
    gMisc_strings[241] = "LAPS";
    gNet_cash_headup = 30;
    gNet_ped_headup = 31;
    gHeadup_detail_level = 1;
    gNot_shown_race_type_headup = 0;
    gTime_for_punishment = 0;
    gINT_0068d920 = 42;
    g_test_net_game.options.starting_target = 25;
    for (i = 0; i < sizeof(games) / sizeof(games[0]); i++) {
        g_test_net_game.type = games[i].type;
        g_test_net_game.options.starting_target = games[i].type == 7 ? 25000 : 25;
        DoNetworkHeadups(1234);
        ExpectStr("credits", gHeadups[30].data.text_info.text, "\xf8" "1234\xfa CREDITS");
        ExpectStr("what it is about", gHeadups[31].data.text_info.text, games[i].text);
        ExpectInt("where", gHeadups[31].original_x, 0x1e0);
    }
    gMisc_strings[94] = gMisc_strings[180] = gMisc_strings[181] = gMisc_strings[182] = gMisc_strings[241] = NULL;
    gCurrent_net_game = NULL;
}

static const tC2_test g_tests[] = {

    C2_TEST(net_player_id),
    C2_TEST(net_get_contents_size_matches_jump_table),
    C2_TEST(net_build_guaranteed_message),
    C2_TEST(net_sort_net_scores),
    C2_TEST(net_add_to_guarantee_list),
#if defined(_M_IX86) && defined(C2_HAVE_ASM_NET_LEAVES)
    C2_TEST(asm_net_leaves),
#endif
    C2_TEST(net_clear_car_references),
    C2_TEST(net_player_info_wire),
    C2_TEST(net_guaranteed_send_notify_fail),
    C2_TEST(net_stacks_wait_for_their_turn),
    C2_TEST(net_players_changed_same_roster),
    C2_TEST(net_car_physics_state_unpack),
    C2_TEST(race_board_reads_net_players),
    C2_TEST(net_message_powerup_chunk_layout),
    C2_TEST(net_message_shrapnel_non_car_layout),
    C2_TEST(net_message_chunk_offsets),
#ifdef C2_TEST_SOCKETS
    C2_TEST(hosting_a_game),
    C2_TEST(points_for_a_place),
    C2_TEST(statuses_are_told),
    C2_TEST(status_changes_the_car),
    C2_TEST(leaving_a_game),
    C2_TEST(silent_players_disappear),
    C2_TEST(guaranteed_messages_are_repeated),
#endif
    C2_TEST(headups_of_network_games),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    return C2_RUN_TESTS("net", g_tests, argc, argv, NULL);
}
