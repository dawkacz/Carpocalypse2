/* Models: their vertices for the graphics chip, and what a material and the lights of BRender mean to it.
 *
 * What is drawn how follows commonrend/modelrender.c, commonrend/modeldata.c and the shaders there, which the other drivers
 * use. It is a file of its own because the work is divided differently: this chip has little memory for uniforms and no
 * program for each pixel, and the processor is slow, so nothing is computed that a draw does not need. */
#include "drv.h"

#include <math.h>
#include <string.h>

#include "core/v1db/custsupt.h"

/* ------------------------------------------------------------------------------------------------------ vertices --- */

static void FillVertex(tPica_vertex* out, const struct v11group* group, br_uint_16 i) {
    const fmt_vertex* v = &group->vertices[i];
    br_colour colour = group->vertex_colours[i];

    out->p[0] = v->p.v[0];
    out->p[1] = v->p.v[1];
    out->p[2] = v->p.v[2];
    out->uv[0] = v->map.v[0];
    out->uv[1] = v->map.v[1];
    out->n[0] = C2PicaNormalByte(v->n.v[0]);
    out->n[1] = C2PicaNormalByte(v->n.v[1]);
    out->n[2] = C2PicaNormalByte(v->n.v[2]);
    out->n[3] = 0;
    out->c[0] = BR_RED(colour);
    out->c[1] = BR_GRN(colour);
    out->c[2] = BR_BLU(colour);
    out->c[3] = BR_ALPHA(colour);
}

/* Writes the vertices and indices of all groups to where the chip reads them, and fills self->c3d_groups. */
static void FillGeometry(br_geometry_stored* self) {
    const struct v11model* model = self->model;
    int first_vertex = 0, first_index = 0;
    br_uint_16 g, i, k;

    for (g = 0; g < model->ngroups; g++) {
        struct v11group* group = &model->groups[g];
        c3d_groupinfo* info = &self->c3d_groups[g];
        tPica_vertex* vertices = self->vertices + first_vertex;
        br_uint_16* indices = self->indices + first_index;
        br_vector3 low, high;
        float squared = 0.f;

        BrVector3Set(&low, 1e30f, 1e30f, 1e30f);
        BrVector3Set(&high, -1e30f, -1e30f, -1e30f);
        for (i = 0; i < group->nvertices; i++) {
            FillVertex(&vertices[i], group, i);
            for (k = 0; k < 3; k++) {
                float p = vertices[i].p[k];

                if (p < low.v[k]) {
                    low.v[k] = p;
                }
                if (p > high.v[k]) {
                    high.v[k] = p;
                }
            }
        }
        for (k = 0; k < 3; k++) {
            float half = (high.v[k] - low.v[k]) * .5f;

            info->centre.v[k] = (high.v[k] + low.v[k]) * .5f;
            squared += half * half;
        }
        info->radius = group->nvertices != 0 ? sqrtf(squared) : 0.f;

        /* The indices count from the group's own first vertex, so a model may have more than 65536 of them. */
        for (i = 0; i < group->nfaces; i++) {
            const v11face* face = &group->faces[i];
            int whole = face->vertices[0] < group->nvertices && face->vertices[1] < group->nvertices
                && face->vertices[2] < group->nvertices;

            /* The chip would read anything. A face without an area draws nothing. */
            for (k = 0; k < 3; k++) {
                *indices++ = whole ? face->vertices[k] : 0;
            }
        }
        info->count = group->nfaces * 3;
        info->offset = first_index;
        info->vertex_offset = first_vertex;
        info->group = group;
        first_vertex += group->nvertices;
        first_index += info->count;
    }
}

/* Bytes that the vertices (rounded up, so that the indices start in a cache line of their own) and the indices take. */
static void GeometrySizes(const struct v11model* model, u32* vertex_bytes, u32* index_bytes) {
    u32 vertices = 0, faces = 0;
    br_uint_16 g;

    for (g = 0; g < model->ngroups; g++) {
        vertices += model->groups[g].nvertices;
        faces += model->groups[g].nfaces;
    }
    *vertex_bytes = (vertices * sizeof(tPica_vertex) + 31) & ~31u;
    *index_bytes = faces * 3 * sizeof(br_uint_16);
}

