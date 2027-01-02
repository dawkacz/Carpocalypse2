#include "second_screen.h"

#include <brender/brender.h>

#include <math.h>
#include <stddef.h>

typedef struct tRect {
    int x, y, w, h;
} tRect;

static const tRect kMap = { 0, 0, 208, 197 };

/* The column to the right of the map. */
#define SIDE_X 212
#define SIDE_W (SECOND_SCREEN_W - SIDE_X - 2)

static const tRect kButtons[kSecond_screen_button_count] = {
    { 0, 0, 0, 0 },
    { 0, 0, 208, 197 },
    { 1, 200, 32, 39 },
    { 35, 200, 96, 39 },
    { 133, 200, 32, 39 },
    { 169, 200, 48, 39 },
    { 219, 200, 48, 39 },
    { 269, 200, 50, 39 },
    { SIDE_X - 2, 75, SIDE_W + 4, 14 },
    { SIDE_X - 2, 89, SIDE_W + 4, 14 },
    { SIDE_X - 2, 103, SIDE_W + 4, 14 },
};

#define COLOUR_BACK SECOND_SCREEN_RGB(10, 14, 30)
#define COLOUR_BUTTON SECOND_SCREEN_RGB(28, 40, 84)
#define COLOUR_PRESSED SECOND_SCREEN_RGB(170, 100, 20)
#define COLOUR_RIM SECOND_SCREEN_RGB(80, 110, 180)
#define COLOUR_TEXT SECOND_SCREEN_RGB(200, 220, 255)
#define COLOUR_BRIGHT SECOND_SCREEN_RGB(255, 200, 60)
#define COLOUR_FAINT SECOND_SCREEN_RGB(70, 85, 125)
#define COLOUR_BLACK SECOND_SCREEN_RGB(0, 0, 0)

/* Pictures on the buttons, 11x11; bit 10 is the left column. */
#define ICON_SIZE 11
static const unsigned short kIcon_previous[ICON_SIZE] = {
    0x006, 0x00E, 0x01E, 0x03E, 0x07E, 0x0FE, 0x07E, 0x03E, 0x01E, 0x00E, 0x006
};
static const unsigned short kIcon_next[ICON_SIZE] = {
    0x300, 0x380, 0x3C0, 0x3E0, 0x3F0, 0x3F8, 0x3F0, 0x3E0, 0x3C0, 0x380, 0x300
};
/* A spanner. */
static const unsigned short kIcon_repair[ICON_SIZE] = {
    0x038, 0x070, 0x061, 0x073, 0x07F, 0x0FE, 0x1C0, 0x380, 0x700, 0x600, 0x000
};
/* An arrow that turns back. */
static const unsigned short kIcon_recover[ICON_SIZE] = {
    0x0F2, 0x1FE, 0x30E, 0x61E, 0x600, 0x600, 0x600, 0x603, 0x306, 0x1FC, 0x0F8
};
static const unsigned short kIcon_camera[ICON_SIZE] = {
    0x000, 0x070, 0x7FF, 0x401, 0x471, 0x4D9, 0x4D9, 0x471, 0x401, 0x7FF, 0x000
};

/* ------------------------------------------------------------------------------------------------- simple shapes --- */

static void Put(uint16_t* pixels, int x, int y, uint16_t colour) {
    if (x >= 0 && x < SECOND_SCREEN_W && y >= 0 && y < SECOND_SCREEN_H) {
        pixels[SECOND_SCREEN_PIXEL(x, y)] = colour;
    }
}

static void Fill(uint16_t* pixels, int x, int y, int w, int h, uint16_t colour) {
    int i, j;

    for (i = x; i < x + w; i++) {
        uint16_t* column = &pixels[SECOND_SCREEN_PIXEL(i, y + h - 1)];

        for (j = 0; j < h; j++) {
            column[j] = colour;
        }
    }
}

static void Frame(uint16_t* pixels, const tRect* r, uint16_t colour) {
    Fill(pixels, r->x, r->y, r->w, 1, colour);
    Fill(pixels, r->x, r->y + r->h - 1, r->w, 1, colour);
    Fill(pixels, r->x, r->y, 1, r->h, colour);
    Fill(pixels, r->x + r->w - 1, r->y, 1, r->h, colour);
}

