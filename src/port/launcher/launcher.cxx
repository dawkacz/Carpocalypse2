/* The launcher: a small window with the settings that the game takes from environment variables and its command line. It
 * remembers them, and the game takes its place when the player presses Play. What it looks like is in scene.h. */
#include "launcher_choices.h"
#include "scene.h"
#include "sdl3/display_settings.h"

#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Preferences.H>
#include <FL/Fl_RGB_Image.H>
#include <FL/Fl_Return_Button.H>
#include <FL/filename.H>
#include <FL/fl_ask.H>
#include <FL/fl_draw.H>
#include <FL/fl_utf8.h>

#include <algorithm>
#include <chrono>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#ifdef _WIN32
#define NOMINMAX
#include <FL/platform.H> /* windows.h too */
#endif

#define GAME_NAME "carpocalypse2"

/* A widget of FLTK that works as always, but that the scene draws. */
template <class T> class Unseen : public T {
public:
    using T::T;

private:
    void draw() override {}
};

/* A list of which one entry shows, with an arrow to either side. The arrows, the left and right keys and the mouse wheel go
 * through it. */
class Selector : public Fl_Widget {
public:
    Selector(int pX, int pY, int pW, int pH, const char* pLabel) : Fl_Widget(pX, pY, pW, pH, pLabel) {
        set_flag(SHORTCUT_LABEL); /* '&' in the label, for test_shortcut() */
    }

    void add(const char* pText) { mTexts.push_back(pText); }
    int value() const { return mValue; }
    const char* text() const { return mTexts[mValue]; }

    /* Selects an entry by its text. An unknown one changes nothing. */
    void select(const char* pText) {
        for (size_t i = 0; i < mTexts.size(); i++) {
            if (strcmp(mTexts[i], pText) == 0) {
                mValue = (int)i;
            }
        }
    }

private:
    std::vector<const char*> mTexts;
    int mValue = 0;

    void draw() override {}

    void Step(int pBy) {
        int count = (int)mTexts.size();

        mValue = (mValue + pBy + count) % count;
        Scene_Sparks(pBy < 0 ? x() + 12 : x() + w() - 12, y() + h() - 13 - kScene_title_height);
    }

    int handle(int pEvent) override {
        switch (pEvent) {
        case FL_ENTER:
        case FL_LEAVE:
        case FL_FOCUS:
        case FL_UNFOCUS:
            return 1;
        case FL_PUSH:
            take_focus();
            Step(Fl::event_x() < x() + w() / 2 ? -1 : 1);
            return 1;
        case FL_MOUSEWHEEL:
            if (Fl::belowmouse() != this || Fl::event_dy() == 0) {
                return 0;
            }
            Step(Fl::event_dy() < 0 ? -1 : 1);
            return 1;
        case FL_KEYBOARD:
            if (Fl::event_key() != FL_Left && Fl::event_key() != FL_Right) {
                return 0;
            }
            Step(Fl::event_key() == FL_Left ? -1 : 1);
            return 1;
        case FL_SHORTCUT:
            return test_shortcut() && take_focus();
        }
        return Fl_Widget::handle(pEvent);
    }
};

static Selector* gSize;
static Selector* gRenderer;
static Fl_Check_Button* gFullscreen;
static Fl_Check_Button* gClassic;
static Fl_Check_Button* gNo_films;
static Fl_Button* gPlay;
static Fl_Button* gQuit;
static Fl_Button* gMinimise;
static Fl_Button* gClose;

/* The game's program file. Without a folder, the system looks for it like for any command. */
static char gGame[FL_PATH_MAX] = GAME_NAME;

/* Whether the current directory has the game's data, in any case: the game finds "data" too. */
static bool HasData() {
    dirent** files;
    bool found = false;
    int count = fl_filename_list(".", &files);

    for (int i = 0; i < count; i++) {
        /* FLTK ends the names of folders with a slash. */
        found = found || C2SameName(files[i]->d_name, "DATA/");
    }
    if (count >= 0) {
        fl_filename_free_list(&files, count);
    }
    return found;
}

/* Looks for the game next to the launcher. The game wants to start in the folder with DATA: that is the current one if it has
 * DATA, else the launcher's, because file managers on Linux start programs in the home folder. */
static void FindGame(const char* pLauncher) {
    if (fl_filename_name(pLauncher) == pLauncher) {
        return;
    }
    fl_filename_absolute(gGame, sizeof(gGame), pLauncher);
    char* name = (char*)fl_filename_name(gGame);
    *name = '\0';
    if (!HasData()) {
        fl_chdir(gGame);
    }
    snprintf(name, sizeof(gGame) - (name - gGame), "%s", GAME_NAME);
}

/* A full screen always has the size of the desktop. */
static void AllowSize() {
    if (gFullscreen->value()) {
        gSize->deactivate();
    } else {
        gSize->activate();
    }
}

static void SwitchChanged(Fl_Widget* pSwitch, void*) {
    Scene_Sparks(pSwitch->x() + 23, pSwitch->y() + pSwitch->h() / 2 - kScene_title_height);
}

