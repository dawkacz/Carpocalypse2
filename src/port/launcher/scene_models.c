/* The solid things in the launcher's picture: the chrome logo and the car. Triangles with a depth buffer, in four times the
 * pixels of the picture, which gives them smooth edges. Their shine is a small picture of the surroundings, looked up by the
 * direction that a surface faces. */
#include "scene_parts.h"

#include <math.h>
#include <string.h>

enum {
    STAGE_WIDTH = WIDTH * 2,
    STAGE_HEIGHT = 336 * 2, /* the logo and the car are above this row */
    SHINE_SIZE = 128,
    LOGO_LETTERS = 12,
};

typedef struct tVec {
    float x, y, z;
} tVec;

/* What a surface looks like: a colour of its own, and how much it reflects of each colour (256 is all). */
typedef struct tMaterial {
    int r, g, b;
    int shine_r, shine_g, shine_b;
} tMaterial;

/* Where a model is: turned by the matrix, then moved. y is up, z is away from the camera. */
typedef struct tPlace {
    float m[3][3];
    tVec at;
    float scale;
    float glide; /* how much the shine changes from the bottom of a flat face to its top */
} tPlace;

/* A point on the stage. */
typedef struct tPoint {
    float x, y, nearness; /* 1 / distance */
    float u, v;           /* in the picture of the surroundings */
} tPoint;

static uint32_t gStage[STAGE_HEIGHT][STAGE_WIDTH]; /* 0 is empty, else 0xFFRRGGBB */
static float gNearness[STAGE_HEIGHT][STAGE_WIDTH];
static uint8_t gShine[SHINE_SIZE][SHINE_SIZE][3];
/* What was drawn on since the stage was last cleared. */
static int gLeft, gRight, gTop, gBottom;

/* The colours that chrome shows: a night sky over a burning horizon, which is a hard line, over the road. */
static void MakeShine(void) {
    static const struct {
        float height;
        int r, g, b;
    } colours[] = {
        { -1.0f, 104, 40, 18 },
        { -0.62f, 88, 30, 16 },
        { -0.30f, 186, 92, 38 },
        { -0.02f, 44, 12, 12 },
        { 0.03f, 255, 250, 226 },
        { 0.16f, 255, 190, 92 },
        { 0.36f, 196, 62, 26 },
        { 0.62f, 70, 26, 46 },
        { 0.80f, 78, 74, 116 },
        { 1.0f, 226, 226, 250 },
    };
    int x, y, i, c;

    for (y = 0; y < SHINE_SIZE; y++) {
        for (x = 0; x < SHINE_SIZE; x++) {
            /* The horizon is not quite level, so that the shine runs along a surface that turns. */
            float height = 1 - y / (SHINE_SIZE / 2.0f) + 0.10f * sinf(x * 0.11f) + (Noise(x * 500, y * 200) - 128) / 1100.0f;
            height = ClampF(height, -0.999f, 0.999f);
            for (i = 0; height > colours[i + 1].height; i++) {
            }
            float t = (height - colours[i].height) / (colours[i + 1].height - colours[i].height);
            for (c = 0; c < 3; c++) {
                gShine[y][x][c] = (uint8_t)((&colours[i].r)[c] * (1 - t) + (&colours[i + 1].r)[c] * t);
            }
        }
    }
}

static void ClearStage(void) {
    int y;

    for (y = gTop; y < gBottom; y++) {
        memset(&gStage[y][gLeft], 0, (gRight - gLeft) * sizeof(gStage[0][0]));
        memset(&gNearness[y][gLeft], 0, (gRight - gLeft) * sizeof(gNearness[0][0]));
    }
    gLeft = STAGE_WIDTH;
    gTop = STAGE_HEIGHT;
    gRight = gBottom = 0;
}