/* Puts the model into the memory of this frame. Returns 0 when that is full. */
static int UseRing(br_geometry_stored* self) {
    u32 vertex_bytes, index_bytes;
    u8* memory;

    GeometrySizes(self->model, &vertex_bytes, &index_bytes);
    memory = C3DREND_RingAllocate(self->hVideo, vertex_bytes + index_bytes);
    if (memory == NULL) {
        return 0;
    }
    self->vertices = (tPica_vertex*)memory;
    self->indices = (br_uint_16*)(memory + vertex_bytes);
    self->ring_frame = self->hVideo->frame;
    FillGeometry(self);
    return 1;
}

void C3DREND_BuildGeometry(br_geometry_stored* self, HVIDEO video, int one_frame) {
    u32 vertex_bytes, index_bytes;
    u8* memory;

    self->hVideo = video;
    self->vertices = NULL;
    self->indices = NULL;
    self->ring_frame = 0;
    self->c3d_groups = BrResAllocate(self, sizeof(c3d_groupinfo) * self->model->ngroups, BR_MEMORY_OBJECT_DATA);
    if (one_frame && UseRing(self)) {
        return;
    }
    GeometrySizes(self->model, &vertex_bytes, &index_bytes);
    memory = C3DREND_LinearAllocate(vertex_bytes + index_bytes);
    if (memory == NULL) {
        BrWarning("c3drend: no memory for a model (%u bytes)", (unsigned)(vertex_bytes + index_bytes));
        return;
    }
    self->vertices = (tPica_vertex*)memory;
    self->indices = (br_uint_16*)(memory + vertex_bytes);
    FillGeometry(self);
    GSPGPU_FlushDataCache(memory, vertex_bytes + index_bytes);
}

void C3DREND_FreeGeometry(br_geometry_stored* self) {
    if (self->ring_frame == 0) {
        C3DREND_FreeLater(C3DREND_LiveVideo(), self->vertices);
    }
    self->vertices = NULL;
    self->indices = NULL;
}

/* ------------------------------------------------------------------------------------------------------ matrices --- */

/* What the groups of a model have in common. BRender draws them one after the other. */
static struct {
    state_matrix input;
    int valid;
    br_matrix4 model_to_screen;     /* as BRender has it */
    int mirrors;
    C3D_FVec mvp[4];                /* without the offset of the depth */
    C3D_FVec normal[3];
    C3D_FVec view[3];
} g_matrices;

