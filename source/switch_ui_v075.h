#include "font5x7.h"
#include "font5x7.h"
#ifndef SWITCH_UI_V075_H
#define SWITCH_UI_V075_H

#include <stdio.h>
#include <time.h>
#include <grrlib.h>
#include <wiiuse/wpad.h>

typedef struct {
    int use_24h_clock;
    int menu_sounds;
    int dark_theme;
    int show_fps;
    int wiilink_shortcuts;
    int overscan_padding;
} SwitchSettings;

typedef struct {
    int cursor;
    int scroll_offset;
    int total_items;
    int visible_rows;
} SettingsScrollState;

static void format_wii_clock(char *out, size_t out_size, int use_24h) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (!t) {
        snprintf(out, out_size, "--:--");
        return;
    }
    if (use_24h) {
        snprintf(out, out_size, "%02d:%02d", t->tm_hour, t->tm_min);
    } else {
        int hour12 = t->tm_hour % 12;
        if (hour12 == 0) hour12 = 12;
        const char *ampm = (t->tm_hour >= 12) ? "PM" : "AM";
        snprintf(out, out_size, "%d:%02d %s", hour12, t->tm_min, ampm);
    }
}

static void draw_top_clock(int right_x, int y, int use_24h) {
    char buf[16];
    format_wii_clock(buf, sizeof(buf), use_24h);
    int text_w = (int)(sizeof("12:00 PM") - 1) * 6 * 2;
    draw_text(right_x - text_w, y, buf, 2, 0xFFFFFFFF);
}

static void draw_controller_badge(int x, int y, GRRLIB_texImg *wii_remote_tex, GRRLIB_texImg *switch_tex) {
    u32 connected_mask = 0;
    for (int chan = 0; chan < 4; chan++) {
        u32 type;
        if (WPAD_Probe(chan, &type) == WPAD_ERR_NONE) {
            connected_mask |= (1u << chan);
        }
    }

    int active = (connected_mask != 0);
    u32 pill_color = active ? 0x2B2F36FF : 0x1E2126FF;
    u32 ring_color = active ? 0x00D0FFFF : 0x555B66FF;

    GRRLIB_Rectangle(x, y, 124, 34, pill_color, true);
    GRRLIB_Rectangle(x, y, 124, 2, ring_color, true);
    GRRLIB_Rectangle(x, y + 32, 124, 2, ring_color, true);

    if (wii_remote_tex != NULL) {
        GRRLIB_DrawImg(x + 8, y + 4, wii_remote_tex, 0, 0.35f, 0.35f, 0xFFFFFFFF);
    }
    if (switch_tex != NULL) {
        GRRLIB_DrawImg(x + 42, y + 4, switch_tex, 0, 0.35f, 0.35f, 0xFFFFFFFF);
    }

    char label[16];
    snprintf(label, sizeof(label), active ? "P1 OK" : "NO PAD");
    draw_text(x + 74, y + 11, label, 1, active ? 0xFFFFFFFF : 0x9AA0A6FF);
}

static void update_settings_scroll(SettingsScrollState *st, u32 down_btns) {
    if (down_btns & WPAD_BUTTON_DOWN) {
        if (st->cursor < st->total_items - 1) st->cursor++;
    }
    if (down_btns & WPAD_BUTTON_UP) {
        if (st->cursor > 0) st->cursor--;
    }
    if (st->cursor < st->scroll_offset) {
        st->scroll_offset = st->cursor;
    }
    if (st->cursor >= st->scroll_offset + st->visible_rows) {
        st->scroll_offset = st->cursor - st->visible_rows + 1;
    }
}