static void Triangle(const tPoint* pA, const tPoint* pB, const tPoint* pC, const tMaterial* pMaterial) {
    int left = Clamp((int)fminf(pA->x, fminf(pB->x, pC->x)), 0, STAGE_WIDTH);
    int right = Clamp((int)fmaxf(pA->x, fmaxf(pB->x, pC->x)) + 1, 0, STAGE_WIDTH);
    int top = Clamp((int)fminf(pA->y, fminf(pB->y, pC->y)), 0, STAGE_HEIGHT);
    int bottom = Clamp((int)fmaxf(pA->y, fmaxf(pB->y, pC->y)) + 1, 0, STAGE_HEIGHT);
    float area = (pB->x - pA->x) * (pC->y - pA->y) - (pB->y - pA->y) * (pC->x - pA->x);
    int x, y;

    if (fabsf(area) < 0.01f || left >= right || top >= bottom) {
        return;
    }
    gLeft = left < gLeft ? left : gLeft;
    gRight = right > gRight ? right : gRight;
    gTop = top < gTop ? top : gTop;
    gBottom = bottom > gBottom ? bottom : gBottom;
    /* b and c: how much of the points B and C is in a pixel. They change evenly along a row. */
    float b_step = (pC->y - pA->y) / area, c_step = -(pB->y - pA->y) / area;
    for (y = top; y < bottom; y++) {
        float dx = left + 0.5f - pA->x, dy = y + 0.5f - pA->y;
        float b = (dx * (pC->y - pA->y) - dy * (pC->x - pA->x)) / area;
        float c = (dy * (pB->x - pA->x) - dx * (pB->y - pA->y)) / area;
        bool inside = false;
        for (x = left; x < right; x++, b += b_step, c += c_step) {
            if (b < 0 || c < 0 || b + c > 1) {
                if (inside) {
                    break;
                }
                continue;
            }
            inside = true;
            float nearness = pA->nearness + (pB->nearness - pA->nearness) * b + (pC->nearness - pA->nearness) * c;
            if (nearness <= gNearness[y][x]) {
                continue;
            }
            gNearness[y][x] = nearness;
            int u = Clamp((int)(pA->u + (pB->u - pA->u) * b + (pC->u - pA->u) * c), 0, SHINE_SIZE - 1);
            int v = Clamp((int)(pA->v + (pB->v - pA->v) * b + (pC->v - pA->v) * c), 0, SHINE_SIZE - 1);
            const uint8_t* shine = gShine[v][u];
            int red = pMaterial->r + ((shine[0] * pMaterial->shine_r) >> 8);
            int green = pMaterial->g + ((shine[1] * pMaterial->shine_g) >> 8);
            int blue = pMaterial->b + ((shine[2] * pMaterial->shine_b) >> 8);
            gStage[y][x] = 0xFF000000u | (uint32_t)Clamp(red, 0, 255) << 16 | (uint32_t)Clamp(green, 0, 255) << 8
                | (uint32_t)Clamp(blue, 0, 255);
        }
    }
}

static tVec Turn(const tPlace* pPlace, tVec pV) {
    const float(*m)[3] = pPlace->m;
    tVec v;

    v.x = m[0][0] * pV.x + m[0][1] * pV.y + m[0][2] * pV.z;
    v.y = m[1][0] * pV.x + m[1][1] * pV.y + m[1][2] * pV.z;
    v.z = m[2][0] * pV.x + m[2][1] * pV.y + m[2][2] * pV.z;
    return v;
}

/* A point of a model on the stage, for a camera at (0, 0, 0). pNormal need not have a length of 1. */
static tPoint Project(const tPlace* pPlace, tVec pV, tVec pNormal) {
    tVec v = Turn(pPlace, pV), n = Turn(pPlace, pNormal);
    float length = sqrtf(n.x * n.x + n.y * n.y + n.z * n.z) + 1e-6f;
    tPoint point;

    v.x = v.x * pPlace->scale + pPlace->at.x;
    v.y = v.y * pPlace->scale + pPlace->at.y;
    v.z = fmaxf(v.z * pPlace->scale + pPlace->at.z, 0.1f);
    point.nearness = 1 / v.z;
    point.x = (WIDTH / 2 + FOCAL * v.x / v.z) * 2;
    point.y = (HORIZON - FOCAL * v.y / v.z) * 2;
    /* Flat faces would have one colour each. The direction to the point makes the shine glide over them. */
    point.u = (1 + n.x / length * 0.7f + v.x / v.z * 0.6f) * (SHINE_SIZE / 2);
    point.v = (1 - n.y / length * 0.8f - (v.y - pPlace->at.y) / v.z * pPlace->glide) * (SHINE_SIZE / 2);
    return point;
}

