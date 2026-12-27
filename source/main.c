#include <grrlib.h>
#include <wiiuse/wpad.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

typedef struct {
    const char *title;
    u32 bg_color;
} MenuItem;

// Helper to draw clean vector cover art for each game inside its 128x128 tile
static void draw_game_cover(int idx, float tx, float ty) {
    float s = 128.0f;
    
    if (idx == 0) { // REEL RHYTHM DX (Sky blue, swinging orb, anchor, platform, bounce pad)
        GRRLIB_Rectangle(tx, ty, s, s, 0x29B6F6FF, 1);
        // Clouds
        GRRLIB_Circle(tx + 25, ty + 25, 10, 0xFFFFFF66, 1);
        GRRLIB_Circle(tx + 36, ty + 23, 12, 0xFFFFFF66, 1);
        GRRLIB_Circle(tx + 48, ty + 25, 9,  0xFFFFFF66, 1);
        GRRLIB_Circle(tx + 105, ty + 30, 9, 0xFFFFFF66, 1);
        GRRLIB_Circle(tx + 115, ty + 28, 11, 0xFFFFFF66, 1);
        // Anchor target top-center
        GRRLIB_Rectangle(tx + 48, ty + 30, 24, 24, 0xFFA726FF, 1);
        GRRLIB_Circle(tx + 60, ty + 42, 8, 0xFFFFFFFF, 1);
        GRRLIB_Circle(tx + 60, ty + 42, 4, 0xD32F2FFF, 1);
        // Grapple dashed line
        GRRLIB_Line(tx + 60, ty + 42, tx + 92, ty + 78, 0xFFFFFFFF);
        // Swinging player orb
        GRRLIB_Circle(tx + 92, ty + 78, 12, 0x00E5FFFF, 1);
        GRRLIB_Circle(tx + 95, ty + 75, 2,  0x000000FF, 1);
        // Swing trail arc
        GRRLIB_Line(tx + 50, ty + 102, tx + 92, ty + 92, 0x80FFFFFF);
        // Bounce pad (pink rectangle)
        GRRLIB_Rectangle(tx + 15, ty + 104, 38, 12, 0xFF4081FF, 1);
        // Small platform
        GRRLIB_Rectangle(tx + 82, ty + 104, 32, 14, 0x8D6E63FF, 1);
        GRRLIB_Rectangle(tx + 82, ty + 100, 32, 4,  0x66BB6AFF, 1);
        
    } else if (idx == 1) { // TETRIS MEGAMIX (Deep purple, floating neon T-piece, stacked tetrominoes)
        GRRLIB_Rectangle(tx, ty, s, s, 0x311B92FF, 1);
        // Stacked blocks at bottom
        GRRLIB_Rectangle(tx + 8,   ty + 104, 16, 16, 0xFF5722FF, 1); // Orange
        GRRLIB_Rectangle(tx + 24,  ty + 104, 16, 16, 0xE91E63FF, 1); // Red
        GRRLIB_Rectangle(tx + 40,  ty + 104, 16, 16, 0x00BCD4FF, 1); // Cyan
        GRRLIB_Rectangle(tx + 56,  ty + 104, 16, 16, 0xFFEB3BFF, 1); // Yellow
        GRRLIB_Rectangle(tx + 72,  ty + 104, 16, 16, 0x9C27B0FF, 1); // Purple
        GRRLIB_Rectangle(tx + 88,  ty + 104, 16, 16, 0x2196F3FF, 1); // Blue
        GRRLIB_Rectangle(tx + 104, ty + 104, 16, 16, 0x4CAF50FF, 1); // Green
        GRRLIB_Rectangle(tx + 24,  ty + 88,  16, 16, 0x00BCD4FF, 1);
        GRRLIB_Rectangle(tx + 40,  ty + 88,  16, 16, 0xFF9800FF, 1);
        GRRLIB_Rectangle(tx + 88,  ty + 88,  16, 16, 0x9C27B0FF, 1);
        GRRLIB_Rectangle(tx + 56,  ty + 72,  16, 16, 0xFFEB3BFF, 1);
        // Floating T-piece with glowing halo
        GRRLIB_Circle(tx + 64, ty + 46, 28, 0x44FFFFFF, 0);
        GRRLIB_Rectangle(tx + 42, ty + 34, 44, 14, 0x00E676FF, 1);
        GRRLIB_Rectangle(tx + 56, ty + 48, 16, 14, 0x00E676FF, 1);
        // T-piece inner detail
        GRRLIB_Rectangle(tx + 44, ty + 36, 40, 10, 0xB9F6CAFF, 0);
        GRRLIB_Rectangle(tx + 58, ty + 48, 12, 11, 0xB9F6CAFF, 0);
        
    } else if (idx == 2) { // ULTIMATE SPIN (Coral-orange, orbital rings, spinning sun/star)
        GRRLIB_Rectangle(tx, ty, s, s, 0xFF7043FF, 1);
        // Circular orbital arcs
        GRRLIB_Circle(tx + 64, ty + 64, 48, 0xFFFFFFFF, 0);
        GRRLIB_Circle(tx + 64, ty + 64, 42, 0xFFEB3B88, 0);
        GRRLIB_Circle(tx + 64, ty + 64, 34, 0x00E5FF88, 0);
        // Motion dots & tick marks
        for (int a = 0; a < 360; a += 45) {
            float rad = a * M_PI / 180.0f;
            float px = tx + 64 + cosf(rad) * 44;
            float py = ty + 64 + sinf(rad) * 44;
            GRRLIB_Circle(px, py, 2, 0xFFFFFFFF, 1);
        }
        // Central star / diamond wheel
        GRRLIB_Circle(tx + 64, ty + 64, 22, 0xFFA000FF, 1);
        // Geometric diamond spikes
        for (int a = 0; a < 360; a += 45) {
            float rad = a * M_PI / 180.0f;
            float rad_next = (a + 22.5f) * M_PI / 180.0f;
            float rad_p = (a - 22.5f) * M_PI / 180.0f;
            float x0 = tx + 64 + cosf(rad) * 18;
            float y0 = ty + 64 + sinf(rad) * 18;
            float x1 = tx + 64 + cosf(rad_p) * 12;
            float y1 = ty + 64 + sinf(rad_p) * 12;
            float x2 = tx + 64 + cosf(rad_next) * 12;
            float y2 = ty + 64 + sinf(rad_next) * 12;
            GRRLIB_Line(x1, y1, x0, y0, 0xFFEB3BFF);
            GRRLIB_Line(x0, y0, x2, y2, 0xFFEB3BFF);
        }
        GRRLIB_Circle(tx + 64, ty + 64, 10, 0xFFEB3BFF, 1);
        GRRLIB_Circle(tx + 64, ty + 64, 5,  0xD84315FF, 1);
        
    } else if (idx == 3) { // BALLOON BOUNCING (Green, floating balloons, bounce pad)
        GRRLIB_Rectangle(tx, ty, s, s, 0x66BB6AFF, 1);
        // Fluffy clouds
        GRRLIB_Circle(tx + 30, ty + 25, 10, 0xFFFFFFFF, 1);
        GRRLIB_Circle(tx + 40, ty + 22, 12, 0xFFFFFFFF, 1);
        GRRLIB_Circle(tx + 50, ty + 25, 9,  0xFFFFFFFF, 1);
        GRRLIB_Circle(tx + 100, ty + 28, 9, 0xFFFFFFFF, 1);
        GRRLIB_Circle(tx + 110, ty + 26, 11, 0xFFFFFFFF, 1);
        // Red balloon
        GRRLIB_Circle(tx + 45, ty + 60, 14, 0xE53935FF, 1);
        GRRLIB_Circle(tx + 40, ty + 54, 4,  0xFF8A80FF, 1); // Highlight
        // Red balloon knot & string
        GRRLIB_Line(tx + 45, ty + 74, tx + 45, ty + 94, 0xFFFFFFFF);
        // Yellow balloon
        GRRLIB_Circle(tx + 82, ty + 52, 15, 0xFFB300FF, 1);
        GRRLIB_Circle(tx + 77, ty + 46, 5,  0xFFE082FF, 1); // Highlight
        // Yellow balloon knot & string
        GRRLIB_Line(tx + 82, ty + 67, tx + 82, ty + 94, 0xFFFFFFFF);
        // Springy bounce pad at bottom
        GRRLIB_Rectangle(tx + 30, ty + 100, 68, 10, 0xFF1744FF, 1);
        GRRLIB_Rectangle(tx + 36, ty + 96,  56, 4,  0xFFFFFFFF, 1);
        GRRLIB_Rectangle(tx + 44, ty + 104, 40, 4,  0xFF1744FF, 1);
    }
}

