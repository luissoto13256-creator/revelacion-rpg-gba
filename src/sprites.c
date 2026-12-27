#include "sprites.h"
#include "gfx.h"
#include "game_data.h"

void draw_tile(int sx, int sy, char t, u8 map_id, u32 frame) {
    int is_babel = (map_id == MAP_CAOS || map_id == MAP_CRISTAL);
    int is_desert = (map_id == MAP_DESIERTO);

    switch (t) {
        case '.': /* Grass / Caos ground */
            if (is_babel) {
                gfx_rect(sx, sy, 16, 16, COL_BABEL_BG);
                gfx_pixel(sx + 3, sy + 4, COL_BABEL_MID);
                gfx_pixel(sx + 11, sy + 9, COL_BABEL_MID);
                gfx_pixel(sx + 7, sy + 13, COL_BABEL_DARK);
            } else {
                gfx_rect(sx, sy, 16, 16, COL_GRASS_M);
                gfx_pixel(sx + 2, sy + 3, COL_GRASS_L);
                gfx_pixel(sx + 3, sy + 2, COL_GRASS_L);
                gfx_pixel(sx + 10, sy + 6, COL_GRASS_D);
                gfx_pixel(sx + 11, sy + 12, COL_GRASS_L);
                gfx_pixel(sx + 5, sy + 13, COL_GRASS_D);
            }
            break;

        case '#': /* Asphalt / Road / Aisle */
            if (map_id == MAP_IGLESIA) {
                gfx_rect(sx, sy, 16, 16, COL_ROBE_RED);
                gfx_vline(sx, sy, 16, COL_GOLD);
                gfx_vline(sx + 15, sy, 16, COL_GOLD);
                gfx_pixel(sx + 7, sy + 7, COL_GOLD_DARK);
            } else if (is_babel) {
                gfx_rect(sx, sy, 16, 16, COL_BABEL_DARK);
                gfx_hline(sx, sy + 7, 16, COL_BABEL_MID);
                if (((sx + sy) & 16) == 0)
                    gfx_rect(sx + 6, sy + 7, 4, 2, COL_BABEL_CYAN);
            } else {
                gfx_rect(sx, sy, 16, 16, COL_ROAD_M);
                gfx_pixel(sx + 4, sy + 4, COL_ROAD_D);
                gfx_pixel(sx + 12, sy + 11, COL_ROAD_L);
                if (((sx / 16) + (sy / 16)) % 2 == 0) {
                    gfx_rect(sx + 6, sy + 7, 4, 1, COL_ROAD_L);
                }
            }
            break;

        case 'W': /* Building / Wall */
            if (is_babel) {
                gfx_rect(sx, sy, 16, 16, COL_BABEL_MID);
                gfx_rect(sx, sy, 16, 4, COL_BABEL_GLASS);
                gfx_rect(sx + 2, sy + 6, 4, 6, COL_BABEL_DARK);
                gfx_rect(sx + 10, sy + 6, 4, 6, COL_BABEL_DARK);
                gfx_pixel(sx + 3, sy + 7, COL_BABEL_NEON);
                gfx_pixel(sx + 11, sy + 7, COL_BABEL_NEON);
                gfx_hline(sx, sy + 15, 16, COL_BABEL_DARK);
            } else if (is_desert) {
                gfx_rect(sx, sy, 16, 16, COL_WALL_D);
                gfx_rect(sx, sy, 16, 5, COL_SAND_D);
                gfx_hline(sx, sy + 9, 16, COL_INK_DEEP);
                gfx_vline(sx + 8, sy + 5, 4, COL_INK_DEEP);
                gfx_vline(sx + 4, sy + 9, 7, COL_INK_DEEP);
            } else {
                gfx_rect(sx, sy, 16, 16, COL_WALL_M);
                gfx_rect(sx, sy, 16, 5, COL_ROOF_M);
                gfx_hline(sx, sy + 5, 16, COL_ROOF_D);
                gfx_rect(sx + 2, sy + 8, 5, 5, COL_INK_DEEP);
                gfx_rect(sx + 3, sy + 9, 3, 3, COL_GOLD_DARK);
                gfx_rect(sx + 10, sy + 8, 4, 8, COL_WOOD_D);
                gfx_hline(sx, sy + 15, 16, COL_WALL_D);
            }
            break;

        case 'T': /* Dominican Palm / Tree */
            gfx_rect(sx, sy, 16, 16, COL_GRASS_D);
            /* Trunk */
            gfx_rect(sx + 7, sy + 8, 3, 7, COL_WOOD_D);
            gfx_pixel(sx + 7, sy + 10, COL_WOOD_M);
            gfx_pixel(sx + 8, sy + 12, COL_WOOD_M);
            /* Fronds */
            gfx_circle(sx + 8, sy + 6, 5, COL_TREE_M);
            gfx_circle(sx + 6, sy + 5, 3, COL_TREE_L);
            gfx_circle(sx + 10, sy + 7, 3, COL_TREE_D);
            if (((frame / 24) + sx) & 1) {
                gfx_pixel(sx + 3, sy + 6, COL_TREE_L);
                gfx_pixel(sx + 13, sy + 5, COL_TREE_L);
            }
            break;

        case 'S': /* Sand / Desert Dune */
            gfx_rect(sx, sy, 16, 16, COL_SAND_M);
            gfx_hline(sx + 1, sy + 4, 12, COL_SAND_L);
            gfx_hline(sx + 4, sy + 11, 10, COL_SAND_D);
            /* Haunting desert eyes in Desierto de Dunas y Ojos */
            if (is_desert && (((sx * 7 + sy * 13) % 11) == 0)) {
                gfx_rect(sx + 6, sy + 6, 5, 3, COL_CREAM);
                gfx_rect(sx + 8, sy + 6, 2, 2, COL_CRIMSON);
            }
            break;

        case 'G': /* Babel Crystal Floor */
            gfx_rect(sx, sy, 16, 16, COL_BABEL_GLASS);
            gfx_rect_outline(sx, sy, 16, 16, COL_BABEL_MID);
            gfx_hline(sx + 2, sy + 2, 6, COL_BABEL_GL_HI);
            gfx_pixel(sx + 3, sy + 3, COL_WHITE);
            break;

        case 'F': /* Wood Floor */
            gfx_rect(sx, sy, 16, 16, COL_WOOD_M);
            gfx_hline(sx, sy + 4, 16, COL_WOOD_D);
            gfx_hline(sx, sy + 9, 16, COL_WOOD_D);
            gfx_hline(sx, sy + 14, 16, COL_WOOD_D);
            gfx_pixel(sx + 5, sy + 2, COL_WOOD_L);
            gfx_pixel(sx + 11, sy + 7, COL_WOOD_L);
            break;

        case 'A': /* Caribbean Water */
            gfx_rect(sx, sy, 16, 16, COL_WATER_M);
            {
                int off = (frame / 10) & 7;
                gfx_hline(sx + ((off) % 10), sy + 4, 5, COL_WATER_L);
                gfx_hline(sx + ((off + 5) % 9), sy + 11, 6, COL_WATER_D);
            }
            break;

        case 'C': /* Pew / Desk / Bed */
            gfx_rect(sx, sy, 16, 16, COL_WOOD_M);
            gfx_rect(sx + 1, sy + 3, 14, 10, COL_PEW_D);
            gfx_rect(sx + 2, sy + 4, 12, 6, COL_PEW_M);
            gfx_hline(sx + 2, sy + 4, 12, COL_WOOD_L);
            break;

        case 'R': /* Empty clothes (Arrebato) / Rubble */
            gfx_rect(sx, sy, 16, 16, is_babel ? COL_BABEL_BG : COL_WOOD_M);
            gfx_rect(sx + 3, sy + 7, 10, 6, COL_RUBBLE_L);
            gfx_rect(sx + 5, sy + 5, 6, 4, COL_ROBE_BLU);
            gfx_pixel(sx + 4, sy + 9, COL_RUBBLE_M);
            gfx_pixel(sx + 11, sy + 11, COL_RUBBLE_D);
            break;

        case 'P': /* Portal marker */
            gfx_rect(sx, sy, 16, 16, is_babel ? COL_BABEL_DARK : COL_ROAD_D);
            {
                u8 glow = ((frame / 8) & 1) ? COL_GOLD_BRIGHT : COL_GOLD;
                gfx_rect_outline(sx + 1, sy + 1, 14, 14, glow);
                gfx_rect(sx + 5, sy + 5, 6, 6, is_babel ? COL_BABEL_NEON : glow);
            }
            break;

        default:
            gfx_rect(sx, sy, 16, 16, COL_GRASS_M);
            break;
    }
}