static void Quad(const tPlace* pPlace, const tVec pV[4], tVec pNormal, const tMaterial* pMaterial) {
    tPoint points[4];
    int i;

    for (i = 0; i < 4; i++) {
        points[i] = Project(pPlace, pV[i], pNormal);
    }
    Triangle(&points[0], &points[1], &points[2], pMaterial);
    Triangle(&points[0], &points[2], &points[3], pMaterial);
}

/* A direction that goes away from both edges of a quad, outwards from pInside. */
static tVec NormalOf(const tVec pV[4], tVec pInside) {
    tVec a = { pV[2].x - pV[0].x, pV[2].y - pV[0].y, pV[2].z - pV[0].z };
    tVec b = { pV[3].x - pV[1].x, pV[3].y - pV[1].y, pV[3].z - pV[1].z };
    tVec n = { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };

    if (n.x * (pV[0].x - pInside.x) + n.y * (pV[0].y - pInside.y) + n.z * (pV[0].z - pInside.z) < 0) {
        n.x = -n.x;
        n.y = -n.y;
        n.z = -n.z;
    }
    return n;
}

/* Puts the stage into the picture. pMirror_row is 0, or the row that the picture stands on: then it goes below that row upside
 * down, and pale, as on a wet road. */
static void ShowStage(int pMirror_row, double pTime) {
    int x, y;

    for (y = gTop / 2; y < (gBottom + 1) / 2; y++) {
        int row = pMirror_row ? 2 * pMirror_row - y : y;
        int below = row - pMirror_row;
        int shift = pMirror_row ? (Noise(row * 1700, (int)(pTime * 9000)) - 128) * (below + 6) >> 10 : 0;
        if (row < 0 || row >= HEIGHT || (pMirror_row && below < 0)) {
            continue;
        }
        for (x = gLeft / 2; x < (gRight + 1) / 2; x++) {
            uint32_t p[4] = { gStage[y * 2][x * 2], gStage[y * 2][x * 2 + 1], gStage[y * 2 + 1][x * 2],
                gStage[y * 2 + 1][x * 2 + 1] };
            int i, r = 0, g = 0, b = 0, count = 0;
            for (i = 0; i < 4; i++) {
                if (p[i]) {
                    count++;
                    r += (p[i] >> 16) & 255;
                    g += (p[i] >> 8) & 255;
                    b += p[i] & 255;
                }
            }
            if (count && x + shift >= 0 && x + shift < WIDTH) {
                int alpha = pMirror_row ? count * Clamp(44 - below / 2, 0, 44) : count * 64;
                Blend(PixelAt(x + shift, row), r / count, g / count, b / count, alpha);
            }
        }
    }
}

