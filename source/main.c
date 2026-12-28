#include <stdio.h>
#include <stdlib.h>
#include <gccore.h>
#include <fat.h>
#include <wiiuse/wpad.h>
#include <grrlib.h>
#include "switch_ui_v075.h"

#define SCREEN_W 640
#define SCREEN_H 480

static GRRLIB_texImg *try_load_tex(const char *path) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return NULL;
    fclose(fp);
    return GRRLIB_LoadTextureFromFile(path);
}

int main(void) {
    fatInitDefault();
    WPAD_Init();
    GRRLIB_Init();

    SwitchSettings cfg = {
        .use_24h_clock = 0,
        .menu_sounds = 1,
        .dark_theme = 1,
        .show_fps = 0,
        .wiilink_shortcuts = 1,
        .overscan_padding = 1
    };

    SettingsScrollState scroll = {
        .cursor = 0,
        .scroll_offset = 0,
        .total_items = 6,
        .visible_rows = 3
    };

    int settings_open = 0;
    int battery_bars = 4;

    GRRLIB_texImg *avatar_tex = try_load_tex("sd:/apps/switch-menu-wii/assets/avatar.png");
    if (!avatar_tex) {
        avatar_tex = try_load_tex("sd:/apps/switch-menu-wii/avatar.png");
    }
    GRRLIB_texImg *wiimote_tex = try_load_tex("sd:/apps/switch-menu-wii/assets/wiimote.png");
    GRRLIB_texImg *switch_tex  = try_load_tex("sd:/apps/switch-menu-wii/assets/switch_icon.png");

    while (1) {
        WPAD_ScanPads();
        u32 down = WPAD_ButtonsDown(0);

        if (down & WPAD_BUTTON_HOME) break;

        if (down & WPAD_BUTTON_PLUS) {
            settings_open = !settings_open;
        }

        if (settings_open) {
            update_settings_scroll_v075(&scroll, down);
            if (down & WPAD_BUTTON_B) {
                settings_open = 0;
            }
            if (down & WPAD_BUTTON_A) {
                switch (scroll.cursor) {
                    case 0: cfg.use_24h_clock = !cfg.use_24h_clock; break;
                    case 1: cfg.menu_sounds = !cfg.menu_sounds; break;
                    case 2: cfg.dark_theme = !cfg.dark_theme; break;
                    case 3: cfg.show_fps = !cfg.show_fps; break;
                    case 4: cfg.wiilink_shortcuts = !cfg.wiilink_shortcuts; break;
                    case 5: cfg.overscan_padding = !cfg.overscan_padding; break;
                }
            }
        }

        int safe_x = cfg.overscan_padding ? 32 : 16;
        int safe_y = cfg.overscan_padding ? 10 : 6;

        GRRLIB_FillScreen(cfg.dark_theme ? 0x2B2F38FF : 0xE6EAF0FF);

        int tile_w = 126;
        int tile_h = 126;
        int gap = 16;
        int start_x = safe_x + 12;
        int tile_y = 138;
        u32 tile_cols[4] = {0x29B6F6FF, 0x1565C0FF, 0xFF8A65FF, 0x66BB6AFF};

        for (int i = 0; i < 4; i++) {
            int tx = start_x + i * (tile_w + gap);
            GRRLIB_Rectangle(tx, tile_y, tile_w, tile_h, tile_cols[i], true);
            if (!settings_open && i == 0) {
                GRRLIB_Rectangle(tx - 3, tile_y - 3, tile_w + 6, 3, 0x00D0FFFF, true);
                GRRLIB_Rectangle(tx - 3, tile_y + tile_h, tile_w + 6, 3, 0x00D0FFFF, true);
                GRRLIB_Rectangle(tx - 3, tile_y, 3, tile_h, 0x00D0FFFF, true);
                GRRLIB_Rectangle(tx + tile_w, tile_y, 3, tile_h, 0x00D0FFFF, true);
            }
        }

        draw_top_hud_v075(
            safe_x, safe_y, SCREEN_W,
            avatar_tex, wiimote_tex, switch_tex,
            cfg.use_24h_clock, battery_bars
        );

        draw_bottom_bar_v075(
            safe_x, SCREEN_W, SCREEN_H,
            settings_open ? "Up/Down: Scroll  A: Toggle  B: Close" : "+: Settings  A: Launch  HOME: Exit"
        );

        if (settings_open) {
            draw_settings_modal_v075(90, 96, 460, 250, &cfg, &scroll);
        }

        GRRLIB_Render();
    }

    if (avatar_tex) GRRLIB_FreeTexture(avatar_tex);
    if (wiimote_tex) GRRLIB_FreeTexture(wiimote_tex);
    if (switch_tex) GRRLIB_FreeTexture(switch_tex);

    GRRLIB_Exit();
    return 0;
}
