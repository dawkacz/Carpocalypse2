/* The front of the launcher's picture: the metal panel with its controls, the letters on it, and the scroller. */
#include "scene_parts.h"

#include <math.h>
#include <string.h>

enum {
    PANEL_LEFT = 10,
    PANEL_RIGHT = WIDTH - 10,
    SCROLLER_ROW = 459,
    /* The largest letter, with room for its lines to be thick. */
    GLYPH_SIZE = 56,
    TEXT_SIZES = 3,
};

/* The lines of each letter from ' ' to 'Z' (LetterStrokes). */
static const char* const kStrokes[] = {
    "", "0004 0606", "", "", "", "", "", "0001", "10010516", "00111506", "", "0343 2125", "0607", "0333", "0606", "0640",
    "103041453616050110", "011016", "01103041420646", "0110304142334445361605 1333", "36300444", "400003334445361605",
    "4130100105163645443303", "00402326", "103041423313020110 1304051636454433", "0516364541301001021343", "0202 0505", "",
    "", "0242 0444", "", "", "", "060110304146 0444", "00304142334445360600 0333", "4130100105163645", "00304145360600",
    "40000646 0333", "400006 0333", "41301001051636454323", "0006 4046 0343", "0006", "404536160504", "0006 400346", "000646",
    "0600234046", "06004640", "103041453616050110", "06003041423303", "103041453616050110 2446", "06003041423303 2346",
    "413010010213334445361605", "0040 2026", "000516364540", "002640", "0006244640", "0046 4006", "002340 2326", "00400646",
};

/* The sizes of text: how high a capital letter is, and half the thickness of its lines, in pixels. */
static const struct {
    float height, thickness;
} kSizes[TEXT_SIZES] = { { 8, 0.72f }, { 13, 1.25f }, { 30, 3.4f } };

/* How much of each pixel a letter covers. Letters are drawn once, when they are first needed. */
typedef struct tGlyph {
    bool ready;
    int advance;
    uint8_t cover[GLYPH_SIZE][GLYPH_SIZE];
} tGlyph;

static tGlyph gGlyphs[TEXT_SIZES][sizeof(kStrokes) / sizeof(kStrokes[0])];

enum { GLYPH_MARGIN = 5 };

const char* LetterStrokes(char pLetter) {
    if (pLetter >= 'a' && pLetter <= 'z') {
        pLetter += 'A' - 'a';
    }
    return pLetter >= ' ' && pLetter <= 'Z' ? kStrokes[pLetter - ' '] : "";
}

static float DistanceToLine(float pX, float pY, const char* pLine, float pScale) {
    float ax = (pLine[0] - '0') * pScale, ay = (pLine[1] - '0') * pScale;
    float dx = (pLine[2] - '0') * pScale - ax, dy = (pLine[3] - '0') * pScale - ay;
    float t = ClampF(((pX - ax) * dx + (pY - ay) * dy) / (dx * dx + dy * dy + 1e-6f), 0, 1);

    dx = pX - ax - dx * t;
    dy = pY - ay - dy * t;
    return sqrtf(dx * dx + dy * dy);
}

static const tGlyph* GetGlyph(int pSize, char pLetter) {
    const char* strokes = LetterStrokes(pLetter);
    int index = pLetter >= 'a' && pLetter <= 'z' ? pLetter - 'a' + 'A' - ' ' : pLetter - ' ';
    tGlyph* glyph = &gGlyphs[pSize][index < 0 || index >= (int)(sizeof(kStrokes) / sizeof(kStrokes[0])) ? 0 : index];
    float scale = kSizes[pSize].height / 6;
    int x, y, right = 0;
    const char* s;

    if (glyph->ready) {
        return glyph;
    }
    glyph->ready = true;
    for (s = strokes; *s; s += s[2] == ' ' ? 3 : 2) {
        right = s[0] - '0' > right ? s[0] - '0' : right;
    }
    glyph->advance = *strokes ? (int)(right * scale + 2 * kSizes[pSize].thickness + scale * 1.25f + 0.5f) : (int)(scale * 3.4f);
    for (y = 0; y < GLYPH_SIZE; y++) {
        for (x = 0; x < GLYPH_SIZE; x++) {
            float nearest = 1e9f;
            for (s = strokes; *s; s += s[2] == ' ' ? 3 : 2) {
                if (s[2] && s[2] != ' ') {
                    nearest = fminf(nearest, DistanceToLine((float)x - GLYPH_MARGIN, (float)y - GLYPH_MARGIN, s, scale));
                }
            }
            glyph->cover[y][x] = (uint8_t)(255 * ClampF(kSizes[pSize].thickness + 0.5f - nearest, 0, 1));
        }
    }
    return glyph;
}