/* A line of a letter as a bar with bevelled edges. Bars that meet go through each other: the depth buffer joins them. */
static void Bar(const tPlace* pPlace, const tVec* pFrom, const tVec* pTo, const tVec* pFrom_side, const tVec* pTo_side,
    const tMaterial* pMaterial) {
    /* The section of the bar: how far to the side, how far to the front, and where the face after it looks. */
    static const float section[6][4] = {
        { -0.62f, 0.7f, -1, 0 },
        { -0.62f, -0.45f, -0.62f, -0.6f },
        { -0.20f, -0.9f, 0, -1 },
        { 0.20f, -0.9f, 0.62f, -0.6f },
        { 0.62f, -0.45f, 1, 0 },
        { 0.62f, 0.7f, 0, 0 },
    };
    int i, end;

    for (i = 0; i < 5; i++) {
        const float *a = section[i], *b = section[i + 1];
        tVec corners[4] = {
            { pFrom->x + pFrom_side->x * a[0], pFrom->y + pFrom_side->y * a[0], a[1] },
            { pTo->x + pTo_side->x * a[0], pTo->y + pTo_side->y * a[0], a[1] },
            { pTo->x + pTo_side->x * b[0], pTo->y + pTo_side->y * b[0], b[1] },
            { pFrom->x + pFrom_side->x * b[0], pFrom->y + pFrom_side->y * b[0], b[1] },
        };
        tVec normal = { pFrom_side->x * a[2], pFrom_side->y * a[2], a[3] };
        Quad(pPlace, corners, normal, pMaterial);
    }
    for (end = 0; end < 2; end++) {
        const tVec *at = end ? pTo : pFrom, *side = end ? pTo_side : pFrom_side;
        tVec normal = { end ? pTo->x - pFrom->x : pFrom->x - pTo->x, end ? pTo->y - pFrom->y : pFrom->y - pTo->y, 0 };
        tVec corners[6];
        for (i = 0; i < 6; i++) {
            corners[i].x = at->x + side->x * section[i][0];
            corners[i].y = at->y + side->y * section[i][0];
            corners[i].z = section[i][1];
        }
        tVec front[4] = { corners[1], corners[2], corners[3], corners[4] };
        tVec back[4] = { corners[0], corners[1], corners[4], corners[5] };
        Quad(pPlace, front, normal, pMaterial);
        Quad(pPlace, back, normal, pMaterial);
    }
}

/* The side of a bar at a corner between two lines, so that they meet without a gap. */
static tVec SideAt(const tVec* pBefore, const tVec* pAt, const tVec* pAfter) {
    float ax = pAt->x - pBefore->x, ay = pAt->y - pBefore->y, bx = pAfter->x - pAt->x, by = pAfter->y - pAt->y;
    float a = sqrtf(ax * ax + ay * ay) + 1e-6f, b = sqrtf(bx * bx + by * by) + 1e-6f;
    tVec side = { ay / a + by / b, -(ax / a + bx / b), 0 };
    float half = (side.x * side.x + side.y * side.y) / 2; /* 1 + cos of the turn */

    half = fmaxf(half, 0.5f); /* no endless spikes at sharp corners */
    side.x /= half;
    side.y /= half;
    return side;
}

static void Letter(const tPlace* pPlace, char pLetter, const tMaterial* pMaterial) {
    const char* stroke = LetterStrokes(pLetter);

    while (*stroke) {
        tVec points[16];
        int count = 0, i;
        for (; *stroke && *stroke != ' '; stroke += 2) {
            points[count].x = stroke[0] - '0' - 2.0f;
            points[count].y = 3.0f - (stroke[1] - '0');
            points[count++].z = 0;
        }
        while (*stroke == ' ') {
            stroke++;
        }
        bool closed = points[0].x == points[count - 1].x && points[0].y == points[count - 1].y;
        for (i = 0; i + 1 < count; i++) {
            const tVec* before = i > 0 ? &points[i - 1] : closed ? &points[count - 2] : NULL;
            const tVec* after = i + 2 < count ? &points[i + 2] : closed ? &points[1] : NULL;
            tVec from = points[i], to = points[i + 1];
            tVec beyond = { 2 * to.x - from.x, 2 * to.y - from.y, 0 }, behind = { 2 * from.x - to.x, 2 * from.y - to.y, 0 };
            tVec from_side = SideAt(before ? before : &behind, &from, &to);
            tVec to_side = SideAt(&from, &to, after ? after : &beyond);
            Bar(pPlace, &from, &to, &from_side, &to_side, pMaterial);
        }
    }
}

/* Turned about the upright axis, then the one across, then the one to the front. */
static void SetPlace(tPlace* pPlace, float pYaw, float pPitch, float pRoll, float pScale, float pGlide) {
    float cy = cosf(pYaw), sy = sinf(pYaw), cp = cosf(pPitch), sp = sinf(pPitch), cr = cosf(pRoll), sr = sinf(pRoll);
    float m[3][3] = {
        { cr * cy - sr * sp * sy, -sr * cp, cr * sy + sr * sp * cy },
        { sr * cy + cr * sp * sy, cr * cp, sr * sy - cr * sp * cy },
        { -cp * sy, sp, cp * cy },
    };

    memcpy(pPlace->m, m, sizeof(m));
    pPlace->scale = pScale;
    pPlace->glide = pGlide;
}

