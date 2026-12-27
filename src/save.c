#include "save.h"

#define SAVE_MAGIC 0x52455631u /* "REV1" */

static u32 calc_checksum(const SaveData *d) {
    const u8 *p = (const u8 *)d;
    u32 len = (u32)((const u8 *)&d->checksum - p);
    u32 h = 0x811C9DC5u;
    for (u32 i = 0; i < len; i++) {
        h ^= p[i];
        h *= 0x01000193u;
    }
    return h;
}

void *memcpy(void *dst, const void *src, unsigned int n) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    while (n--) *d++ = *s++;
    return dst;
}

void *memset(void *dst, int c, unsigned int n) {
    u8 *d = (u8 *)dst;
    while (n--) *d++ = (u8)c;
    return dst;
}

void save_write(const SaveData *data) {
    SaveData copy;
    memcpy(&copy, data, sizeof(SaveData));
    copy.magic = SAVE_MAGIC;
    copy.checksum = calc_checksum(&copy);
    const u8 *src = (const u8 *)&copy;
    for (u32 i = 0; i < sizeof(SaveData); i++) {
        SRAM_BASE[i] = src[i];
    }
}

bool save_read(SaveData *out) {
    u8 *dst = (u8 *)out;
    for (u32 i = 0; i < sizeof(SaveData); i++) {
        dst[i] = SRAM_BASE[i];
    }
    if (out->magic != SAVE_MAGIC) return false;
    if (out->checksum != calc_checksum(out)) return false;
    if (out->map_id >= MAX_MAPS) return false;
    return true;
}

bool save_exists(void) {
    SaveData tmp;
    return save_read(&tmp);
}
