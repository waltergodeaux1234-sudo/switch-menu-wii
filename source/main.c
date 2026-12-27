#include <grrlib.h>
#include <wiiuse/wpad.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef struct {
    const char *title;
    u32 bg_color;
    u32 accent_color;
} GameTile;

int main(void) {
    GRRLIB_Init();
    WPAD_Init();
    WPAD_SetDataFormat(WPAD_CHAN_0, WPAD_FMT_BTNS_ACC_IR);

    GameTile tiles[6] = {
        { "Reel Rhythm DX",   0x29B6F6FF, 0xFFEB3BFF },
        { "Tetris Megamix",   0x7E57C2FF, 0x00E676FF },
        { "Ultimate Spin",    0xFF7043FF, 0xFFF176FF },
        { "Cosmic Scrapyard", 0x263238FF, 0xFF4081FF },
        { "RainbowDrift DX",  0xEC407AFF, 0x40C4FFFF },
        { "Balloon Bouncing", 0x66BB6AFF, 0xFFFFFFFF }
    };

    int selected = 0;
    bool dark_mode = true;
    bool show_popup = false;
    int pulse = 0;
    float scroll_x = 0.0f;

    while (1) {
        WPAD_ScanPads();
        u32 down = WPAD_ButtonsDown(0);

        if (down & WPAD_BUTTON_HOME) break;

        if (!show_popup) {
            if ((down & WPAD_BUTTON_RIGHT) && selected < 5) selected++;
            if ((down & WPAD_BUTTON_LEFT)  && selected > 0) selected--;
            if (down & WPAD_BUTTON_A) show_popup = true;
            if ((down & WPAD_BUTTON_PLUS) || (down & WPAD_BUTTON_MINUS)) {
                dark_mode = !dark_mode;
            }
        } else {
            if ((down & WPAD_BUTTON_B) || (down & WPAD_BUTTON_A)) {
                show_popup = false;
            }
        }

        // Smooth camera scroll for tiles
        float target_scroll = (selected > 2) ? (selected - 2) * 146.0f : 0.0f;
        scroll_x += (target_scroll - scroll_x) * 0.18f;
        pulse = (pulse + 1) % 60;

        u32 bg      = dark_mode ? 0x2D2D2DFF : 0xEBEBEBFF;
        u32 fg      = dark_mode ? 0xFFFFFFFF : 0x222222FF;
        u32 bar_col = dark_mode ? 0x3D3D3DFF : 0xFFFFFFFF;
        u32 sel_col = (pulse < 30) ? 0x00D8FFFF : 0x33ECFFFF;

        GRRLIB_FillScreen(bg);

        // Top status bar: mini profile circle + Wi-Fi + battery bars
        GRRLIB_Circle(44, 38, 18, 0xE60012FF, 1);
        GRRLIB_Circle(44, 38, 14, 0xFFFFFFFF, 1);
        GRRLIB_Circle(44, 38, 10, 0x29B6F6FF, 1);

        // Battery icon
        GRRLIB_Rectangle(566, 29, 32, 18, fg, 0);
        GRRLIB_Rectangle(598, 34, 4, 8, fg, 1);
        GRRLIB_Rectangle(569, 32, 24, 12, 0x00E676FF, 1);

        // Live time indicator (simple bar clock)
        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        if (t) {
            // Subtle progress indicator for seconds on top right
            GRRLIB_Rectangle(480, 36, 70, 4, dark_mode ? 0x555555FF : 0xCCCCCCFF, 1);
            GRRLIB_Rectangle(480, 36, (t->tm_sec * 70) / 60, 4, sel_col, 1);
        }

        // Game tiles row
        float start_x = 46.0f - scroll_x;
        float tile_y = 148.0f;
        float tile_s = 128.0f;

        for (int i = 0; i < 6; i++) {
            float tx = start_x + i * 146.0f;
            if (tx + tile_s < -20.0f || tx > 660.0f) continue;

            // Selection glow border
            if (i == selected) {
                GRRLIB_Rectangle(tx - 6, tile_y - 6, tile_s + 12, tile_s + 12, sel_col, 1);
                GRRLIB_Rectangle(tx - 2, tile_y - 2, tile_s + 4,  tile_s + 4,  bg, 1);
            }

            // Tile body & geometric icon
            GRRLIB_Rectangle(tx, tile_y, tile_s, tile_s, tiles[i].bg_color, 1);
            GRRLIB_Circle(tx + 64, tile_y + 64, 34, tiles[i].accent_color, 1);
            GRRLIB_Rectangle(tx + 44, tile_y + 44, 40, 40, 0xFFFFFF44, 1);
        }

        // Divider line above bottom icon dock
        GRRLIB_Rectangle(36, 365, 568, 2, dark_mode ? 0x4A4A4AFF : 0xD0D0D0FF, 1);

        // Bottom dock circular icons (News, eShop, Album, Controllers, Settings, Sleep)
        u32 dock_colors[6] = {
            0xFF5252FF, 0xFF9800FF, 0x2196F3FF,
            0x9E9E9EFF, 0x607D8BFF, 0x4CAF50FF
        };
        for (int i = 0; i < 6; i++) {
            float cx = 145.0f + i * 70.0f;
            GRRLIB_Circle(cx, 326, 24, bar_col, 1);
            GRRLIB_Circle(cx, 326, 10, dock_colors[i], 1);
        }

        // Bottom control hint blocks
        GRRLIB_Circle(54, 420, 12, fg, 1);
        GRRLIB_Circle(54, 420, 8, bg, 1);
        GRRLIB_Rectangle(78, 412, 54, 16, dark_mode ? 0x444444FF : 0xCCCCCCFF, 1);

        // Launch popup overlay
        if (show_popup) {
            GRRLIB_Rectangle(0, 0, 640, 480, 0x000000AA, 1);
            GRRLIB_Rectangle(140, 150, 360, 180, bar_col, 1);
            GRRLIB_Rectangle(144, 154, 352, 172, sel_col, 0);
            GRRLIB_Rectangle(200, 185, 80, 80, tiles[selected].bg_color, 1);
            GRRLIB_Circle(240, 225, 22, tiles[selected].accent_color, 1);
            GRRLIB_Rectangle(310, 232, 140, 34, sel_col, 1);
        }

        GRRLIB_Render();
    }

    GRRLIB_Exit();
    return 0;
}
