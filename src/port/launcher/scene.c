/* The world of the launcher's picture, from back to front: sky, burning city, wet road, lamps and embers. */
#include "scene_parts.h"

#include "emblem.h"

#include <math.h>
#include <string.h>

#define SPEED 38.0f /* of the car, in metres per second */
#define ROAD_HALF_WIDTH 4.4f
#define LAMP_SPACING 22.0f

enum {
    SKYLINE_WIDTH = 1024,
    SKYLINE_HEIGHT = 80,
    FIRE_RATE = 50, /* steps per second */
    SPARKS = 28,    /* in a burst */
    BURSTS = 4,
};

uint8_t* gScene_pixels;
uint8_t gLogo_mask[FIRE_HEIGHT][FIRE_WIDTH];

static uint8_t gNoise[256][256];
static uint8_t gFire_colours[256][3];
static uint8_t gGlow[64][64];
static uint8_t gFire[2][FIRE_HEIGHT][FIRE_WIDTH];
static int gFire_step;
/* 0 where there is sky, 1 for a wall, 2 for a lit window. The second one is nearer. */
static uint8_t gSkyline[2][SKYLINE_HEIGHT][SKYLINE_WIDTH];

static struct {
    int x, y;
    double start; /* below 0: with the next frame */
} gBursts[BURSTS];
static int gNext_burst;
/* The time between the last frame and this one, in seconds. */
static float gElapsed;

float Hash(int pSeed) {
    uint32_t h = (uint32_t)pSeed * 0x9E3779B1u;

    h = (h ^ (h >> 15)) * 0x85EBCA77u;
    h = (h ^ (h >> 13)) * 0xC2B2AE3Du;
    return (float)((h ^ (h >> 16)) >> 8) / 16777216.0f;
}

float Approach(float pSpeed) {
    return 1 - expf(-pSpeed * gElapsed);
}

int Noise(int pU, int pV) {
    int x = (pU >> 8) & 255, y = (pV >> 8) & 255;
    int fx = pU & 255, fy = pV & 255;
    int x1 = (x + 1) & 255, y1 = (y + 1) & 255;
    int top = gNoise[y][x] * (256 - fx) + gNoise[y][x1] * fx;
    int bottom = gNoise[y1][x] * (256 - fx) + gNoise[y1][x1] * fx;

    return (top * (256 - fy) + bottom * fy) >> 16;
}

const uint8_t* FireColour(int pHeat) {
    return gFire_colours[Clamp(pHeat, 0, 255)];
}

static void MakeNoise(void) {
    static float sum[256][256];
    float low = 1e9f, high = -1e9f;
    int x, y, cells;

    /* Octaves of smoothed random numbers. */
    for (cells = 4; cells <= 128; cells *= 2) {
        int size = 256 / cells;
        for (y = 0; y < 256; y++) {
            for (x = 0; x < 256; x++) {
                int cx = x / size, cy = y / size;
                int cx1 = (cx + 1) % cells, cy1 = (cy + 1) % cells;
                float fx = (float)(x % size) / size, fy = (float)(y % size) / size;
                fx = fx * fx * (3 - 2 * fx);
                fy = fy * fy * (3 - 2 * fy);
#define CORNER(px, py) Hash(cells * 65536 + (py) * 256 + (px))
                sum[y][x] += ((CORNER(cx, cy) * (1 - fx) + CORNER(cx1, cy) * fx) * (1 - fy)
                                 + (CORNER(cx, cy1) * (1 - fx) + CORNER(cx1, cy1) * fx) * fy)
                    / cells;
#undef CORNER
            }
        }
    }
    for (y = 0; y < 256; y++) {
        for (x = 0; x < 256; x++) {
            low = fminf(low, sum[y][x]);
            high = fmaxf(high, sum[y][x]);
        }
    }
    for (y = 0; y < 256; y++) {
        for (x = 0; x < 256; x++) {
            gNoise[y][x] = (uint8_t)((sum[y][x] - low) / (high - low) * 255);
        }
    }
}

