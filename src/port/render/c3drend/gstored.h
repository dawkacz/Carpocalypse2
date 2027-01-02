#ifndef _GSTORED_H_
#define _GSTORED_H_

/* A model whose vertices the graphics chip reads. */

typedef struct c3d_groupinfo {
    int count;                  /* of indices */
    int offset;                 /* of the first one, in indices */
    int vertex_offset;
    br_vector3 centre;          /* of its vertices, in model space */
    float radius;               /* around the centre */
    struct v11group* group;
    br_renderer_state_stored* stored;
    br_renderer_state_stored* default_state;
} c3d_groupinfo;

#ifdef BR_GEOMETRY_STORED_PRIVATE

#include "gstored_base.h"

typedef struct br_geometry_stored {
    BR_GEOMETRY_STORED_BASE;

    tPica_vertex* vertices;
    br_uint_16* indices;
    unsigned ring_frame;        /* the frame whose ring has the data, or 0: they are its own */
    HVIDEO hVideo;

    c3d_groupinfo* c3d_groups;
} br_geometry_stored;

/* modelrender.c: makes the chip's data of self->model. one_frame: it is drawn once and then freed. */
void C3DREND_BuildGeometry(br_geometry_stored* self, HVIDEO video, int one_frame);
void C3DREND_FreeGeometry(br_geometry_stored* self);

#endif

#endif
