#include "pica_geometry.h"

#include <string.h>

#define MAX_CUT_CORNERS 16

int8_t C2PicaNormalByte(float n) {
    if (!(n > -1.f)) { /* also for a value that is no number */
        return -127;
    }
    if (n > 1.f) {
        return 127;
    }
    return (int8_t)(n * 127.f + (n < 0.f ? -.5f : .5f));
}

/* The vertex at t (0..1) of the way from a to b. */
static void Between(const tPica_vertex* a, const tPica_vertex* b, float t, tPica_vertex* out) {
    int i;

    for (i = 0; i < 3; i++) {
        out->p[i] = a->p[i] + (b->p[i] - a->p[i]) * t;
    }
    for (i = 0; i < 2; i++) {
        out->uv[i] = a->uv[i] + (b->uv[i] - a->uv[i]) * t;
    }
    for (i = 0; i < 4; i++) {
        out->n[i] = (int8_t)((float)a->n[i] + (float)(b->n[i] - a->n[i]) * t);
        out->c[i] = (uint8_t)((float)a->c[i] + (float)(b->c[i] - a->c[i]) * t);
    }
}

int C2PicaCutTriangle(const tPica_vertex* const triangle[3], const float transform[4][4], const float (*planes)[4],
    int count, tPica_vertex* out) {
    tPica_vertex polygons[2][MAX_CUT_CORNERS];
    tPica_vertex* in = polygons[0];
    tPica_vertex* next = polygons[1];
    tPica_vertex* swap;
    float distances[MAX_CUT_CORNERS];
    int corners = 3;
    int i, j, k, n;

    for (i = 0; i < 3; i++) {
        in[i] = *triangle[i];
    }
    for (j = 0; j < count && corners != 0; j++) {
        /* The plane in the space of the vertices. */
        float plane[4];

        for (i = 0; i < 4; i++) {
            plane[i] = 0.f;
            for (k = 0; k < 4; k++) {
                plane[i] += transform[i][k] * planes[j][k];
            }
        }
        for (i = 0; i < corners; i++) {
            distances[i] = in[i].p[0] * plane[0] + in[i].p[1] * plane[1] + in[i].p[2] * plane[2] + plane[3];
        }
        n = 0;
        for (i = 0; i < corners; i++) {
            int after = i + 1 < corners ? i + 1 : 0;

            if (distances[i] >= 0.f) {
                next[n++] = in[i];
            }
            if ((distances[i] >= 0.f) != (distances[after] >= 0.f) && n < MAX_CUT_CORNERS) {
                Between(&in[i], &in[after], distances[i] / (distances[i] - distances[after]), &next[n++]);
            }
            if (n >= MAX_CUT_CORNERS) {
                break;
            }
        }
        corners = n;
        swap = in;
        in = next;
        next = swap;
    }
    memcpy(out, in, (size_t)corners * sizeof(*out));
    return corners;
}

int C2PicaMirrors(const float m[4][4]) {
    float s0 = m[0][0] * m[1][1] - m[0][1] * m[1][0];
    float s1 = m[0][0] * m[1][2] - m[0][2] * m[1][0];
    float s2 = m[0][0] * m[1][3] - m[0][3] * m[1][0];
    float s3 = m[0][1] * m[1][2] - m[0][2] * m[1][1];
    float s4 = m[0][1] * m[1][3] - m[0][3] * m[1][1];
    float s5 = m[0][2] * m[1][3] - m[0][3] * m[1][2];
    float c0 = m[2][0] * m[3][1] - m[2][1] * m[3][0];
    float c1 = m[2][0] * m[3][2] - m[2][2] * m[3][0];
    float c2 = m[2][0] * m[3][3] - m[2][3] * m[3][0];
    float c3 = m[2][1] * m[3][2] - m[2][2] * m[3][1];
    float c4 = m[2][1] * m[3][3] - m[2][3] * m[3][1];
    float c5 = m[2][2] * m[3][3] - m[2][3] * m[3][2];

    return s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0 < 0.f;
}

void C2PicaNormalMatrix(const float m[4][3], float out[3][3]) {
    /* The inverse transposed is the matrix of cofactors divided by the determinant, whose size does not matter here. */
    float sign;
    int i, j;

    for (i = 0; i < 3; i++) {
        const float* a = m[(i + 1) % 3];
        const float* b = m[(i + 2) % 3];

        out[i][0] = a[1] * b[2] - a[2] * b[1];
        out[i][1] = a[2] * b[0] - a[0] * b[2];
        out[i][2] = a[0] * b[1] - a[1] * b[0];
    }
    sign = m[0][0] * out[0][0] + m[0][1] * out[0][1] + m[0][2] * out[0][2];
    if (sign < 0.f) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                out[i][j] = -out[i][j];
            }
        }
    }
}
