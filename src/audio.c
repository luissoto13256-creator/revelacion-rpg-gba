#include "audio.h"

static bool s_muted = false;
static MusicTheme s_theme = THEME_NONE;
static u32 s_tick = 0;
static u32 s_note_idx = 0;

/* GBA frequency register formula: reg = 2048 - 131072 / hz */
#define N_REST 0
#define N_C3   1046
#define N_D3   1155
#define N_E3   1253
#define N_F3   1297
#define N_G3   1379
#define N_A3   1452
#define N_AS3  1486
#define N_B3   1517
#define N_C4   1546
#define N_D4   1602
#define N_DS4  1627
#define N_E4   1650
#define N_F4   1673
#define N_G4   1714
#define N_A4   1750
#define N_AS4  1767
#define N_B4   1782
#define N_C5   1797
#define N_D5   1825
#define N_E5   1849

static const u16 s_barrio[] = {
    N_A3, N_C4, N_E4, N_C4, N_G3, N_B3, N_D4, N_B3,
    N_F3, N_A3, N_C4, N_A3, N_E3, N_G3, N_B3, N_REST
};
static const u16 s_sacred[] = {
    N_D4, N_REST, N_F4, N_REST, N_A4, N_G4, N_F4, N_REST,
    N_C4, N_REST, N_E4, N_REST, N_G4, N_F4, N_E4, N_REST
};
static const u16 s_babel[] = {
    N_A3, N_A3, N_C4, N_A3, N_DS4, N_A3, N_E4, N_DS4,
    N_F3, N_F3, N_G3, N_A3, N_AS3, N_A3, N_G3, N_E3
};
static const u16 s_desert[] = {
    N_D3, N_REST, N_A3, N_REST, N_AS3, N_A3, N_REST, N_REST,
    N_G3, N_REST, N_F3, N_REST, N_E3, N_REST, N_REST, N_REST
};
static const u16 s_battle[] = {
    N_E4, N_E4, N_G4, N_A4, N_E4, N_E4, N_B4, N_A4,
    N_G4, N_F4, N_E4, N_D4, N_E4, N_G4, N_A4, N_B4
};
static const u16 s_boss[] = {
    N_D3, N_D3, N_D4, N_DS4, N_D3, N_A3, N_C4, N_AS3,
    N_D3, N_D3, N_F4, N_E4, N_DS4, N_D4, N_C4, N_AS3
};

void audio_init(void) {
    REG_SOUNDCNT_X = 0x0080; /* Master enable */
    REG_SOUNDCNT_L = 0xFF77; /* Enable PSG 1-4 L+R, max volume */
    REG_SOUNDCNT_H = 0x0002; /* 100% PSG volume */
}

void audio_set_muted(bool muted) {
    s_muted = muted;
    if (muted) {
        REG_SOUNDCNT_L = 0x0000;
    } else {
        REG_SOUNDCNT_L = 0xFF77;
    }
}

bool audio_is_muted(void) { return s_muted; }

void audio_toggle_mute(void) {
    audio_set_muted(!s_muted);
}

void audio_play_theme(MusicTheme theme) {
    if (s_theme == theme) return;
    s_theme = theme;
    s_tick = 0;
    s_note_idx = 0;
}

static void play_sq1(u16 freq, u16 duty_env, u16 sweep) {
    if (s_muted) return;
    REG_SOUND1CNT_L = sweep;
    REG_SOUND1CNT_H = duty_env;
    REG_SOUND1CNT_X = 0x8000 | (freq & 0x07FF);
}

static void play_sq2(u16 freq, u16 duty_env) {
    if (s_muted) return;
    REG_SOUND2CNT_L = duty_env;
    REG_SOUND2CNT_H = 0x8000 | (freq & 0x07FF);
}

static void play_noise(u16 env, u16 ctrl) {
    if (s_muted) return;
    REG_SOUND4CNT_L = env;
    REG_SOUND4CNT_H = 0x8000 | ctrl;
}

void audio_sfx(SfxId id) {
    if (s_muted) return;
    switch (id) {
        case SFX_SELECT:
            play_sq1(N_C5, 0x8180, 0x0000);
            break;
        case SFX_TEXT:
            play_sq1(N_E4, 0x4180, 0x0000);
            break;
        case SFX_HEAL:
            play_sq1(N_G4, 0xA280, 0x0016);
            break;
        case SFX_HIT:
            play_noise(0xA180, 0x0052);
            break;
        case SFX_CRIT:
            play_sq1(N_C4, 0xC280, 0x002B);
            play_noise(0xC280, 0x0044);
            break;
        case SFX_SHOT:
            play_noise(0xE280, 0x0031);
            break;
        case SFX_THUNDER:
            play_noise(0xF580, 0x0075);
            break;
        case SFX_ERROR:
            play_sq1(N_D3, 0x9280, 0x001D);
            break;
        case SFX_LEVELUP:
            play_sq1(N_A4, 0xB380, 0x0024);
            break;
        case SFX_VICTORY:
            play_sq1(N_C5, 0xB480, 0x0013);
            break;
    }
}

void audio_update(void) {
    if (s_muted || s_theme == THEME_NONE) return;

    const u16 *mel = s_barrio;
    u32 tempo = 18;
    u16 env = 0x5480; /* Quiet warm background pulse */

    switch (s_theme) {
        case THEME_BARRIO: mel = s_barrio; tempo = 20; env = 0x4480; break;
        case THEME_SACRED: mel = s_sacred; tempo = 26; env = 0x4580; break;
        case THEME_BABEL:  mel = s_babel;  tempo = 14; env = 0x4380; break;
        case THEME_DESERT: mel = s_desert; tempo = 28; env = 0x3580; break;
        case THEME_BATTLE: mel = s_battle; tempo = 10; env = 0x5380; break;
        case THEME_BOSS:   mel = s_boss;   tempo = 11; env = 0x5380; break;
        default: return;
    }

    if (s_tick == 0) {
        u16 note = mel[s_note_idx & 15];
        if (note != N_REST) {
            play_sq2(note, env);
        }
        s_note_idx = (s_note_idx + 1) & 15;
    }
    s_tick++;
    if (s_tick >= tempo) s_tick = 0;
}