static void draw_dock_icon(int idx, float cx, float cy, u32 fg, u32 bg_col) {
    switch (idx) {
        case 0: // Online (red circular emblem)
            GRRLIB_Circle(cx, cy, 18, 0xE60012FF, 1);
            GRRLIB_Circle(cx, cy, 8,  0xFFFFFFFF, 1);
            GRRLIB_Circle(cx, cy, 4,  0xE60012FF, 1);
            break;
        case 1: // News (speech bubble)
            GRRLIB_Rectangle(cx - 10, cy - 8, 20, 14, 0xFF5252FF, 1);
            GRRLIB_Rectangle(cx - 6,  cy + 6, 5,  4,  0xFF5252FF, 1);
            GRRLIB_Rectangle(cx - 6,  cy - 4, 12, 2,  0xFFFFFFFF, 1);
            GRRLIB_Rectangle(cx - 6,  cy,     8,  2,  0xFFFFFFFF, 1);
            break;
        case 2: // Store / eShop (orange shopping bag)
            GRRLIB_Rectangle(cx - 9, cy - 4, 18, 15, 0xFF9800FF, 1);
            GRRLIB_Rectangle(cx - 5, cy - 10, 10, 6, 0xFF9800FF, 0);
            GRRLIB_Circle(cx - 3, cy + 2, 2, 0xFFFFFFFF, 1);
            GRRLIB_Circle(cx + 3, cy + 2, 2, 0xFFFFFFFF, 1);
            break;
        case 3: // Album (blue framed photo)
            GRRLIB_Rectangle(cx - 11, cy - 8, 22, 16, 0x2196F3FF, 1);
            GRRLIB_Rectangle(cx - 8,  cy - 5, 16, 10, 0xFFFFFFFF, 1);
            GRRLIB_Circle(cx - 4, cy - 1, 2, 0x2196F3FF, 1);
            GRRLIB_Line(cx - 6, cy + 4, cx + 1, cy - 2, 0x2196F3FF);
            GRRLIB_Line(cx + 1, cy - 2, cx + 6, cy + 4, 0x2196F3FF);
            break;
        case 4: // Controllers (twin grips)
            GRRLIB_Rectangle(cx - 11, cy - 9, 9, 18, fg, 1);
            GRRLIB_Rectangle(cx + 2,  cy - 9, 9, 18, fg, 1);
            GRRLIB_Circle(cx - 6, cy - 3, 2, bg_col, 1);
            GRRLIB_Circle(cx + 6, cy + 3, 2, bg_col, 1);
            break;
        case 5: // System Settings (gear)
            GRRLIB_Circle(cx, cy, 9, fg, 1);
            GRRLIB_Rectangle(cx - 2, cy - 13, 4, 26, fg, 1);
            GRRLIB_Rectangle(cx - 13, cy - 2, 26, 4, fg, 1);
            GRRLIB_Circle(cx, cy, 5, bg_col, 1);
            break;
        case 6: // Sleep Mode (power symbol)
            GRRLIB_Circle(cx, cy + 1, 9, fg, 1);
            GRRLIB_Circle(cx, cy + 1, 6, bg_col, 1);
            GRRLIB_Rectangle(cx - 3, cy - 10, 6, 8, bg_col, 1);
            GRRLIB_Rectangle(cx - 1, cy - 11, 2, 10, fg, 1);
            break;
    }
}

