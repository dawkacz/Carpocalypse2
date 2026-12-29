#ifndef C2_N3DS_SECOND_SCREEN_H
#define C2_N3DS_SECOND_SCREEN_H

/* The picture on the lower screen in a race: the map, the powerups, the race so far, and buttons to touch.
 *
 * This part only draws, and only knows what is in tSecond_screen_view. race_panel.c fills that from the game. So the
 * tests can look at the picture on any computer. */

#include <stdint.h>

/* The size of the lower screen as the player holds the console. */
#define SECOND_SCREEN_W 320
#define SECOND_SCREEN_H 240

/* The place of a pixel in the picture. The screen is built in on its side: its rows are our columns, from below. */
#define SECOND_SCREEN_PIXEL(x, y) ((x) * SECOND_SCREEN_H + (SECOND_SCREEN_H - 1 - (y)))

/* The colour of a pixel, each part 0 to 255. */
#define SECOND_SCREEN_RGB(r, g, b) ((uint16_t)((((r) >> 3) << 11) | (((g) >> 2) << 5) | ((b) >> 3)))

typedef enum tSecond_screen_format {
    kSecond_screen_rgb565,      /* black is clear, as in the game's 2D */
    kSecond_screen_argb4444
} tSecond_screen_format;

/* A picture of the game, 16 bits a pixel. There is none when pixels is NULL. */
typedef struct tSecond_screen_image {
    const void* pixels;
    int row_bytes;
    int width, height;
    tSecond_screen_format format;
} tSecond_screen_image;

typedef enum tSecond_screen_marker_kind {
    kSecond_screen_dot,             /* a pedestrian, a powerup or a target */
    kSecond_screen_car,             /* an arrow along (dx, dy) */
    kSecond_screen_player,          /* the same, larger */
    kSecond_screen_checkpoint,      /* a number in a ring */
    kSecond_screen_next_checkpoint  /* the same, bright, and at the edge of the map while it is outside */
} tSecond_screen_marker_kind;

typedef struct tSecond_screen_marker {
    tSecond_screen_marker_kind kind;
    float x, y;     /* pixels of the map */
    float dx, dy;   /* where the nose of a car points, of any length */
    int number;     /* of a checkpoint, from 1 */
    uint16_t colour;
} tSecond_screen_marker;

#define SECOND_SCREEN_MARKERS 192

/* A powerup that the player has: its picture, its name, and what is left of it. */
typedef struct tSecond_screen_powerup {
    tSecond_screen_image icon;
    char name[32];
    char amount[12];
} tSecond_screen_powerup;

#define SECOND_SCREEN_ACTIVE_POWERUPS 4
#define SECOND_SCREEN_LINES 4

typedef struct tSecond_screen_view {
    tSecond_screen_image map;
    float player_x, player_y;   /* pixels of the map */
    int zoom;                   /* one of kSecond_screen_zoom_*, below */
    int marker_count;
    tSecond_screen_marker markers[SECOND_SCREEN_MARKERS]; /* later ones lie on top */

    char timer[16];
    char lines[SECOND_SCREEN_LINES][40]; /* laps, kills and so on, as the game words them */
    int levels[3], slots[3];             /* armour, power and offence: how many the car has, and could have */
    tSecond_screen_image damage;         /* the game's picture of the parts of the car */

    int active_count;                    /* powerups that work now */
    tSecond_screen_powerup active[SECOND_SCREEN_ACTIVE_POWERUPS];
    int has_item;                        /* a powerup is ready to be used */
    int item_count;                      /* and so many can be chosen */
    tSecond_screen_powerup item;
} tSecond_screen_view;

enum {
    kSecond_screen_zoom_near,   /* two pixels for each of the map's */
    kSecond_screen_zoom_middle, /* one */
    kSecond_screen_zoom_all,    /* the whole map */
    kSecond_screen_zoom_count
};

/* What a finger can touch. */
typedef enum tSecond_screen_button {
    kSecond_screen_no_button,
    kSecond_screen_map,         /* changes the zoom */
    kSecond_screen_previous,    /* chooses another powerup */
    kSecond_screen_use,         /* uses it, for as long as the finger stays */
    kSecond_screen_next,
    kSecond_screen_repair,
    kSecond_screen_recover,
    kSecond_screen_camera,
    kSecond_screen_buy_armour,  /* the bars: buys one more step with credits */
    kSecond_screen_buy_power,
    kSecond_screen_buy_offence,
    kSecond_screen_button_count
} tSecond_screen_button;

/* The button at a point of the screen. */
tSecond_screen_button SecondScreen_ButtonAt(int x, int y);

/* Draws all of it into pixels (SECOND_SCREEN_W * SECOND_SCREEN_H, RGB565; SECOND_SCREEN_PIXEL). Bit n of pressed: a
 * finger is on button n. */
void SecondScreen_Draw(uint16_t* pixels, const tSecond_screen_view* view, unsigned pressed);

#endif
