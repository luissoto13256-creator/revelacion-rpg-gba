#ifndef GFX_H
#define GFX_H

#include "gba.h"
#include "assets_data.h"

/* Core Códice Caribeño UI Palette Indices */
enum {
    COL_TRANSP      = 0,
    COL_BLACK       = 1,
    COL_INK_DEEP    = 2,
    COL_INK_SOFT    = 3,
    COL_PARCHMENT   = 4,
    COL_PARCH_DARK  = 5,
    COL_PARCH_EDGE  = 6,
    COL_CREAM       = 7,
    COL_WHITE       = 8,
    COL_GOLD        = 9,
    COL_GOLD_BRIGHT = 10,
    COL_GOLD_DARK   = 11,
    COL_TERRACOTTA  = 12,
    COL_CRIMSON     = 13,
    COL_EMERALD     = 14,
    COL_BABEL_CYAN  = 15,

    /* Barrio / Mella world */
    COL_GRASS_D     = 16,
    COL_GRASS_M     = 17,
    COL_GRASS_L     = 18,
    COL_ROAD_D      = 19,
    COL_ROAD_M      = 20,
    COL_ROAD_L      = 21,
    COL_WALL_D      = 22,
    COL_WALL_M      = 23,
    COL_WALL_L      = 24,
    COL_ROOF_D      = 25,
    COL_ROOF_M      = 26,
    COL_TREE_D      = 27,
    COL_TREE_M      = 28,
    COL_TREE_L      = 29,
    COL_WATER_D     = 30,
    COL_WATER_M     = 31,
    COL_WATER_L     = 32,

    /* Interior / Sacred */
    COL_WOOD_D      = 33,
    COL_WOOD_M      = 34,
    COL_WOOD_L      = 35,
    COL_PEW_D       = 36,
    COL_PEW_M       = 37,
    COL_RUBBLE_D    = 38,
    COL_RUBBLE_M    = 39,
    COL_RUBBLE_L    = 40,

    /* Babel / Cristal */
    COL_BABEL_BG    = 41,
    COL_BABEL_MID   = 42,
    COL_BABEL_GLASS = 43,
    COL_BABEL_GL_HI = 44,
    COL_BABEL_DARK  = 45,
    COL_BABEL_NEON  = 46,
    COL_BABEL_PURP  = 47,

    /* Desert */
    COL_SAND_D      = 48,
    COL_SAND_M      = 49,
    COL_SAND_L      = 50,
    COL_FIRE_R      = 51,
    COL_FIRE_O      = 52,
    COL_FIRE_Y      = 53,

    /* Characters */
    COL_SKIN_L      = 54,
    COL_SKIN_M      = 55,
    COL_SKIN_D      = 56,
    COL_HAIR_D      = 57,
    COL_HAIR_M      = 58,
    COL_LAURA_TOP   = 59,
    COL_LAURA_JEAN  = 60,
    COL_SAMUEL_COAT = 61,
    COL_JONAS_COAT  = 62,
    COL_DANIEL_COAT = 63,
    COL_DIMITRI_S   = 64,
    COL_ANGEL_GLOW  = 65,
    COL_SHADOW_VIO  = 66,
    COL_SHADOW_DK   = 67,
    COL_BONE        = 68,
    COL_ROBE_RED    = 69,
    COL_ROBE_BLU    = 70,
    COL_GRAY_D      = 71,
    COL_GRAY_M      = 72,
    COL_GRAY_L      = 73,

    /* Battle/UI accents */
    COL_HP_BG       = 74,
    COL_HP_RED      = 75,
    COL_HP_GRN      = 76,
    COL_SP_BLU      = 77,
    COL_PORTRAIT_BG = 196,
};

extern u8 g_fb[SCREEN_W * SCREEN_H];

void gfx_init(void);
void gfx_load_game_palette(void);
void gfx_load_splash(const GbaSplash *splash);
void gfx_load_portrait_pal(PortraitId id);
void gfx_present(void);
void gfx_present_shake(s16 sx, s16 sy);

void gfx_clear(u8 col);
void gfx_pixel(int x, int y, u8 col);
void gfx_rect(int x, int y, int w, int h, u8 col);
void gfx_rect_outline(int x, int y, int w, int h, u8 col);
void gfx_panel(int x, int y, int w, int h, u8 fill, u8 border, u8 accent);
void gfx_panel_dark(int x, int y, int w, int h);
void gfx_hline(int x, int y, int w, u8 col);
void gfx_vline(int x, int y, int h, u8 col);
void gfx_circle(int cx, int cy, int r, u8 col);
void gfx_blit_portrait(PortraitId id, int dx, int dy);

int  gfx_char_w(u32 cp);
int  gfx_text_w(const char *utf8);
void gfx_draw_text(int x, int y, const char *utf8, u8 col);
void gfx_draw_text_shadow(int x, int y, const char *utf8, u8 col, u8 sh);
void gfx_draw_text_center(int y, const char *utf8, u8 col, u8 sh);
int  gfx_draw_wrapped(int x, int y, int max_w, int line_h, const char *utf8, u8 col, int max_chars);
void gfx_draw_int(int x, int y, int val, u8 col);

#endif /* GFX_H */
