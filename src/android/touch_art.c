/* Race controls in tile pixels, origin at the centre, positive Y down.
 * Draw the vector artwork once. A one-pixel coverage ramp keeps diagonal
 * strokes smooth on a phone without shipping separate images for each DPI. */
#include "touch_art.h"

#include <math.h>
#include <string.h>

enum {
    IVORY = 0xfff6e5, ICE = 0x60f2d1, AMBER = 0xffbb39, RED = 0xff715d,
    STEEL = 0xabbac3, GRAPHITE = 0x101822
};

/* Packed 24-bit RGB interpolated component by component. */
static unsigned tint(unsigned a, unsigned b, float t) {
    unsigned out = 0;
    int i;
    for (i = 0; i < 24; i += 8) {
        float c = (float)((a >> i) & 255);
        out |= (unsigned)(c + t * ((float)((b >> i) & 255) - c) + .5f) << i;
    }
    return out;
}

/* Signed distance to a rounded rectangle of half-extents w,h and corner radius r. */
static float box(float x, float y, float w, float h, float r) {
    float a = fabsf(x) - w + r;
    float b = fabsf(y) - h + r;
    if (a < 0.f || b < 0.f) {
        return fmaxf(a, b) - r;
    }
    return sqrtf(a*a + b*b) - r;
}

/* Distance from the sample to a round-ended stroke joining two points. */
static float line(float x, float y, float ax, float ay, float bx, float by, float width) {
    float dx = bx - ax, dy = by - ay;
    float t = ((x - ax)*dx + (y - ay)*dy) / (dx*dx + dy*dy);
    t = fmaxf(0.f, fminf(1.f, t));
    x -= ax + dx*t;
    y -= ay + dy*t;
    return sqrtf(x*x + y*y) - width * .5f;
}

/* Pointed lightning bolt. Crossings determine the interior of this concave outline. */
static float bolt(float x, float y) {
    static const float path[][2] = { { 7,-34 }, { 24,-34 }, { 6,-6 }, { 23,-6 },
        { -12,35 }, { -4,6 }, { -23,6 } };
    float d = 100.f;
    int i, j, inside = 0;

    for (i = 0, j = 6; i < 7; j = i++) {
        float ax = path[j][0], ay = path[j][1], bx = path[i][0], by = path[i][1];
        d = fminf(d, line(x, y, ax, ay, bx, by, 0.f));
        if ((ay > y) != (by > y) && x < ax + (y - ay)*(bx - ax)/(by - ay)) {
            inside = !inside;
        }
    }
    return inside ? -d : d;
}

/* Opaque glyph over the button face, with fractional edge coverage. */
static void ink(unsigned* rgb, float d, unsigned colour) {
    if (d < .5f) {
        *rgb = d <= -.5f ? colour : tint(*rgb, colour, .5f - d);
    }
}

/* White or dark control pictograms, with extra colour only for the secondary action. */
static float symbol(tC2_touch_pad pad, float x, float y, unsigned* rgb, unsigned fg, unsigned accent) {
    float d;
    switch (pad) {
    case kC2_touch_pad_steer:
        return line(fabsf(x), fabsf(y), 42, 0, 33, 10, 4);
    case kC2_touch_pad_accel:
        /* Fine horizontal cues explain the two lateral selection gestures. */
        ink(rgb, line(fabsf(x), fabsf(y), 45, 0, 38, 8, 3.5f), accent);
        return fminf(line(fabsf(x), y, 0,-20, 20,-4, 8), line(fabsf(x), y, 0,1, 20,17, 8));
    case kC2_touch_pad_boost:
        ink(rgb, line(fabsf(x), y, 0,15, 20,29, 6), fg);
        return bolt(x * 1.53f, (y + 11.f) * 1.53f) / 1.53f;
    case kC2_touch_pad_powerup:
        return bolt(x, y);
    case kC2_touch_pad_inv_prev:
    case kC2_touch_pad_inv_next:
        return line(pad == kC2_touch_pad_inv_next ? -x : x, fabsf(y), -11, 0, 9, 21, 10);
    case kC2_touch_pad_brake:
        ink(rgb, box(x, y - 25, 23, 3, 2), accent);
        return line(fabsf(x), y, 0,9, 22,-11, 9);
    case kC2_touch_pad_handbrake:
        /* Parking brake brackets, with H distinct from the reverse pedal. */
        d = fabsf(sqrtf(x*x + y*y) - 32.f) - 3.f;
        ink(rgb, fmaxf(d, fabsf(y) - 22.f), accent);
        return fminf(box(fabsf(x) - 10, y, 3.5f, 17, 1), box(x, y, 10, 3.5f, 1));
    case kC2_touch_pad_pause:
        return box(fabsf(x) - 12, y, 6, 23, 2);
    case kC2_touch_pad_camera:
        d = fminf(box(x, y - 3, 30, 20, 5), box(x, y + 16, 13, 8, 3));
        return fmaxf(d, 12.f - sqrtf(x*x + (y-3)*(y-3)));
    case kC2_touch_pad_repair:
        /* An open-ended spanner, diagonal with its jaws at the upper right. */
        d = sqrtf((x-11)*(x-11) + (y+11)*(y+11)) - 17.f;
        d = fmaxf(d, -line(x, y, 12,-12, 27,-27, 16));
        return fminf(d, line(x, y, -20,20, 6,-6, 13));
    case kC2_touch_pad_reset:
        d = fabsf(sqrtf(x*x + y*y) - 23.f) - 4.5f;
        d = fmaxf(d, fminf(-x, -y - 6.f));
        return fminf(d, fminf(line(x,y,-23,-7,-34,5,8), line(x,y,-23,-7,-10,3,8)));
    default:
        return 100.f;
    }
}

