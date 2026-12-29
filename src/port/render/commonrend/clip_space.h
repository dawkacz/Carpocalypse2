/* From BRender's projection matrix to the clip space of SDL3's GPU interface: z from 0 to w, and y down. The matrices have
 * their vectors in rows, so a column holds what makes one component of the result. */
#ifndef CLIP_SPACE_H
#define CLIP_SPACE_H

#include <brender/brender.h>

/* Changes the sign of one component of what pM gives. pComponent: 0 for x to 3 for w. */
static inline void ClipSpaceNegate(br_matrix4* pM, int pComponent) {
    int i;

    for (i = 0; i < 4; i++) {
        pM->m[i][pComponent] = -pM->m[i][pComponent];
    }
}

/* Turns pM, BRender's matrix from view to screen, into that of the GPU. pFlip_depth: also turns the depth round, for the
 * cameras (perspective and parallel) whose matrices have the near plane at the far end.
 *
 * All of y has to change its sign, also m[2][1], which moves the picture up or down when the origin of the pixelmap is not
 * in its middle: the wreck gallery (120 of 312 lines) showed its cars too low, and cut off, when that kept its sign. */
static inline void ClipSpaceFromScreen(br_matrix4* pM, int pFlip_depth) {
    if (pFlip_depth) {
        ClipSpaceNegate(pM, 2);
    }
    ClipSpaceNegate(pM, 1);
}

#endif
