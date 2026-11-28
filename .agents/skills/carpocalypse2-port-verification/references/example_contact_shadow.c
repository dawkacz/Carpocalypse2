/* TEMP DEBUG: compare the C contact generators against the original asm, in game.
 * C2_CONTACTS=shadow  run both, log differences to c2_contact_shadow.log, keep the C result
 * C2_CONTACTS=asm     use the original asm only (top-level functions)
 * Each hooked function snapshots the memory it writes, runs C, restores, runs the asm, compares,
 * then puts the C result back. Nested hooks (a hooked helper called from a hooked C caller) are
 * shadowed too, so a mismatch can be pinned to the innermost function that causes it.
 * Only in the 32-bit native build. Remove together with contact_asm_shadow.c. */
#if defined(_M_IX86) && !defined(CARPOCALYPSE2_MATCHING)

#include "contact_shadow.h"

#include "physics.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 0x28
#define MAX_REGIONS 6
#define REGION_BYTES 0x8000

int CALL_ASM_FUN_00425ca0(tPhysics_object* pObject1, tPhysics_object* pObject2, void* pRecords, int pRecord_count);
int CALL_ASM_FUN_004228b0(tPhysics_object* pObject, void* pCollision_buffer, int pIndex);
int CALL_ASM_FUN_004236a0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch, int* pHas_collision);
int CALL_ASM_FUN_00423ed0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch);
int CALL_ASM_FUN_00424270(float* pStart, float* pEnd, tPhysics_object* pObject, tPhysics_shape* pBounds_shape, tCollision_contact* pCollision_list, int pCollision_count, tFace_ref* pFace, tCollision_shape_test_data* pShape_data);
int CALL_ASM_FUN_00424990(float* p1, float* p2, float* p3, float* p4, float* p5, float* p6, tCollision_contact* p7, undefined4 p8, tPhysics_object* p9, tPhysics_object* p10);
int CALL_ASM_FUN_00422fe0(tCollision_contact* pCollision_list, float* pContact_pos, float pT, float* pNormal, undefined4 pUnk5, int pCollision_count, tPhysics_object* pOwner, int pType, void* pCollision_data, float* pOptional_normal);
int ASM_RelocateJumpTables(void);

/* the error string the asm passes to PhysicsError by its original address (asm_extract --raw) */
char gRaw_00676920[] = "physics error (original asm)";

enum { kFn_425ca0, kFn_4228b0, kFn_4236a0, kFn_423ed0, kFn_424270, kFn_424990, kFn_422fe0, kFn_count };
static const char* gFn_names[kFn_count] = {
    "FUN_00425ca0 (object-object)", "FUN_004228b0 (object-track)",
    "FUN_004236a0 (track, field_0xed path)", "FUN_00423ed0 (track faces)", "FUN_00424270 (face edge vs body)", "FUN_00424990 (edge vs edge)", "FUN_00422fe0 (insert contact)"
};
static int gMode = -1; /* 0 off, 1 shadow, 2 asm */
static int gIn_shadow[kFn_count];
static FILE* gLog;
static int gCalls[kFn_count];
static int gMismatches[kFn_count];

static int Mode(void) {
    if (gMode < 0) {
        const char* s = getenv("C2_CONTACTS");
        gMode = s == NULL ? 0 : strcmp(s, "asm") == 0 ? 2 : strcmp(s, "shadow") == 0 ? 1 : 0;
        if (gMode == 1) {
            gLog = fopen("c2_contact_shadow.log", "w");
        }
        if (gMode != 0 && ASM_RelocateJumpTables() != 0) {
            fprintf(stderr, "C2_CONTACTS: asm jump tables do not line up, shadow test disabled\n");
            if (gLog != NULL) {
                fprintf(gLog, "asm jump tables do not line up, shadow test disabled\n");
                fflush(gLog);
            }
            gMode = 0;
        }
    }
    return gMode;
}

/* same value: identical bits, or two normal floats within a small relative tolerance (x87 vs SSE) */
static int SameDword(const void* a, const void* b) {
    float fa, fb;
    if (memcmp(a, b, 4) == 0) {
        return 1;
    }
    memcpy(&fa, a, 4);
    memcpy(&fb, b, 4);
    if (!isfinite(fa) || !isfinite(fb) || fabsf(fa) < 1e-20f || fabsf(fb) < 1e-20f) {
        return 0;
    }
    return fabsf(fa - fb) <= 1e-3f * fmaxf(1.f, fmaxf(fabsf(fa), fabsf(fb)));
}