/* Darkens the picture around the logo, softly, so that the letters stand out from the fire. */
static void DrawLogoShade(void) {
    enum { REACH = 5 };
    static uint8_t rows[FIRE_HEIGHT][FIRE_WIDTH], shade[FIRE_HEIGHT][FIRE_WIDTH];
    int x, y, sum;

    /* How many cells around each one have the logo, first along the rows, then along the columns. */
    for (y = 0; y < FIRE_HEIGHT; y++) {
        for (x = 0, sum = 0; x < FIRE_WIDTH + REACH; x++) {
            sum += x < FIRE_WIDTH ? gLogo_mask[y][x] : 0;
            sum -= x > 2 * REACH ? gLogo_mask[y][x - 2 * REACH - 1] : 0;
            if (x >= REACH) {
                rows[y][x - REACH] = (uint8_t)sum;
            }
        }
    }
    for (x = 0; x < FIRE_WIDTH; x++) {
        for (y = 0, sum = 0; y < FIRE_HEIGHT + REACH; y++) {
            sum += y < FIRE_HEIGHT ? rows[y][x] : 0;
            sum -= y > 2 * REACH ? rows[y - 2 * REACH - 1][x] : 0;
            if (y >= REACH) {
                shade[y - REACH][x] = (uint8_t)sum;
            }
        }
    }
    for (y = 0; y < HORIZON; y++) {
        for (x = 0; x < WIDTH; x++) {
            int next_x = Clamp(x / 2 + (x & 1), 0, FIRE_WIDTH - 1), next_y = Clamp(y / 2 + (y & 1), 0, FIRE_HEIGHT - 1);
            sum = shade[y / 2][x / 2] + shade[y / 2][next_x] + shade[next_y][x / 2] + shade[next_y][next_x];
            if (sum) {
                Blend(PixelAt(x, y), 8, 0, 4, Clamp(sum * 5 / 4, 0, 190));
            }
        }
    }
}

void DrawLogo(const tScene_view* pView) {
    static const tMaterial chrome = { 0, 0, 0, 256, 250, 246 }, red_hot = { 96, 10, 0, 256, 190, 60 };
    static bool ready;
    static float smooth_x, smooth_y;
    float time = (float)pView->time;
    int i, x, y;

    if (!ready) {
        ready = true;
        MakeShine();
    }
    /* The logo follows the mouse slowly, because it is heavy. */
    smooth_x += (pView->mouse_x - smooth_x) * Approach(3.7f);
    smooth_y += (pView->mouse_y - smooth_y) * Approach(3.7f);
    float yaw = 0.15f * sinf(time * 0.61f) + 0.16f * smooth_x, pitch = 0.10f * sinf(time * 0.83f) + 0.13f * smooth_y;

    ClearStage();
    for (i = 0; i <= LOGO_LETTERS; i++) {
        /* The last one is the big 2 below the name. */
        bool two = i == LOGO_LETTERS;
        /* The letters fly in one after another, and overshoot a little. */
        float t = ClampF((time - 0.15f - i * 0.055f) / 0.7f, 0, 1) - 1;
        float missing = -t * t * (2.4f * t + 1.4f) * -1;
        tPlace whole, place;
        float along = two ? 0 : (i - (LOGO_LETTERS - 1) / 2.0f);
        /* An arch: the name is higher and nearer at both ends. */
        tVec at = { along * 0.482f, two ? -0.66f : 0.0085f * along * along, two ? -0.2f : -0.007f * along * along };

        if (t <= -1) {
            continue;
        }
        SetPlace(&whole, yaw, pitch, 0, 1, 0);
        at = Turn(&whole, at);
        SetPlace(&place, yaw + along * -0.035f + missing * 2.5f, pitch - 0.20f + 0.05f * sinf(time * 1.7f + i * 0.5f), missing * 1.5f,
            two ? 0.112f : 0.092f + 0.0007f * along * along, 5.5f);
        place.at.x = at.x * (1 + missing);
        place.at.y = at.y + 1.22f + missing * 1.2f + 0.018f * sinf(time * 1.7f + i * 0.5f);
        place.at.z = 4.75f + at.z - missing * 2.2f;
        Letter(&place, two ? '2' : "CARPOCALYPSE"[i], two ? &red_hot : &chrome);
    }
    for (y = 0; y < FIRE_HEIGHT; y++) {
        for (x = 0; x < FIRE_WIDTH; x++) {
            gLogo_mask[y][x] = gStage[y * 4 + 2][x * 4 + 2] != 0;
        }
    }
    DrawLogoShade();
    ShowStage(0, 0);
}