void draw_player(int sx, int sy, u8 dir, u8 walk_frame) {
    int bob = (walk_frame & 1) ? -1 : 0;
    /* Shadow */
    gfx_rect(sx + 3, sy + 13, 10, 3, COL_BLACK);
    /* Legs */
    int l1 = (walk_frame & 1) ? 1 : 0;
    int l2 = (walk_frame & 1) ? 0 : 1;
    gfx_rect(sx + 5, sy + 11 - l1, 2, 4, COL_LAURA_JEAN);
    gfx_rect(sx + 9, sy + 11 - l2, 2, 4, COL_LAURA_JEAN);
    /* Torso */
    gfx_rect(sx + 4, sy + 6 + bob, 8, 6, COL_LAURA_TOP);
    gfx_rect_outline(sx + 4, sy + 6 + bob, 8, 6, COL_INK_DEEP);
    /* Fiery Grieta de Fuego glint on chest when facing down/side */
    if (dir != 1) {
        gfx_pixel(sx + 8, sy + 8 + bob, COL_FIRE_O);
        gfx_pixel(sx + 7, sy + 9 + bob, COL_FIRE_Y);
    }
    /* Head */
    gfx_rect(sx + 4, sy + 1 + bob, 8, 6, COL_SKIN_M);
    /* Hair */
    gfx_rect(sx + 3, sy + bob, 10, 3, COL_HAIR_D);
    gfx_rect(sx + 3, sy + 2 + bob, 2, 6, COL_HAIR_D);
    gfx_rect(sx + 11, sy + 2 + bob, 2, 6, COL_HAIR_D);
    /* Eyes */
    if (dir == 0) { /* down */
        gfx_pixel(sx + 6, sy + 4 + bob, COL_BLACK);
        gfx_pixel(sx + 9, sy + 4 + bob, COL_BLACK);
    } else if (dir == 2) { /* left */
        gfx_pixel(sx + 5, sy + 4 + bob, COL_BLACK);
    } else if (dir == 3) { /* right */
        gfx_pixel(sx + 10, sy + 4 + bob, COL_BLACK);
    }
}