typedef struct {
    const char* name;
    void* ptr;
    size_t size;
    size_t stride; /* > 0: label differences as name[i]+off */
} tRegion;

typedef struct {
    int count;
    tRegion r[MAX_REGIONS];
    unsigned char pre[MAX_REGIONS][REGION_BYTES];
    unsigned char c[MAX_REGIONS][REGION_BYTES];
    unsigned char a[MAX_REGIONS][REGION_BYTES];
} tShadow;

static tShadow gShadows[kFn_count];

static void AddRegion(tShadow* s, const char* name, void* ptr, size_t size, size_t stride) {
    if (ptr == NULL || size == 0 || s->count >= MAX_REGIONS) {
        return;
    }
    if (size > REGION_BYTES) {
        size = REGION_BYTES;
    }
    s->r[s->count].name = name;
    s->r[s->count].ptr = ptr;
    s->r[s->count].size = size;
    s->r[s->count].stride = stride;
    s->count++;
}

static void Save(tShadow* s, unsigned char (*dst)[REGION_BYTES]) {
    int i;
    for (i = 0; i < s->count; i++) {
        memcpy(dst[i], s->r[i].ptr, s->r[i].size);
    }
}

static void Load(tShadow* s, unsigned char (*src)[REGION_BYTES]) {
    int i;
    for (i = 0; i < s->count; i++) {
        memcpy(s->r[i].ptr, src[i], s->r[i].size);
    }
}

/* Fields a new contact never sets (both the original and the port leave whatever was in the slot,
 * the original even copies the slot before it in): not part of the contact's meaning. r2 only
 * means something for edge contacts (type 0). */
static int IgnoredContactField(const unsigned char* c_rec, const unsigned char* a_rec, size_t off) {
    int type_c, type_a;
    void* o2_c;
    void* o2_a;
    memcpy(&type_c, c_rec + 0x5c, 4);
    memcpy(&type_a, a_rec + 0x5c, 4);
    memcpy(&o2_c, c_rec + 0x8, sizeof(void*));
    memcpy(&o2_a, a_rec + 0x8, sizeof(void*));
    if (off == 0x10 || (off >= 0x44 && off < 0x5c)) {
        return 1;
    }
    /* r2 and field_0x38 (object2's lever and normal) matter for object-object contacts and for
     * edge contacts (type 0); for a body-vs-track contact (no object2) they are unused */
    if ((off >= 0x20 && off < 0x2c) || (off >= 0x38 && off < 0x44)) {
        return o2_c == NULL && o2_a == NULL && type_c != 0 && type_a != 0;
    }
    return 0;
}

static int DiffRegion(const tRegion* r, const unsigned char* c, const unsigned char* a, int budget) {
    size_t i;
    int n = 0;
    for (i = 0; i + 4 <= r->size; i += 4) {
        if (SameDword(c + i, a + i)) {
            continue;
        }
        if (r->stride == sizeof(tCollision_contact) && IgnoredContactField(c + i - i % r->stride, a + i - i % r->stride, i % r->stride)) {
            continue;
        }
        if (n < budget) {
            float fc, fa;
            unsigned uc, ua;
            memcpy(&fc, c + i, 4);
            memcpy(&fa, a + i, 4);
            memcpy(&uc, c + i, 4);
            memcpy(&ua, a + i, 4);
            if (r->stride != 0) {
                fprintf(gLog, "    %s[%u]+0x%02x: C %08x (%g)  asm %08x (%g)\n", r->name,
                    (unsigned)(i / r->stride), (unsigned)(i % r->stride), uc, fc, ua, fa);
            } else {
                fprintf(gLog, "    %s+0x%03x: C %08x (%g)  asm %08x (%g)\n", r->name, (unsigned)i, uc, fc, ua, fa);
            }
        }
        n++;
    }
    return n;
}

/* returns 1 when the caller should return `result` instead of running its C body */
static int Begin(int fn) {
    if (gIn_shadow[fn] || Mode() == 0) {
        return 0;
    }
    gShadows[fn].count = 0;
    return 1;
}

static void Finish(int fn, int rc, int ra, const char* extra) {
    tShadow* s = &gShadows[fn];
    int i, n = rc != ra;
    gCalls[fn]++;
    for (i = 0; i < s->count; i++) {
        n += DiffRegion(&s->r[i], s->c[i], s->a[i], 0);
    }
    if (n != 0 && ++gMismatches[fn] <= 150) {
        fprintf(gLog, "%s call %d (mismatch %d): C returned %d, asm returned %d %s\n",
            gFn_names[fn], gCalls[fn], gMismatches[fn], rc, ra, extra);
        for (i = 0; i < s->count; i++) {
            DiffRegion(&s->r[i], s->c[i], s->a[i], 24);
        }
        fflush(gLog);
    }
    Load(s, s->c);
}

