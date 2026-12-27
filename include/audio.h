#ifndef AUDIO_H
#define AUDIO_H

#include "gba.h"

typedef enum {
    THEME_NONE = 0,
    THEME_BARRIO,
    THEME_SACRED,
    THEME_BABEL,
    THEME_DESERT,
    THEME_BATTLE,
    THEME_BOSS
} MusicTheme;

typedef enum {
    SFX_SELECT = 0,
    SFX_TEXT,
    SFX_HEAL,
    SFX_HIT,
    SFX_CRIT,
    SFX_SHOT,
    SFX_THUNDER,
    SFX_ERROR,
    SFX_LEVELUP,
    SFX_VICTORY
} SfxId;

void audio_init(void);
void audio_set_muted(bool muted);
bool audio_is_muted(void);
void audio_toggle_mute(void);
void audio_play_theme(MusicTheme theme);
void audio_sfx(SfxId id);
void audio_update(void);

#endif /* AUDIO_H */
