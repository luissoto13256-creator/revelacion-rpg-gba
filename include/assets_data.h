#ifndef ASSETS_DATA_H
#define ASSETS_DATA_H

#include <stdint.h>

#define PORTRAIT_SIZE 44
#define PORTRAIT_PAL_START 196
#define PORTRAIT_PAL_COUNT 59

typedef enum {
    PORTRAIT_LAURA,
    PORTRAIT_SAMUEL,
    PORTRAIT_JONAS,
    PORTRAIT_DANIEL,
    PORTRAIT_DIMITRI,
    PORTRAIT_BESTIA,
    PORTRAIT_ANGEL,
    PORTRAIT_NARRADOR,
    PORTRAIT_PROFESORA,
    PORTRAIT_DONA,
    PORTRAIT_ANCIANA,
    PORTRAIT_EMBARAZADA,
    PORTRAIT_JOVEN,
    PORTRAIT_PROFETA,
    PORTRAIT_COUNT,
    PORTRAIT_NONE = 255
} PortraitId;

typedef struct {
    const uint16_t *pal;
    const uint8_t  *pixels;
} GbaSplash;

typedef struct {
    const uint16_t *pal;
    const uint8_t  *pixels;
} GbaPortrait;

extern const GbaSplash g_splash_revelacion;
extern const GbaSplash g_splash_sellos;
extern const GbaSplash g_splash_babel;

extern const GbaPortrait g_portraits[PORTRAIT_COUNT];

#endif /* ASSETS_DATA_H */