static void MakeSkyline(int pLayer) {
    int x = 0, building = pLayer * 1000;

    while (x < SKYLINE_WIDTH) {
        int width = 14 + (int)(Hash(++building) * 34);
        int height = pLayer == 0 ? 22 + (int)(Hash(building + 500) * 54) : 6 + (int)(Hash(building + 500) * 30);
        bool pointed = Hash(building + 700) > 0.72f;
        int column, row;

        for (column = 0; column < width && x + column < SKYLINE_WIDTH; column++) {
            /* Some have a mast or a roof in steps. */
            int from_middle = column * 2 > width ? column * 2 - width : width - column * 2;
            int top = height - (pointed ? from_middle / 3 : 0) + (pointed && from_middle < 2 ? 9 : 0);
            /* A gap between two buildings. */
            if (column < 2) {
                top = top / 3;
            }
            for (row = 0; row < top && row < SKYLINE_HEIGHT; row++) {
                bool window = column > 2 && column < width - 2 && column % 4 < 2 && row % 5 < 2 && row < height - 9
                    && Hash(building * 4096 + (row / 5) * 64 + column / 4) > 0.74f;
                gSkyline[pLayer][SKYLINE_HEIGHT - 1 - row][x + column] = window ? 2 : 1;
            }
        }
        x += width;
    }
}

static void MakeTables(void) {
    int i, x, y;

    MakeNoise();
    for (i = 0; i < 256; i++) {
        float heat = i / 255.0f;
        gFire_colours[i][0] = (uint8_t)(255 * ClampF(heat * 2.1f, 0, 1));
        gFire_colours[i][1] = (uint8_t)(255 * ClampF((heat - 0.28f) * 1.45f, 0, 1));
        gFire_colours[i][2] = (uint8_t)(255 * ClampF((heat - 0.66f) * 2.2f, 0, 1));
    }
    for (y = 0; y < 64; y++) {
        for (x = 0; x < 64; x++) {
            float dx = (x - 31.5f) / 32, dy = (y - 31.5f) / 32;
            float light = ClampF(1 - sqrtf(dx * dx + dy * dy), 0, 1);
            gGlow[y][x] = (uint8_t)(255 * light * light * light);
        }
    }
    MakeSkyline(0);
    MakeSkyline(1);
}

void Glow(float pX, float pY, float pRadius, int pR, int pG, int pB) {
    int left = Clamp((int)(pX - pRadius), 0, WIDTH), right = Clamp((int)(pX + pRadius) + 1, 0, WIDTH);
    int top = Clamp((int)(pY - pRadius), 0, HEIGHT), bottom = Clamp((int)(pY + pRadius) + 1, 0, HEIGHT);
    float scale = 32 / pRadius;
    int x, y;

    for (y = top; y < bottom; y++) {
        const uint8_t* row = gGlow[Clamp((int)((y - pY) * scale + 32), 0, 63)];
        for (x = left; x < right; x++) {
            int light = row[Clamp((int)((x - pX) * scale + 32), 0, 63)];
            Add(PixelAt(x, y), (pR * light) >> 8, (pG * light) >> 8, (pB * light) >> 8);
        }
    }
}

/* One step of the fire: every cell takes the heat from below it, a little to one side, and cools down. */
static void StepFire(void) {
    int x, y;
    const uint8_t(*from)[FIRE_WIDTH] = gFire[gFire_step & 1];
    uint8_t(*to)[FIRE_WIDTH] = gFire[~gFire_step & 1];

    gFire_step++;
    for (y = 0; y < FIRE_HEIGHT; y++) {
        const uint8_t* below = from[y + 2 < FIRE_HEIGHT ? y + 2 : FIRE_HEIGHT - 1];
        const uint8_t* near_below = from[y + 1 < FIRE_HEIGHT ? y + 1 : FIRE_HEIGHT - 1];
        const uint8_t* wind = gNoise[(y * 3 + gFire_step * 5) & 255];
        const uint8_t* cold = gNoise[(y * 2 + gFire_step * 3 + 90) & 255];
        for (x = 0; x < FIRE_WIDTH; x++) {
            int side = Clamp(x + ((wind[(x * 5) & 255] - 122) >> 5), 1, FIRE_WIDTH - 2);
            int heat = (below[side] * 2 + below[side - 1] + below[side + 1] + near_below[side] * 4) >> 3;
            heat -= 2 + (cold[(x * 7 + 40) & 255] >> 4);
            to[y][x] = (uint8_t)(heat < 0 ? 0 : heat);
        }
    }
    /* What burns: the city, and the logo. */
    for (x = 0; x < FIRE_WIDTH; x++) {
        int heat = Clamp((Noise(x * 1500, gFire_step * 500) - 70) * 4, 0, 255);
        to[FIRE_HEIGHT - 1][x] = to[FIRE_HEIGHT - 2][x] = (uint8_t)heat;
    }
    for (y = 0; y < FIRE_HEIGHT; y++) {
        for (x = 0; x < FIRE_WIDTH; x++) {
            if (gLogo_mask[y][x]) {
                int heat = Clamp((Noise(x * 1700, (y * 2 + gFire_step * 2) * 256) - 84) * 3, 0, 235);
                if (heat > to[y][x]) {
                    to[y][x] = (uint8_t)heat;
                }
            }
        }
    }
}