void DrawLogoAgain(void) {
    ShowStage(0, 0);
}

/* A body between sections from back to front. Each is half of a ring, from the bottom to the top: the other half is its
 * mirror image. */
static void Loft(const tPlace* pPlace, const tVec* pPoints, int pSections, int pPoints_each, const tMaterial* pMaterial) {
    int section, i, side;

    for (section = 0; section + 1 < pSections; section++) {
        const tVec *back = pPoints + section * pPoints_each, *front = back + pPoints_each;
        tVec inside = { 0, (back[0].y + back[pPoints_each - 1].y) / 2, (back[0].z + front[0].z) / 2 };
        for (i = 0; i + 1 < pPoints_each; i++) {
            for (side = -1; side <= 1; side += 2) {
                tVec corners[4] = { back[i], front[i], front[i + 1], back[i + 1] };
                corners[0].x *= side;
                corners[1].x *= side;
                corners[2].x *= side;
                corners[3].x *= side;
                Quad(pPlace, corners, NormalOf(corners, inside), pMaterial);
            }
        }
    }
    /* The back, which is all that is seen of the ends. */
    for (i = 0; i + 1 < pPoints_each; i++) {
        tVec corners[4] = { pPoints[i], pPoints[i + 1], pPoints[i + 1], pPoints[i] };
        tVec normal = { 0, 0.15f, -1 };
        corners[2].x *= -1;
        corners[3].x *= -1;
        Quad(pPlace, corners, normal, pMaterial);
    }
}

static void Box(const tPlace* pPlace, float pX0, float pX1, float pY0, float pY1, float pZ0, float pZ1, const tMaterial* pMaterial) {
    tVec c[8];
    /* Back, top, left, right and bottom. The front is never seen. */
    static const int faces[5][4] = { { 0, 1, 3, 2 }, { 2, 3, 7, 6 }, { 0, 2, 6, 4 }, { 1, 3, 7, 5 }, { 0, 1, 5, 4 } };
    static const tVec normals[5] = { { 0, 0.1f, -1 }, { 0, 1, -0.1f }, { -1, 0.1f, 0 }, { 1, 0.1f, 0 }, { 0, -1, 0 } };
    int i, k;

    for (i = 0; i < 8; i++) {
        c[i].x = i & 1 ? pX1 : pX0;
        c[i].y = i & 2 ? pY1 : pY0;
        c[i].z = i & 4 ? pZ1 : pZ0;
    }
    for (i = 0; i < 5; i++) {
        tVec corners[4];
        for (k = 0; k < 4; k++) {
            corners[k] = c[faces[i][k]];
        }
        Quad(pPlace, corners, normals[i], pMaterial);
    }
}

static void Wheel(const tPlace* pPlace, float pX, float pZ, float pRadius, float pWidth) {
    static const tMaterial rubber = { 15, 13, 14, 22, 20, 20 }, rim = { 20, 18, 18, 190, 180, 176 };
    int i, side;

    for (i = 0; i < 16; i++) {
        float a = i * 6.2832f / 16, b = (i + 1) * 6.2832f / 16;
        float ya = pRadius + pRadius * sinf(a), za = pZ + pRadius * cosf(a), yb = pRadius + pRadius * sinf(b),
              zb = pZ + pRadius * cosf(b);
        tVec tread[4] = { { pX - pWidth / 2, ya, za }, { pX + pWidth / 2, ya, za }, { pX + pWidth / 2, yb, zb },
            { pX - pWidth / 2, yb, zb } };
        tVec normal = { 0, sinf((a + b) / 2), cosf((a + b) / 2) };
        Quad(pPlace, tread, normal, &rubber);
        for (side = -1; side <= 1; side += 2) {
            float x = pX + side * pWidth / 2;
            tVec wall[4] = { { x, ya, za }, { x, yb, zb }, { x, pRadius, pZ }, { x, pRadius, pZ } };
            tVec out = { (float)side, 0.1f, 0 };
            Quad(pPlace, wall, out, i % 3 ? &rubber : &rim);
        }
    }
}