/* The throttle has a common silhouette with a straight seam. The inventory
 * wings point at a separate, round USE key. A lit face inverts its symbol. */
static tC2_touch_pixel sample(tC2_touch_pad pad, int down, float x, float y) {
    int stick = pad == kC2_touch_pad_steer;
    int knob = pad == kC2_touch_pad_none;
    int utility = pad == kC2_touch_pad_repair || pad == kC2_touch_pad_camera
        || pad == kC2_touch_pad_reset || pad == kC2_touch_pad_pause;
    int arrow = pad == kC2_touch_pad_inv_prev || pad == kC2_touch_pad_inv_next;
    int power = pad == kC2_touch_pad_boost || pad == kC2_touch_pad_powerup;
    int brake = pad == kC2_touch_pad_brake || pad == kC2_touch_pad_handbrake;
    unsigned accent = (power || arrow) ? AMBER : brake ? RED : utility ? STEEL : ICE;
    unsigned fg = down && !stick ? GRAPHITE : IVORY;
    unsigned rgb;
    float radius = sqrtf(x*x + y*y);
    float d;
    float alpha;
    tC2_touch_pixel pixel = { 0,0,0,0 };

    if (stick || knob || pad == kC2_touch_pad_powerup) {
        d = radius - 58.f;
    } else if (pad == kC2_touch_pad_accel || pad == kC2_touch_pad_boost) {
        d = box(x, y, 58, 59, ((pad == kC2_touch_pad_accel) == (y > 0)) ? 16.f : 4.f);
    } else {
        d = box(x, y, 57, arrow ? 47.f : 57.f, utility ? 20.f : 16.f);
    }
    if (d >= .5f) {
        return pixel;
    }
    rgb = tint(0x293340, 0x090f17, (y + 64.f) / 128.f);
    alpha = stick ? 136.f : 192.f;
    if (down && !stick) {
        rgb = tint(accent, IVORY, .11f - y * .0016f);
        alpha = 245.f;
    } else if (knob) {
        rgb = tint(0x617787, GRAPHITE, (y + 64.f) / 128.f);
        alpha = 245.f;
    } else if (power || pad == kC2_touch_pad_accel) {
        rgb = tint(rgb, accent, .105f);
    }

    /* A dark lip keeps the bright keyline legible even against sky or headlights. */
    if (d > -5.f) {
        unsigned edge = down ? IVORY : tint(accent, IVORY, .19f - .003f*y);
        rgb = tint(GRAPHITE, rgb, fminf(1.f, -d * .2f + .1f));
        ink(&rgb, fabsf(d + 3.3f) - (utility ? 1.45f : 1.05f), edge);
        alpha = 235.f;
    }
    if (knob) {
        ink(&rgb, box(fabsf(x) - 12, y, 3, 17, 2), fg);
        ink(&rgb, box(x, y, 3, 17, 2), fg);
    } else if (stick) {
        /* Graduations on the outer arcs. The knob moves horizontally only. */
        if (fabsf(y) > 24.f && radius > 43.f && radius < 51.f) {
            float angle = atan2f(x, fabsf(y));
            ink(&rgb, fmaxf(fabsf(sinf(15.f*angle))*3.2f - .72f, fabsf(x) < 3.f ? -1.f : 46.f - radius), STEEL);
        }
        ink(&rgb, fabsf(radius - 23.f) - .8f, STEEL);
    } else if (pad == kC2_touch_pad_accel || pad == kC2_touch_pad_handbrake) {
        ink(&rgb, box(x, y - 44, 18, 1.6f, 1.5f), down ? GRAPHITE : accent);
    }
    if (!knob) {
        float glyph = symbol(pad, x, y, &rgb, fg, down ? GRAPHITE : accent);
        ink(&rgb, glyph, power && !down ? AMBER : fg);
        if (glyph < .5f) {
            alpha = 255.f;
        }
    }
    pixel.b = (uint8_t)rgb;
    pixel.g = (uint8_t)(rgb >> 8);
    pixel.r = (uint8_t)(rgb >> 16);
    pixel.a = (uint8_t)(alpha * fminf(1.f, .5f - d));
    return pixel;
}

/* Two adjacent tiles per control. Leave unused atlas cells fully transparent. */
void C2TouchPaintAtlas(tC2_touch_pixel* pixels) {
    int tile, x, y;
    memset(pixels, 0, sizeof(*pixels) * C2_TOUCH_WIDTH * C2_TOUCH_HEIGHT);
    for (tile = 0; tile < 2 * kC2_touch_pad_pointer; ++tile) {
        int base = (tile / C2_TOUCH_COLS * C2_TOUCH_WIDTH + tile % C2_TOUCH_COLS) * C2_TOUCH_TILE;
        for (y = 0; y < C2_TOUCH_TILE; ++y) {
            for (x = 0; x < C2_TOUCH_TILE; ++x) {
                pixels[base + y*C2_TOUCH_WIDTH + x] = sample((tC2_touch_pad)(tile / 2), tile & 1,
                    x + .5f - C2_TOUCH_TILE / 2, y + .5f - C2_TOUCH_TILE / 2);
            }
        }
    }
}