static void DrawFire(void) {
    const uint8_t(*fire)[FIRE_WIDTH] = gFire[gFire_step & 1];
    int x, y;

    for (y = 0; y < HORIZON; y++) {
        const uint8_t* row = fire[y / 2];
        const uint8_t* next = fire[y / 2 + 1 < FIRE_HEIGHT ? y / 2 + 1 : y / 2];
        int fraction = y & 1;
        uint8_t* pixel = PixelAt(0, y);
        for (x = 0; x < WIDTH; x++, pixel += 3) {
            int cell = x / 2;
            int right = cell + (x & 1 && cell + 1 < FIRE_WIDTH);
            int heat = (row[cell] + row[right] + (fraction ? next[cell] + next[right] : row[cell] + row[right])) >> 2;
            const uint8_t* colour = gFire_colours[heat];
            Add(pixel, colour[0], colour[1], colour[2]);
        }
    }
}

/* Two sheets of clouds that go away to the horizon, lit from below by the city. */
static void DrawSky(double pTime) {
    int x, y;

    for (y = 0; y < HORIZON; y++) {
        float height = (HORIZON - y) / (float)HORIZON;
        float distance = 24.0f / (HORIZON - y + 14);
        float glow = 1 - height;
        int step = (int)(distance * 256 * 0.8f);
        int u = -WIDTH / 2 * step + (int)(pTime * 500);
        int v = (int)(distance * 256 * 110 + pTime * 1500);
        int red = (int)(14 + 150 * glow * glow * glow), green = (int)(5 + 46 * glow * glow * glow * glow);
        int blue = (int)(20 + 12 * glow);
        int cloud_red = (int)(46 + 150 * glow * glow * glow), cloud_green = (int)(16 + 62 * glow * glow * glow * glow);
        int cloud_blue = (int)(42 - 18 * glow);
        uint8_t* pixel = PixelAt(0, y);
        for (x = 0; x < WIDTH; x++, pixel += 3, u += step) {
            int cloud = Clamp((Noise(u, v) + Noise(u * 2 + 9000, v * 2 + (int)(pTime * 900)) / 2 - 150) * 3 / 2, 0, 255);
            pixel[0] = (uint8_t)(red + (((cloud_red - red) * cloud) >> 8));
            pixel[1] = (uint8_t)(green + (((cloud_green - green) * cloud) >> 8));
            pixel[2] = (uint8_t)(blue + (((cloud_blue - blue) * cloud) >> 8));
        }
    }
}

static void DrawSkyline(int pLayer, float pOffset, double pTime) {
    int x, y, offset = (int)floorf(pOffset);

    for (y = 0; y < SKYLINE_HEIGHT; y++) {
        int haze = pLayer == 0 ? 46 + y / 2 : 10 + y / 6;
        for (x = 0; x < WIDTH; x++) {
            int column = (x + offset) & (SKYLINE_WIDTH - 1);
            int what = gSkyline[pLayer][y][column];
            uint8_t* pixel = PixelAt(x, HORIZON - SKYLINE_HEIGHT + y);
            if (what == 2) {
                /* Some of the windows burn. */
                int light = Hash(column / 4 * 97 + y / 5) > 0.6f ? Noise(column * 300, (int)(pTime * 9000)) : 170;
                Blend(pixel, light, light * 5 / 8, light / 4, 230);
            } else if (what == 1) {
                Blend(pixel, haze, haze / 4, haze / 4, 240);
            }
        }
    }
}

/* The skull of the project's logo, over the city and behind the name. Its flames flicker, and its eyes glow. The logo cuts
 * its bones off above the name, so they fade out here. */