void draw_npc(int sx, int sy, u8 body_col, u8 is_spark, u32 frame) {
    if (is_spark) {
        int bob = ((frame / 10) & 1) ? -1 : 0;
        u8 c1 = ((frame / 6) & 1) ? COL_GOLD_BRIGHT : COL_FIRE_Y;
        gfx_circle(sx + 8, sy + 8 + bob, 5, body_col);
        gfx_circle(sx + 8, sy + 8 + bob, 3, c1);
        gfx_pixel(sx + 8, sy + 8 + bob, COL_WHITE);
        /* Little exclamation/asterisk diamond above */
        gfx_rect(sx + 7, sy - 2 + bob, 2, 4, COL_GOLD_BRIGHT);
        return;
    }
    /* Shadow */
    gfx_rect(sx + 3, sy + 13, 10, 3, COL_BLACK);
    /* Legs */
    gfx_rect(sx + 5, sy + 11, 2, 4, COL_INK_DEEP);
    gfx_rect(sx + 9, sy + 11, 2, 4, COL_INK_DEEP);
    /* Body */
    gfx_rect(sx + 4, sy + 6, 8, 6, body_col);
    gfx_rect_outline(sx + 4, sy + 6, 8, 6, COL_INK_DEEP);
    /* Head */
    gfx_rect(sx + 4, sy + 1, 8, 6, COL_SKIN_M);
    gfx_rect(sx + 4, sy, 8, 2, COL_HAIR_M);
    gfx_pixel(sx + 6, sy + 4, COL_BLACK);
    gfx_pixel(sx + 9, sy + 4, COL_BLACK);
    /* Floating quest bob indicator */
    if ((frame / 16) & 1) {
        gfx_pixel(sx + 7, sy - 3, COL_GOLD_BRIGHT);
        gfx_pixel(sx + 8, sy - 3, COL_GOLD_BRIGHT);
    }
}

