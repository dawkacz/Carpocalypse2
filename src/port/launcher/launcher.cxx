/* The launcher: a small window with the settings that the game takes from environment variables and its command line. It
 * remembers them, and the game takes its place when the player presses Play. */
#include "launcher_choices.h"
#include "sdl3/display_settings.h"

#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Preferences.H>
#include <FL/Fl_Return_Button.H>
#include <FL/Fl_Window.H>
#include <FL/filename.H>
#include <FL/fl_ask.H>
#include <FL/fl_utf8.h>

#include <errno.h>
#include <stdio.h>
#include <string.h>

#define GAME_NAME "carpocalypse2"

static Fl_Choice* gSize;
static Fl_Choice* gRenderer;
static Fl_Check_Button* gFullscreen;
static Fl_Check_Button* gClassic;
static Fl_Check_Button* gNo_films;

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
static void FullscreenChanged(Fl_Widget*, void*) {
    if (gFullscreen->value()) {
        gSize->deactivate();
    } else {
        gSize->activate();
    }
}

/* Selects the entry that was saved. An unknown one, from another version of the launcher, leaves the list as it is. */
static void LoadChoice(Fl_Preferences& pPreferences, const char* pKey, Fl_Choice* pChoice) {
    char text[64];

    pPreferences.get(pKey, text, "", sizeof(text));
    const Fl_Menu_Item* item = pChoice->find_item(text);
    if (item != NULL) {
        pChoice->value(item);
    }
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

int main(int argc, char** argv) {
    FindGame(argv[0]);

    Fl_Window window(300, 200, "Carpocalypse 2");
    gRenderer = new Fl_Choice(90, 12, 198, 24, "&Renderer:");
    for (const auto& renderer : kLauncher_renderers) {
        gRenderer->add(renderer.label);
    }
    gRenderer->value(0);
    gSize = new Fl_Choice(90, 42, 198, 24, "&Window:");
    for (const char* size : kLauncher_sizes) {
        gSize->add(size);
    }
    gSize->value(0);
    gFullscreen = new Fl_Check_Button(86, 72, 202, 22, "&Full screen");
    gFullscreen->callback(FullscreenChanged);
    gClassic = new Fl_Check_Button(86, 96, 202, 22, "&Original 1998 look");
    gClassic->tooltip("No widescreen, shadows, lights or other changes to the picture");
    gNo_films = new Fl_Check_Button(86, 120, 202, 22, "&Skip films");
    Fl_Return_Button play(90, 160, 96, 28, "&Play");
    play.callback(Play);
    Fl_Button quit(192, 160, 96, 28, "&Quit");
    quit.callback(Quit);
    window.end();

    {
        Fl_Preferences preferences(Fl_Preferences::USER_L, GAME_NAME, "launcher");
        LoadChoice(preferences, "renderer", gRenderer);
        LoadChoice(preferences, "size", gSize);
        LoadCheck(preferences, "fullscreen", gFullscreen);
        LoadCheck(preferences, "classic", gClassic);
        LoadCheck(preferences, "no_films", gNo_films);
    }
    FullscreenChanged(NULL, NULL);

    window.show(argc, argv);
    play.take_focus();
    return Fl::run();
}
