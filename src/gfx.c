#include "gfx.h"

u8 g_fb[SCREEN_W * SCREEN_H] EWRAM_DATA __attribute__((aligned(4)));
static int s_page = 0;

/* Master Códice Caribeño Palette (indices 0..77) */
static const u16 s_game_pal[] = {
    [COL_TRANSP]      = RGB24(24, 18, 16),
    [COL_BLACK]       = RGB24(14, 10, 10),
    [COL_INK_DEEP]    = RGB24(42, 28, 22),
    [COL_INK_SOFT]    = RGB24(88, 62, 48),
    [COL_PARCHMENT]   = RGB24(242, 228, 198),
    [COL_PARCH_DARK]  = RGB24(218, 198, 162),
    [COL_PARCH_EDGE]  = RGB24(168, 134, 92),
    [COL_CREAM]       = RGB24(250, 244, 228),
    [COL_WHITE]       = RGB24(255, 255, 255),
    [COL_GOLD]        = RGB24(218, 166, 72),
    [COL_GOLD_BRIGHT] = RGB24(248, 212, 112),
    [COL_GOLD_DARK]   = RGB24(148, 102, 36),
    [COL_TERRACOTTA]  = RGB24(182, 88, 58),
    [COL_CRIMSON]     = RGB24(192, 52, 56),
    [COL_EMERALD]     = RGB24(62, 152, 92),
    [COL_BABEL_CYAN]  = RGB24(84, 214, 224),

    [COL_GRASS_D]     = RGB24(62, 84, 52),
    [COL_GRASS_M]     = RGB24(92, 116, 72),
    [COL_GRASS_L]     = RGB24(124, 146, 94),
    [COL_ROAD_D]      = RGB24(86, 80, 74),
    [COL_ROAD_M]      = RGB24(118, 110, 100),
    [COL_ROAD_L]      = RGB24(154, 144, 132),
    [COL_WALL_D]      = RGB24(124, 78, 58),
    [COL_WALL_M]      = RGB24(184, 118, 84),
    [COL_WALL_L]      = RGB24(218, 162, 122),
    [COL_ROOF_D]      = RGB24(104, 52, 38),
    [COL_ROOF_M]      = RGB24(146, 76, 56),
    [COL_TREE_D]      = RGB24(36, 62, 42),
    [COL_TREE_M]      = RGB24(58, 96, 58),
    [COL_TREE_L]      = RGB24(92, 134, 76),
    [COL_WATER_D]     = RGB24(38, 86, 108),
    [COL_WATER_M]     = RGB24(62, 124, 144),
    [COL_WATER_L]     = RGB24(124, 184, 198),

    [COL_WOOD_D]      = RGB24(88, 64, 46),
    [COL_WOOD_M]      = RGB24(134, 102, 74),
    [COL_WOOD_L]      = RGB24(174, 138, 104),
    [COL_PEW_D]       = RGB24(68, 46, 34),
    [COL_PEW_M]       = RGB24(108, 76, 54),
    [COL_RUBBLE_D]    = RGB24(64, 58, 54),
    [COL_RUBBLE_M]    = RGB24(114, 106, 98),
    [COL_RUBBLE_L]    = RGB24(176, 168, 158),

    [COL_BABEL_BG]    = RGB24(34, 44, 56),
    [COL_BABEL_MID]   = RGB24(58, 78, 94),
    [COL_BABEL_GLASS] = RGB24(96, 148, 174),
    [COL_BABEL_GL_HI] = RGB24(152, 206, 226),
    [COL_BABEL_DARK]  = RGB24(24, 34, 44),
    [COL_BABEL_NEON]  = RGB24(92, 232, 238),
    [COL_BABEL_PURP]  = RGB24(126, 78, 152),

    [COL_SAND_D]      = RGB24(158, 114, 62),
    [COL_SAND_M]      = RGB24(202, 156, 94),
    [COL_SAND_L]      = RGB24(232, 196, 134),
    [COL_FIRE_R]      = RGB24(204, 62, 34),
    [COL_FIRE_O]      = RGB24(238, 132, 46),
    [COL_FIRE_Y]      = RGB24(252, 214, 96),

    [COL_SKIN_L]      = RGB24(228, 182, 148),
    [COL_SKIN_M]      = RGB24(194, 138, 102),
    [COL_SKIN_D]      = RGB24(134, 88, 62),
    [COL_HAIR_D]      = RGB24(38, 26, 22),
    [COL_HAIR_M]      = RGB24(78, 52, 38),
    [COL_LAURA_TOP]   = RGB24(218, 196, 168),
    [COL_LAURA_JEAN]  = RGB24(64, 96, 138),
    [COL_SAMUEL_COAT] = RGB24(84, 122, 82),
    [COL_JONAS_COAT]  = RGB24(142, 118, 96),
    [COL_DANIEL_COAT] = RGB24(58, 98, 92),
    [COL_DIMITRI_S]   = RGB24(48, 62, 78),
    [COL_ANGEL_GLOW]  = RGB24(250, 240, 206),
    [COL_SHADOW_VIO]  = RGB24(74, 42, 88),
    [COL_SHADOW_DK]   = RGB24(28, 18, 36),
    [COL_BONE]        = RGB24(224, 218, 206),
    [COL_ROBE_RED]    = RGB24(168, 54, 48),
    [COL_ROBE_BLU]    = RGB24(62, 108, 146),
    [COL_GRAY_D]      = RGB24(76, 76, 82),
    [COL_GRAY_M]      = RGB24(134, 134, 140),
    [COL_GRAY_L]      = RGB24(192, 192, 198),

    [COL_HP_BG]       = RGB24(38, 28, 28),
    [COL_HP_RED]      = RGB24(218, 62, 62),
    [COL_HP_GRN]      = RGB24(82, 196, 104),
    [COL_SP_BLU]      = RGB24(82, 178, 232),
};