void draw_enemy_sprite(int cx, int cy, u8 sprite_id, u8 is_boss, u8 flash, u32 frame) {
    int bob = ((frame / 12) & 1) ? -2 : 0;
    int r = is_boss ? 22 : 16;
    u8 c_main = COL_SHADOW_VIO;
    u8 c_dark = COL_SHADOW_DK;
    u8 c_eye  = COL_FIRE_Y;

    cy += bob;

    switch (sprite_id) {
        case 0: /* Sombra Errante / Sombra de la Pared */
            c_main = flash ? COL_WHITE : COL_SHADOW_VIO;
            c_dark = flash ? COL_WHITE : COL_SHADOW_DK;
            gfx_circle(cx, cy, r, c_dark);
            gfx_circle(cx, cy - 3, r - 4, c_main);
            gfx_rect(cx - r + 2, cy + 4, (r - 2) * 2, 10, c_dark);
            gfx_rect(cx - 7, cy - 6, 4, 3, c_eye);
            gfx_rect(cx + 3, cy - 6, 4, 3, c_eye);
            break;

        case 1: /* Espiral de Duda */
            c_main = flash ? COL_WHITE : COL_BABEL_PURP;
            gfx_circle(cx, cy, r, COL_SHADOW_DK);
            gfx_circle(cx, cy, r - 4, c_main);
            gfx_circle(cx, cy, r - 9, COL_INK_DEEP);
            gfx_circle(cx, cy, 4, COL_BABEL_NEON);
            break;

        case 2: /* Banda del Caos */
            c_main = flash ? COL_WHITE : COL_ROBE_RED;
            gfx_rect(cx - 10, cy - 2, 20, 18, c_main);
            gfx_rect_outline(cx - 10, cy - 2, 20, 18, COL_BLACK);
            gfx_circle(cx, cy - 9, 7, flash ? COL_WHITE : COL_SKIN_M);
            gfx_rect(cx - 7, cy - 11, 14, 4, COL_BLACK);
            gfx_pixel(cx - 3, cy - 9, COL_FIRE_Y);
            gfx_pixel(cx + 3, cy - 9, COL_FIRE_Y);
            break;

        case 3: /* Dron Babel / Operador */
            c_main = flash ? COL_WHITE : COL_BABEL_MID;
            gfx_rect(cx - 16, cy - 10, 32, 20, c_main);
            gfx_rect_outline(cx - 16, cy - 10, 32, 20, COL_BABEL_NEON);
            gfx_rect(cx - 22, cy - 4, 6, 8, COL_BABEL_DARK);
            gfx_rect(cx + 16, cy - 4, 6, 8, COL_BABEL_DARK);
            gfx_circle(cx, cy, 6, COL_BLACK);
            gfx_circle(cx, cy, 3, COL_CRIMSON);
            break;

        case 4: /* Jinete Blanco */
        case 5: /* Jinete Rojo */
        case 6: /* Jinete Pálido */
            if (sprite_id == 4)      c_main = flash ? COL_WHITE : COL_CREAM;
            else if (sprite_id == 5) c_main = flash ? COL_WHITE : COL_CRIMSON;
            else                     c_main = flash ? COL_WHITE : COL_GRAY_L;
            gfx_rect(cx - 14, cy - 4, 28, 22, c_main);
            gfx_rect_outline(cx - 14, cy - 4, 28, 22, COL_INK_DEEP);
            gfx_circle(cx, cy - 12, 9, flash ? COL_WHITE : COL_BONE);
            gfx_rect(cx - 6, cy - 22, 12, 5, COL_GOLD_BRIGHT);
            gfx_rect(cx - 5, cy - 13, 3, 2, COL_CRIMSON);
            gfx_rect(cx + 2, cy - 13, 3, 2, COL_CRIMSON);
            /* Sword */
            gfx_rect(cx + 14, cy - 20, 3, 26, sprite_id == 5 ? COL_FIRE_O : COL_GRAY_L);
            break;

        case 7: /* Dimitri Candelop */
            c_main = flash ? COL_WHITE : COL_DIMITRI_S;
            gfx_rect(cx - 14, cy - 4, 28, 24, c_main);
            gfx_rect_outline(cx - 14, cy - 4, 28, 24, COL_BABEL_NEON);
            gfx_rect(cx - 3, cy - 4, 6, 16, COL_CRIMSON); /* Tie */
            gfx_circle(cx, cy - 13, 9, flash ? COL_WHITE : COL_SKIN_L);
            gfx_rect(cx - 9, cy - 22, 18, 5, COL_HAIR_D);
            gfx_pixel(cx - 3, cy - 14, COL_BABEL_NEON);
            gfx_pixel(cx + 3, cy - 14, COL_BABEL_NEON);
            break;

        case 8: /* La Bestia de Un Solo Ojo (Final Boss) */
            c_main = flash ? COL_WHITE : COL_SHADOW_DK;
            gfx_circle(cx, cy, 24, c_main);
            gfx_rect_outline(cx - 24, cy - 24, 48, 48, COL_CRIMSON);
            /* Horns / Babel spikes */
            gfx_rect(cx - 22, cy - 28, 6, 10, COL_BABEL_NEON);
            gfx_rect(cx + 16, cy - 28, 6, 10, COL_BABEL_NEON);
            /* Giant single glowing eye */
            gfx_circle(cx, cy - 4, 11, COL_CREAM);
            gfx_circle(cx, cy - 4, 6, COL_CRIMSON);
            gfx_circle(cx, cy - 4, 3, COL_BLACK);
            gfx_pixel(cx - 2, cy - 6, COL_WHITE);
            /* Fiery lower maw */
            gfx_rect(cx - 12, cy + 12, 24, 4, COL_FIRE_O);
            break;
    }
}