static void DrawEmblem(double pTime) {
    enum { LEFT = (WIDTH - EMBLEM_WIDTH) / 2, TOP = 1 };
    int x, y, side, glow = 130 + (int)(80 * sin(pTime * 2.3));

    for (y = 0; y < EMBLEM_HEIGHT; y++) {
        for (x = 0; x < EMBLEM_WIDTH; x++) {
            if (kEmblem[y][x] != ' ') {
                const uint8_t* colour = kEmblem_colours[kEmblem[y][x] - 'a'];
                bool flame = colour[0] > colour[2] + 80;
                /* Less green makes yellow redder, not darker. */
                int green = flame ? 120 + Noise(x * 1500, y * 900 + (int)(pTime * 26000)) * 8 / 15 : 256;
                Blend(PixelAt(LEFT + x, TOP + y), colour[0], (colour[1] * green) >> 8, colour[2],
                    Clamp((EMBLEM_HEIGHT - y) * 14, 0, 256));
            }
        }
    }
    for (side = 0; side < 2; side++) {
        Glow(LEFT + (side ? 0.59f : 0.37f) * EMBLEM_WIDTH, TOP + 0.61f * EMBLEM_HEIGHT, 15, glow, glow / 4, 0);
    }
}

/* How far the road has turned at a row, in pixels: more in the distance. */
static float RoadBend(int pRow, float pBend) {
    float far_away = 1 - (pRow - HORIZON) / (float)(HEIGHT - HORIZON);

    return pBend * far_away * far_away * far_away;
}

/* The road and the ground beside it. They are wet: the picture above the horizon is seen in them again. */
static void DrawRoad(double pTime, float pBend) {
    static uint8_t above[(HORIZON + 1) * WIDTH * 3];
    double travelled = pTime * SPEED;
    int x, y;

    memcpy(above, gScene_pixels, HORIZON * WIDTH * 3);
    for (y = HORIZON; y < HEIGHT; y++) {
        /* Behind the panel, where little of it shows, every second row is enough. */
        if (y > PANEL_TOP && y < PANEL_BOTTOM && y & 1) {
            memcpy(PixelAt(0, y), PixelAt(0, y - 1), WIDTH * 3);
            continue;
        }
        float below = y - HORIZON + 0.5f;
        float distance = FOCAL * CAMERA_HEIGHT / below;
        double along = distance + travelled;
        float metre = below / CAMERA_HEIGHT; /* in pixels */
        float middle = WIDTH / 2 + RoadBend(y, pBend);
        int v = (int)(fmod(along, 256.0) * 256 * 4);
        int puddle_v = (int)(fmod(along, 1024.0) * 64);
        bool dash = fmod(along, 9.0) < 3.6, kerb = fmod(along, 3.0) < 1.5;
        int detail = Clamp((int)(below * 3), 20, 256); /* less of it in the distance, where it would flicker */
        int haze = Clamp(200 - (int)(below * 5), 0, 256);
        int mirrored = HORIZON - 1 - (int)(below * 0.72f);
        uint8_t* pixel = PixelAt(0, y);
        float across = (0 - middle) / metre;
        for (x = 0; x < WIDTH; x++, pixel += 3, across += 1 / metre) {
            float side = fabsf(across);
            int u = (int)(across * 256 * 6);
            int grain = ((Noise(u * 2, v) - 128) * detail) >> 8;
            int puddle = Clamp((Noise((int)(across * 256 * 3) + 5000, puddle_v * 3) - 96) * 3, 40, 255);
            int r, g, b, wave, wet;
            const uint8_t* seen;

            if (side < ROAD_HALF_WIDTH) {
                r = 30 + grain / 5;
                g = 27 + grain / 5;
                b = 32 + grain / 5;
                if ((side < 0.09f && dash) || (side > ROAD_HALF_WIDTH - 0.5f && side < ROAD_HALF_WIDTH - 0.34f)) {
                    r = 168 + grain;
                    g = 150 + grain;
                    b = 118 + grain;
                }
                wet = puddle;
            } else if (side < ROAD_HALF_WIDTH + 0.45f) {
                r = kerb ? 150 : 130;
                g = kerb ? 18 : 118;
                b = kerb ? 14 : 104;
                wet = 60;
            } else {
                r = 26 + grain / 6;
                g = 16 + grain / 7;
                b = 13 + grain / 8;
                wet = puddle / 3;
            }
            /* The nearer, the more the water moves the reflection. */
            wave = ((Noise(u * 2 + (int)(pTime * 700), v / 2) - 128) * (int)(below + 12)) >> 10;
            seen = above + (Clamp(mirrored + wave, 0, HORIZON - 1) * WIDTH + Clamp(x + wave / 2, 0, WIDTH - 1)) * 3;
            r = r + ((seen[0] * wet) >> 8);
            g = g + ((seen[1] * wet) >> 8);
            b = b + ((seen[2] * wet) >> 8);
            r += ((226 - r) * haze) >> 8;
            g += ((84 - g) * haze) >> 8;
            b += ((26 - b) * haze) >> 8;
            pixel[0] = (uint8_t)Clamp(r, 0, 255);
            pixel[1] = (uint8_t)Clamp(g, 0, 255);
            pixel[2] = (uint8_t)Clamp(b, 0, 255);
        }
    }
}