/* ---------------------------------------------------------------------------------------------------------- text --- */

static int TextWidth(const br_font* font, const char* text) {
    int w = 0;

    for (; *text != '\0'; text++) {
        w += font->width[(unsigned char)*text] + 1;
    }
    return w > 0 ? w - 1 : 0;
}

/* Writes what fits between x and right, each pixel of the letters scale wide and high. Returns where it ends. */
static int Text(uint16_t* pixels, const br_font* font, int x, int y, int right, int scale, uint16_t colour, const char* text) {
    for (; *text != '\0'; text++) {
        unsigned char c = (unsigned char)*text;
        const br_uint_8* glyph = &font->glyphs[font->encoding[c]];
        int w = font->width[c];
        int stride = (w + 7) / 8;
        int i, j;

        if (x + w * scale > right) {
            break;
        }
        for (j = 0; j < font->glyph_y; j++) {
            for (i = 0; i < w; i++) {
                if (glyph[j * stride + i / 8] & (0x80 >> (i % 8))) {
                    Fill(pixels, x + i * scale, y + j * scale, scale, scale, colour);
                }
            }
        }
        x += (w + 1) * scale;
    }
    return x;
}

static void TextCentred(uint16_t* pixels, const br_font* font, const tRect* r, int y, int scale, uint16_t colour, const char* text) {
    int x = r->x + (r->w - TextWidth(font, text) * scale) / 2;

    Text(pixels, font, x < r->x + 1 ? r->x + 1 : x, y, r->x + r->w, scale, colour, text);
}

/* ------------------------------------------------------------------------------------------------------ pictures --- */

/* Lays a colour over a pixel; opacity 0 to 15. */
static uint16_t Mix(uint16_t under, int r, int g, int b, int opacity) {
    int ur = (under >> 11) << 3, ug = ((under >> 5) & 0x3F) << 2, ub = (under & 0x1F) << 3;

    return SECOND_SCREEN_RGB(ur + (r - ur) * opacity / 15, ug + (g - ug) * opacity / 15, ub + (b - ub) * opacity / 15);
}

static uint16_t Blend(uint16_t under, uint16_t texel, tSecond_screen_format format) {
    if (format == kSecond_screen_argb4444) {
        return Mix(under, ((texel >> 8) & 0xF) * 17, ((texel >> 4) & 0xF) * 17, (texel & 0xF) * 17, texel >> 12);
    }
    return texel != 0 ? texel : under;
}

/* Draws a picture as large as it gets in r with its shape kept, in the middle. */
static void Image(uint16_t* pixels, const tSecond_screen_image* image, const tRect* r) {
    int w = r->w, h = r->h;
    int x0, y0, x, y;

    if (image->pixels == NULL || image->width <= 0 || image->height <= 0) {
        return;
    }
    if (image->width * h > image->height * w) {
        h = image->height * w / image->width;
    } else {
        w = image->width * h / image->height;
    }
    x0 = r->x + (r->w - w) / 2;
    y0 = r->y + (r->h - h) / 2;
    for (y = 0; y < h; y++) {
        const uint16_t* row = (const uint16_t*)((const char*)image->pixels + y * image->height / h * image->row_bytes);

        for (x = 0; x < w; x++) {
            uint16_t* p = &pixels[SECOND_SCREEN_PIXEL(x0 + x, y0 + y)];

            *p = Blend(*p, row[x * image->width / w], image->format);
        }
    }
}

static void Icon(uint16_t* pixels, const unsigned short* bits, int x, int y, uint16_t colour) {
    int i, j;

    for (j = 0; j < ICON_SIZE; j++) {
        for (i = 0; i < ICON_SIZE; i++) {
            if (bits[j] & (1 << (ICON_SIZE - 1 - i))) {
                Put(pixels, x + i, y + j, colour);
            }
        }
    }
}

/* ----------------------------------------------------------------------------------------------------------- map --- */

/* Which part of the map is on the screen: the pixel (left, top) of the map is at the corner, and each is scale large. */
typedef struct tWindow {
    float left, top, scale;
} tWindow;

/* The start of a piece of the given size around the middle that stays inside the map; one that is larger than the map has
 * the map in its middle. */
