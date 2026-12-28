#include <grrlib.h>
#include <aesndlib.h>
#include <malloc.h>
#include <wiiuse/wpad.h>
#include <gccore.h>
#include <network.h>
#include <asndlib.h>
#include <stdlib.h>
#include <stdio.h>
#include <fat.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

#define TITLE_ID(x,y) (((u64)(x) << 32) | (y))

// Channel Title IDs (USA / 4.3U)
#define TID_SHOP_CHANNEL     TITLE_ID(0x00010002, 0x48414241) // HABA (Wii Shop / WiiMart)
#define TID_PHOTO_11         TITLE_ID(0x00010002, 0x48415941) // HAYA (Photo Channel 1.1)
#define TID_NINTENDO_CHANNEL TITLE_ID(0x00010001, 0x48415445) // HATE (Nintendo Channel)
#define TID_FORECAST         TITLE_ID(0x00010002, 0x48414645) // HAFE (Forecast Channel)
#define TID_NEWS             TITLE_ID(0x00010002, 0x48414745) // HAGE (News Channel)
#define TID_VOTES            TITLE_ID(0x00010001, 0x48414A45) // HAJE (Everybody Votes)
#define TID_CHECK_MII_OUT    TITLE_ID(0x00010001, 0x48415045) // HAPE (Check Mii Out)
#define TID_FOOD             TITLE_ID(0x00010001, 0x4843494A) // HCIJ (Food Channel)
#define TID_PHOTO_PRINTS     TITLE_ID(0x00010001, 0x4843444A) // HCDJ (Photo Prints)
#define TID_WII_ROOM         TITLE_ID(0x00010001, 0x48434945) // HCIE (Wii Room)
#define TID_KIRBY_TV         TITLE_ID(0x00010001, 0x48434D50) // HCMP (Kirby TV)
#define TID_TV_GUIDE         TITLE_ID(0x00010001, 0x4843524A) // HCRJ (TV Guide - WiiLink Beta)

// --- Tiny 3x5 bitmap font for HH:MM clock ---
static const u8 FONT_DIGITS[11][5] = {
    {0b111,0b101,0b101,0b101,0b111}, // 0
    {0b010,0b110,0b010,0b010,0b111}, // 1
    {0b111,0b001,0b111,0b100,0b111}, // 2
    {0b111,0b001,0b111,0b001,0b111}, // 3
    {0b101,0b101,0b111,0b001,0b001}, // 4
    {0b111,0b100,0b111,0b001,0b111}, // 5
    {0b111,0b100,0b111,0b101,0b111}, // 6
    {0b111,0b001,0b010,0b010,0b010}, // 7
    {0b111,0b101,0b111,0b101,0b111}, // 8
    {0b111,0b101,0b111,0b001,0b111}, // 9
    {0b000,0b010,0b000,0b010,0b000}  // :
};

static void draw_char_3x5(int idx, float x, float y, float scale, u32 color) {
    if (idx < 0 || idx > 10) return;
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 3; c++) {
            if (FONT_DIGITS[idx][r] & (1 << (2 - c))) {
                GRRLIB_Rectangle(x + c * scale, y + r * scale, scale, scale, color, 1);
            }
        }
    }
}

typedef struct {
    const char *title;
    u32 bg_color;
} MenuItem;