/* Street lamps that rush by, the farthest first, with their light on the wet road. */
static void DrawLamps(double pTime, float pBend) {
    double travelled = pTime * SPEED;
    float first = (float)(LAMP_SPACING - fmod(travelled, LAMP_SPACING));
    int lamp, side, y;

    for (lamp = 6; lamp >= 0; lamp--) {
        float distance = first + lamp * LAMP_SPACING;
        float metre = FOCAL / distance;
        int foot = (int)(HORIZON + CAMERA_HEIGHT * metre);
        float light = ClampF(1.3f - distance / 150, 0, 1);

        if (foot >= HEIGHT) {
            continue;
        }
        for (side = -1; side <= 1; side += 2) {
            float x = WIDTH / 2 + RoadBend(foot, pBend) + side * (ROAD_HALF_WIDTH + 1.4f) * metre;
            float head_x = x - side * 1.3f * metre;
            int head = (int)(HORIZON - (5.6f - CAMERA_HEIGHT) * metre);
            int width = Clamp((int)(0.13f * metre), 1, 12);
            int column;

            for (y = Clamp(head, 0, HEIGHT); y < foot; y++) {
                for (column = Clamp((int)x, 0, WIDTH); column < Clamp((int)x + width, 0, WIDTH); column++) {
                    Blend(PixelAt(column, y), 22 + 60 * (column == (int)x), 12 + 26 * (column == (int)x), 14, 240);
                }
            }
            for (y = Clamp(head, 0, HEIGHT); y < Clamp(head + width, 0, HEIGHT); y++) {
                int from = Clamp((int)(side < 0 ? x : head_x), 0, WIDTH), to = Clamp((int)(side < 0 ? head_x : x), 0, WIDTH);
                for (column = from; column < to; column++) {
                    Blend(PixelAt(column, y), 26, 14, 16, 240);
                }
            }
            Glow(head_x, (float)head + width, 1.7f * metre, (int)(255 * light), (int)(176 * light), (int)(92 * light));
            Glow(head_x, foot + 0.9f * metre, 1.2f * metre, (int)(90 * light), (int)(52 * light), (int)(20 * light));
        }
    }
}

/* Embers in the wind, some of them close to the camera. */
static void DrawEmbers(double pTime) {
    int i;

    for (i = 0; i < 90; i++) {
        float near_by = Hash(i + 100);
        float life = (float)fmod(pTime * (0.10f + 0.22f * near_by) + Hash(i), 1.0);
        float x = Hash(i + 200) * (WIDTH + 80) - 40 + sinf(life * 9 + i) * (8 + 26 * near_by);
        float y = 330 - life * 380;
        float light = ClampF(life * 6, 0, 1) * ClampF((1 - life) * 2, 0, 1) * (0.6f + 0.4f * sinf((float)pTime * 11 + i * 7));

        Glow(x, y, 1.5f + 3.5f * near_by * near_by, (int)(400 * light), (int)(190 * light), (int)(60 * light));
    }
}

static void DrawSparks(double pTime) {
    int burst, i, step;

    for (burst = 0; burst < BURSTS; burst++) {
        if (gBursts[burst].start < 0) {
            gBursts[burst].start = pTime;
        }
        for (i = 0; i < SPARKS; i++) {
            float age = (float)(pTime - gBursts[burst].start) / (0.35f + 0.5f * Hash(i));
            float angle = Hash(i + 40) * 6.283f, speed = 40 + 170 * Hash(i + 80);

            if (gBursts[burst].start == 0 || age >= 1) {
                continue;
            }
            for (step = 0; step < 3; step++) {
                /* A short tail, along the way that it came. */
                float t = (age - step * 0.03f) * 0.6f;
                float light = (1 - age) * (1 - step * 0.3f);
                if (t > 0) {
                    Glow(gBursts[burst].x + cosf(angle) * speed * t, gBursts[burst].y + sinf(angle) * speed * t + 260 * t * t, 3.2f,
                        (int)(420 * light), (int)(300 * light), (int)(130 * light));
                }
            }
        }
    }
}