static void draw_scrollable_settings(
    int box_x, int box_y, int box_w, int box_h,
    const SwitchSettings *cfg,
    const SettingsScrollState *st
) {
    const char *names[6] = {
        "24H CLOCK",
        "CLICK SFX",
        "DARK THEME",
        "FPS COUNT",
        "WIILINK",
        "SAFE MARGIN"
    };
    int values[6] = {
        cfg->use_24h_clock,
        cfg->menu_sounds,
        cfg->dark_theme,
        cfg->show_fps,
        cfg->wiilink_shortcuts,
        cfg->overscan_padding
    };

    GRRLIB_Rectangle(box_x, box_y, box_w, box_h, 0x2D3038F2, true);
    GRRLIB_Rectangle(box_x, box_y, box_w, 3, 0x00D0FFFF, true);
    GRRLIB_Rectangle(box_x, box_y + box_h - 3, box_w, 3, 0x00D0FFFF, true);
    draw_text(box_x + 18, box_y + 14, "SETTINGS V0.75", 2, 0xFFFFFFFF);

    int row_h = 46;
    int start_y = box_y + 52;

    for (int i = 0; i < st->visible_rows; i++) {
        int idx = st->scroll_offset + i;
        if (idx >= st->total_items) break;

        int ry = start_y + i * (row_h + 10);
        int selected = (idx == st->cursor);

        GRRLIB_Rectangle(box_x + 18, ry, box_w - 54, row_h, selected ? 0x3C4250FF : 0x22252BFF, true);
        if (selected) {
            GRRLIB_Rectangle(box_x + 18, ry, 6, row_h, 0x00D0FFFF, true);
        }

        draw_text(box_x + 36, ry + 16, names[idx], 2, 0xFFFFFFFF);

        int pill_x = box_x + box_w - 118;
        u32 pill_col = values[idx] ? 0x00D0FFFF : 0x6E737DFF;
        GRRLIB_Rectangle(pill_x, ry + 12, 64, 22, pill_col, true);
        draw_text(pill_x + 14, ry + 19, values[idx] ? "ON" : "OFF", 1, 0x111317FF);
    }

    int track_x = box_x + box_w - 22;
    int track_h = box_h - 70;
    GRRLIB_Rectangle(track_x, start_y, 8, track_h, 0x181A1FFF, true);

    int thumb_h = (track_h * st->visible_rows) / st->total_items;
    if (thumb_h < 24) thumb_h = 24;
    int max_scroll = st->total_items - st->visible_rows;
    int thumb_y = start_y;
    if (max_scroll > 0) {
        thumb_y += ((track_h - thumb_h) * st->scroll_offset) / max_scroll;
    }
    GRRLIB_Rectangle(track_x, thumb_y, 8, thumb_h, 0x00D0FFFF, true);
}

#endif

static inline void update_settings_scroll_v075(SettingsScrollState *st, u32 down_btns) {
    update_settings_scroll(st, down_btns);
}

static inline void draw_top_hud_v075(
    int safe_x, int safe_y, int screen_w,
    GRRLIB_texImg *avatar_tex,
    GRRLIB_texImg *wiimote_tex,
    GRRLIB_texImg *switch_tex,
    int use_24h,
    int battery_bars
) {
    (void)battery_bars;
    GRRLIB_Rectangle(0, 0, screen_w, 56, 0x20232AFF, true);
    if (avatar_tex != NULL) {
        float scale = 40.0f / (float)avatar_tex->w;
        GRRLIB_DrawImg(safe_x, safe_y, avatar_tex, 0, scale, scale, 0xFFFFFFFF);
    }
    draw_controller_badge(safe_x + 56, safe_y + 8, wiimote_tex, switch_tex);
    draw_top_clock(screen_w - safe_x - 54, safe_y + 12, use_24h);
}

static inline void draw_bottom_bar_v075(int safe_x, int screen_w, int screen_h, const char *hint) {
    int line_y = screen_h - 46;
    GRRLIB_Rectangle(safe_x, line_y, screen_w - safe_x * 2, 2, 0x4A505CFF, true);
    draw_text(safe_x, line_y + 12, hint ? hint : "A: Select  B: Back  HOME: Exit", 2, 0xD0D6E0FF);
}

static inline void draw_settings_modal_v075(
    int x, int y, int w, int h,
    const SwitchSettings *cfg,
    const SettingsScrollState *st
) {
    (void)h;
    draw_scrollable_settings(x, y, w, cfg, st);
}

static inline void update_settings_scroll_v075(SettingsScrollState *st, u32 down_btns) {
    update_settings_scroll(st, down_btns);
}

static inline void draw_top_hud_v075(
    int safe_x, int safe_y, int screen_w,
    GRRLIB_texImg *avatar_tex,
    GRRLIB_texImg *wiimote_tex,
    GRRLIB_texImg *switch_tex,
    int use_24h,
    int battery_bars
) {
    (void)battery_bars;
    GRRLIB_Rectangle(0, 0, screen_w, 56, 0x20232AFF, true);
    if (avatar_tex != NULL) {
        float scale = 40.0f / (float)avatar_tex->w;
        GRRLIB_DrawImg(safe_x, safe_y, avatar_tex, 0, scale, scale, 0xFFFFFFFF);
    }
    draw_controller_badge(safe_x + 56, safe_y + 8, wiimote_tex, switch_tex);
    draw_top_clock(screen_w - safe_x - 54, safe_y + 12, use_24h);
}

static inline void draw_bottom_bar_v075(int safe_x, int screen_w, int screen_h, const char *hint) {
    int line_y = screen_h - 46;
    GRRLIB_Rectangle(safe_x, line_y, screen_w - safe_x * 2, 2, 0x4A505CFF, true);
    draw_text(safe_x, line_y + 12, hint ? hint : "A: Select  B: Back  HOME: Exit", 2, 0xD0D6E0FF);
}

static inline void draw_settings_modal_v075(
    int x, int y, int w, int h,
    const SwitchSettings *cfg,
    const SettingsScrollState *st
) {
    (void)h;
    draw_scrollable_settings(x, y, w, cfg, st);
}