static void draw_game_cover(int idx, float tx, float ty) {
    float s = 128.0f;
    if (idx == 0) { // Reel Rhythm DX
        GRRLIB_Rectangle(tx, ty, s, s, 0x29B6F6FF, 1);
        GRRLIB_Circle(tx + 25, ty + 25, 10, 0xFFFFFF66, 1);
        GRRLIB_Circle(tx + 36, ty + 23, 12, 0xFFFFFF66, 1);
        GRRLIB_Circle(tx + 48, ty + 25, 9,  0xFFFFFF66, 1);
        GRRLIB_Circle(tx + 105, ty + 30, 9, 0xFFFFFF66, 1);
        GRRLIB_Circle(tx + 115, ty + 28, 11, 0xFFFFFF66, 1);
        GRRLIB_Rectangle(tx + 48, ty + 30, 24, 24, 0xFFA726FF, 1);
        GRRLIB_Circle(tx + 60, ty + 42, 8, 0xFFFFFFFF, 1);
        GRRLIB_Circle(tx + 60, ty + 42, 4, 0xD32F2FFF, 1);
        GRRLIB_Line(tx + 60, ty + 42, tx + 92, ty + 78, 0xFFFFFFFF);
        GRRLIB_Circle(tx + 92, ty + 78, 12, 0x00E5FFFF, 1);
        GRRLIB_Circle(tx + 95, ty + 75, 2,  0x000000FF, 1);
        GRRLIB_Rectangle(tx + 15, ty + 104, 38, 12, 0xFF4081FF, 1);
        GRRLIB_Rectangle(tx + 82, ty + 104, 32, 14, 0x8D6E63FF, 1);
        GRRLIB_Rectangle(tx + 82, ty + 100, 32, 4,  0x66BB6AFF, 1);
    } else if (idx == 1) { // Tetris Megamix
        GRRLIB_Rectangle(tx, ty, s, s, 0x311B92FF, 1);
        GRRLIB_Rectangle(tx + 8,   ty + 104, 16, 16, 0xFF5722FF, 1);
        GRRLIB_Rectangle(tx + 24,  ty + 104, 16, 16, 0xE91E63FF, 1);
        GRRLIB_Rectangle(tx + 40,  ty + 104, 16, 16, 0x00BCD4FF, 1);
        GRRLIB_Rectangle(tx + 56,  ty + 104, 16, 16, 0xFFEB3BFF, 1);
        GRRLIB_Rectangle(tx + 72,  ty + 104, 16, 16, 0x9C27B0FF, 1);
        GRRLIB_Rectangle(tx + 88,  ty + 104, 16, 16, 0x2196F3FF, 1);
        GRRLIB_Rectangle(tx + 104, ty + 104, 16, 16, 0x4CAF50FF, 1);
        GRRLIB_Rectangle(tx + 24,  ty + 88,  16, 16, 0x00BCD4FF, 1);
        GRRLIB_Rectangle(tx + 40,  ty + 88,  16, 16, 0xFF9800FF, 1);
        GRRLIB_Rectangle(tx + 88,  ty + 88,  16, 16, 0x9C27B0FF, 1);
        GRRLIB_Rectangle(tx + 56,  ty + 72,  16, 16, 0xFFEB3BFF, 1);
        GRRLIB_Circle(tx + 64, ty + 46, 28, 0x44FFFFFF, 0);
        GRRLIB_Rectangle(tx + 42, ty + 34, 44, 14, 0x00E676FF, 1);
        GRRLIB_Rectangle(tx + 56, ty + 48, 16, 14, 0x00E676FF, 1);
    } else if (idx == 2) { // Ultimate Spin
        GRRLIB_Rectangle(tx, ty, s, s, 0xFF7043FF, 1);
        GRRLIB_Circle(tx + 64, ty + 64, 48, 0xFFFFFFFF, 0);
        GRRLIB_Circle(tx + 64, ty + 64, 42, 0xFFEB3B88, 0);
        GRRLIB_Circle(tx + 64, ty + 64, 34, 0x00E5FF88, 0);
        GRRLIB_Circle(tx + 64, ty + 64, 22, 0xFFA000FF, 1);
        GRRLIB_Circle(tx + 64, ty + 64, 10, 0xFFEB3BFF, 1);
        GRRLIB_Circle(tx + 64, ty + 64, 5,  0xD84315FF, 1);
    } else if (idx == 3) { // Balloon Bouncing
        GRRLIB_Rectangle(tx, ty, s, s, 0x66BB6AFF, 1);
        GRRLIB_Circle(tx + 30, ty + 25, 10, 0xFFFFFFFF, 1);
        GRRLIB_Circle(tx + 40, ty + 22, 12, 0xFFFFFFFF, 1);
        GRRLIB_Circle(tx + 50, ty + 25, 9,  0xFFFFFFFF, 1);
        GRRLIB_Circle(tx + 100, ty + 28, 9, 0xFFFFFFFF, 1);
        GRRLIB_Circle(tx + 110, ty + 26, 11, 0xFFFFFFFF, 1);
        GRRLIB_Circle(tx + 45, ty + 60, 14, 0xE53935FF, 1);
        GRRLIB_Circle(tx + 40, ty + 54, 4,  0xFF8A80FF, 1);
        GRRLIB_Line(tx + 45, ty + 74, tx + 45, ty + 94, 0xFFFFFFFF);
        GRRLIB_Circle(tx + 82, ty + 52, 15, 0xFFB300FF, 1);
        GRRLIB_Circle(tx + 77, ty + 46, 5,  0xFFE082FF, 1);
        GRRLIB_Line(tx + 82, ty + 67, tx + 82, ty + 94, 0xFFFFFFFF);
        GRRLIB_Rectangle(tx + 30, ty + 100, 68, 10, 0xFF1744FF, 1);
        GRRLIB_Rectangle(tx + 36, ty + 96,  56, 4,  0xFFFFFFFF, 1);
    }
}

