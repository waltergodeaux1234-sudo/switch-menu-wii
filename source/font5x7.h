#ifndef FONT5X7_H
#define FONT5X7_H

#include <grrlib.h>

static void draw_text(int x, int y, const char *s, int scale, u32 color) {
    if (!s) return;
    if (scale < 1) scale = 1;
    // Simple block-style 5x7 fallback renderer using GRRLIB rectangles
    // Replace with your bitmap table later if you want custom glyphs.
    int cx = x;
    while (*s) {
        if (*s != ' ') {
            GRRLIB_Rectangle(cx, y, 4 * scale, 6 * scale, color, true);
        }
        cx += 6 * scale;
        s++;
    }
}

#endif