#define RUN_BOTH(fn, c_call, asm_call, extra) do {   \
        tShadow* s_ = &gShadows[fn];                  \
        int rc_, ra_;                                 \
        Save(s_, s_->pre);                            \
        gIn_shadow[fn] = 1;                           \
        rc_ = (c_call);                               \
        gIn_shadow[fn] = 0;                           \
        Save(s_, s_->c);                              \
        Load(s_, s_->pre);                            \
        ra_ = (asm_call);                             \
        Save(s_, s_->a);                              \
        Finish(fn, rc_, ra_, extra);                  \
        *pResult = rc_;                               \
    } while (0)

int ContactShadow_00425ca0(tPhysics_object* pObject1, tPhysics_object* pObject2, void* pRecords, int pRecord_count, int* pResult) {
    if (!Begin(kFn_425ca0)) {
        return 0;
    }
    if (gMode == 2) {
        *pResult = CALL_ASM_FUN_00425ca0(pObject1, pObject2, pRecords, pRecord_count);
        return 1;
    }
    AddRegion(&gShadows[kFn_425ca0], "rec", pRecords, CAPACITY * sizeof(tCollision_contact), sizeof(tCollision_contact));
    AddRegion(&gShadows[kFn_425ca0], "obj1", pObject1, sizeof(tPhysics_object), 0);
    AddRegion(&gShadows[kFn_425ca0], "obj2", pObject2, sizeof(tPhysics_object), 0);
    RUN_BOTH(kFn_425ca0, FUN_00425ca0(pObject1, pObject2, pRecords, pRecord_count),
        CALL_ASM_FUN_00425ca0(pObject1, pObject2, pRecords, pRecord_count), "");
    return 1;
}

int ContactShadow_004228b0(tPhysics_object* pObject, void* pCollision_buffer, int pIndex, int* pResult) {
    if (!Begin(kFn_4228b0)) {
        return 0;
    }
    if (gMode == 2) {
        *pResult = CALL_ASM_FUN_004228b0(pObject, pCollision_buffer, pIndex);
        return 1;
    }
    AddRegion(&gShadows[kFn_4228b0], "rec", pCollision_buffer, CAPACITY * sizeof(tCollision_contact), sizeof(tCollision_contact));
    AddRegion(&gShadows[kFn_4228b0], "obj", pObject, sizeof(tPhysics_object), 0);
    RUN_BOTH(kFn_4228b0, FUN_004228b0(pObject, pCollision_buffer, pIndex),
        CALL_ASM_FUN_004228b0(pObject, pCollision_buffer, pIndex), "");
    return 1;
}

int ContactShadow_004236a0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch, int* pHas_collision, int* pResult) {
    char extra[64];
    tShadow* s;
    if (!Begin(kFn_4236a0) || gMode == 2) {
        return 0;
    }
    s = &gShadows[kFn_4236a0];
    sprintf(extra, "(count in %d, shape type %d)", pCollision_count, pShape->common.type);
    AddRegion(s, "rec", pCollision_slot, (size_t)pMax_collisions * sizeof(tCollision_contact), sizeof(tCollision_contact));
    AddRegion(s, "obj", pObject, sizeof(tPhysics_object), 0);
    AddRegion(s, "shape_data", pShape_data, sizeof(tCollision_shape_test_data), 0);
    AddRegion(s, "scratch", pScratch, 8 * sizeof(br_vector3), 0);
    AddRegion(s, "has_collision", pHas_collision, sizeof(int), 0);
    RUN_BOTH(kFn_4236a0,
        FUN_004236a0(pObject, pShape, pCollision_slot, pCollision_count, pMax_collisions, pShape_data, pScratch, pHas_collision),
        CALL_ASM_FUN_004236a0(pObject, pShape, pCollision_slot, pCollision_count, pMax_collisions, pShape_data, pScratch, pHas_collision),
        extra);
    return 1;
}