static float KeepInside(float middle, float size, float map_size) {
    float start = middle - size / 2.f;

    if (size >= map_size) {
        return (map_size - size) / 2.f;
    }
    if (start < 0.f) {
        return 0.f;
    }
    return start > map_size - size ? map_size - size : start;
}

static void ChooseWindow(const tSecond_screen_view* view, tWindow* window) {
    float w = (float)view->map.width, h = (float)view->map.height;

    switch (view->zoom) {
    case kSecond_screen_zoom_near:
        window->scale = 2.f;
        break;
    case kSecond_screen_zoom_all:
        window->scale = (float)kMap.w / w < (float)kMap.h / h ? (float)kMap.w / w : (float)kMap.h / h;
        break;
    default:
        window->scale = 1.f;
        break;
    }
    window->left = KeepInside(view->player_x, (float)kMap.w / window->scale, w);
    window->top = KeepInside(view->player_y, (float)kMap.h / window->scale, h);
}

static void DrawMapPicture(uint16_t* pixels, const tSecond_screen_image* map, const tWindow* window) {
    /* 16.16 fixed point: this is most of the pixels of the picture. */
    int step = (int)(65536.f / window->scale);
    int left = (int)(window->left * 65536.f), top = (int)(window->top * 65536.f);
    int x, y;

    for (x = 0; x < kMap.w; x++) {
        int u = (left + x * step) >> 16;
        uint16_t* column = &pixels[SECOND_SCREEN_PIXEL(kMap.x + x, kMap.y + kMap.h - 1)];

        for (y = 0; y < kMap.h; y++) {
            int v = (top + (kMap.h - 1 - y) * step) >> 16;

            column[y] = u >= 0 && u < map->width && v >= 0 && v < map->height
                ? *(const uint16_t*)((const char*)map->pixels + v * map->row_bytes + u * 2)
                : COLOUR_BLACK;
        }
    }
}

static void PutOnMap(uint16_t* pixels, int x, int y, uint16_t colour) {
    if (x >= kMap.x && x < kMap.x + kMap.w && y >= kMap.y && y < kMap.y + kMap.h) {
        pixels[SECOND_SCREEN_PIXEL(x, y)] = colour;
    }
}

/* A dart of the given length around (x, y) with its tip along (dx, dy), in a black rim. */
static void DrawDart(uint16_t* pixels, float x, float y, float dx, float dy, float length, uint16_t colour) {
    float n = sqrtf(dx * dx + dy * dy);
    int reach = (int)length + 1;
    int i, j;

    if (n < 1e-6f) {
        dx = 0.f;
        dy = -1.f;
    } else {
        dx /= n;
        dy /= n;
    }
    for (j = -reach; j <= reach; j++) {
        for (i = -reach; i <= reach; i++) {
            float along = (float)i * dx + (float)j * dy;
            float across = fabsf((float)i * dy - (float)j * dx);
            /* The sides run from the tip (along = length) to the back corners (along = -length). */
            float inside = (length - along) * .4f - across;

            if (along >= -length && inside >= 0.f) {
                PutOnMap(pixels, (int)x + i, (int)y + j, inside < 1.f || along < -length + 1.f ? COLOUR_BLACK : colour);
            }
        }
    }
}

static void DrawCheckpoint(uint16_t* pixels, int x, int y, int number, int next) {
    uint16_t colour = next ? COLOUR_BRIGHT : COLOUR_TEXT;
    int r = next ? 8 : 6;
    char digit[2];
    int i, j;

    for (j = -r; j <= r; j++) {
        for (i = -r; i <= r; i++) {
            int d = i * i + j * j;

            if (d <= r * r + 1) {
                PutOnMap(pixels, x + i, y + j, d >= (r - 1) * (r - 1) ? colour : COLOUR_BLACK);
            }
        }
    }
    digit[0] = (char)('0' + number % 10);
    digit[1] = '\0';
    /* Whole on the map: Text does not cut letters off at its edges. */
    if (x >= kMap.x + 5 && x < kMap.x + kMap.w - 5 && y >= kMap.y + 5 && y < kMap.y + kMap.h - 5) {
        Text(pixels, BrFontProp7x9, x - TextWidth(BrFontProp7x9, digit) / 2, y - 4, kMap.x + kMap.w, 1, colour, digit);
    }
}

static float Clamp(float v, float low, float high) {
    return v < low ? low : v > high ? high : v;
}

