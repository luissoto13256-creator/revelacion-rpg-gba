#ifndef SAVE_H
#define SAVE_H

#include "gba.h"
#include "game_data.h"

typedef struct {
    u8 active;
    u8 lv;
    s16 xp, xp_next;
    s16 hp, max_hp;
    s16 sp, max_sp;
    s16 atk, def, spd;
} PartyMemberState;

typedef struct {
    u32 magic;
    u8 act;
    u8 map_id;
    u8 x, y;
    u8 faith;
    u8 curiosity;
    u8 flags;           /* bit0=empanada_given, bit1=met_samuel */
    u8 visited_mask;    /* 8 bits for 8 maps */
    u32 ast_mask;       /* 18 bits for 18 asterisks */
    u32 ach_mask;       /* 22 bits for 22 achievements */
    u8 inv[MAX_ITEMS];
    PartyMemberState party[MAX_PARTY];
    u32 checksum;
} SaveData;

bool save_exists(void);
void save_write(const SaveData *data);
bool save_read(SaveData *out);

#endif /* SAVE_H */