static int TextWidth(int pSize, const char* pText) {
    int width = 0;

    for (; *pText; pText++) {
        width += *pText == '&' ? 0 : GetGlyph(pSize, *pText)->advance;
    }
    return width;
}

/* Colours of text from its top to its bottom, and how solid it is (0 to 256). */
typedef struct tInk {
    int top[3], bottom[3];
    int alpha;
} tInk;

static void DrawGlyph(const tGlyph* pGlyph, int pSize, int pX, int pY, const tInk* pInk) {
    int height = (int)kSizes[pSize].height, x, y;

    for (y = 0; y < GLYPH_SIZE; y++) {
        int row = pY + y - GLYPH_MARGIN;
        int t = Clamp((y - GLYPH_MARGIN) * 256 / height, 0, 256);
        int r = pInk->top[0] + (((pInk->bottom[0] - pInk->top[0]) * t) >> 8);
        int g = pInk->top[1] + (((pInk->bottom[1] - pInk->top[1]) * t) >> 8);
        int b = pInk->top[2] + (((pInk->bottom[2] - pInk->top[2]) * t) >> 8);
        if (row < 0 || row >= HEIGHT) {
            continue;
        }
        for (x = 0; x < GLYPH_SIZE; x++) {
            int column = pX + x - GLYPH_MARGIN;
            if (pGlyph->cover[y][x] && column >= 0 && column < WIDTH) {
                Blend(PixelAt(column, row), r, g, b, (pGlyph->cover[y][x] * pInk->alpha) >> 8);
            }
        }
    }
}

/* pX and pY are the top left of the first capital letter. '&' underlines the letter after it. */
static void DrawText(int pSize, int pX, int pY, const char* pText, const tInk* pInk) {
    static const tInk shadow = { { 0, 0, 0 }, { 0, 0, 0 }, 200 };
    int pass, x, i;

    for (pass = 0; pass < 2; pass++) {
        const tInk* ink = pass ? pInk : &shadow;
        const char* text;
        int offset = pass ? 0 : pSize == TEXT_SIZES - 1 ? 2 : 1;
        for (x = pX + offset, text = pText; *text; text++) {
            const tGlyph* glyph;
            bool underlined = *text == '&' && text[1];
            text += underlined;
            glyph = GetGlyph(pSize, *text);
            DrawGlyph(glyph, pSize, x, pY + offset, ink);
            if (underlined && pass) {
                int row = pY + (int)kSizes[pSize].height + 3;
                for (i = 0; i < glyph->advance - 2; i++) {
                    Blend(PixelAt(x + i, row), pInk->top[0], pInk->top[1], pInk->top[2], 170);
                }
            }
            x += glyph->advance;
        }
    }
}

static void Fill(int pLeft, int pTop, int pRight, int pBottom, int pR, int pG, int pB, int pAlpha) {
    int x, y;

    for (y = pTop; y < pBottom; y++) {
        for (x = pLeft; x < pRight; x++) {
            Blend(PixelAt(x, y), pR, pG, pB, pAlpha);
        }
    }
}