static void DrawMap(uint16_t* pixels, const tSecond_screen_view* view) {
    tWindow window;
    int i;

    if (view->map.pixels == NULL || view->map.width <= 0 || view->map.height <= 0) {
        Fill(pixels, kMap.x, kMap.y, kMap.w, kMap.h, COLOUR_BLACK);
        return;
    }
    ChooseWindow(view, &window);
    DrawMapPicture(pixels, &view->map, &window);
    for (i = 0; i < view->marker_count && i < SECOND_SCREEN_MARKERS; i++) {
        const tSecond_screen_marker* m = &view->markers[i];
        float x = (float)kMap.x + (m->x - window.left) * window.scale;
        float y = (float)kMap.y + (m->y - window.top) * window.scale;

        /* Far outside, a number may not even fit an int. */
        if (m->kind == kSecond_screen_next_checkpoint) {
            x = Clamp(x, (float)kMap.x + 9.f, (float)(kMap.x + kMap.w) - 10.f);
            y = Clamp(y, (float)kMap.y + 9.f, (float)(kMap.y + kMap.h) - 10.f);
        } else if (!(x > -20.f && x < (float)kMap.w + 20.f && y > -20.f && y < (float)kMap.h + 20.f)) {
            continue;
        }
        switch (m->kind) {
        case kSecond_screen_dot: {
            int dx, dy;

            for (dy = -2; dy <= 2; dy++) {
                for (dx = -2; dx <= 2; dx++) {
                    PutOnMap(pixels, (int)x + dx, (int)y + dy,
                        dx == -2 || dx == 2 || dy == -2 || dy == 2 ? COLOUR_BLACK : m->colour);
                }
            }
            break;
        }
        case kSecond_screen_car:
            DrawDart(pixels, x, y, m->dx, m->dy, 5.f, m->colour);
            break;
        case kSecond_screen_player:
            DrawDart(pixels, x, y, m->dx, m->dy, 7.f, m->colour);
            break;
        default:
            DrawCheckpoint(pixels, (int)x, (int)y, m->number, m->kind == kSecond_screen_next_checkpoint);
            break;
        }
    }
}

/* ------------------------------------------------------------------------------------------- the rest of the panel --- */

/* The most that a car can have of armour, power or offence. */
#define LEVEL_STEPS 30

/* The bar for one of them: lit for each step the car has, faint for each it can buy, and dark for the rest. */
static void DrawLevel(uint16_t* pixels, tSecond_screen_button button, const char* letter, int level, int slots, uint16_t colour,
    unsigned pressed) {
    const tRect* r = &kButtons[button];
    int i;

    if (pressed & (1u << button)) {
        Fill(pixels, r->x, r->y, r->w, r->h, COLOUR_PRESSED);
    }
    Text(pixels, BrFontProp7x9, SIDE_X, r->y + 3, SECOND_SCREEN_W, 1, colour, letter);
    for (i = 0; i < LEVEL_STEPS; i++) {
        Fill(pixels, SIDE_X + 13 + i * 3, r->y + 3, 2, 9, i < level ? colour : i < slots ? COLOUR_FAINT : COLOUR_BUTTON);
    }
}

static void DrawSide(uint16_t* pixels, const tSecond_screen_view* view, unsigned pressed) {
    static const tRect clock = { SIDE_X, 0, SIDE_W, 24 };
    static const tRect damage = { SIDE_X, 119, 40, 78 };
    int i, y;

    TextCentred(pixels, BrFontProp7x9, &clock, 4, 2, COLOUR_BRIGHT, view->timer);
    y = 28;
    for (i = 0; i < SECOND_SCREEN_LINES; i++) {
        const char* line = view->lines[i];
        const br_font* font = TextWidth(BrFontProp7x9, line) <= SIDE_W ? BrFontProp7x9 : BrFontProp4x6;

        if (line[0] != '\0') {
            Text(pixels, font, SIDE_X, y, SECOND_SCREEN_W, 1, COLOUR_TEXT, line);
            y += 12;
        }
    }
    DrawLevel(pixels, kSecond_screen_buy_armour, "A", view->levels[0], view->slots[0], SECOND_SCREEN_RGB(90, 150, 255), pressed);
    DrawLevel(pixels, kSecond_screen_buy_power, "P", view->levels[1], view->slots[1], SECOND_SCREEN_RGB(250, 200, 50), pressed);
    DrawLevel(pixels, kSecond_screen_buy_offence, "O", view->levels[2], view->slots[2], SECOND_SCREEN_RGB(240, 70, 50), pressed);
    Image(pixels, &view->damage, &damage);
    for (i = 0; i < view->active_count && i < SECOND_SCREEN_ACTIVE_POWERUPS; i++) {
        tRect icon = { SIDE_X + 44, 119 + i * 20, 19, 19 };

        Image(pixels, &view->active[i].icon, &icon);
        Text(pixels, BrFontProp7x9, icon.x + 23, icon.y + 6, SECOND_SCREEN_W, 1, COLOUR_BRIGHT, view->active[i].amount);
    }
}