static void FullscreenChanged(Fl_Widget* pSwitch, void*) {
    SwitchChanged(pSwitch, NULL);
    AllowSize();
}

/* Selects the entry that was saved. An unknown one, from another version of the launcher, leaves the list as it is. */
static void LoadChoice(Fl_Preferences& pPreferences, const char* pKey, Selector* pSelector) {
    char text[64];

    pPreferences.get(pKey, text, "", sizeof(text));
    pSelector->select(text);
}

static void LoadCheck(Fl_Preferences& pPreferences, const char* pKey, Fl_Check_Button* pButton) {
    int on;

    pPreferences.get(pKey, on, 0);
    pButton->value(on);
}

static void SetVariable(const char* pName, const char* pValue) {
    char text[128];

    snprintf(text, sizeof(text), "%s=%s", pName, pValue);
    fl_putenv(text);
}

static void Play(Fl_Widget*, void*) {
    {
        /* In a block of its own: the file is written when this object goes, and the game replaces us below. */
        Fl_Preferences preferences(Fl_Preferences::USER_L, GAME_NAME, "launcher");
        preferences.set("size", gSize->text());
        preferences.set("renderer", gRenderer->text());
        preferences.set("fullscreen", gFullscreen->value());
        preferences.set("classic", gClassic->value());
        preferences.set("no_films", gNo_films->value());
    }
    SetVariable("C2_RESOLUTION", gSize->text());
    SetVariable("C2_RENDERER", kLauncher_renderers[gRenderer->value()].value);
    SetVariable("C2_FULLSCREEN", gFullscreen->value() ? "1" : "0");
    SetVariable("C2_CLASSIC", gClassic->value() ? "1" : "0");

    char name[] = GAME_NAME;
    char no_films[] = "-NOCUTSCENES";
    char* args[] = { name, gNo_films->value() ? no_films : NULL, NULL };
    fl_execvp(gGame, args);
    /* Only when the game did not start. */
    fl_alert("Cannot start %s:\n%s", gGame, strerror(errno));
}

static void Quit(Fl_Widget* pButton, void*) {
    pButton->window()->hide();
}

static void Minimise(Fl_Widget* pButton, void*) {
    pButton->window()->iconize();
}

