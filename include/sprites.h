#ifndef SPRITES_H
#define SPRITES_H

#include "gba.h"

void draw_tile(int sx, int sy, char t, u8 map_id, u32 frame);
void draw_player(int sx, int sy, u8 dir, u8 walk_frame);
void draw_npc(int sx, int sy, u8 body_col, u8 is_spark, u32 frame);
void draw_enemy_sprite(int cx, int cy, u8 sprite_id, u8 is_boss, u8 flash, u32 frame);

#endif /* SPRITES_H */
