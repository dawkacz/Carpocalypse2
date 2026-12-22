#ifndef SOFTREND_ZSRMACRO_H
#define SOFTREND_ZSRMACRO_H

#include "types.h"

enum {
    BR_SORT_AVERAGE             = 0x0001,
    BR_SORT_MIN                 = 0x0002,
    BR_SORT_MAX                 = 0x0003,
    BR_SORT_FIRST_VERTEX        = 0x0004
};

#define VIEW_Z(v) ((v)->comp[C_W])

#define SORT_VALUE_TRIANGLE(type, v0, v1, v2) do {          \
        zprim = VIEW_Z(v0);                                 \
        switch (type) {                                     \
        case BR_SORT_AVERAGE:                               \
            zprim += VIEW_Z(v1) + VIEW_Z(v2);               \
            zprim *= 1.f / 3.f;                             \
            break;                                          \
        case BR_SORT_MIN:                                   \
            if (VIEW_Z(v1) < zprim) { zprim = VIEW_Z(v1); } \
            if (VIEW_Z(v2) < zprim) { zprim = VIEW_Z(v2); } \
            break;                                          \
        case BR_SORT_MAX:                                   \
            if (VIEW_Z(v1) > zprim) { zprim = VIEW_Z(v1); } \
            if (VIEW_Z(v2) > zprim) { zprim = VIEW_Z(v2); } \
            break;                                          \
        case BR_SORT_FIRST_VERTEX:                          \
            break;                                          \
        }                                                   \
    } while(0)

#define INSERT_PRIMITIVE_FIRST_BUCKET(ot, prim, depth) do { \
        (prim)->next=(ot)->table[0];                        \
        (ot)->table[0]=(prim);                              \
    } while(0)

/* Order-table bucket for a primitive pDepth (view-space units) beyond the
 * table's min_z, given the table's pScale (buckets per unit) and pSize
 * (bucket count, > 0). Returns an index in [0, pSize - 1].
 *
 * Retail (OpHeapAddTriangleConvert and friends) sends a negative depth to
 * bucket 0 and clamps a converted index >= size to size - 1. It converts with
 * _ftol first, so a NaN depth, or one whose product with scale overflows an
 * int, becomes INT_MIN and indexes far outside the table. This port-only
 * version picks the same bucket for every depth retail handles and sends NaN
 * to bucket 0 and huge depths to the last bucket instead (issue #62: a NaN
 * camera position crashed the software renderer here).
 *
 * __inline, not inline: heap.c includes this header in the matching build too,
 * and Visual C++ 5 has no plain inline in C. */
static __inline int SoftrendOrderTableBucket(br_scalar pDepth, br_scalar pScale, int pSize) {
    br_scalar f;

    if (!(pDepth >= 0.f)) {
        return 0;
    }
    f = pScale * pDepth;
    /* Compared as floats so the clamp happens before the int conversion. */
    if (!(f < (br_scalar)pSize)) {
        return pSize - 1;
    }
    return (int)f;
}

#define INSERT_PRIMITIVE_HEAD(ot, prim, depth) do {         \
        int bucket;                                         \
        (depth)=(depth)-(ot)->min_z;                        \
        bucket = SoftrendOrderTableBucket((depth), (ot)->scale, (ot)->size); \
        (prim)->next = (ot)->table[bucket];                 \
        (ot)->table[bucket] = (prim);                       \
    } while(0)


#define INSERT_PRIMITIVE(ot, prim, depth) do {              \
        if ((ot)->flags & 0x4) {                            \
            INSERT_PRIMITIVE_FIRST_BUCKET(ot,prim,depth);   \
        } else {                                            \
            INSERT_PRIMITIVE_HEAD(ot,prim,depth);           \
        }                                                   \
    } while(0)

#define SORT_VALUE_EDGE(type,z0,z1) do {                    \
        zprim = VIEW_Z(z0);                                 \
        switch (type) {                                     \
        case BR_SORT_AVERAGE:                               \
            zprim += VIEW_Z(z1);                            \
            zprim *= 1.f / 2.f;                             \
            break;                                          \
        case BR_SORT_MIN:                                   \
            if (VIEW_Z(z1) < zprim) { zprim = VIEW_Z(z1); } \
            break;                                          \
        case BR_SORT_MAX:                                   \
            if (VIEW_Z(z1) > zprim) { zprim = VIEW_Z(z1); } \
            break;                                          \
        case BR_SORT_FIRST_VERTEX:                          \
            break;                                          \
        }                                                   \
    } while (0)

#define SORT_VALUE_POINT(type, z0) zprim = VIEW_Z(v0)

#endif /* SOFTREND_ZSRMACRO_H */