int ContactShadow_00423ed0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch, int* pResult) {
    char extra[64];
    tShadow* s;
    if (!Begin(kFn_423ed0) || gMode == 2) {
        return 0;
    }
    s = &gShadows[kFn_423ed0];
    sprintf(extra, "(count in %d, shape type %d)", pCollision_count, pShape->common.type);
    AddRegion(s, "rec", pCollision_slot, (size_t)pMax_collisions * sizeof(tCollision_contact), sizeof(tCollision_contact));
    AddRegion(s, "obj", pObject, sizeof(tPhysics_object), 0);
    AddRegion(s, "shape_data", pShape_data, sizeof(tCollision_shape_test_data), 0);
    AddRegion(s, "scratch", pScratch, 8 * sizeof(br_vector3), 0);
    RUN_BOTH(kFn_423ed0,
        FUN_00423ed0(pObject, pShape, pCollision_slot, pCollision_count, pMax_collisions, pShape_data, pScratch),
        CALL_ASM_FUN_00423ed0(pObject, pShape, pCollision_slot, pCollision_count, pMax_collisions, pShape_data, pScratch),
        extra);
    return 1;
}

int ContactShadow_00424270(float* pStart, float* pEnd, tPhysics_object* pObject, tPhysics_shape* pBounds_shape, tCollision_contact* pCollision_list, int pCollision_count, tFace_ref* pFace, tCollision_shape_test_data* pShape_data, int* pResult) {
    char extra[160];
    tShadow* s;
    if (!Begin(kFn_424270) || gMode == 2) {
        return 0;
    }
    s = &gShadows[kFn_424270];
    sprintf(extra, "(count in %d, edge (%.3f %.3f %.3f)-(%.3f %.3f %.3f), face flags %d)", pCollision_count,
        pStart[0], pStart[1], pStart[2], pEnd[0], pEnd[1], pEnd[2], pFace->flags);
    AddRegion(s, "rec", pCollision_list, 8 * sizeof(tCollision_contact), sizeof(tCollision_contact));
    AddRegion(s, "bounds_shape", pBounds_shape, 0x40, 0);
    RUN_BOTH(kFn_424270,
        FUN_00424270(pStart, pEnd, pObject, pBounds_shape, pCollision_list, pCollision_count, pFace, pShape_data),
        CALL_ASM_FUN_00424270(pStart, pEnd, pObject, pBounds_shape, pCollision_list, pCollision_count, pFace, pShape_data),
        extra);
    return 1;
}

int ContactShadow_00424990(float* p1, float* p2, float* p3, float* p4, float* p5, float* p6, tCollision_contact* p7, undefined4 p8, tPhysics_object* p9, tPhysics_object* p10, int* pResult) {
    char extra[200];
    tShadow* s;
    if (!Begin(kFn_424990) || gMode == 2) {
        return 0;
    }
    s = &gShadows[kFn_424990];
    sprintf(extra, "(face edge start (%.3f %.3f %.3f) dir (%.3f %.3f %.3f), body edge start (%.3f %.3f %.3f) dir (%.3f %.3f %.3f))",
        p1[0], p1[1], p1[2], p2[0], p2[1], p2[2], p3[0], p3[1], p3[2], p4[0], p4[1], p4[2]);
    AddRegion(s, "rec", p7, sizeof(tCollision_contact), 0);
    RUN_BOTH(kFn_424990, FUN_00424990(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10),
        CALL_ASM_FUN_00424990(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10), extra);
    return 1;
}

int ContactShadow_00422fe0(tCollision_contact* pCollision_list, float* pContact_pos, float pT, float* pNormal, undefined4 pUnk5, int pCollision_count, tPhysics_object* pOwner, int pType, void* pCollision_data, float* pOptional_normal, int* pResult) {
    char extra[200];
    tShadow* s;
    if (!Begin(kFn_422fe0) || gMode == 2) {
        return 0;
    }
    s = &gShadows[kFn_422fe0];
    sprintf(extra, "(count in %d, type %d, t %g, pos (%.3f %.3f %.3f), normal (%.3f %.3f %.3f))", pCollision_count, pType, pT,
        pContact_pos[0], pContact_pos[1], pContact_pos[2], pNormal[0], pNormal[1], pNormal[2]);
    AddRegion(s, "rec", pCollision_list, 6 * sizeof(tCollision_contact), sizeof(tCollision_contact));
    RUN_BOTH(kFn_422fe0,
        FUN_00422fe0(pCollision_list, pContact_pos, pT, pNormal, pUnk5, pCollision_count, pOwner, pType, pCollision_data, pOptional_normal),
        CALL_ASM_FUN_00422fe0(pCollision_list, pContact_pos, pT, pNormal, pUnk5, pCollision_count, pOwner, pType, pCollision_data, pOptional_normal),
        extra);
    return 1;
}

#endif