/* The lit and the dark edges of something that sticks out of the panel, or of a hole in it. */
static void Edges(int pLeft, int pTop, int pRight, int pBottom, bool pRaised, int pAlpha) {
    int top = pRaised ? 255 : 0, bottom = pRaised ? 0 : 255;

    Fill(pLeft, pTop, pRight, pTop + 1, top, top * 7 / 8, top * 3 / 4, pAlpha);
    Fill(pLeft, pTop + 1, pLeft + 1, pBottom, top, top * 7 / 8, top * 3 / 4, pAlpha * 2 / 3);
    Fill(pLeft + 1, pBottom - 1, pRight, pBottom, bottom, bottom * 7 / 8, bottom * 3 / 4, pRaised ? pAlpha : pAlpha / 3);
    Fill(pRight - 1, pTop + 1, pRight, pBottom - 1, bottom, bottom * 7 / 8, bottom * 3 / 4, pRaised ? pAlpha : pAlpha / 3);
}

/* Brushed metal, from pLight dark to bright, over which the light of the fire wanders. */
static void Metal(int pLeft, int pTop, int pRight, int pBottom, int pLight, int pAlpha, double pTime) {
    int x, y;

    for (y = pTop; y < pBottom; y++) {
        int shade = pLight + (pBottom - y) * 18 / (pBottom - pTop);
        for (x = pLeft; x < pRight; x++) {
            int scratch = (Noise(x * 9, y * 7000) - 128) >> 3;
            int fire = Noise(x * 60 + (int)(pTime * 2600), y * 90 + (int)(pTime * 1700));
            int glow = Clamp(fire - 120, 0, 90) >> 1;
            /* A bright line that runs over the metal every few seconds. */
            int sweep = x + y - (int)(fmod(pTime, 6.5) * 420) + 500;
            int shine = sweep > -34 && sweep < 34 ? (34 - (sweep < 0 ? -sweep : sweep)) : 0;
            int level = shade + scratch + shine;
            Blend(PixelAt(x, y), Clamp(level + glow, 0, 255), Clamp(level + glow / 3, 0, 255), Clamp(level + 3, 0, 255), pAlpha);
        }
    }
}

static void Rivet(int pX, int pY) {
    int x, y;

    for (y = -4; y <= 4; y++) {
        for (x = -4; x <= 4; x++) {
            float r = sqrtf((float)(x * x + y * y));
            int light = Clamp(96 - x * 22 - y * 26, 10, 240);
            Blend(PixelAt(pX + x, pY + y), light, light * 7 / 8, light * 4 / 5, (int)(ClampF(4 - r, 0, 1) * 256));
            if (r > 3 && r < 4.6f) {
                Blend(PixelAt(pX + x, pY + y), 0, 0, 0, 130);
            }
        }
    }
}

/* The light around a control that has the keyboard. */
static void Focus(const tScene_control* pControl, double pTime) {
    int light = 150 + (int)(60 * sin(pTime * 5)), i;

    for (i = 1; i <= 4; i++) {
        int l = pControl->x - i, t = pControl->y - i, r = pControl->x + pControl->w + i, b = pControl->y + pControl->h + i;
        int alpha = i == 2 ? light : light / (i + 2);
        Fill(l, t, r, t + 1, 255, 140, 30, alpha);
        Fill(l, b - 1, r, b, 255, 140, 30, alpha);
        Fill(l, t + 1, l + 1, b - 1, 255, 140, 30, alpha);
        Fill(r - 1, t + 1, r, b - 1, 255, 140, 30, alpha);
    }
}

static const tInk kLabel_ink = { { 236, 226, 210 }, { 190, 170, 146 }, 256 };
static const tInk kHot_ink = { { 255, 246, 200 }, { 255, 166, 50 }, 256 };
static const tInk kOff_ink = { { 120, 112, 106 }, { 96, 90, 86 }, 200 };

static const tInk* InkOf(const tScene_control* pControl) {
    return pControl->disabled ? &kOff_ink : pControl->hot || pControl->focused ? &kHot_ink : &kLabel_ink;
}

