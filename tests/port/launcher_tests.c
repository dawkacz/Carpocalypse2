/* Tests for the launcher's picture (src/port/launcher/scene*.c), which is drawn into memory without a window. */
#include "launcher/scene.h"

#include "test_harness.h"

#include <string.h>

enum { FRAME_SIZE = kScene_width * kScene_height * 3, GUARD = 4096 };

static uint8_t gBuffer[GUARD + FRAME_SIZE + GUARD];
static uint8_t gOther[FRAME_SIZE];
/* The scene's time must not go back, and the tests share it. */
static double gTime;

static tScene_control gControls[] = {
    { eScene_selector, 30, 330, 200, 40, "&Renderer", "OpenGL", false, false, false, false },
    { eScene_switch, 252, 332, 200, 28, "&Full screen", NULL, false, false, false, false },
    { eScene_button, 468, 404, 146, 30, "&Quit", NULL, false, false, false, false },
    { eScene_fire_button, 468, 332, 146, 62, "&Play", NULL, false, false, false, false },
};

/* The picture at gTime, with the controls as they are. */
static const uint8_t* Draw(float pMouse, bool pOriginal_look) {
    tScene_view view = { gTime, pMouse, pMouse, pOriginal_look, gControls, 4 };

    Scene_Draw(gBuffer + GUARD, &view);
    return gBuffer + GUARD;
}

/* How many bytes differ from gOther inside a rectangle, or outside of it. */
static int CountChanges(const uint8_t* pFrame, const tScene_control* pArea, bool pInside) {
    int x, y, changes = 0;

    for (y = 0; y < kScene_height; y++) {
        for (x = 0; x < kScene_width * 3; x++) {
            bool inside = x / 3 >= pArea->x && x / 3 < pArea->x + pArea->w && y >= pArea->y && y < pArea->y + pArea->h;
            changes += inside == pInside && pFrame[y * kScene_width * 3 + x] != gOther[y * kScene_width * 3 + x];
        }
    }
    return changes;
}

/* Nothing is drawn outside of the picture: not by letters that fly in, sparks at its corners, lamps that pass, or a jump in
 * time after the window was minimised. */
static void test_stays_in_picture(void) {
    static const double times[] = { 0, 0.2, 0.4, 0.6, 0.8, 1.1, 2, 3.3, 4.7, 6, 6.1, 9.4, 14.2, 33.3, 70.9, 4000, 90000 };
    size_t i;
    int k, damage = 0;

    memset(gBuffer, 0xA5, sizeof(gBuffer));
    for (i = 0; i < sizeof(times) / sizeof(times[0]); i++) {
        gTime = times[i];
        Scene_Sparks(i & 1 ? 0 : kScene_width - 1, i & 2 ? 0 : kScene_height - 1);
        Draw(i & 1 ? -1.0f : 1.0f, i % 3 == 0);
        gTime += 0.1;
        Draw(i & 2 ? -1.0f : 1.0f, false);
    }
    for (k = 0; k < GUARD; k++) {
        damage += gBuffer[k] != 0xA5;
        damage += gBuffer[GUARD + FRAME_SIZE + k] != 0xA5;
    }
    ExpectInt("bytes written outside of the picture", damage, 0);
}

/* What the player changes has to show, and only in its own place: each state of a control looks different. */
static void test_controls_show_their_state(void) {
    static const struct {
        const char* what;
        int control;
        size_t field;
    } states[] = {
        { "switch on", 1, offsetof(tScene_control, on) },
        { "switch disabled", 1, offsetof(tScene_control, disabled) },
        { "switch under the mouse", 1, offsetof(tScene_control, hot) },
        { "selector disabled", 0, offsetof(tScene_control, disabled) },
        { "button held down", 2, offsetof(tScene_control, on) },
        { "play held down", 3, offsetof(tScene_control, on) },
    };
    size_t i;

    gTime += 10; /* no sparks any more */
    Draw(-1, false);
    gTime += 0.1;
    for (i = 0; i < sizeof(states) / sizeof(states[0]); i++) {
        tScene_control* control = &gControls[states[i].control];
        bool* state = (bool*)((char*)control + states[i].field);
        tScene_control around = *control;

        /* The light of a lamp or of the focus goes a little further. */
        around.x -= 24;
        around.y -= 24;
        around.w += 48;
        around.h += 48;

        /* Time stands still, so nothing else moves: not even the logo, which is still on its way to the mouse. */
        memcpy(gOther, Draw(0, false), FRAME_SIZE);
        *state = true;
        const uint8_t* frame = Draw(0, false);
        *state = false;
        ExpectTrue(states[i].what, CountChanges(frame, control, true) > 50);
        ExpectInt("changes elsewhere", CountChanges(frame, &around, false), 0);
    }
}