/* A fast car of no known make, seen from behind. In metres, with the ground at 0 and the back bumper at z = 0. */
static void CarModel(const tPlace* pPlace, bool pFlames) {
    static const tMaterial paint = { 34, 0, 2, 250, 62, 48 }, glass = { 4, 4, 8, 120, 116, 130 };
    static const tMaterial black = { 12, 10, 11, 52, 48, 48 }, stripe = { 70, 66, 60, 170, 160, 150 };
    static const tMaterial steel = { 26, 24, 24, 220, 214, 210 }, lamp = { 255, 38, 18, 40, 10, 10 };
    static const tVec body[4][7] = {
        { { 0.70f, 0.30f, 0.0f }, { 0.90f, 0.36f, 0.0f }, { 0.97f, 0.56f, 0.02f }, { 0.96f, 0.74f, 0.06f }, { 0.86f, 0.90f, 0.12f },
            { 0.60f, 0.93f, 0.12f }, { 0, 0.94f, 0.12f } },
        { { 0.74f, 0.24f, 0.9f }, { 0.94f, 0.30f, 0.9f }, { 1.03f, 0.56f, 0.9f }, { 1.02f, 0.80f, 0.9f }, { 0.90f, 0.99f, 0.9f },
            { 0.62f, 0.99f, 0.9f }, { 0, 1.00f, 0.9f } },
        { { 0.74f, 0.24f, 2.6f }, { 0.90f, 0.30f, 2.6f }, { 0.96f, 0.56f, 2.6f }, { 0.95f, 0.78f, 2.6f }, { 0.84f, 0.95f, 2.6f },
            { 0.60f, 0.97f, 2.6f }, { 0, 0.98f, 2.6f } },
        { { 0.70f, 0.24f, 4.6f }, { 0.86f, 0.30f, 4.6f }, { 0.92f, 0.50f, 4.6f }, { 0.90f, 0.62f, 4.6f }, { 0.80f, 0.72f, 4.6f },
            { 0.56f, 0.74f, 4.6f }, { 0, 0.75f, 4.6f } },
    };
    static const tVec cabin[3][4] = {
        { { 0.80f, 0.95f, 0.75f }, { 0.78f, 0.97f, 0.75f }, { 0.74f, 0.99f, 0.76f }, { 0, 1.00f, 0.76f } },
        { { 0.80f, 0.95f, 1.60f }, { 0.68f, 1.26f, 1.55f }, { 0.60f, 1.36f, 1.55f }, { 0, 1.39f, 1.55f } },
        { { 0.80f, 0.95f, 2.90f }, { 0.66f, 1.26f, 2.35f }, { 0.58f, 1.36f, 2.35f }, { 0, 1.39f, 2.35f } },
    };
    /* The rear window lies on the slope between the first two sections of the cabin. */
    static const tVec window[4] = { { -0.66f, 1.045f, 0.80f }, { 0.66f, 1.045f, 0.80f }, { 0.53f, 1.345f, 1.42f }, { -0.53f, 1.345f, 1.42f } };
    static const tVec slope = { 0, 0.85f, -0.5f };
    int side;

    Loft(pPlace, &body[0][0], 4, 7, &paint);
    Loft(pPlace, &cabin[0][0], 3, 4, &paint);
    Quad(pPlace, window, slope, &glass);
    Box(pPlace, -0.80f, 0.80f, 0.27f, 0.42f, -0.10f, 0.1f, &black); /* bumper */
    Box(pPlace, -0.86f, 0.86f, 0.60f, 0.80f, -0.03f, 0.1f, &black); /* between the lamps */
    Box(pPlace, -0.24f, 0.24f, 0.45f, 0.57f, -0.04f, 0.1f, &stripe); /* number plate */
    Box(pPlace, -1.02f, 1.02f, 1.235f, 1.285f, -0.12f, 0.26f, &paint); /* wing */
    for (side = -1; side <= 1; side += 2) {
        float x = side * 0.17f;
        Box(pPlace, side * 1.02f - 0.025f, side * 1.02f + 0.025f, 1.14f, 1.33f, -0.16f, 0.30f, &black);
        Box(pPlace, side * 0.66f - 0.035f, side * 0.66f + 0.035f, 0.9f, 1.24f, 0.0f, 0.18f, &black);
        Box(pPlace, side * 0.64f - 0.17f, side * 0.64f + 0.17f, 0.635f, 0.765f, -0.05f, 0.0f, &lamp);
        Box(pPlace, side * 0.33f - 0.08f, side * 0.33f + 0.08f, 0.635f, 0.765f, -0.05f, 0.0f, &lamp);
        Box(pPlace, side * 0.52f - 0.075f, side * 0.52f + 0.075f, 0.22f, 0.32f, -0.2f, 0.2f, &steel); /* exhausts */
        Box(pPlace, x - 0.09f, x + 0.09f, 0.90f, 0.955f, 0.10f, 0.8f, &stripe);
        Box(pPlace, x - 0.09f, x + 0.09f, 1.36f, 1.402f, 1.52f, 2.3f, &stripe);
        Wheel(pPlace, side * 0.93f, 0.95f, 0.39f, 0.34f);
        Wheel(pPlace, side * 0.90f, 3.70f, 0.35f, 0.28f);
        if (pFlames) {
            Box(pPlace, side * 0.52f - 0.05f, side * 0.52f + 0.05f, 0.24f, 0.30f, -0.21f, -0.2f, &lamp);
        }
    }
}