static void Arrow(int pX, int pY, int pDirection, const tInk* pInk) {
    int x, y;

    for (x = 0; x < 7; x++) {
        for (y = -x; y <= x; y++) {
            Blend(PixelAt(pX + (pDirection < 0 ? x : 6 - x), pY + y), pInk->top[0], pInk->top[1], pInk->top[2], pInk->alpha);
        }
    }
}

static void DrawSelector(const tScene_control* pControl) {
    static const tInk value_ink = { { 255, 214, 110 }, { 255, 120, 24 }, 256 };
    static const tInk off_ink = { { 116, 92, 66 }, { 96, 62, 40 }, 200 };
    int x = pControl->x, y = pControl->y, right = x + pControl->w, bottom = y + pControl->h;
    int box = bottom - 25, row;

    DrawText(0, x + 2, y + 2, pControl->label, InkOf(pControl));
    /* The value is on a dark screen with lines, like a dashboard's. */
    Fill(x, box, right, bottom, 8, 5, 5, 226);
    Edges(x, box, right, bottom, false, 200);
    for (row = box + 2; row < bottom - 1; row += 2) {
        Fill(x + 24, row, right - 24, row + 1, 60, 22, 8, 90);
    }
    DrawText(1, x + (pControl->w - TextWidth(1, pControl->value)) / 2, box + 6, pControl->value,
        pControl->disabled ? &off_ink : &value_ink);
    Arrow(x + 9, box + 12, -1, InkOf(pControl));
    Arrow(right - 16, box + 12, 1, InkOf(pControl));
}

static void DrawSwitch(const tScene_control* pControl) {
    int x = pControl->x + 3, y = pControl->y + (pControl->h - 18) / 2, on = pControl->on;
    int lever = x + (on ? 20 : 2);

    Fill(x, y, x + 40, y + 18, on ? 92 : 10, on ? 18 : 7, on ? 4 : 7, 240);
    Edges(x, y, x + 40, y + 18, false, 210);
    Fill(lever, y + 2, lever + 18, y + 16, 128, 120, 114, 256);
    Fill(lever, y + 2, lever + 18, y + 7, 178, 170, 160, 256);
    Edges(lever, y + 2, lever + 18, y + 16, true, 190);
    Fill(lever + 6, y + 5, lever + 7, y + 13, 40, 36, 34, 220);
    Fill(lever + 9, y + 5, lever + 10, y + 13, 40, 36, 34, 220);
    Fill(lever + 12, y + 5, lever + 13, y + 13, 40, 36, 34, 220);
    if (on) {
        Glow(x + 10.0f, y + 9.0f, 21, 255, 110, 24);
        Glow(x + 10.0f, y + 9.0f, 9, 255, 230, 150);
    }
    DrawText(0, x + 50, y + 5, pControl->label, InkOf(pControl));
}

static void DrawButton(const tScene_control* pControl, double pTime) {
    int x = pControl->x, y = pControl->y, right = x + pControl->w, bottom = y + pControl->h, down = pControl->on;

    Metal(x, y, right, bottom, pControl->hot ? 92 : 68, 256, pTime);
    Edges(x, y, right, bottom, !down, 170);
    DrawText(1, x + (pControl->w - TextWidth(1, pControl->label)) / 2 + down, y + (pControl->h - 13) / 2 + down, pControl->label,
        InkOf(pControl));
}