static void draw_dock_icon(int idx, float cx, float cy, u32 fg, u32 bg_col) {
    switch (idx) {
        case 0: // Online (WiiLink apps)
            GRRLIB_Circle(cx, cy, 18, 0xE60012FF, 1);
            GRRLIB_Circle(cx, cy, 8,  0xFFFFFFFF, 1);
            GRRLIB_Circle(cx, cy, 4,  0xE60012FF, 1);
            break;
        case 1: // News (Nintendo Channel)
            GRRLIB_Rectangle(cx - 10, cy - 8, 20, 14, 0xFF5252FF, 1);
            GRRLIB_Rectangle(cx - 6,  cy + 6, 5,  4,  0xFF5252FF, 1);
            GRRLIB_Rectangle(cx - 6,  cy - 4, 12, 2,  0xFFFFFFFF, 1);
            GRRLIB_Rectangle(cx - 6,  cy,     8,  2,  0xFFFFFFFF, 1);
            break;
        case 2: // Store (WiiMart / Wii Shop)
            GRRLIB_Rectangle(cx - 9, cy - 4, 18, 15, 0xFF9800FF, 1);
            GRRLIB_Rectangle(cx - 5, cy - 10, 10, 6, 0xFF9800FF, 0);
            GRRLIB_Circle(cx - 3, cy + 2, 2, 0xFFFFFFFF, 1);
            GRRLIB_Circle(cx + 3, cy + 2, 2, 0xFFFFFFFF, 1);
            break;
        case 3: // Album (Photo Channel 1.1)
            GRRLIB_Rectangle(cx - 11, cy - 8, 22, 16, 0x2196F3FF, 1);
            GRRLIB_Rectangle(cx - 8,  cy - 5, 16, 10, 0xFFFFFFFF, 1);
            GRRLIB_Circle(cx - 4, cy - 1, 2, 0x2196F3FF, 1);
            GRRLIB_Line(cx - 6, cy + 4, cx + 1, cy - 2, 0x2196F3FF);
            GRRLIB_Line(cx + 1, cy - 2, cx + 6, cy + 4, 0x2196F3FF);
            break;
        case 4: // Controllers
            GRRLIB_Rectangle(cx - 11, cy - 9, 9, 18, fg, 1);
            GRRLIB_Rectangle(cx + 2,  cy - 9, 9, 18, fg, 1);
            GRRLIB_Circle(cx - 6, cy - 3, 2, bg_col, 1);
            GRRLIB_Circle(cx + 6, cy + 3, 2, bg_col, 1);
            break;
        case 5: // Settings
            GRRLIB_Circle(cx, cy, 9, fg, 1);
            GRRLIB_Rectangle(cx - 2, cy - 13, 4, 26, fg, 1);
            GRRLIB_Rectangle(cx - 13, cy - 2, 26, 4, fg, 1);
            GRRLIB_Circle(cx, cy, 5, bg_col, 1);
            break;
        case 6: // Power / Sleep
            GRRLIB_Circle(cx, cy + 1, 9, fg, 1);
            GRRLIB_Circle(cx, cy + 1, 6, bg_col, 1);
            GRRLIB_Rectangle(cx - 3, cy - 10, 6, 8, bg_col, 1);
            GRRLIB_Rectangle(cx - 1, cy - 11, 2, 10, fg, 1);
            break;
    }
}


typedef struct {
    bool use_24h_clock;
    bool dark_theme;
    bool sfx_enabled;
    int  highlight_color;
    bool show_status_bar;
    char profile_name[32];
} MenuSettings;

static const u32 HIGHLIGHT_COLORS[4] = {
    0x00D8FFFF, // 0: Switch Cyan
    0xFF3C28FF, // 1: Neon Red
    0x0AB9E6FF, // 2: Neon Blue
    0x34B3E4FF  // 3: Classic Wii Blue
};

#define CONFIG_PATH "sd:/apps/switch-menu-wii/config.txt"
static MenuSettings cfg = {
    .use_24h_clock   = true,
    .dark_theme      = true,
    .sfx_enabled     = true,
    .highlight_color = 0,
    .show_status_bar = true,
    .profile_name    = "waltergodeaux1234-sudo"
};


static void draw_clock(float x, float y, float scale, u32 color) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (!t) return;
    int disp_hour = t->tm_hour;
    if (!cfg.use_24h_clock) {
        disp_hour %= 12;
        if (disp_hour == 0) disp_hour = 12;
    }
    draw_char_3x5(disp_hour / 10, x, y, scale, color);
    draw_char_3x5(disp_hour % 10, x + 4 * scale, y, scale, color);
    draw_char_3x5(10,              x + 8 * scale, y, scale, color);
    draw_char_3x5(t->tm_min / 10,  x + 11 * scale, y, scale, color);
    draw_char_3x5(t->tm_min % 10,  x + 15 * scale, y, scale, color);
}

// --- Synthesized click_confirm sound (1200 -> 1800 Hz, 75ms) ---
#define CLICK_SAMPLES 3600
static s16 click_buf[CLICK_SAMPLES] __attribute__((aligned(32)));
static bool sound_enabled = true;

static void init_click(void) {
    ASND_Init();
    for (int i = 0; i < CLICK_SAMPLES; i++) {
        float t = (float)i / 48000.0f;
        float p = (float)i / (float)CLICK_SAMPLES;
        float freq = 1200.0f + (1800.0f - 1200.0f) * p;
        float env = powf(1.0f - p, 2.2f);
        click_buf[i] = (s16)(sinf(2.0f * M_PI * freq * t) * env * 22000.0f);
    }
}

static void play_click(void) {
    if (!cfg.sfx_enabled) return;
    if (!sound_enabled) return;
    ASND_SetVoice(ASND_GetFirstUnusedVoice(), VOICE_MONO_16BIT, 48000, 0,
                  click_buf, sizeof(click_buf), 180, 180, NULL);
}

static void launch_channel(u64 tid) {
    ASND_End();
    WPAD_Shutdown();
    WII_Initialize();
    WII_LaunchTitle(tid);
}


static void load_settings(void) {
    FILE *f = fopen(CONFIG_PATH, "r");
    if (!f) return;
    int c24, dark, sfx, col, bar;
    if (fscanf(f, "%d %d %d %d %d", &c24, &dark, &sfx, &col, &bar) == 5) {
        cfg.use_24h_clock   = (c24 != 0);
        cfg.dark_theme      = (dark != 0);
        cfg.sfx_enabled     = (sfx != 0);
        cfg.highlight_color = (col >= 0 && col < 4) ? col : 0;
        cfg.show_status_bar = (bar != 0);
    }
    char line[64];
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "profile=", 8) == 0) {
            line[strcspn(line, "\r\n")] = 0;
            snprintf(cfg.profile_name, sizeof(cfg.profile_name), "%s", line + 8);
        }
    }
    fclose(f);
}