void gfx_init(void) {
    REG_DISPCNT = MODE_4 | BG2_ENABLE;
    s_page = 0;
    gfx_load_game_palette();
    gfx_clear(COL_BLACK);
    gfx_present();
}

void gfx_load_game_palette(void) {
    int count = (int)(sizeof(s_game_pal) / sizeof(s_game_pal[0]));
    for (int i = 0; i < count; i++) {
        PAL_BG[i] = s_game_pal[i];
    }
    PAL_BG[COL_PORTRAIT_BG] = RGB24(42, 28, 22);
}

void gfx_load_splash(const GbaSplash *splash) {
    if (!splash) return;
    for (int i = 0; i < 256; i++) {
        PAL_BG[i] = splash->pal[i];
    }
    dma3_copy32(g_fb, splash->pixels, (SCREEN_W * SCREEN_H) / 4);
}

void gfx_load_portrait_pal(PortraitId id) {
    if (id >= PORTRAIT_COUNT) return;
    const u16 *pal = g_portraits[id].pal;
    PAL_BG[COL_PORTRAIT_BG] = RGB24(42, 28, 22);
    for (int i = 0; i < PORTRAIT_PAL_COUNT; i++) {
        PAL_BG[PORTRAIT_PAL_START + 1 + i] = pal[i];
    }
}

void gfx_present(void) {
    vu16 *vram = s_page ? VRAM_PAGE1 : VRAM_PAGE0;
    dma3_copy32((void *)vram, g_fb, (SCREEN_W * SCREEN_H) / 4);
    vsync();
    if (s_page) {
        REG_DISPCNT |= BACKBUFFER;
    } else {
        REG_DISPCNT &= ~BACKBUFFER;
    }
    s_page ^= 1;
}

void gfx_present_shake(s16 sx, s16 sy) {
    if (sx == 0 && sy == 0) {
        gfx_present();
        return;
    }
    vu16 *vram = s_page ? VRAM_PAGE1 : VRAM_PAGE0;
    u8 line[SCREEN_W] __attribute__((aligned(4)));
    for (int y = 0; y < SCREEN_H; y++) {
        int src_y = y - sy;
        if (src_y < 0 || src_y >= SCREEN_H) {
            for (int x = 0; x < SCREEN_W; x++) line[x] = COL_BLACK;
        } else {
            const u8 *src = &g_fb[src_y * SCREEN_W];
            for (int x = 0; x < SCREEN_W; x++) {
                int src_x = x - sx;
                line[x] = (src_x >= 0 && src_x < SCREEN_W) ? src[src_x] : COL_BLACK;
            }
        }
        dma3_copy32((void *)(vram + y * (SCREEN_W / 2)), line, SCREEN_W / 4);
    }
    vsync();
    if (s_page) {
        REG_DISPCNT |= BACKBUFFER;
    } else {
        REG_DISPCNT &= ~BACKBUFFER;
    }
    s_page ^= 1;
}