void Scene_Sparks(int pX, int pY) {
    gBursts[gNext_burst].x = pX;
    gBursts[gNext_burst].y = pY;
    gBursts[gNext_burst].start = -1;
    gNext_burst = (gNext_burst + 1) % BURSTS;
}

void Scene_Icon(uint8_t* pPixels, int pSize) {
    enum { LEFT = (kScene_icon_size - EMBLEM_WIDTH) / 2, TOP = (kScene_icon_size - EMBLEM_HEIGHT) / 2 };
    int step = kScene_icon_size / pSize, x, y, i;

    for (i = 0; i < pSize * pSize; i++) {
        int sum[3] = { 0, 0, 0 }, count = 0;
        for (y = i / pSize * step - TOP; y < (i / pSize + 1) * step - TOP; y++) {
            for (x = i % pSize * step - LEFT; x < (i % pSize + 1) * step - LEFT; x++) {
                if (x >= 0 && x < EMBLEM_WIDTH && y >= 0 && y < EMBLEM_HEIGHT && kEmblem[y][x] != ' ') {
                    const uint8_t* colour = kEmblem_colours[kEmblem[y][x] - 'a'];
                    sum[0] += colour[0];
                    sum[1] += colour[1];
                    sum[2] += colour[2];
                    count++;
                }
            }
        }
        pPixels[i * 4 + 0] = (uint8_t)(count ? sum[0] / count : 0);
        pPixels[i * 4 + 1] = (uint8_t)(count ? sum[1] / count : 0);
        pPixels[i * 4 + 2] = (uint8_t)(count ? sum[2] / count : 0);
        pPixels[i * 4 + 3] = (uint8_t)(count * 255 / (step * step));
    }
}

/* Turns the picture into one of 320 x 240 with 6 levels per colour, in a pattern of dots. */
static void MakeOriginalLook(void) {
    static const int dots[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };
    int x, y, i;

    for (y = 0; y < HEIGHT; y += 2) {
        for (x = 0; x < WIDTH; x += 2) {
            uint8_t* pixel = PixelAt(x, y);
            int dot = dots[(y / 2) & 3][(x / 2) & 3] * 3 + 1;
            for (i = 0; i < 3; i++) {
                int level = (pixel[i] * 5 + dot * 5) / 255;
                pixel[i] = (uint8_t)(Clamp(level, 0, 5) * 51);
            }
            memcpy(pixel + 3, pixel, 3);
        }
        memcpy(PixelAt(0, y + 1), PixelAt(0, y), WIDTH * 3);
    }
}

void Scene_Draw(uint8_t* pPixels, const tScene_view* pView) {
    static bool ready;
    static double previous;
    double time = pView->time;
    float bend = 95 * sinf((float)time * 0.31f) + 45 * sinf((float)time * 0.17f + 1);
    float sway = 0.7f * sinf((float)time * 0.53f) + 0.25f * sinf((float)time * 1.3f);
    int steps, i;

    if (!ready) {
        ready = true;
        MakeTables();
        /* Let it burn already when the window opens. */
        for (i = 0; i < 60; i++) {
            StepFire();
        }
    }
    gScene_pixels = pPixels;
    /* After a pause, such as a minimised window, the fire goes on from where it was. */
    steps = Clamp((int)(time * FIRE_RATE) - (int)(previous * FIRE_RATE), 0, 4);
    gElapsed = (float)(time - previous);
    previous = time;
    for (i = 0; i < steps; i++) {
        StepFire();
    }

    DrawSky(time);
    DrawSkyline(0, 200 + 60 * sinf((float)time * 0.31f - 1.2f), time);
    DrawFire();
    DrawSkyline(1, 200 + 110 * sinf((float)time * 0.31f - 1.2f), time);
    DrawEmblem(time);
    DrawLogo(pView);
    DrawRoad(time, bend);
    DrawLamps(time, bend);
    DrawLogoAgain();
    DrawCar(time, sway, 0.05f * cosf((float)time * 0.53f));
    DrawEmbers(time);
    if (pView->original_look) {
        MakeOriginalLook();
    }
    DrawPanel(pView);
    DrawScroller(time);
    DrawSparks(time);
    if (time < 0.5) {
        for (i = 0; i < WIDTH * HEIGHT * 3; i++) {
            pPixels[i] = (uint8_t)(pPixels[i] * time * 2);
        }
    }
}
