#ifndef GBA_H
#define GBA_H

#include <stdint.h>
#include <stdbool.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;
typedef volatile uint8_t  vu8;
typedef volatile uint16_t vu16;
typedef volatile uint32_t vu32;

#define SCREEN_W 240
#define SCREEN_H 160

/* Display Registers */
#define REG_DISPCNT   (*(vu16 *)0x04000000)
#define REG_DISPSTAT  (*(vu16 *)0x04000004)
#define REG_VCOUNT    (*(vu16 *)0x04000006)
#define MODE_4        0x0004
#define BG2_ENABLE    0x0400
#define BACKBUFFER    0x0010

/* Palette & VRAM */
#define PAL_BG        ((vu16 *)0x05000000)
#define VRAM_PAGE0    ((vu16 *)0x06000000)
#define VRAM_PAGE1    ((vu16 *)0x0600A000)

/* DMA3 */
#define REG_DMA3SAD   (*(vu32 *)0x040000D4)
#define REG_DMA3DAD   (*(vu32 *)0x040000D8)
#define REG_DMA3CNT   (*(vu32 *)0x040000DC)
#define DMA_ENABLE    0x80000000
#define DMA_32        0x04000000
#define DMA_16        0x00000000
#define DMA_SRC_FIXED 0x01000000

/* Keypad */
#define REG_KEYINPUT  (*(vu16 *)0x04000130)
#define KEY_A         0x0001
#define KEY_B         0x0002
#define KEY_SELECT    0x0004
#define KEY_START     0x0008
#define KEY_RIGHT     0x0010
#define KEY_LEFT      0x0020
#define KEY_UP        0x0040
#define KEY_DOWN      0x0080
#define KEY_R         0x0100
#define KEY_L         0x0200
#define KEY_MASK      0x03FF

/* PSG Sound Registers */
#define REG_SOUNDCNT_L (*(vu16 *)0x04000080)
#define REG_SOUNDCNT_H (*(vu16 *)0x04000082)
#define REG_SOUNDCNT_X (*(vu16 *)0x04000084)
#define REG_SOUND1CNT_L (*(vu16 *)0x04000060)
#define REG_SOUND1CNT_H (*(vu16 *)0x04000062)
#define REG_SOUND1CNT_X (*(vu16 *)0x04000064)
#define REG_SOUND2CNT_L (*(vu16 *)0x04000068)
#define REG_SOUND2CNT_H (*(vu16 *)0x0400006C)
#define REG_SOUND4CNT_L (*(vu16 *)0x04000078)
#define REG_SOUND4CNT_H (*(vu16 *)0x0400007C)

/* Battery-backed SRAM */
#define SRAM_BASE     ((vu8 *)0x0E000000)

/* RGB -> BGR555 helper */
#define RGB15(r, g, b) ((u16)(((r) & 31) | (((g) & 31) << 5) | (((b) & 31) << 10)))
#define RGB24(r, g, b) RGB15((r) >> 3, (g) >> 3, (b) >> 3)

#define EWRAM_DATA __attribute__((section(".ewram")))
#define IWRAM_CODE __attribute__((section(".iwram"), target("arm")))

static inline void vsync(void) {
    while (REG_VCOUNT >= 160) {}
    while (REG_VCOUNT < 160)  {}
}

static inline void dma3_copy32(void *dst, const void *src, u32 words) {
    REG_DMA3SAD = (u32)src;
    REG_DMA3DAD = (u32)dst;
    REG_DMA3CNT = words | DMA_32 | DMA_ENABLE;
}

static inline void dma3_copy16(void *dst, const void *src, u32 halfwords) {
    REG_DMA3SAD = (u32)src;
    REG_DMA3DAD = (u32)dst;
    REG_DMA3CNT = halfwords | DMA_16 | DMA_ENABLE;
}

#endif /* GBA_H */