void gfx_clear(u8 col) {
    u32 val = (u32)col | ((u32)col << 8) | ((u32)col << 16) | ((u32)col << 24);
    u32 *p = (u32 *)g_fb;
    for (int i = 0; i < (SCREEN_W * SCREEN_H) / 4; i++) {
        p[i] = val;
    }
}

void gfx_pixel(int x, int y, u8 col) {
    if ((u32)x >= SCREEN_W || (u32)y >= SCREEN_H) return;
    g_fb[y * SCREEN_W + x] = col;
}

void gfx_rect(int x, int y, int w, int h, u8 col) {
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > SCREEN_W) w = SCREEN_W - x;
    if (y + h > SCREEN_H) h = SCREEN_H - y;
    if (w <= 0 || h <= 0) return;
    for (int j = 0; j < h; j++) {
        u8 *row = &g_fb[(y + j) * SCREEN_W + x];
        for (int i = 0; i < w; i++) row[i] = col;
    }
}

void gfx_hline(int x, int y, int w, u8 col) {
    gfx_rect(x, y, w, 1, col);
}

void gfx_vline(int x, int y, int h, u8 col) {
    gfx_rect(x, y, 1, h, col);
}

void gfx_rect_outline(int x, int y, int w, int h, u8 col) {
    gfx_hline(x, y, w, col);
    gfx_hline(x, y + h - 1, w, col);
    gfx_vline(x, y, h, col);
    gfx_vline(x + w - 1, y, h, col);
}

void gfx_panel(int x, int y, int w, int h, u8 fill, u8 border, u8 accent) {
    gfx_rect(x + 2, y + 2, w, h, COL_BLACK);
    gfx_rect(x, y, w, h, fill);
    gfx_rect_outline(x, y, w, h, border);
    gfx_rect_outline(x + 1, y + 1, w - 2, h - 2, accent);
    /* Decorative corner pixels */
    gfx_pixel(x, y, COL_TRANSP);
    gfx_pixel(x + w - 1, y, COL_TRANSP);
    gfx_pixel(x, y + h - 1, COL_TRANSP);
    gfx_pixel(x + w - 1, y + h - 1, COL_TRANSP);
}

void gfx_panel_dark(int x, int y, int w, int h) {
    gfx_panel(x, y, w, h, COL_INK_DEEP, COL_GOLD, COL_GOLD_DARK);
}

void gfx_circle(int cx, int cy, int r, u8 col) {
    int r2 = r * r;
    for (int y = -r; y <= r; y++) {
        for (int x = -r; x <= r; x++) {
            if (x * x + y * y <= r2) {
                gfx_pixel(cx + x, cy + y, col);
            }
        }
    }
}

void gfx_blit_portrait(PortraitId id, int dx, int dy) {
    if (id >= PORTRAIT_COUNT) return;
    gfx_load_portrait_pal(id);
    const u8 *px = g_portraits[id].pixels;
    gfx_rect(dx - 2, dy - 2, PORTRAIT_SIZE + 4, PORTRAIT_SIZE + 4, COL_INK_DEEP);
    gfx_rect_outline(dx - 2, dy - 2, PORTRAIT_SIZE + 4, PORTRAIT_SIZE + 4, COL_GOLD);
    for (int y = 0; y < PORTRAIT_SIZE; y++) {
        int ty = dy + y;
        if ((u32)ty >= SCREEN_H) continue;
        for (int x = 0; x < PORTRAIT_SIZE; x++) {
            int tx = dx + x;
            if ((u32)tx >= SCREEN_W) continue;
            g_fb[ty * SCREEN_W + tx] = px[y * PORTRAIT_SIZE + x];
        }
    }
}

/* ================================================================
 * Crisp 4x6 / 5x7 Bitmap Font (ASCII + Full Spanish UTF-8)
 * Each glyph is 7 rows of 5 bits (MSB = left pixel).
 * ================================================================ */