void DrawCar(double pTime, float pSway, float pLean) {
    float time = (float)pTime, distance = 7.0f;
    float bump = 0.012f * sinf(time * 23) + 0.008f * sinf(time * 37 + 1);
    /* Now and then unburnt fuel burns in the exhausts. */
    float flames = ClampF(sinf(time * 1.9f) * 3 - 2.1f, 0, 1) * (0.7f + 0.3f * sinf(time * 61));
    float metre = FOCAL / distance;
    float ground = HORIZON + CAMERA_HEIGHT * metre, middle = WIDTH / 2 + pSway * metre;
    tPlace place;
    int x, y, side;

    /* Its shadow. */
    for (y = (int)ground - 14; y < (int)ground + 5; y++) {
        for (x = (int)(middle - 1.12f * metre); x < (int)(middle + 1.12f * metre); x++) {
            float dx = (x - middle) / (1.12f * metre), dy = (y - (ground - 4)) / 10;
            Blend(PixelAt(x, y), 6, 3, 5, (int)(ClampF(1.25f - dx * dx * dx * dx - dy * dy, 0, 0.85f) * 256));
        }
    }
    ClearStage();
    SetPlace(&place, -1.6f * pLean, 0.4f * bump, pLean * 0.5f, 1, 2.6f);
    place.at.x = pSway;
    place.at.y = -CAMERA_HEIGHT + bump;
    place.at.z = distance;
    CarModel(&place, flames > 0);
    ShowStage((int)ground, pTime);
    ShowStage(0, 0);

    for (side = -1; side <= 1; side += 2) {
        float lamp_x = middle + side * 0.56f * metre, lamp_y = ground - 0.70f * metre;
        Glow(lamp_x, lamp_y, 22, 120, 26, 12);
        Glow(lamp_x, ground + 0.55f * metre, 26, 130, 18, 8);
        if (flames > 0) {
            float exhaust_x = middle + side * 0.52f * metre, exhaust_y = ground - 0.27f * metre;
            Glow(exhaust_x, exhaust_y, 9 + 17 * flames, 255, 170, 80);
            Glow(exhaust_x, exhaust_y + 3, 20 + 20 * flames, 150, 60, 12);
        }
    }
}
