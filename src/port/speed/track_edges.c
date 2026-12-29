/* The edges between the faces of a track model.
 *
 * MungeTrackModel (world3.c, a part of LoadTrack, 0x0050646e) finds out which edges of a model have a flat or a hollow
 * neighbour, so that a car does not catch on them. It compares each vertex with each other one, and each face with each
 * other one. On a handheld console that took the most of a minute for a large track. This does the same with two tables that
 * say at once what is near, and gives the same flags: tests/port/speed_tests.c compares both. */
#include "world3.h"

#include "c2_hooks.h"

#include <brender/brender.h>

#include <math.h>

/* The size of the cells that vertices are sorted into, in the units of the game. It has to be more than the distance of two
 * vertices that count as one, which is 0.0001. */
#define CELL (1.f / 64.f)
#define SAME_VERTEX_SQUARED 1e-8f
/* A little more than their distance, for what is lost in rounding. */
#define SAME_VERTEX_REACH 2e-4f

/* One table for both uses: chains of numbers that have the same key or happen to share its place. */
typedef struct tChains {
    int* first; /* 1 + the first number of each chain; 0: none */
    int* next;  /* 1 + the number after this one */
    unsigned mask;
} tChains;

/* BrMemAllocate gives memory that is all 0. */
static void AllocateChains(tChains* pChains, int pCount) {
    unsigned size = 64;

    while (size < (unsigned)pCount) {
        size *= 2;
    }
    pChains->mask = size - 1;
    pChains->first = BrMemAllocate(size * sizeof(int), BR_MEMORY_APPLICATION);
    pChains->next = BrMemAllocate((pCount + 1) * sizeof(int), BR_MEMORY_APPLICATION);
}

static void FreeChains(tChains* pChains) {
    BrMemFree(pChains->first);
    BrMemFree(pChains->next);
}

static void AddToChain(tChains* pChains, unsigned pHash, int pNumber) {
    pHash &= pChains->mask;
    pChains->next[pNumber] = pChains->first[pHash];
    pChains->first[pHash] = pNumber + 1;
}

static unsigned Hash(unsigned a, unsigned b, unsigned c) {
    unsigned h = a * 73856093u ^ b * 19349663u ^ c * 83492791u;

    return h ^ h >> 15;
}

static unsigned Cell(float pPosition) {
    return (unsigned)(int)floorf(pPosition * (1.f / CELL));
}

/* Gives each vertex the number of the one that stands for all in its place, as the original does: each vertex that has none
 * yet takes over all later ones near it, even from an earlier one. */
static void NumberVertices(const br_model* pModel, int* pNumbers) {
    tChains chains;
    int i;

    AllocateChains(&chains, pModel->nvertices);
    for (i = 0; i < pModel->nvertices; i++) {
        const br_vector3* p = &pModel->vertices[i].p;

        AddToChain(&chains, Hash(Cell(p->v[0]), Cell(p->v[1]), Cell(p->v[2])), i);
        pNumbers[i] = -1;
    }
    for (i = 0; i < pModel->nvertices; i++) {
        const br_vector3* p = &pModel->vertices[i].p;
        unsigned low[3], high[3];
        unsigned x, y, z;
        int k;

        if (pNumbers[i] >= 0) {
            continue;
        }
        pNumbers[i] = i;
        for (k = 0; k < 3; k++) {
            low[k] = Cell(p->v[k] - SAME_VERTEX_REACH);
            high[k] = Cell(p->v[k] + SAME_VERTEX_REACH);
        }
        for (x = low[0]; x != high[0] + 1; x++) {
            for (y = low[1]; y != high[1] + 1; y++) {
                for (z = low[2]; z != high[2] + 1; z++) {
                    int j;

                    for (j = chains.first[Hash(x, y, z) & chains.mask] - 1; j >= 0; j = chains.next[j] - 1) {
                        br_vector3 d;

                        if (j <= i) {
                            continue;
                        }
                        BrVector3Sub(&d, p, &pModel->vertices[j].p);
                        if (BrVector3LengthSquared(&d) < SAME_VERTEX_SQUARED) {
                            pNumbers[j] = i;
                        }
                    }
                }
            }
        }
    }
    FreeChains(&chains);
}