/* Its flames are noise that rises, and gets thinner on its way up. They grow under the mouse. */
static void DrawFireButton(const tScene_control* pControl, double pTime) {
    static const tInk ink = { { 255, 255, 236 }, { 255, 206, 96 }, 256 };
    static float heat_now;
    int x, y, down = pControl->on, right = pControl->x + pControl->w, bottom = pControl->y + pControl->h;
    int text_x = pControl->x + (pControl->w - TextWidth(2, pControl->label)) / 2 + 3 + down;

    heat_now += ((pControl->hot || pControl->focused ? (pControl->hot ? 1.0f : 0.45f) : 0.2f) - heat_now) * Approach(6.3f);
    for (y = pControl->y; y < bottom; y++) {
        int above = bottom - y;
        for (x = pControl->x; x < right; x++) {
            int flame = Noise(x * 520, y * 260 + (int)(pTime * 30000)) + Noise(x * 1100 + 7000, y * 540 + (int)(pTime * 52000)) / 2;
            int heat = flame - 62 + (int)(86 * heat_now) - above * 150 / pControl->h;
            const uint8_t* colour = FireColour(Clamp(heat, 0, down ? 255 : 226));
            uint8_t* pixel = PixelAt(x, y);
            pixel[0] = (uint8_t)Clamp(colour[0] + 34, 0, 255);
            pixel[1] = (uint8_t)Clamp(colour[1] + 6, 0, 255);
            pixel[2] = (uint8_t)Clamp(colour[2] + 6, 0, 255);
        }
    }
    Edges(pControl->x, pControl->y, right, bottom, !down, 230);
    Edges(pControl->x + 1, pControl->y + 1, right - 1, bottom - 1, !down, 120);
    DrawText(2, text_x, pControl->y + (pControl->h - 30) / 2 + down, pControl->label, &ink);
}

/* The small square buttons of the title bar. */
static void DrawTitleButton(const tScene_control* pControl, double pTime) {
    int x = pControl->x, y = pControl->y, right = x + pControl->w, bottom = y + pControl->h, down = pControl->on;
    int middle = (x + right) / 2 + down, row = (y + bottom) / 2 + down, i;
    const tInk* ink = InkOf(pControl);

    Metal(x, y, right, bottom, pControl->hot ? 96 : 66, 256, pTime);
    Edges(x, y, right, bottom, !down, 190);
    if (pControl->kind == eScene_minimise) {
        Fill(middle - 5, row + 3, middle + 5, row + 5, ink->top[0], ink->top[1], ink->top[2], 256);
        return;
    }
    for (i = 0; i < 9; i++) {
        Fill(middle - 5 + i, row - 4 + i, middle - 3 + i, row - 3 + i, ink->top[0], ink->top[1], ink->top[2], 256);
        Fill(middle - 5 + i, row + 4 - i, middle - 3 + i, row + 5 - i, ink->top[0], ink->top[1], ink->top[2], 256);
    }
}

void Scene_DrawTitle(uint8_t* pPixels, const tScene_view* pView, bool pActive) {
    enum { ICON = 16, ICON_LEFT = 6, ICON_TOP = (kScene_title_height - ICON) / 2 };
    static const tInk active_ink = { { 255, 255, 236 }, { 255, 214, 120 }, 256 };
    static uint8_t icon[ICON * ICON * 4];
    int x, y, i;

    PrepareScene();
    gScene_pixels = pPixels;
    memset(pPixels, 0, kScene_width * kScene_title_height * 3);
    Metal(0, 0, WIDTH, kScene_title_height, 40, 256, pView->time);
    if (pActive) {
        /* As in 1998 the colour fades to the right, but here it is a fire. */
        for (y = 0; y < kScene_title_height; y++) {
            for (x = 0; x < WIDTH; x++) {
                int flame = Noise(x * 300, y * 420 + (int)(pView->time * 16000)) + Noise(x * 800 + 7000, y * 800 + (int)(pView->time * 29000)) / 2;
                const uint8_t* colour = FireColour(Clamp(flame / 2 + 26 - (kScene_title_height - y) * 3, 24, 170));
                Blend(PixelAt(x, y), colour[0], colour[1], colour[2], Clamp(290 - x * 290 / WIDTH, 0, 256));
            }
        }
    }
    Edges(0, 0, WIDTH, kScene_title_height, true, 170);
    if (icon[(ICON / 2 * ICON + ICON / 2) * 4 + 3] == 0) {
        Scene_Icon(icon, ICON);
    }
    for (i = 0; i < ICON * ICON; i++) {
        const uint8_t* pixel = &icon[i * 4];
        Blend(PixelAt(ICON_LEFT + i % ICON, ICON_TOP + i / ICON), pixel[0], pixel[1], pixel[2], pixel[3] + (pixel[3] >> 7));
    }
    DrawText(1, ICON_LEFT + ICON + 8, 5, "CARPOCALYPSE 2", pActive ? &active_ink : &kOff_ink);
    for (i = 0; i < pView->control_count; i++) {
        DrawTitleButton(&pView->controls[i], pView->time);
    }
}