static void save_settings(void) {
    FILE *f = fopen(CONFIG_PATH, "w");
    if (!f) return;
    fprintf(f, "%d %d %d %d %d\n",
        cfg.use_24h_clock ? 1 : 0,
        cfg.dark_theme ? 1 : 0,
        cfg.sfx_enabled ? 1 : 0,
        cfg.highlight_color,
        cfg.show_status_bar ? 1 : 0);
    fclose(f);
}

static bool in_settings = false;
static int settings_sel = 0;
static const char *HIGHLIGHT_NAMES[4] = {
    "Cyan", "Neon Red", "Neon Blue", "Wii Blue"
};

static const unsigned char FONT5X7_DIGITS[10][7] = {
    {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}, {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E},
    {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F}, {0x1F,0x02,0x04,0x02,0x01,0x11,0x0E},
    {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E},
    {0x0E,0x10,0x1E,0x11,0x11,0x11,0x0E}, {0x1F,0x01,0x02,0x04,0x08,0x08,0x08},
    {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}
};

static const unsigned char FONT5X7_ALPHA[26][7] = {
    {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, // A
    {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, // B
    {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, // C
    {0x1E,0x11,0x11,0x11,0x11,0x11,0x1E}, // D
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, // E
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, // F
    {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}, // G
    {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, // H
    {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}, // I
    {0x07,0x02,0x02,0x02,0x12,0x12,0x0C}, // J
    {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, // K
    {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, // L
    {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, // M
    {0x11,0x19,0x15,0x13,0x11,0x11,0x11}, // N
    {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, // O
    {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, // P
    {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, // Q
    {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, // R
    {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, // S
    {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, // T
    {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, // U
    {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, // V
    {0x11,0x11,0x11,0x15,0x15,0x1B,0x11}, // W
    {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, // X
    {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, // Y
    {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}  // Z
};

static void draw_bitmap_5x7(const unsigned char *g, int x, int y, int scale, u32 color) {
    for (int r = 0; r < 7; r++)
        for (int c = 0; c < 5; c++)
            if (g[r] & (1 << (4 - c)))
                GRRLIB_Rectangle(x + c * scale, y + r * scale, scale, scale, color, true);
}

static void draw_glyph_5x7(char ch, int x, int y, int scale, u32 color) {
    if (ch >= 'a' && ch <= 'z') ch = (char)(ch - 'a' + 'A');
    if (ch >= '0' && ch <= '9') {
        draw_bitmap_5x7(FONT5X7_DIGITS[ch - '0'], x, y, scale, color);
        return;
    }
    if (ch >= 'A' && ch <= 'Z') {
        draw_bitmap_5x7(FONT5X7_ALPHA[ch - 'A'], x, y, scale, color);
        return;
    }
    if (ch == ' ') return;
    if (ch == '-') { GRRLIB_Rectangle(x + scale, y + 3 * scale, 3 * scale, scale, color, true); return; }
    if (ch == '_') { GRRLIB_Rectangle(x, y + 6 * scale, 5 * scale, scale, color, true); return; }
    if (ch == '.') { GRRLIB_Rectangle(x + 2 * scale, y + 5 * scale, scale, 2 * scale, color, true); return; }
    if (ch == ':') {
        GRRLIB_Rectangle(x + 2 * scale, y + scale, scale, scale, color, true);
        GRRLIB_Rectangle(x + 2 * scale, y + 5 * scale, scale, scale, color, true);
        return;
    }
    if (ch == '/') {
        for (int i = 0; i < 5; i++)
            GRRLIB_Rectangle(x + (4 - i) * scale, y + (1 + i) * scale, scale, scale, color, true);
        return;
    }
    GRRLIB_Rectangle(x + scale, y + 2 * scale, 3 * scale, 3 * scale, color, false);
}

static void draw_text_5x7(int x, int y, int scale, u32 color, const char *s) {
    if (!s) return;
    int cx = x;
    for (int i = 0; s[i] != '\0'; i++) {
        draw_glyph_5x7(s[i], cx, y, scale, color);
        cx += 6 * scale;
    }
}

static void draw_wii_dialog_frame(int x, int y, int w, int h, u32 bg, u32 accent, u32 border) {
    GRRLIB_Rectangle(x - 4, y - 4, w + 8, h + 8, border, false);
    GRRLIB_Rectangle(x, y, w, h, bg, true);
    GRRLIB_Rectangle(x, y, w, h, accent, false);
    GRRLIB_Rectangle(x, y, w, 34, accent, true);
}


typedef struct {
    u8 *pcm;
    u32 size;
    u32 sample_rate;
    u16 channels;
    u16 bits_per_sample;
    bool loaded;
} WavSfx;

static WavSfx sfx_soft = {0};
static WavSfx sfx_snappy = {0};
static WavSfx sfx_confirm = {0};
static bool sfx_audio_ready = false;

static u32 sfx_read_le32(const u8 *b) {
    return (u32)b[0] | ((u32)b[1] << 8) | ((u32)b[2] << 16) | ((u32)b[3] << 24);
}

static u16 sfx_read_le16(const u8 *b) {
    return (u16)b[0] | ((u16)b[1] << 8);
}

static void sfx_load_wav(const char *path, WavSfx *out) {
    memset(out, 0, sizeof(*out));
    FILE *fp = fopen(path, "rb");
    if (!fp) return;

    u8 hdr[12];
    if (fread(hdr, 1, 12, fp) != 12 || memcmp(hdr, "RIFF", 4) != 0 || memcmp(hdr + 8, "WAVE", 4) != 0) {
        fclose(fp);
        return;
    }

    while (true) {
        u8 ch[8];
        if (fread(ch, 1, 8, fp) != 8) break;
        u32 sz = sfx_read_le32(ch + 4);
        if (memcmp(ch, "fmt ", 4) == 0 && sz >= 16) {
            u8 fmt[16];
            if (fread(fmt, 1, 16, fp) == 16) {
                out->channels = sfx_read_le16(fmt + 2);
                out->sample_rate = sfx_read_le32(fmt + 4);
                out->bits_per_sample = sfx_read_le16(fmt + 14);
            }
            if (sz > 16) fseek(fp, sz - 16, SEEK_CUR);
        } else if (memcmp(ch, "data", 4) == 0) {
            out->pcm = (u8 *)memalign(32, sz);
            if (out->pcm && fread(out->pcm, 1, sz, fp) == sz) {
                out->size = sz;
                out->loaded = true;
            }
            break;
        } else {
            fseek(fp, sz, SEEK_CUR);
        }
    }
    fclose(fp);
}

static void sfx_init_all(void) {
    if (sfx_audio_ready) return;
    AESND_Init();
    AESND_Pause(false);
    sfx_audio_ready = true;

    const char *dirs[] = { "sd:/apps/switch-menu-wii/", "fat:/apps/switch-menu-wii/", "./" };
    char path[160];
    for (int i = 0; i < 3; i++) {
        snprintf(path, sizeof(path), "%sclick_soft.wav", dirs[i]);
        sfx_load_wav(path, &sfx_soft);
        if (sfx_soft.loaded) {
            snprintf(path, sizeof(path), "%sclick_snappy.wav", dirs[i]);
            sfx_load_wav(path, &sfx_snappy);
            snprintf(path, sizeof(path), "%sclick_confirm.wav", dirs[i]);
            sfx_load_wav(path, &sfx_confirm);
            break;
        }
    }
}

static void sfx_play(const WavSfx *sfx) {
    if (!sfx_audio_ready || !sfx || !sfx->loaded || !sfx->pcm || sfx->size == 0) return;

    u32 fmt = VOICE_MONO16;
    if (sfx->channels == 2 && sfx->bits_per_sample == 16) fmt = VOICE_STEREO16;
    else if (sfx->channels == 1 && sfx->bits_per_sample == 8) fmt = VOICE_MONO8;
    else if (sfx->channels == 2 && sfx->bits_per_sample == 8) fmt = VOICE_STEREO8;

    AESNDPB *pb = AESND_AllocateVoice(NULL);
    if (!pb) return;
    AESND_SetVoiceFormat(pb, fmt);
    AESND_SetVoiceFrequency(pb, sfx->sample_rate ? sfx->sample_rate : 48000);
    AESND_SetVoiceVolume(pb, 255, 255);
    AESND_SetVoiceBuffer(pb, sfx->pcm, sfx->size);
    AESND_SetVoiceStop(pb, false);
}


static int get_wiimote_battery_bars(void) {
    u32 type = 0;
    s32 err = WPAD_Probe(WPAD_CHAN_0, &type);
    if (err != WPAD_ERR_NONE) {
        return 0; // Remote off or disconnected -> 0 bars
    }
    u8 lvl = WPAD_BatteryLevel(WPAD_CHAN_0);
    if (lvl == 0) return 0;
    if (lvl < 25) return 1;
    if (lvl < 55) return 2;
    if (lvl < 85) return 3;
    return 4;
}

static void draw_battery_icon(int x, int y) {
    int bars = get_wiimote_battery_bars();
    int w = 34, h = 16;
    u32 border = (bars == 0) ? 0x888888FF : 0xFFFFFFFF;

    // Outer battery shell + terminal nub
    GRRLIB_Rectangle(x, y, w, h, border, false);
    GRRLIB_Rectangle(x + w, y + 5, 3, 6, border, true);

    // Only draw bars when connected and > 0
    if (bars <= 0) return;

    int gap = 2;
    int bw = (w - 6 - gap * 3) / 4;
    u32 fill = (bars == 1) ? 0xFF5555FF : 0xFFFFFFFF;
    for (int i = 0; i < bars; i++) {
        int bx = x + 3 + i * (bw + gap);
        GRRLIB_Rectangle(bx, y + 3, bw, h - 6, fill, true);
    }
}

static void draw_settings_overlay(void) {
    static int scroll_offset = 0;
    const int total_rows = 6;
    const int visible_rows = 4;

    if (settings_sel < scroll_offset) scroll_offset = settings_sel;
    if (settings_sel >= scroll_offset + visible_rows) scroll_offset = settings_sel - visible_rows + 1;
    if (scroll_offset < 0) scroll_offset = 0;
    if (scroll_offset > total_rows - visible_rows) scroll_offset = total_rows - visible_rows;

    u32 panel_bg = cfg.dark_theme ? 0x1E1E1EFF : 0xF4F4F4FF;
    u32 text_col = cfg.dark_theme ? 0xFFFFFFFF : 0x1E1E1EFF;
    u32 border   = cfg.dark_theme ? 0x8C8C8CFF : 0x64B5F6FF;
    u32 accent   = HIGHLIGHT_COLORS[cfg.highlight_color];

    draw_wii_dialog_frame(52, 48, 536, 376, panel_bg, accent, border);
    draw_text_5x7(68, 56, 3, 0xFFFFFFFF, "SYSTEM SETTINGS");
    draw_text_5x7(370, 58, 2, 0xFFFFFFFF, cfg.profile_name);

    const char *labels[6] = {
        "CLOCK FORMAT",
        "THEME",
        "SOUND FX",
        "HIGHLIGHT",
        "STATUS BAR",
        "RESET DEFAULTS"
    };
    char values[6][24];
    snprintf(values[0], sizeof(values[0]), "%s", cfg.use_24h_clock ? "24H" : "12H");
    snprintf(values[1], sizeof(values[1]), "%s", cfg.dark_theme ? "DARK" : "LIGHT");
    snprintf(values[2], sizeof(values[2]), "%s", cfg.sfx_enabled ? "ON" : "OFF");
    snprintf(values[3], sizeof(values[3]), "%s", HIGHLIGHT_NAMES[cfg.highlight_color]);
    snprintf(values[4], sizeof(values[4]), "%s", cfg.show_status_bar ? "SHOW" : "HIDE");
    snprintf(values[5], sizeof(values[5]), "A: RESET");

    for (int v = 0; v < visible_rows; v++) {
        int idx = scroll_offset + v;
        int y = 104 + v * 62;
        if (idx == settings_sel) {
            GRRLIB_Rectangle(70, y - 6, 482, 48, accent, false);
        }
        draw_text_5x7(84, y + 6, 3, text_col, labels[idx]);
        draw_text_5x7(365, y + 6, 3, accent, values[idx]);
    }

    // Scrollbar track & thumb
    GRRLIB_Rectangle(562, 100, 10, 248, border, false);
    int thumb_h = 248 * visible_rows / total_rows;
    int thumb_y = 100 + (248 - thumb_h) * scroll_offset / (total_rows - visible_rows);
    GRRLIB_Rectangle(562, thumb_y, 10, thumb_h, accent, true);

    draw_text_5x7(68, 392, 2, text_col, "UP/DN SCROLL  A: TOGGLE  B: SAVE");
}


static void draw_switch_card_polish(int x, int y, int w, int h, bool selected, u32 accent, bool dark) {
    u32 base = dark ? 0x3A3A3AFF : 0xE2E2E2FF;
    u32 bar  = dark ? 0x181818CC : 0xFFFFFFCC;
    GRRLIB_Rectangle(x, y, w, h, base, true);
    GRRLIB_Rectangle(x, y + h - 22, w, 22, bar, true);
    if (selected) {
        GRRLIB_Rectangle(x - 3, y - 3, w + 6, h + 6, accent, false);
        GRRLIB_Rectangle(x - 1, y - 1, w + 2, h + 2, 0xFFFFFFFF, false);
    } else {
        GRRLIB_Rectangle(x, y, w, h, dark ? 0x555555FF : 0xC8C8C8FF, false);
    }
}

int main(void) {
    fatInitDefault();
    sfx_init_all();
    load_settings();
    GRRLIB_Init();
    WPAD_Init();
    WPAD_SetDataFormat(WPAD_CHAN_0, WPAD_FMT_BTNS_ACC_IR);
    init_click();

    bool wifi_ok = (net_init() >= 0 && net_gethostip() != 0);

    MenuItem games[4] = {
        { "Reel Rhythm DX",   0x29B6F6FF },
        { "Tetris Megamix",   0x311B92FF },
        { "Ultimate Spin",    0xFF7043FF },
        { "Balloon Bouncing", 0x66BB6AFF }
    };

    int focus_row = 0;      // 0 = games, 1 = dock
    int sel_game = 0;
    int sel_dock = 0;
    int modal_mode = 0;     // 0 = none, 1 = popup, 2 = WiiLink 2x5 picker, 3 = settings
    int modal_sel = 0;
    bool dark_mode = true;
    int pulse = 0;
    float scroll_x = 0.0f;

    while (1) {
        WPAD_ScanPads();
        u32 down = WPAD_ButtonsDown(0);
        if (down & WPAD_BUTTON_MINUS) {
            if (in_settings) {
                save_settings();
            }
            in_settings = !in_settings;
            play_click();
        }
        if (in_settings) {
            if (down & WPAD_BUTTON_UP)    { settings_sel = (settings_sel + 5) % 6; play_click(); }
            if (down & WPAD_BUTTON_DOWN)  { settings_sel = (settings_sel + 1) % 6; play_click(); }
            if (down & (WPAD_BUTTON_A | WPAD_BUTTON_RIGHT)) {
                switch (settings_sel) {
                    case 0: cfg.use_24h_clock   = !cfg.use_24h_clock;   break;
                    case 1: cfg.dark_theme      = !cfg.dark_theme;      break;
                    case 2: cfg.sfx_enabled     = !cfg.sfx_enabled;     break;
                    case 3: cfg.highlight_color = (cfg.highlight_color + 1) % 4; break;
                    case 4: cfg.show_status_bar = !cfg.show_status_bar; break;
                    case 5:
                        cfg.use_24h_clock = true; cfg.dark_theme = true;
                        cfg.sfx_enabled = true; cfg.highlight_color = 0;
                        cfg.show_status_bar = true;
                        break;
                }
                play_click();
            }
            if (down & WPAD_BUTTON_LEFT) {
                if (settings_sel == 3) cfg.highlight_color = (cfg.highlight_color + 3) % 4;
                else if (settings_sel == 0) cfg.use_24h_clock = !cfg.use_24h_clock;
                else if (settings_sel == 1) cfg.dark_theme = !cfg.dark_theme;
                else if (settings_sel == 2) cfg.sfx_enabled = !cfg.sfx_enabled;
                else if (settings_sel == 4) cfg.show_status_bar = !cfg.show_status_bar;
                play_click();
            }
            if (down & WPAD_BUTTON_B) {
                save_settings();
                in_settings = false;
                play_click();
            }
            continue;
        }

        if (down & WPAD_BUTTON_HOME) break;

        if (modal_mode == 0) {
            if (down & WPAD_BUTTON_DOWN) { if (focus_row != 1) play_click(); focus_row = 1; }
            if (down & WPAD_BUTTON_UP)   { if (focus_row != 0) play_click(); focus_row = 0; }

            if (focus_row == 0) {
                if ((down & WPAD_BUTTON_RIGHT) && sel_game < 3) { sel_game++; play_click(); }
                if ((down & WPAD_BUTTON_LEFT)  && sel_game > 0) { sel_game--; play_click(); }
            } else {
                if ((down & WPAD_BUTTON_RIGHT) && sel_dock < 6) { sel_dock++; play_click(); }
                if ((down & WPAD_BUTTON_LEFT)  && sel_dock > 0) { sel_dock--; play_click(); }
            }

            if ((down & WPAD_BUTTON_PLUS) || (down & WPAD_BUTTON_MINUS)) {
                dark_mode = !dark_mode;
                play_click();
            }

            if (down & WPAD_BUTTON_A) {
                play_click();
                if (focus_row == 0) {
                    modal_mode = 1;
                } else {
                    switch (sel_dock) {
                        case 0: modal_mode = 2; modal_sel = 0; break;
                        case 1: launch_channel(TID_NINTENDO_CHANNEL); break;
                        case 2: launch_channel(TID_SHOP_CHANNEL); break;
                        case 3: launch_channel(TID_PHOTO_11); break;
                        case 4: modal_mode = 1; break;
                        case 5: modal_mode = 3; modal_sel = 0; break;
                        case 6: SYS_ResetSystem(SYS_POWEROFF, 0, 0); break;
                    }
                }
            }
        } else if (modal_mode == 1) {
            if ((down & WPAD_BUTTON_B) || (down & WPAD_BUTTON_A)) {
                modal_mode = 0;
                play_click();
            }
        } else if (modal_mode == 2) { // WiiLink apps picker (10 apps, 2x5 grid)
            if ((down & WPAD_BUTTON_RIGHT) && (modal_sel % 5) < 4) { modal_sel++; play_click(); }
            if ((down & WPAD_BUTTON_LEFT)  && (modal_sel % 5) > 0) { modal_sel--; play_click(); }
            if ((down & WPAD_BUTTON_DOWN)  && modal_sel < 5) { modal_sel += 5; play_click(); }
            if ((down & WPAD_BUTTON_UP)    && modal_sel >= 5) { modal_sel -= 5; play_click(); }
            if (down & WPAD_BUTTON_B) { modal_mode = 0; play_click(); }
            if (down & WPAD_BUTTON_A) {
                u64 wl_tids[10] = {
                    TID_FORECAST, TID_NEWS, TID_VOTES, TID_CHECK_MII_OUT, TID_NINTENDO_CHANNEL,
                    TID_FOOD, TID_PHOTO_PRINTS, TID_WII_ROOM, TID_KIRBY_TV, TID_TV_GUIDE
                };
                launch_channel(wl_tids[modal_sel]);
            }
        } else if (modal_mode == 3) { // Settings (Theme, Sound, Exit)
            if ((down & WPAD_BUTTON_DOWN) && modal_sel < 2) { modal_sel++; play_click(); }
            if ((down & WPAD_BUTTON_UP)   && modal_sel > 0) { modal_sel--; play_click(); }
            if (down & WPAD_BUTTON_B) { modal_mode = 0; play_click(); }
            if (down & WPAD_BUTTON_A) {
                play_click();
                if (modal_sel == 0) dark_mode = !dark_mode;
                else if (modal_sel == 1) sound_enabled = !sound_enabled;
                else if (modal_sel == 2) break;
            }
        }

        float target_scroll = (sel_game > 2) ? (sel_game - 2) * 146.0f : 0.0f;
        scroll_x += (target_scroll - scroll_x) * 0.18f;
        pulse = (pulse + 1) % 60;

        u32 bg      = dark_mode ? 0x2D2D2DFF : 0xEBEBEBFF;
        u32 fg      = dark_mode ? 0xFFFFFFFF : 0x2D2D2DFF;
        u32 bar_col = dark_mode ? 0x3D3D3DFF : 0xFFFFFFFF;
        u32 sel_col = (pulse < 30) ? 0x00D8FFFF : 0x33ECFFFF;

        GRRLIB_FillScreen(cfg.dark_theme ? 0x2D2D2DFF : 0xEBEBEBFF);

        // Top left profile badge
        GRRLIB_Circle(44, 38, 18, 0xE60012FF, 1);
        GRRLIB_Circle(44, 38, 14, 0xFFFFFFFF, 1);
        GRRLIB_Circle(44, 38, 10, 0x29B6F6FF, 1);

        // Top right: REAL Wii Remote battery in 25% increments (4 bars)
        u8 batt = WPAD_BatteryLevel(0);
        int bars = 1;
        if (batt >= 192) bars = 4;      // 75% - 100%
        else if (batt >= 128) bars = 3; // 50% - 74%
        else if (batt >= 64)  bars = 2; // 25% - 49%
        u32 batt_col = (bars >= 3) ? 0x00E676FF : (bars == 2 ? 0xFFEB3BFF : 0xFF5252FF);
        GRRLIB_Rectangle(456, 29, 32, 18, fg, 0);
        GRRLIB_Rectangle(488, 34, 4, 8, fg, 1);
        for (int b = 0; b < bars; b++) {
            GRRLIB_Rectangle(459 + b * 7, 32, 5, 12, batt_col, 1);
        }

        // Top right: REAL Wi-Fi signal bars
        u32 wifi_col = wifi_ok ? 0x00E676FF : 0x666666FF;
        GRRLIB_Rectangle(508, 40, 4, 6,  wifi_col, 1);
        GRRLIB_Rectangle(515, 36, 4, 10, wifi_col, 1);
        GRRLIB_Rectangle(522, 31, 4, 15, wifi_col, 1);

        // Top right: REAL HH:MM clock digits
        draw_clock(544, 31, 3.0f, fg);

        // Game tiles row
        float start_x = 46.0f - scroll_x;
        float tile_y = 138.0f;
        float tile_s = 128.0f;
        for (int i = 0; i < 4; i++) {
            float tx = start_x + i * 146.0f;
            if (tx + tile_s < -20.0f || tx > 660.0f) continue;
            if (focus_row == 0 && modal_mode == 0 && i == sel_game) {
                GRRLIB_Rectangle(tx - 6, tile_y - 6, tile_s + 12, tile_s + 12, sel_col, 1);
                GRRLIB_Rectangle(tx - 2, tile_y - 2, tile_s + 4,  tile_s + 4,  bg, 1);
            }
            draw_game_cover(i, tx, tile_y);
        }

        // Bottom dock (7 buttons)
        for (int i = 0; i < 7; i++) {
            float cx = 110.0f + i * 70.0f;
            float cy = 326.0f;
            if (focus_row == 1 && modal_mode == 0 && i == sel_dock) {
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

        // Modals
        if (modal_mode == 1) {
            GRRLIB_Rectangle(0, 0, 640, 480, 0x000000AA, 1);
            GRRLIB_Rectangle(140, 150, 360, 180, bar_col, 1);
            GRRLIB_Rectangle(144, 154, 352, 172, sel_col, 0);
            if (focus_row == 0) draw_game_cover(sel_game, 190, 176);
            else draw_dock_icon(sel_dock, 228, 240, fg, bar_col);
            GRRLIB_Rectangle(340, 224, 120, 32, sel_col, 1);
        } else if (modal_mode == 2) { // WiiLink apps picker (2x5 grid)
            GRRLIB_Rectangle(0, 0, 640, 480, 0x000000AA, 1);
            GRRLIB_Rectangle(60, 118, 520, 244, bar_col, 1);
            GRRLIB_Rectangle(64, 122, 512, 236, sel_col, 0);
            u32 wl_cols[10] = {
                0x29B6F6FF, 0x00E676FF, 0xFFB300FF, 0xAB47BCFF, 0x5C6BC0FF,
                0xFF5252FF, 0xEC407AFF, 0x26A69AFF, 0xFFCA28FF, 0x78909CFF
            };
            for (int i = 0; i < 10; i++) {
                int col = i % 5;
                int row = i / 5;
                float wx = 98.0f + col * 94.0f;
                float wy = 148.0f + row * 100.0f;
                if (i == modal_sel) GRRLIB_Rectangle(wx - 5, wy - 5, 80, 80, sel_col, 1);
                GRRLIB_Rectangle(wx, wy, 70, 70, wl_cols[i], 1);
            }
        } else if (modal_mode == 3) { // Settings (Theme, Sound, Exit)
            GRRLIB_Rectangle(0, 0, 640, 480, 0x000000AA, 1);
            GRRLIB_Rectangle(160, 130, 320, 220, bar_col, 1);
            GRRLIB_Rectangle(164, 134, 312, 212, sel_col, 0);
            u32 row_cols[3] = {
                dark_mode ? 0x607D8BFF : 0xFFEB3BFF,
                sound_enabled ? 0x00E676FF : 0x9E9E9EFF,
                0xFF5252FF
            };
            for (int i = 0; i < 3; i++) {
                float ry = 165.0f + i * 54.0f;
                if (i == modal_sel) GRRLIB_Rectangle(184, ry - 4, 272, 42, sel_col, 1);
                GRRLIB_Rectangle(188, ry, 264, 34, bg, 1);
                GRRLIB_Rectangle(408, ry + 8, 32, 18, row_cols[i], 1);
            }
        }

        if (in_settings) { draw_settings_overlay(); }
        GRRLIB_Render();
    }

    GRRLIB_Exit();
    return 0;
}