static const u8 s_font_ascii[96][7] = {
    [' ' - 32] = {0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    ['!' - 32] = {0x04,0x04,0x04,0x04,0x00,0x04,0x00},
    ['"' - 32] = {0x0A,0x0A,0x00,0x00,0x00,0x00,0x00},
    ['#' - 32] = {0x0A,0x1F,0x0A,0x1F,0x0A,0x00,0x00},
    ['$' - 32] = {0x04,0x0F,0x14,0x0E,0x05,0x1E,0x04},
    ['%' - 32] = {0x19,0x19,0x02,0x04,0x08,0x13,0x13},
    ['&' - 32] = {0x0C,0x12,0x0C,0x16,0x19,0x16,0x00},
    ['\''- 32] = {0x04,0x04,0x00,0x00,0x00,0x00,0x00},
    ['(' - 32] = {0x02,0x04,0x08,0x08,0x04,0x02,0x00},
    [')' - 32] = {0x08,0x04,0x02,0x02,0x04,0x08,0x00},
    ['*' - 32] = {0x00,0x0A,0x04,0x1F,0x04,0x0A,0x00},
    ['+' - 32] = {0x00,0x04,0x04,0x1F,0x04,0x04,0x00},
    [',' - 32] = {0x00,0x00,0x00,0x00,0x04,0x04,0x08},
    ['-' - 32] = {0x00,0x00,0x00,0x1F,0x00,0x00,0x00},
    ['.' - 32] = {0x00,0x00,0x00,0x00,0x00,0x04,0x00},
    ['/' - 32] = {0x01,0x02,0x04,0x08,0x10,0x00,0x00},
    ['0' - 32] = {0x0E,0x11,0x13,0x15,0x19,0x0E,0x00},
    ['1' - 32] = {0x04,0x0C,0x04,0x04,0x04,0x0E,0x00},
    ['2' - 32] = {0x0E,0x11,0x02,0x04,0x08,0x1F,0x00},
    ['3' - 32] = {0x1E,0x01,0x0E,0x01,0x01,0x1E,0x00},
    ['4' - 32] = {0x02,0x06,0x0A,0x1F,0x02,0x02,0x00},
    ['5' - 32] = {0x1F,0x10,0x1E,0x01,0x01,0x1E,0x00},
    ['6' - 32] = {0x0E,0x10,0x1E,0x11,0x11,0x0E,0x00},
    ['7' - 32] = {0x1F,0x01,0x02,0x04,0x08,0x08,0x00},
    ['8' - 32] = {0x0E,0x11,0x0E,0x11,0x11,0x0E,0x00},
    ['9' - 32] = {0x0E,0x11,0x0F,0x01,0x02,0x0C,0x00},
    [':' - 32] = {0x00,0x04,0x00,0x00,0x04,0x00,0x00},
    [';' - 32] = {0x00,0x04,0x00,0x00,0x04,0x04,0x08},
    ['<' - 32] = {0x02,0x04,0x08,0x04,0x02,0x00,0x00},
    ['=' - 32] = {0x00,0x1F,0x00,0x1F,0x00,0x00,0x00},
    ['>' - 32] = {0x08,0x04,0x02,0x04,0x08,0x00,0x00},
    ['?' - 32] = {0x0E,0x11,0x02,0x04,0x00,0x04,0x00},
    ['@' - 32] = {0x0E,0x11,0x17,0x15,0x10,0x0E,0x00},
    ['A' - 32] = {0x0E,0x11,0x11,0x1F,0x11,0x11,0x00},
    ['B' - 32] = {0x1E,0x11,0x1E,0x11,0x11,0x1E,0x00},
    ['C' - 32] = {0x0E,0x11,0x10,0x10,0x11,0x0E,0x00},
    ['D' - 32] = {0x1C,0x12,0x11,0x11,0x12,0x1C,0x00},
    ['E' - 32] = {0x1F,0x10,0x1E,0x10,0x10,0x1F,0x00},
    ['F' - 32] = {0x1F,0x10,0x1E,0x10,0x10,0x10,0x00},
    ['G' - 32] = {0x0E,0x11,0x10,0x17,0x11,0x0E,0x00},
    ['H' - 32] = {0x11,0x11,0x1F,0x11,0x11,0x11,0x00},
    ['I' - 32] = {0x0E,0x04,0x04,0x04,0x04,0x0E,0x00},
    ['J' - 32] = {0x07,0x02,0x02,0x12,0x12,0x0C,0x00},
    ['K' - 32] = {0x11,0x12,0x1C,0x12,0x11,0x11,0x00},
    ['L' - 32] = {0x10,0x10,0x10,0x10,0x10,0x1F,0x00},
    ['M' - 32] = {0x11,0x1B,0x15,0x11,0x11,0x11,0x00},
    ['N' - 32] = {0x11,0x19,0x15,0x13,0x11,0x11,0x00},
    ['O' - 32] = {0x0E,0x11,0x11,0x11,0x11,0x0E,0x00},
    ['P' - 32] = {0x1E,0x11,0x11,0x1E,0x10,0x10,0x00},
    ['Q' - 32] = {0x0E,0x11,0x11,0x15,0x12,0x0D,0x00},
    ['R' - 32] = {0x1E,0x11,0x11,0x1E,0x12,0x11,0x00},
    ['S' - 32] = {0x0F,0x10,0x0E,0x01,0x01,0x1E,0x00},
    ['T' - 32] = {0x1F,0x04,0x04,0x04,0x04,0x04,0x00},
    ['U' - 32] = {0x11,0x11,0x11,0x11,0x11,0x0E,0x00},
    ['V' - 32] = {0x11,0x11,0x11,0x11,0x0A,0x04,0x00},
    ['W' - 32] = {0x11,0x11,0x11,0x15,0x1B,0x11,0x00},
    ['X' - 32] = {0x11,0x0A,0x04,0x04,0x0A,0x11,0x00},
    ['Y' - 32] = {0x11,0x11,0x0A,0x04,0x04,0x04,0x00},
    ['Z' - 32] = {0x1F,0x02,0x04,0x08,0x10,0x1F,0x00},
    ['[' - 32] = {0x0E,0x08,0x08,0x08,0x08,0x0E,0x00},
    ['\\' - 32]= {0x10,0x08,0x04,0x02,0x01,0x00,0x00},
    [']' - 32] = {0x0E,0x02,0x02,0x02,0x02,0x0E,0x00},
    ['^' - 32] = {0x04,0x0A,0x11,0x00,0x00,0x00,0x00},
    ['_' - 32] = {0x00,0x00,0x00,0x00,0x00,0x1F,0x00},
    ['`' - 32] = {0x08,0x04,0x00,0x00,0x00,0x00,0x00},
    ['a' - 32] = {0x00,0x0E,0x01,0x0F,0x11,0x0F,0x00},
    ['b' - 32] = {0x10,0x10,0x1E,0x11,0x11,0x1E,0x00},
    ['c' - 32] = {0x00,0x0E,0x11,0x10,0x11,0x0E,0x00},
    ['d' - 32] = {0x01,0x01,0x0F,0x11,0x11,0x0F,0x00},
    ['e' - 32] = {0x00,0x0E,0x11,0x1F,0x10,0x0E,0x00},
    ['f' - 32] = {0x06,0x08,0x1E,0x08,0x08,0x08,0x00},
    ['g' - 32] = {0x00,0x0F,0x11,0x0F,0x01,0x0E,0x00},
    ['h' - 32] = {0x10,0x10,0x1E,0x11,0x11,0x11,0x00},
    ['i' - 32] = {0x04,0x00,0x0C,0x04,0x04,0x0E,0x00},
    ['j' - 32] = {0x02,0x00,0x06,0x02,0x12,0x0C,0x00},
    ['k' - 32] = {0x10,0x10,0x12,0x1C,0x12,0x11,0x00},
    ['l' - 32] = {0x0C,0x04,0x04,0x04,0x04,0x0E,0x00},
    ['m' - 32] = {0x00,0x1A,0x15,0x15,0x11,0x11,0x00},
    ['n' - 32] = {0x00,0x1E,0x11,0x11,0x11,0x11,0x00},
    ['o' - 32] = {0x00,0x0E,0x11,0x11,0x11,0x0E,0x00},
    ['p' - 32] = {0x00,0x1E,0x11,0x1E,0x10,0x10,0x00},
    ['q' - 32] = {0x00,0x0F,0x11,0x0F,0x01,0x01,0x00},
    ['r' - 32] = {0x00,0x16,0x19,0x10,0x10,0x10,0x00},
    ['s' - 32] = {0x00,0x0F,0x10,0x0E,0x01,0x1E,0x00},
    ['t' - 32] = {0x08,0x1C,0x08,0x08,0x09,0x06,0x00},
    ['u' - 32] = {0x00,0x11,0x11,0x11,0x13,0x0D,0x00},
    ['v' - 32] = {0x00,0x11,0x11,0x11,0x0A,0x04,0x00},
    ['w' - 32] = {0x00,0x11,0x11,0x15,0x1B,0x11,0x00},
    ['x' - 32] = {0x00,0x11,0x0A,0x04,0x0A,0x11,0x00},
    ['y' - 32] = {0x00,0x11,0x11,0x0F,0x01,0x0E,0x00},
    ['z' - 32] = {0x00,0x1F,0x02,0x04,0x08,0x1F,0x00},
    ['{' - 32] = {0x06,0x04,0x08,0x04,0x04,0x06,0x00},
    ['|' - 32] = {0x04,0x04,0x04,0x04,0x04,0x04,0x00},
    ['}' - 32] = {0x0C,0x04,0x02,0x04,0x04,0x0C,0x00},
    ['~' - 32] = {0x00,0x00,0x0A,0x14,0x00,0x00,0x00},
};

static const u8 s_glyph_a_acute[7] = {0x02,0x0E,0x01,0x0F,0x11,0x0F,0x00};
static const u8 s_glyph_e_acute[7] = {0x02,0x0E,0x11,0x1F,0x10,0x0E,0x00};
static const u8 s_glyph_i_acute[7] = {0x02,0x04,0x0C,0x04,0x04,0x0E,0x00};
static const u8 s_glyph_o_acute[7] = {0x02,0x0E,0x11,0x11,0x11,0x0E,0x00};
static const u8 s_glyph_u_acute[7] = {0x02,0x11,0x11,0x11,0x13,0x0D,0x00};
static const u8 s_glyph_n_tilde[7] = {0x0D,0x16,0x1E,0x11,0x11,0x11,0x00};
static const u8 s_glyph_A_acute[7] = {0x02,0x0E,0x11,0x1F,0x11,0x11,0x00};
static const u8 s_glyph_E_acute[7] = {0x02,0x1F,0x10,0x1E,0x10,0x1F,0x00};
static const u8 s_glyph_I_acute[7] = {0x02,0x0E,0x04,0x04,0x04,0x0E,0x00};
static const u8 s_glyph_O_acute[7] = {0x02,0x0E,0x11,0x11,0x11,0x0E,0x00};
static const u8 s_glyph_U_acute[7] = {0x02,0x11,0x11,0x11,0x11,0x0E,0x00};
static const u8 s_glyph_N_tilde[7] = {0x0D,0x16,0x19,0x15,0x13,0x11,0x00};
static const u8 s_glyph_inv_q[7]   = {0x00,0x04,0x00,0x04,0x08,0x11,0x0E};
static const u8 s_glyph_inv_ex[7]  = {0x00,0x04,0x00,0x04,0x04,0x04,0x04};
static const u8 s_glyph_ellip[7]   = {0x00,0x00,0x00,0x00,0x00,0x15,0x00};
static const u8 s_glyph_laquo[7]   = {0x00,0x09,0x12,0x09,0x00,0x00,0x00};
static const u8 s_glyph_raquo[7]   = {0x00,0x12,0x09,0x12,0x00,0x00,0x00};

static u32 next_utf8(const char **p) {
    const u8 *s = (const u8 *)(*p);
    u8 c = *s;
    if (c == 0) return 0;
    if (c < 0x80) { (*p)++; return c; }
    if ((c & 0xE0) == 0xC0 && s[1]) {
        *p += 2;
        return ((u32)(c & 0x1F) << 6) | (u32)(s[1] & 0x3F);
    }
    if ((c & 0xF0) == 0xE0 && s[1] && s[2]) {
        *p += 3;
        return ((u32)(c & 0x0F) << 12) | ((u32)(s[1] & 0x3F) << 6) | (u32)(s[2] & 0x3F);
    }
    (*p)++;
    return '?';
}

static const u8 *get_glyph(u32 cp) {
    if (cp >= 32 && cp < 128) return s_font_ascii[cp - 32];
    switch (cp) {
        case 0x00E1: return s_glyph_a_acute;
        case 0x00E9: return s_glyph_e_acute;
        case 0x00ED: return s_glyph_i_acute;
        case 0x00F3: return s_glyph_o_acute;
        case 0x00FA: return s_glyph_u_acute;
        case 0x00F1: return s_glyph_n_tilde;
        case 0x00C1: return s_glyph_A_acute;
        case 0x00C9: return s_glyph_E_acute;
        case 0x00CD: return s_glyph_I_acute;
        case 0x00D3: return s_glyph_O_acute;
        case 0x00DA: return s_glyph_U_acute;
        case 0x00D1: return s_glyph_N_tilde;
        case 0x00BF: return s_glyph_inv_q;
        case 0x00A1: return s_glyph_inv_ex;
        case 0x00AB: return s_glyph_laquo;
        case 0x00BB: return s_glyph_raquo;
        case 0x2026: return s_glyph_ellip;
        case 0x201C: case 0x201D: return s_font_ascii['"' - 32];
        case 0x2014: case 0x2013: return s_font_ascii['-' - 32];
        default: return s_font_ascii[' ' - 32];
    }
}

int gfx_char_w(u32 cp) {
    if (cp == ' ' || cp == 'i' || cp == 'l' || cp == '.' || cp == ',' || cp == ':' || cp == '!' || cp == 0x00A1) return 4;
    if (cp == 'I' || cp == '\'') return 5;
    return 6;
}

int gfx_text_w(const char *utf8) {
    int w = 0;
    const char *p = utf8;
    u32 cp;
    while ((cp = next_utf8(&p)) != 0) w += gfx_char_w(cp);
    return w;
}

static void draw_glyph(int x, int y, const u8 *g, u8 col) {
    for (int r = 0; r < 7; r++) {
        u8 bits = g[r];
        if (!bits) continue;
        for (int c = 0; c < 5; c++) {
            if (bits & (0x10 >> c)) gfx_pixel(x + c, y + r, col);
        }
    }
}

void gfx_draw_text(int x, int y, const char *utf8, u8 col) {
    const char *p = utf8;
    u32 cp;
    int cx = x;
    while ((cp = next_utf8(&p)) != 0) {
        if (cp == '\n') { y += 9; cx = x; continue; }
        draw_glyph(cx, y, get_glyph(cp), col);
        cx += gfx_char_w(cp);
    }
}

void gfx_draw_text_shadow(int x, int y, const char *utf8, u8 col, u8 sh) {
    gfx_draw_text(x + 1, y + 1, utf8, sh);
    gfx_draw_text(x, y, utf8, col);
}

void gfx_draw_text_center(int y, const char *utf8, u8 col, u8 sh) {
    int x = (SCREEN_W - gfx_text_w(utf8)) / 2;
    if (sh != COL_TRANSP) gfx_draw_text(x + 1, y + 1, utf8, sh);
    gfx_draw_text(x, y, utf8, col);
}

int gfx_draw_wrapped(int x, int y, int max_w, int line_h, const char *utf8, u8 col, int max_chars) {
    const char *p = utf8;
    int cx = x, cy = y;
    int count = 0;
    int lines = 1;

    while (*p && (max_chars < 0 || count < max_chars)) {
        /* Measure next word */
        const char *wp = p;
        int ww = 0;
        u32 cp;
        while (*wp && *wp != ' ' && *wp != '\n') {
            cp = next_utf8(&wp);
            ww += gfx_char_w(cp);
        }
        if (cx > x && cx + ww > x + max_w) {
            cx = x;
            cy += line_h;
            lines++;
        }
        while (p < wp && (max_chars < 0 || count < max_chars)) {
            cp = next_utf8(&p);
            draw_glyph(cx, cy, get_glyph(cp), col);
            cx += gfx_char_w(cp);
            count++;
        }
        if (*p == ' ' && (max_chars < 0 || count < max_chars)) {
            p++;
            cx += gfx_char_w(' ');
            count++;
        } else if (*p == '\n') {
            p++;
            cx = x;
            cy += line_h;
            lines++;
        }
    }
    return lines;
}

void gfx_draw_int(int x, int y, int val, u8 col) {
    char buf[16];
    int i = 0;
    if (val < 0) {
        buf[i++] = '-';
        val = -val;
    }
    if (val == 0) {
        buf[i++] = '0';
    } else {
        char tmp[12];
        int j = 0;
        while (val > 0 && j < 12) {
            tmp[j++] = (char)('0' + (val % 10));
            val /= 10;
        }
        while (j > 0) buf[i++] = tmp[--j];
    }
    buf[i] = '\0';
    gfx_draw_text(x, y, buf, col);
}