void DrawPanel(const tScene_view* pView) {
    double time = pView->time;
    int i, x;

    /* The panel lets a little of the road through. */
    Metal(PANEL_LEFT, PANEL_TOP, PANEL_RIGHT, PANEL_BOTTOM, 34, 216, time);
    Edges(PANEL_LEFT, PANEL_TOP, PANEL_RIGHT, PANEL_BOTTOM, true, 150);
    Edges(PANEL_LEFT + 3, PANEL_TOP + 3, PANEL_RIGHT - 3, PANEL_BOTTOM - 3, false, 130);
    for (i = 0; i < 2; i++) {
        x = i ? PANEL_RIGHT - 11 : PANEL_LEFT + 10;
        Rivet(x, PANEL_TOP + 10);
        Rivet(x, PANEL_BOTTOM - 11);
    }
    for (i = 0; i < pView->control_count; i++) {
        const tScene_control* control = &pView->controls[i];
        if (control->focused) {
            Focus(control, time);
        }
        switch (control->kind) {
        case eScene_selector:
            DrawSelector(control);
            break;
        case eScene_switch:
            DrawSwitch(control);
            break;
        case eScene_button:
            DrawButton(control, time);
            break;
        case eScene_fire_button:
            DrawFireButton(control, time);
            break;
        case eScene_minimise:
        case eScene_close:
            break; /* in the title bar */
        }
    }
}

void DrawScroller(double pTime) {
    static const char text[] = "WELCOME TO CARPOCALYPSE 2 ...   ENTER STARTS THE GAME, TAB AND THE ARROWS WALK THROUGH THE SETTINGS, "
                               "ESC RUNS AWAY ...   THE SKULL IS THE ONLY PICTURE IN THIS LAUNCHER: SKY, CITY, FIRE, ROAD, CAR AND "
                               "LETTERS ARE CALCULATED, 640 X 480, NO 3D CARD NEEDED ...   GREETINGS TO EVERYONE WHO STILL HAS A "
                               "VOODOO IN THE DRAWER, TO THE DEMO SCENE, AND TO ALL PEDESTRIANS ...   DRIVE SAFELY!";
    static int width;
    const char* letter;
    int x;

    if (width == 0) {
        width = TextWidth(1, text);
    }
    Fill(0, SCROLLER_ROW - 7, WIDTH, HEIGHT, 4, 1, 3, 150);
    x = WIDTH - (int)fmod(pTime * 95, width + WIDTH);
    for (letter = text; *letter && x < WIDTH; letter++) {
        const tGlyph* glyph = GetGlyph(1, *letter);
        if (x > -GLYPH_SIZE) {
            /* A wave, and copper colours that run along it. */
            float wave = sinf(x * 0.021f + (float)pTime * 3.1f), colour = sinf(x * 0.013f - (float)pTime * 1.7f) * 0.5f + 0.5f;
            tInk ink = { { 255, 226, 150 }, { 0, 0, 0 }, 0 };
            ink.bottom[0] = (int)(255 - 75 * colour);
            ink.bottom[1] = (int)(112 - 92 * colour);
            ink.bottom[2] = (int)(16 + 14 * colour);
            /* Soft at both ends. */
            ink.alpha = Clamp((x < WIDTH / 2 ? x + 14 : WIDTH - x) * 6, 0, 256);
            DrawGlyph(glyph, 1, x, SCROLLER_ROW + (int)lroundf(wave * 3), &ink);
        }
        x += glyph->advance;
    }
}