static void test_selector_shows_its_value(void) {
    gTime += 10;
    memcpy(gOther, Draw(0, false), FRAME_SIZE);
    gControls[0].value = "SDL3 GPU";
    ExpectTrue("another value looks different", CountChanges(Draw(0, false), &gControls[0], true) > 50);
    gControls[0].value = "OpenGL";
}

/* The original look has few colours above the panel, in dots of 2 x 2 pixels. */
static void test_original_look(void) {
    int x, y, wrong = 0;

    gTime += 10;
    const uint8_t* frame = Draw(0, true);
    for (y = 0; y < 300; y += 2) {
        for (x = 0; x < kScene_width; x += 2) {
            const uint8_t* pixel = frame + (y * kScene_width + x) * 3;
            wrong += pixel[0] % 51 != 0 || pixel[1] % 51 != 0 || pixel[2] % 51 != 0;
            wrong += memcmp(pixel, pixel + 3, 3) != 0 || memcmp(pixel, pixel + kScene_width * 3, 6) != 0;
        }
    }
    ExpectInt("dots that are not of the original look", wrong, 0);
}

/* In every size the icon has the skull in its middle, nothing in its corners, and no pixel past its end. */
static void test_icon(void) {
    static const int sizes[] = { 16, 32, 48 };
    size_t i;

    for (i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++) {
        int size = sizes[i];
        memset(gOther, 0xA5, sizeof(gOther));
        Scene_Icon(gOther, size);
        ExpectInt("alpha at the top left", gOther[3], 0);
        ExpectInt("alpha at the bottom right", gOther[size * size * 4 - 1], 0);
        ExpectInt("alpha in the middle", gOther[(size / 2 * size + size / 2) * 4 + 3], 255);
        ExpectInt("the byte after the icon", gOther[size * size * 4], 0xA5);
    }
}

/* The title bar stays in its own pixels, burns only for the window with the keyboard, and its buttons show that they are held. */
static void test_title_bar(void) {
    enum { TITLE_SIZE = kScene_width * kScene_title_height * 3 };
    static tScene_control buttons[] = {
        { eScene_minimise, 588, 3, 22, 18, NULL, NULL, false, false, false, false },
        { eScene_close, 613, 3, 22, 18, NULL, NULL, false, false, false, false },
    };
    tScene_view view = { 5, 0, 0, false, buttons, 2 };
    int i, damage = 0;

    memset(gBuffer, 0xA5, sizeof(gBuffer));
    Scene_DrawTitle(gBuffer + GUARD, &view, true);
    for (i = 0; i < GUARD; i++) {
        damage += gBuffer[i] != 0xA5;
        damage += gBuffer[GUARD + TITLE_SIZE + i] != 0xA5;
    }
    ExpectInt("bytes written outside of the title bar", damage, 0);

    memcpy(gOther, gBuffer + GUARD, TITLE_SIZE);
    Scene_DrawTitle(gBuffer + GUARD, &view, false);
    ExpectTrue("another window has the keyboard", memcmp(gOther, gBuffer + GUARD, TITLE_SIZE) != 0);
    for (i = 0; i < 2; i++) {
        buttons[i].on = true;
        Scene_DrawTitle(gBuffer + GUARD, &view, true);
        buttons[i].on = false;
        ExpectTrue("button held down", memcmp(gOther, gBuffer + GUARD, TITLE_SIZE) != 0);
    }
}

static const tC2_test g_tests[] = {
    C2_TEST(stays_in_picture),
    C2_TEST(controls_show_their_state),
    C2_TEST(selector_shows_its_value),
    C2_TEST(original_look),
    C2_TEST(icon),
    C2_TEST(title_bar),
};

int main(int argc, char** argv) {
    return C2_RUN_TESTS("launcher", g_tests, argc, argv, NULL);
}