int main(void) {
    GRRLIB_Init();
    WPAD_Init();
    WPAD_SetDataFormat(WPAD_CHAN_0, WPAD_FMT_BTNS_ACC_IR);

    // 4 game titles with their matching dominant colors
    MenuItem games[4] = {
        { "Reel Rhythm DX",   0x29B6F6FF },
        { "Tetris Megamix",   0x311B92FF },
        { "Ultimate Spin",    0xFF7043FF },
        { "Balloon Bouncing", 0x66BB6AFF }
    };

    // 7 bottom dock items
    MenuItem dock[7] = {
        { "Nintendo Switch Online", 0xE60012FF },
        { "News",                   0xFF5252FF },
        { "Nintendo eShop",         0xFF9800FF },
        { "Album",                  0x2196F3FF },
        { "Controllers",            0x9E9E9EFF },
        { "System Settings",        0x607D8BFF },
        { "Sleep Mode",             0x4CAF50FF }
    };

    int focus_row = 0;   // 0 = game tiles, 1 = bottom dock
    int sel_game = 0;
    int sel_dock = 0;
    bool dark_mode = true;
    bool show_popup = false;
    int pulse = 0;
    float scroll_x = 0.0f;

    while (1) {
        WPAD_ScanPads();
        u32 down = WPAD_ButtonsDown(0);

        if (down & WPAD_BUTTON_HOME) break;

        if (!show_popup) {
            if (down & WPAD_BUTTON_DOWN) focus_row = 1;
            if (down & WPAD_BUTTON_UP)   focus_row = 0;

            if (focus_row == 0) {
                if ((down & WPAD_BUTTON_RIGHT) && sel_game < 3) sel_game++;
                if ((down & WPAD_BUTTON_LEFT)  && sel_game > 0) sel_game--;
            } else {
                if ((down & WPAD_BUTTON_RIGHT) && sel_dock < 6) sel_dock++;
                if ((down & WPAD_BUTTON_LEFT)  && sel_dock > 0) sel_dock--;
            }

            if (down & WPAD_BUTTON_A) show_popup = true;
            if ((down & WPAD_BUTTON_PLUS) || (down & WPAD_BUTTON_MINUS)) {
                dark_mode = !dark_mode;
            }
        } else {
            if ((down & WPAD_BUTTON_B) || (down & WPAD_BUTTON_A)) {
                show_popup = false;
            }
        }

        // Smooth camera scrolling for tiles
        float target_scroll = (sel_game > 2) ? (sel_game - 2) * 146.0f : 0.0f;
        scroll_x += (target_scroll - scroll_x) * 0.18f;
        pulse = (pulse + 1) % 60;

        u32 bg      = dark_mode ? 0x2D2D2DFF : 0xEBEBEBFF;
        u32 fg      = dark_mode ? 0xFFFFFFFF : 0x2D2D2DFF;
        u32 bar_col = dark_mode ? 0x3D3D3DFF : 0xFFFFFFFF;
        u32 sel_col = (pulse < 30) ? 0x00D8FFFF : 0x33ECFFFF;

        GRRLIB_FillScreen(bg);

        // Top status bar: profile circle, battery, and live clock bar
        GRRLIB_Circle(44, 38, 18, 0xE60012FF, 1);
        GRRLIB_Circle(44, 38, 14, 0xFFFFFFFF, 1);
        GRRLIB_Circle(44, 38, 10, 0x29B6F6FF, 1);

        GRRLIB_Rectangle(566, 29, 32, 18, fg, 0);
        GRRLIB_Rectangle(598, 34, 4, 8, fg, 1);
        GRRLIB_Rectangle(569, 32, 24, 12, 0x00E676FF, 1);

        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        if (t) {
            GRRLIB_Rectangle(480, 36, 70, 4, dark_mode ? 0x555555FF : 0xCCCCCCFF, 1);
            GRRLIB_Rectangle(480, 36, (t->tm_sec * 70) / 60, 4, sel_col, 1);
        }

        // Game tiles row with custom basic-shape cover artwork
        float start_x = 46.0f - scroll_x;
        float tile_y = 138.0f;
        float tile_s = 128.0f;

        for (int i = 0; i < 4; i++) {
            float tx = start_x + i * 146.0f;
            if (tx + tile_s < -20.0f || tx > 660.0f) continue;

            // Selection glow border
            if (focus_row == 0 && i == sel_game) {
                GRRLIB_Rectangle(tx - 6, tile_y - 6, tile_s + 12, tile_s + 12, sel_col, 1);
                GRRLIB_Rectangle(tx - 2, tile_y - 2, tile_s + 4,  tile_s + 4,  bg, 1);
            }

            // Draw full vector cover artwork for game i
            draw_game_cover(i, tx, tile_y);
        }

        // Bottom dock: all 7 buttons with custom vector icons
        for (int i = 0; i < 7; i++) {
            float cx = 110.0f + i * 70.0f;
            float cy = 326.0f;

            if (focus_row == 1 && i == sel_dock) {
                GRRLIB_Circle(cx, cy, 29, sel_col, 1);
                GRRLIB_Circle(cx, cy, 25, bg, 1);
            }

            GRRLIB_Circle(cx, cy, 23, bar_col, 1);
            draw_dock_icon(i, cx, cy, fg, bar_col);
        }

        // Divider line & bottom control hint bar
        GRRLIB_Rectangle(36, 375, 568, 2, dark_mode ? 0x4A4A4AFF : 0xD0D0D0FF, 1);
        GRRLIB_Circle(54, 420, 12, fg, 1);
        GRRLIB_Circle(54, 420, 8, bg, 1);
        GRRLIB_Rectangle(78, 412, 54, 16, dark_mode ? 0x444444FF : 0xCCCCCCFF, 1);

        // Popup overlay
        if (show_popup) {
            MenuItem active = (focus_row == 0) ? games[sel_game] : dock[sel_dock];
            GRRLIB_Rectangle(0, 0, 640, 480, 0x000000AA, 1);
            GRRLIB_Rectangle(140, 150, 360, 180, bar_col, 1);
            GRRLIB_Rectangle(144, 154, 352, 172, sel_col, 0);
            GRRLIB_Rectangle(190, 195, 76, 76, active.bg_color, 1);
            if (focus_row == 0) {
                draw_game_cover(sel_game, 190, 195);
            } else {
                draw_dock_icon(sel_dock, 228, 233, fg, bar_col);
            }
            GRRLIB_Rectangle(290, 224, 168, 30, sel_col, 1);
        }

        GRRLIB_Render();
    }

    GRRLIB_Exit();
    return 0;
}