/* Takes the system's frame off a window that shows already. FLTK leaves windows that never had one out of the taskbar. */
static void RemoveFrame(Fl_Window* pWindow) {
#ifdef _WIN32
    HWND window = fl_win32_xid(pWindow);
    RECT inside;

    /* The system menu and the minimise box stay: the taskbar and Alt+F4 need them. */
    GetClientRect(window, &inside);
    SetWindowLongPtrW(window, GWL_STYLE, GetWindowLongPtrW(window, GWL_STYLE) & ~(LONG_PTR)WS_CAPTION);
    SetWindowLongPtrW(window, GWL_EXSTYLE, GetWindowLongPtrW(window, GWL_EXSTYLE) & ~(LONG_PTR)(WS_EX_WINDOWEDGE | WS_EX_DLGMODALFRAME));
    SetWindowPos(window, NULL, 0, 0, inside.right, inside.bottom, SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
#else
    pWindow->border(0);
#endif
}

/* The part of the title bar without buttons: the mouse moves the window with it. */
class TitleBar : public Fl_Widget {
public:
    TitleBar() : Fl_Widget(0, 0, kScene_width, kScene_title_height) {}

private:
    int mFrom_x = 0, mFrom_y = 0;

    void draw() override {}

    int handle(int pEvent) override {
        if (pEvent == FL_PUSH && Fl::event_button() == FL_LEFT_MOUSE) {
            mFrom_x = Fl::event_x_root() - window()->x();
            mFrom_y = Fl::event_y_root() - window()->y();
            return 1;
        }
        if (pEvent == FL_DRAG) {
            window()->position(Fl::event_x_root() - mFrom_x, Fl::event_y_root() - mFrom_y);
            return 1;
        }
        return Fl_Widget::handle(pEvent);
    }
};

/* The picture behind everything. It draws the controls too: they only say where they are and what they do. */
class Scene : public Fl_Widget {
public:
    Scene() : Fl_Widget(0, 0, kScene_width, kScene_title_height + kScene_height) {}

private:
    void draw() override {
        static uint8_t pixels[kScene_width * (kScene_title_height + kScene_height) * 3];
        static const auto start = std::chrono::steady_clock::now();
        tScene_control controls[] = {
            Look(eScene_selector, gRenderer, false, gRenderer->text()),
            Look(eScene_selector, gSize, false, gSize->text()),
            Look(eScene_switch, gFullscreen, gFullscreen->value()),
            Look(eScene_switch, gClassic, gClassic->value()),
            Look(eScene_switch, gNo_films, gNo_films->value()),
            Look(eScene_fire_button, gPlay, gPlay->value()),
            Look(eScene_button, gQuit, gQuit->value()),
        };
        tScene_control title_controls[] = {
            Look(eScene_minimise, gMinimise, gMinimise->value()),
            Look(eScene_close, gClose, gClose->value()),
        };
        tScene_view view;

        for (tScene_control& control : controls) {
            control.y -= kScene_title_height; /* the scene begins below the title bar */
        }

        view.time = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        view.mouse_x = Side(Fl::event_x(), w());
        view.mouse_y = Side(Fl::event_y(), h());
        view.original_look = gClassic->value();
        view.controls = controls;
        view.control_count = sizeof(controls) / sizeof(controls[0]);
        Scene_Draw(pixels + kScene_width * kScene_title_height * 3, &view);
        view.controls = title_controls;
        view.control_count = sizeof(title_controls) / sizeof(title_controls[0]);
        Scene_DrawTitle(pixels, &view, Fl::focus() != NULL);
        fl_draw_image(pixels, 0, 0, w(), h());
    }

    static tScene_control Look(tScene_control_kind pKind, Fl_Widget* pWidget, bool pOn, const char* pValue = NULL) {
        return { pKind, pWidget->x(), pWidget->y(), pWidget->w(), pWidget->h(), pWidget->label(), pValue, pOn,
            Fl::belowmouse() == pWidget && pWidget->active(), Fl::focus() == pWidget, !pWidget->active() };
    }

    /* -1 at one edge of the window, 1 at the other. */
    static float Side(int pMouse, int pSize) {
        float side = 2.0f * pMouse / pSize - 1;
        return side < -1 ? -1 : side > 1 ? 1 : side;
    }
};

/* Draws a frame, and says when the next one is due: 60 times a second, but at least 30 where that would keep a processor
 * more than half busy. A window in the background gets by with 20, and a minimised one with none. */
static void NextFrame(void* pScene) {
    Fl_Widget* scene = (Fl_Widget*)pScene;
    double wait = 1.0 / 20;

    if (scene->visible_r()) {
        auto start = std::chrono::steady_clock::now();
        scene->redraw();
        Fl::flush();
        double cost = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        if (Fl::focus()) {
            wait = std::min(std::max(2 * cost, 1.0 / 60), 1.0 / 30);
        }
    }
    Fl::repeat_timeout(wait, NextFrame, pScene);
}

/* The project's logo on the window and in the taskbar. The system picks the size that it needs. */
static void SetIcon() {
    static uint8_t pixels[3][48 * 48 * 4];
    static const int sizes[3] = { 16, 32, 48 };
    const Fl_RGB_Image* icons[3];

    for (int i = 0; i < 3; i++) {
        Scene_Icon(pixels[i], sizes[i]);
        icons[i] = new Fl_RGB_Image(pixels[i], sizes[i], sizes[i], 4);
    }
    Fl_Window::default_icons(icons, 3);
}

int main(int argc, char** argv) {
    FindGame(argv[0]);
    SetIcon();

    Fl_Double_Window window(kScene_width, kScene_title_height + kScene_height, "Carpocalypse 2");
    Scene scene;
    TitleBar title_bar;
    gMinimise = new Unseen<Fl_Button>(588, 3, 22, 18);
    gMinimise->callback(Minimise);
    gClose = new Unseen<Fl_Button>(613, 3, 22, 18);
    gClose->callback(Quit);
    /* The keyboard has its own ways to do this, as with any title bar. */
    gMinimise->clear_visible_focus();
    gClose->clear_visible_focus();
    gRenderer = new Selector(30, 354, 200, 40, "&Renderer");
    for (const auto& renderer : kLauncher_renderers) {
        gRenderer->add(renderer.label);
    }
    gSize = new Selector(30, 408, 200, 40, "&Window");
    for (const char* size : kLauncher_sizes) {
        gSize->add(size);
    }
    gFullscreen = new Unseen<Fl_Check_Button>(252, 356, 200, 28, "&Full screen");
    gFullscreen->callback(FullscreenChanged);
    gClassic = new Unseen<Fl_Check_Button>(252, 392, 200, 28, "&Original 1998 look");
    gClassic->callback(SwitchChanged);
    gClassic->tooltip("No widescreen, shadows, lights or other changes to the picture");
    gNo_films = new Unseen<Fl_Check_Button>(252, 428, 200, 28, "&Skip films");
    gNo_films->callback(SwitchChanged);
    gPlay = new Unseen<Fl_Return_Button>(468, 356, 146, 62, "&Play");
    gPlay->callback(Play);
    gQuit = new Unseen<Fl_Button>(468, 428, 146, 30, "&Quit");
    gQuit->callback(Quit);
    window.end();

    {
        Fl_Preferences preferences(Fl_Preferences::USER_L, GAME_NAME, "launcher");
        LoadChoice(preferences, "renderer", gRenderer);
        LoadChoice(preferences, "size", gSize);
        LoadCheck(preferences, "fullscreen", gFullscreen);
        LoadCheck(preferences, "classic", gClassic);
        LoadCheck(preferences, "no_films", gNo_films);
    }
    AllowSize();

    window.show(argc, argv);
    RemoveFrame(&window);
    gPlay->take_focus();
    Fl::add_timeout(0, NextFrame, &scene);
    return Fl::run();
}