static void SetVector(C3D_FVec* out, float x, float y, float z, float w) {
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

/* BRender's matrices have the results in their columns, and the shader takes rows. */
#define COLUMN(matrix, c) (matrix)->m[0][c], (matrix)->m[1][c], (matrix)->m[2][c], (matrix)->m[3][c]

static void UpdateMatrices(const state_matrix* matrix) {
    const br_matrix34* mv = &matrix->model_to_view;
    br_matrix4* m = &g_matrices.model_to_screen;
    float normal[3][3];
    int i;

    if (g_matrices.valid && memcmp(&g_matrices.input, matrix, sizeof(*matrix)) == 0) {
        return;
    }
    g_matrices.input = *matrix;
    g_matrices.valid = 1;

    BrMatrix4Mul34(m, (br_matrix34*)mv, (br_matrix4*)&matrix->view_to_screen);
    /* The screen lies on its side (video.c), and near is -w, far 0. */
    SetVector(&g_matrices.mvp[0], COLUMN(m, 1));
    SetVector(&g_matrices.mvp[1], -m->m[0][0], -m->m[1][0], -m->m[2][0], -m->m[3][0]);
    SetVector(&g_matrices.mvp[2], -.5f * (m->m[0][2] + m->m[0][3]), -.5f * (m->m[1][2] + m->m[1][3]),
        -.5f * (m->m[2][2] + m->m[2][3]), -.5f * (m->m[3][2] + m->m[3][3]));
    SetVector(&g_matrices.mvp[3], COLUMN(m, 3));
    for (i = 0; i < 3; i++) {
        SetVector(&g_matrices.view[i], COLUMN(mv, i));
    }
    C2PicaNormalMatrix((const float (*)[3])mv->m, normal);
    for (i = 0; i < 3; i++) {
        SetVector(&g_matrices.normal[i], normal[0][i], normal[1][i], normal[2][i], 0.f);
    }
    /* A parallel view has its depth the other way round, which does not show on the screen. */
    g_matrices.mirrors = C2PicaMirrors((const float (*)[4])m->m);
}

/* ------------------------------------------------------------------------------------------------------- drawing --- */

/* Picks the lamps that reach a group best. */
static void PickLamps(tC3d_draw* draw, const tC3d_scene_lights* lights, const c3d_groupinfo* info, float kd) {
    const br_matrix34* mv = &g_matrices.input.model_to_view;
    float best[C3DREND_MAX_LAMPS];
    int chosen[C3DREND_MAX_LAMPS];
    br_vector3 centre;
    float scale;
    int count = 0;
    int i, j;

    if (lights->lamps == 0) {
        return;
    }
    BrMatrix34ApplyP(&centre, (br_vector3*)&info->centre, (br_matrix34*)mv);
    scale = sqrtf(mv->m[0][0] * mv->m[0][0] + mv->m[0][1] * mv->m[0][1] + mv->m[0][2] * mv->m[0][2]);
    for (i = 0; i < lights->lamps; i++) {
        const tC3d_lamp* lamp = &lights->lamp[i];
        float dx = lamp->position[0] - centre.v[0];
        float dy = lamp->position[1] - centre.v[1];
        float dz = lamp->position[2] - centre.v[2];
        float distance = sqrtf(dx * dx + dy * dy + dz * dz) - info->radius * scale;
        float strength;

        if (distance >= lamp->reach) {
            continue;
        }
        /* Inside of the group's sphere the distance is below zero: the deeper, the better. */
        strength = 1.f - (distance > lamp->fade_from ? distance - lamp->fade_from : 0.f) * lamp->fade_slope;
        if (strength <= 0.f) {
            continue;
        }
        strength *= lamp->colour[0] + lamp->colour[1] + lamp->colour[2];
        strength -= distance * 1e-3f;
        for (j = count; j > 0 && best[j - 1] < strength; j--) {
            if (j < C3DREND_MAX_LAMPS) {
                best[j] = best[j - 1];
                chosen[j] = chosen[j - 1];
            }
        }
        if (j < C3DREND_MAX_LAMPS) {
            best[j] = strength;
            chosen[j] = i;
            if (count < C3DREND_MAX_LAMPS) {
                count++;
            }
        }
    }
    for (i = 0; i < count; i++) {
        const tC3d_lamp* lamp = &lights->lamp[chosen[i]];

        SetVector(&draw->lamp_pos[i], lamp->position[0], lamp->position[1], lamp->position[2], 0.f);
        SetVector(&draw->lamp_colour[i], lamp->colour[0] * kd, lamp->colour[1] * kd, lamp->colour[2] * kd, 0.f);
        SetVector(&draw->lamp_reach[i], lamp->fade_from, lamp->fade_slope, lamp->reach, 0.f);
    }
    draw->lamps = (br_uint_8)count;
}

static float Unit(float x) {
    return x < 0.f ? 0.f : x > 1.f ? 1.f : x;
}

/* Fills in what a material says. */
static void ApplyMaterial(tC3d_draw* draw, br_renderer* renderer, HVIDEO video, const c3d_groupinfo* info) {
    const state_stack* state = renderer->state.current;
    const state_surface* surface = &state->surface;
    const state_primitive* prim = &state->prim;
    const tC3d_scene_lights* lights = &video->lights;
    float red = 1.f, green = 1.f, blue = 1.f;
    float alpha = prim->alpha_val > 1.f ? prim->alpha_val / 255.f : prim->alpha_val; /* the game uses both scales */
    struct br_buffer_stored* map = prim->colour_map;
    const br_matrix23* t = &surface->map_transform;
    int i;

    if (map != NULL) {
        BufferStoredC3DRefresh(map);
        if (map->texture.data != NULL) {
            draw->texture = &map->texture;
        }
    }
    if (surface->colour_source == BRT_SURFACE) {
        red = BR_RED(surface->colour) / 255.f;
        green = BR_GRN(surface->colour) / 255.f;
        blue = BR_BLU(surface->colour) / 255.f;
    }
    draw->alpha = (br_uint_8)(Unit(alpha * surface->opacity) * 255.f + .5f);
    draw->linear = prim->filter == BRT_LINEAR;
    draw->blend = (prim->flags & PRIMF_BLEND) != 0;
    if (draw->texture != NULL && map->blended) {
        /* A texture with holes needs no sorting. */
        if (map->cut_out && draw->alpha == 255 && !draw->blend) {
            draw->cut_out = 1;
        } else {
            draw->blend = 1;
        }
    }

    /* Without a texture, the surface's colour counts twice: that is what the original's shading looked like in the first of
     * these drivers, and the others keep it (brender.frag.glsl). */
    if (draw->texture != NULL) {
        SetVector(&draw->post, 1.f, 1.f, 1.f, 1.f);
        SetVector(&draw->base, 1.f, 1.f, 1.f, 1.f);
    } else {
        SetVector(&draw->post, red, green, blue, 1.f);
        SetVector(&draw->base, red, green, blue, 1.f);
    }

    if (surface->prelighting || surface->colour_source == BRT_GEOMETRY) {
        draw->flags |= VSH_FLAG_has_vertex_colour;
    } else if (surface->lighting) {
        float ka = surface->ka, kd = surface->kd;

        draw->flags |= VSH_FLAG_is_lit;
        SetVector(&draw->ambient, ka + ka * lights->ambient[0], ka + ka * lights->ambient[1], ka + ka * lights->ambient[2], 0.f);
        memcpy(draw->normal, g_matrices.normal, sizeof(draw->normal));
        draw->suns = (br_uint_8)lights->suns;
        for (i = 0; i < lights->suns; i++) {
            SetVector(&draw->sun_dir[i], lights->sun_dir[i][0], lights->sun_dir[i][1], lights->sun_dir[i][2], 0.f);
            SetVector(&draw->sun_colour[i], lights->sun_colour[i][0] * kd, lights->sun_colour[i][1] * kd,
                lights->sun_colour[i][2] * kd, 0.f);
        }
        PickLamps(draw, lights, info, kd);
        if (draw->lamps != 0) {
            memcpy(draw->view, g_matrices.view, sizeof(draw->view));
        }
    }

    /* The chip counts v from the bottom, and the textures are stored from the top. */
    SetVector(&draw->uv[0], t->m[0][0], t->m[1][0], t->m[2][0], 0.f);
    SetVector(&draw->uv[1], -t->m[0][1], -t->m[1][1], 1.f - t->m[2][1], 0.f);
    if (draw->texture != NULL
        && (surface->mapping_source == BRT_ENVIRONMENT_LOCAL || surface->mapping_source == BRT_ENVIRONMENT_INFINITE)) {
        state_cache* cache = &renderer->state.cache;
        const br_vector4* eye = &cache->model.eye_m;
        const br_matrix4* e = &cache->model.environment;

        BREND_FN(State, UpdateModel)(cache, &renderer->state.current->matrix);
        draw->flags |= VSH_FLAG_has_environment;
        SetVector(&draw->eye, eye->v[0], eye->v[1], eye->v[2],
            surface->mapping_source == BRT_ENVIRONMENT_LOCAL ? 1.f : 0.f);
        for (i = 0; i < 3; i++) {
            SetVector(&draw->env[i], e->m[0][i], e->m[1][i], e->m[2][i], 0.f);
        }
    }

    if ((prim->fog_type == BRT_LINEAR || prim->fog_enabled) && prim->fog_max > prim->fog_min) {
        /* 1 at fog_min, 0 at fog_max; the view looks along -z. */
        float slope = 1.f / (prim->fog_max - prim->fog_min);
        const C3D_FVec* z = &g_matrices.view[2];

        draw->fog = 1;
        draw->fog_colour = (u32)BR_BLU(prim->fog_colour) << 16 | (u32)BR_GRN(prim->fog_colour) << 8 | (u32)BR_RED(prim->fog_colour);
        SetVector(&draw->fog_row, z->x * slope, z->y * slope, z->z * slope, z->w * slope + prim->fog_max * slope);
    } else {
        SetVector(&draw->fog_row, 0.f, 0.f, 0.f, 1.f);
    }
}

/* Cuts a group at the clip planes that are on, which only the flat shadows of the cars use: at most 16 triangles, but up to
 * six planes. Returns 0 when nothing is left. */
static int CutGroup(tC3d_draw* draw, HVIDEO video, const struct v11group* group, const shader_data_scene* scene) {
    int planes = (int)scene->num_clip_planes;
    int most = group->nfaces * C2_PICA_CUT_CORNERS(planes);
    tPica_vertex* vertices = C3DREND_RingAllocate(video, (u32)most * sizeof(*vertices));
    br_uint_16* indices = C3DREND_RingAllocate(video, (u32)most * 3 * sizeof(*indices));
    int n = 0, count = 0;
    br_uint_16 f;
    int i;

    if (vertices == NULL || indices == NULL) {
        return 0;
    }
    for (f = 0; f < group->nfaces; f++) {
        const v11face* face = &group->faces[f];
        const tPica_vertex* triangle[3];
        int corners;

        for (i = 0; i < 3; i++) {
            triangle[i] = &draw->vertices[face->vertices[i] < group->nvertices ? face->vertices[i] : 0];
        }
        corners = C2PicaCutTriangle(triangle, (const float (*)[4])g_matrices.model_to_screen.m,
            (const float (*)[4])scene->clip_planes, planes, vertices + n);
        for (i = 2; i < corners; i++) {
            indices[count++] = (br_uint_16)n;
            indices[count++] = (br_uint_16)(n + i - 1);
            indices[count++] = (br_uint_16)(n + i);
        }
        n += corners;
    }
    draw->vertices = vertices;
    draw->indices = indices;
    draw->index_count = count;
    return count != 0;
}

/* The part of the game's screen that a group covers, in its pixels. */
static void ScreenBounds(const struct v11group* group, const br_device_pixelmap* target, br_rectangle* out) {
    const br_matrix4* m = &g_matrices.model_to_screen;
    float x0 = 1e30f, y0 = 1e30f, x1 = -1e30f, y1 = -1e30f;
    br_uint_16 i;

    for (i = 0; i < group->nvertices; i++) {
        const float* p = group->vertices[i].p.v;
        float w = p[0] * m->m[0][3] + p[1] * m->m[1][3] + p[2] * m->m[2][3] + m->m[3][3];
        float x = ((p[0] * m->m[0][0] + p[1] * m->m[1][0] + p[2] * m->m[2][0] + m->m[3][0]) / w + 1.f) * .5f * target->pm_width;
        float y = (1.f - (p[0] * m->m[0][1] + p[1] * m->m[1][1] + p[2] * m->m[2][1] + m->m[3][1]) / w) * .5f * target->pm_height;

        x0 = x < x0 ? x : x0;
        x1 = x > x1 ? x : x1;
        y0 = y < y0 ? y : y0;
        y1 = y > y1 ? y : y1;
    }
    out->x = (int)(x0 + target->pm_base_x);
    out->y = (int)(y0 + target->pm_base_y);
    out->w = (int)(x1 - x0 + .5f);
    out->h = (int)(y1 - y0 + .5f);
}

void StoredC3DRenderGroup(br_geometry_stored* self, br_renderer* renderer, c3d_groupinfo* info) {
    HVIDEO video = self->hVideo;
    state_stack* state = renderer->state.current;
    const shader_data_scene* scene = &renderer->state.cache.scene;
    struct v11group* group = info->group;
    tC3d_draw draw;
    float offset;
    int has_depth, dims, i;
    int waits = 0;

    /* The material: the group's own, or the actor's. */
    if (info->stored != NULL) {
        BREND_FN(State, Copy)(state, &info->stored->state, MASK_STATE_SURFACE | MASK_STATE_PRIMITIVE | MASK_STATE_CULL);
    } else if (info->default_state != NULL) {
        state->surface = info->default_state->state.surface;
        state->prim = info->default_state->state.prim;
        state->cull = info->default_state->state.cull;
    }

    renderer->scene_stats.face_group_count++;
    renderer->scene_stats.triangles_rendered_count += group->nfaces;
    renderer->scene_stats.triangles_drawn_count += group->nfaces;
    renderer->scene_stats.vertices_rendered_count += group->nfaces * 3;
    if (self->ring_frame != 0 && self->ring_frame != video->frame && !UseRing(self)) {
        return;
    }
    if (self->vertices == NULL || group->nfaces == 0) {
        return;
    }

    UpdateMatrices(&state->matrix);
    memset(&draw, 0, offsetof(tC3d_draw, mvp));
    draw.vertices = self->vertices + info->vertex_offset;
    draw.indices = self->indices + info->offset;
    draw.index_count = info->count;
    memcpy(draw.mvp, g_matrices.mvp, sizeof(draw.mvp));
    /* BrSetScreenZOffset: steps of a depth buffer with 16 bits, where less is nearer. It keeps shadows and skid marks above
     * the road that they lie on. */
    offset = gScreenZOffset * (1.f / 65535.f);
    if (offset != 0.f) {
        draw.mvp[2].x += offset * draw.mvp[3].x;
        draw.mvp[2].y += offset * draw.mvp[3].y;
        draw.mvp[2].z += offset * draw.mvp[3].z;
        draw.mvp[2].w += offset * draw.mvp[3].w;
    }
    ApplyMaterial(&draw, renderer, video, info);

    has_depth = !(state->valid & BR_STATE_OUTPUT) || state->output.depth != NULL;
    if (!has_depth || state->surface.force_front || state->surface.force_back) {
        draw.depth = eC3d_depth_off;
    } else {
        draw.depth = state->prim.depth_test == BRT_LESS_OR_EQUAL ? eC3d_depth_less_equal : eC3d_depth_less;
    }
    if (state->cull.type != BRT_TWO_SIDED && state->cull.type != BRT_NONE) {
        draw.cull = g_matrices.mirrors ? eC3d_cull_front : eC3d_cull_back;
    }

    if (scene->num_clip_planes != 0 && !CutGroup(&draw, video, group, scene)) {
        return;
    }

    if (state->surface.force_front) {
        /* On top of everything, what waits included. */
        C3DREND_DrawQueue(video, &video->transparent, 1);
    }
    if (video->draw_above_2d) {
        waits = C3DREND_Enqueue(video, &video->above_2d, &draw, 0.f);
    } else if (draw.blend && draw.depth != eC3d_depth_off
        && (state->hidden.type == BRT_BUCKET_AND_BUFFER || state->hidden.type == BRT_BUCKET_SORT)) {
        const C3D_FVec* z = &g_matrices.view[2];

        waits = C3DREND_Enqueue(video, &video->transparent, &draw,
            z->x * info->centre.v[0] + z->y * info->centre.v[1] + z->z * info->centre.v[2] + z->w);
    }
    if (!waits) {
        C3DREND_Draw(video, &draw);
    }

    /* What this means for the 2D (scene.c). A black rectangle without a texture that one can see through dims what is there. */
    dims = state->surface.colour == 0 && draw.blend && draw.depth == eC3d_depth_off && state->prim.colour_map == NULL;
    i = !dims && draw.depth == eC3d_depth_off && state->prim.colour_map != NULL;
    if (video->purge_pending || dims || i) {
        br_rectangle bounds;

        ScreenBounds(group, state->output.colour, &bounds);
        C3DREND_ModelDrawn(video, &bounds, dims, i);
    }
}