static int IsTwoSided(const br_face* pFace) {
    return pFace->material != NULL && (pFace->material->flags & BR_MATF_TWO_SIDED);
}

/* Edge pEdge_1 of face pFace_1 is also edge pEdge_2 of the later face pFace_2: the later one gets its flag, and the earlier
 * one when the two are flat or hollow there. */
static void MarkSharedEdge(br_model* pModel, int (*pCorners)[3], int pFace_1, int pEdge_1, int pFace_2, int pEdge_2) {
    br_face* face_1 = &pModel->faces[pFace_1];
    br_face* face_2 = &pModel->faces[pFace_2];
    const br_vector3* a = &pModel->vertices[pCorners[pFace_2][pEdge_2]].p;
    const br_vector3* b = &pModel->vertices[pCorners[pFace_2][(pEdge_2 + 1) % 3]].p;
    const br_vector3* other_1 = &pModel->vertices[pCorners[pFace_1][(pEdge_1 + 2) % 3]].p;
    const br_vector3* other_2 = &pModel->vertices[pCorners[pFace_2][(pEdge_2 + 2) % 3]].p;
    br_vector3 along, side, across, normal;
    float d;

    face_2->flags |= 1 << pEdge_2;
    BrVector3Sub(&along, b, a);
    BrVector3Sub(&side, other_2, a);
    BrVector3Sub(&across, other_1, other_2);
    BrVector3Cross(&normal, &side, &along);
    d = BrVector3Dot(&across, &normal);
    if (d < .0001f && ((!IsTwoSided(face_1) && !IsTwoSided(face_2)) || d >= -.0001f)) {
        face_1->flags |= 1 << pEdge_1;
    }
}

/* Replaces MungeTrackModel. */
void C2_HOOK_FASTCALL MungeTrackModel(br_model* pModel) {
    int* numbers = BrMemAllocate((pModel->nvertices + 1) * sizeof(int), BR_MEMORY_APPLICATION);
    int (*corners)[3] = BrMemAllocate((pModel->nfaces + 1) * sizeof(*corners), BR_MEMORY_APPLICATION);
    tChains edges; /* face * 3 + edge */
    int i, k;

    NumberVertices(pModel, numbers);
    for (i = 0; i < pModel->nfaces; i++) {
        for (k = 0; k < 3; k++) {
            corners[i][k] = numbers[pModel->faces[i].vertices[k]];
        }
    }

    AllocateChains(&edges, pModel->nfaces * 3);
    for (i = 0; i < pModel->nfaces; i++) {
        unsigned hash[3];

        for (k = 0; k < 3; k++) {
            int a = corners[i][k];
            int b = corners[i][(k + 1) % 3];
            int low = a < b ? a : b;
            int high = a < b ? b : a;
            int e;

            hash[k] = Hash((unsigned)low, (unsigned)high, 0);
            for (e = edges.first[hash[k] & edges.mask] - 1; e >= 0; e = edges.next[e] - 1) {
                int a_1 = corners[e / 3][e % 3];
                int b_1 = corners[e / 3][(e % 3 + 1) % 3];

                if ((a_1 == a && b_1 == b) || (a_1 == b && b_1 == a)) {
                    MarkSharedEdge(pModel, corners, e / 3, e % 3, i, k);
                }
            }
        }
        /* Only now: the edges of one face are not compared with each other. */
        for (k = 0; k < 3; k++) {
            AddToChain(&edges, hash[k], i * 3 + k);
        }
    }
    FreeChains(&edges);
    BrMemFree(numbers);
    BrMemFree(corners);
    pModel->flags |= BR_MODF_UPDATEABLE;
    BrModelUpdate(pModel, BR_MODU_FACES);
}