static void DrawButton(uint16_t* pixels, tSecond_screen_button button, unsigned pressed) {
    const tRect* r = &kButtons[button];

    Fill(pixels, r->x, r->y, r->w, r->h, pressed & (1u << button) ? COLOUR_PRESSED : COLOUR_BUTTON);
    Frame(pixels, r, COLOUR_RIM);
}

static void DrawButtons(uint16_t* pixels, const tSecond_screen_view* view, unsigned pressed) {
    static const struct {
        tSecond_screen_button button;
        const unsigned short* icon;
        const char* label;
    } kPlain[] = {
        { kSecond_screen_previous, kIcon_previous, NULL },
        { kSecond_screen_next, kIcon_next, NULL },
        { kSecond_screen_repair, kIcon_repair, "REPAIR" },
        { kSecond_screen_recover, kIcon_recover, "RECOVER" },
        { kSecond_screen_camera, kIcon_camera, "CAMERA" },
    };
    const tRect* use = &kButtons[kSecond_screen_use];
    size_t i;

    for (i = 0; i < sizeof(kPlain) / sizeof(kPlain[0]); i++) {
        const tRect* r = &kButtons[kPlain[i].button];
        int chooses = kPlain[i].label == NULL;
        /* There is nothing to choose from with one powerup or none. */
        uint16_t colour = chooses && view->item_count < 2 ? COLOUR_FAINT : COLOUR_TEXT;

        DrawButton(pixels, kPlain[i].button, pressed);
        Icon(pixels, kPlain[i].icon, r->x + (r->w - ICON_SIZE) / 2, r->y + (chooses ? 14 : 8), colour);
        if (!chooses) {
            TextCentred(pixels, BrFontProp4x6, r, r->y + 26, 1, colour, kPlain[i].label);
        }
    }
    DrawButton(pixels, kSecond_screen_use, pressed);
    if (view->has_item) {
        tRect icon = { use->x + 3, use->y + 4, 32, 32 };

        Image(pixels, &view->item.icon, &icon);
        Text(pixels, BrFontProp7x9, use->x + 40, use->y + 8, use->x + use->w - 1, 1, COLOUR_BRIGHT, view->item.amount);
        Text(pixels, BrFontProp4x6, use->x + 40, use->y + 24, use->x + use->w - 1, 1, COLOUR_TEXT, view->item.name);
    } else {
        Fill(pixels, use->x + use->w / 2 - 6, use->y + use->h / 2, 12, 1, COLOUR_FAINT);
    }
}

tSecond_screen_button SecondScreen_ButtonAt(int x, int y) {
    int i;

    for (i = kSecond_screen_no_button + 1; i < kSecond_screen_button_count; i++) {
        const tRect* r = &kButtons[i];

        if (x >= r->x && x < r->x + r->w && y >= r->y && y < r->y + r->h) {
            return (tSecond_screen_button)i;
        }
    }
    return kSecond_screen_no_button;
}

void SecondScreen_Draw(uint16_t* pixels, const tSecond_screen_view* view, unsigned pressed) {
    Fill(pixels, kMap.x + kMap.w, 0, SECOND_SCREEN_W - kMap.w, SECOND_SCREEN_H, COLOUR_BACK);
    Fill(pixels, 0, kMap.y + kMap.h, kMap.w, SECOND_SCREEN_H - kMap.h, COLOUR_BACK);
    DrawMap(pixels, view);
    DrawSide(pixels, view, pressed);
    DrawButtons(pixels, view, pressed);
}
