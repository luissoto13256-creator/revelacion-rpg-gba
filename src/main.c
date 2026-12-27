#include "gba.h"
#include "gfx.h"
#include "audio.h"
#include "game_data.h"
#include "sprites.h"
#include "save.h"
#include <stddef.h>

/* Simple LCG RNG */
static u32 s_rng = 0x13579BDFu;
static u32 rng_next(void) {
    s_rng = s_rng * 1664525u + 1013904223u;
    return s_rng >> 16;
}

/* Input state */
static u16 s_key_prev = 0;
static u16 s_key_curr = 0;
static u16 s_key_hit  = 0;

static void input_poll(void) {
    s_key_prev = s_key_curr;
    s_key_curr = (~REG_KEYINPUT) & KEY_MASK;
    s_key_hit  = s_key_curr & ~s_key_prev;
}

/* Global frame counter & shake */
static u32 s_frame = 0;
static s16 s_shake_timer = 0;

/* Toast notification */
static char s_toast_title[36];
static char s_toast_body[44];
static int  s_toast_timer = 0;

static void copy_str(char *dst, const char *src, int max) {
    int i = 0;
    while (src && src[i] && i < max - 1) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

static void show_toast(const char *title, const char *body) {
    copy_str(s_toast_title, title, sizeof(s_toast_title));
    copy_str(s_toast_body, body, sizeof(s_toast_body));
    s_toast_timer = 150;
}

/* Game modes */
typedef enum {
    STATE_TITLE = 0,
    STATE_SPLASH,
    STATE_WORLD,
    STATE_DIALOGUE,
    STATE_ASTERISK,
    STATE_BATTLE,
    STATE_MENU,
    STATE_ENDING
} GameState;

static GameState s_state = STATE_TITLE;
static GameState s_prev_state = STATE_WORLD;
static SaveData  s_save;

/* Player visual movement */
static u8  s_dir = 0; /* 0=down,1=up,2=left,3=right */
static u8  s_walk_frame = 0;
static int s_move_cd = 0;

/* Title */
static int s_title_cur = 0;
static bool s_has_save = false;

/* Splash */
static const GbaSplash *s_splash_img = NULL;
static char s_splash_kicker[32];
static char s_splash_title[32];
static int  s_splash_timer = 0;
static GameState s_splash_next = STATE_WORLD;
static DialogueId s_splash_dlg = DLG_NONE;

/* Dialogue */
static DialogueId s_dlg_id = DLG_NONE;
static int s_dlg_idx = 0;
static int s_dlg_chars = 0;
static int s_dlg_choice = 0;
static NpcAction s_dlg_after_action = ACT_NONE;

/* Asterisk popup */
static AsteriskId s_ast_cur = AST_GUAGUA;

/* Menu */
static int s_menu_tab = 0; /* 0=Grupo, 1=Objetos, 2=Notas*, 3=Logros, 4=Mapa, 5=Guardar */
static int s_menu_cur = 0;

/* Battle */
typedef struct {
    u8 enemy_id;
    s16 hp, max_hp;
    u8 revived;
    u8 flash;
} BattleEnemy;

static BattleEnemy s_benemies[3];
static int s_benemy_count = 0;
static int s_btarget = 0;
static int s_bactor = 0;
static int s_bcmd = 0;   /* 0=Atacar,1=Habilid,2=Orar,3=Objeto,4=Defend,5=Huir */
static int s_bsub = 0;   /* 0=main, 1=skills, 2=items, 3=msg */
static int s_bsub_cur = 0;
static u8  s_bis_boss = 0;
static u8  s_bdefend[MAX_PARTY];
static u8  s_bdef_buff = 0;
static char s_blog[64];
static int s_bmsg_timer = 0;
static NpcAction s_bafter_win = ACT_NONE;
static int s_bxp_total = 0;
static int s_bfloat_val = 0;
static u8  s_bfloat_heal = 0;
static int s_bfloat_timer = 0;
static int s_bfloat_x = 120, s_bfloat_y = 55;

/* Forward declarations */
static void start_dialogue(DialogueId id, NpcAction after_action);
static void start_battle(const u8 *ids, int count, u8 is_boss, NpcAction after_win);
static void unlock_ach(AchievementId id);
static void discover_ast(AsteriskId id);
static void trigger_action(NpcAction act);

static void reset_new_game(void) {
    for (u32 i = 0; i < sizeof(SaveData); i++) ((u8 *)&s_save)[i] = 0;
    s_save.act = 1;
    s_save.map_id = MAP_MELLA;
    s_save.x = 10;
    s_save.y = 8;
    s_save.faith = 1;
    s_save.curiosity = 1;
    s_save.visited_mask = (1u << MAP_MELLA);
    s_save.inv[ITEM_EMPANADA] = 3;
    s_save.inv[ITEM_CAFE] = 2;
    s_save.inv[ITEM_AGUA_PLAY] = 2;
    s_save.inv[ITEM_ACEITE_FE] = 1;

    for (int i = 0; i < MAX_PARTY; i++) {
        const PartyBase *b = &g_party_base[i];
        PartyMemberState *p = &s_save.party[i];
        p->active = (i == 0) ? 1 : 0;
        p->lv = b->lv;
        p->xp = 0;
        p->xp_next = (i == 3) ? 140 : (i == 2 ? 80 : 60);
        p->max_hp = p->hp = b->hp;
        p->max_sp = p->sp = b->sp;
        p->atk = b->atk;
        p->def = b->def;
        p->spd = b->spd;
    }
    s_dir = 0;
    s_walk_frame = 0;
}

static void enter_splash(const GbaSplash *img, const char *kicker, const char *title, GameState next, DialogueId dlg) {
    s_splash_img = img;
    copy_str(s_splash_kicker, kicker, sizeof(s_splash_kicker));
    copy_str(s_splash_title, title, sizeof(s_splash_title));
    s_splash_timer = 78;
    s_splash_next = next;
    s_splash_dlg = dlg;
    s_state = STATE_SPLASH;
    gfx_load_splash(img);
}

static void load_zone(u8 map_id, u8 tx, u8 ty, bool with_splash) {
    if (map_id >= MAX_MAPS) return;
    const MapDef *m = &g_maps[map_id];
    s_save.map_id = map_id;
    s_save.x = tx;
    s_save.y = ty;
    s_save.visited_mask |= (1u << map_id);
    if (s_save.visited_mask == 0xFF) unlock_ach(ACH_EXPLORADOR);
    if (map_id == MAP_CRISTAL) unlock_ach(ACH_CIUDAD_CRISTAL);
    audio_play_theme(m->theme);
    save_write(&s_save);
    s_has_save = true;
    if (with_splash) {
        enter_splash(m->splash, m->kicker, m->name, STATE_WORLD, DLG_NONE);
    } else {
        gfx_load_game_palette();
        s_state = STATE_WORLD;
    }
}

static int count_bits(u32 v) {
    int c = 0;
    while (v) { c += (int)(v & 1u); v >>= 1; }
    return c;
}

static void discover_ast(AsteriskId id) {
    if (id < 0 || id >= MAX_ASTERISKS) return;
    u32 bit = 1u << id;
    if (!(s_save.ast_mask & bit)) {
        s_save.ast_mask |= bit;
        int n = count_bits(s_save.ast_mask);
        if (n >= 5) unlock_ach(ACH_ASTERISCO_5);
        if (n >= MAX_ASTERISKS) unlock_ach(ACH_ASTERISCO_ALL);
    }
}

static void unlock_ach(AchievementId id) {
    u32 bit = 1u << id;
    if (s_save.ach_mask & bit) return;
    s_save.ach_mask |= bit;
    show_toast("Logro desbloqueado", g_achievements[id].title);
    audio_sfx(SFX_VICTORY);
}

static void recruit(int idx) {
    if (idx < 0 || idx >= MAX_PARTY) return;
    if (s_save.party[idx].active) return;
    s_save.party[idx].active = 1;
    show_toast("Nuevo aliado", g_party_base[idx].name);
    audio_sfx(SFX_LEVELUP);
}

static void heal_party_full(void) {
    for (int i = 0; i < MAX_PARTY; i++) {
        if (s_save.party[i].active) {
            s_save.party[i].hp = s_save.party[i].max_hp;
            s_save.party[i].sp = s_save.party[i].max_sp;
        }
    }
}

static void award_xp(int xp) {
    for (int i = 0; i < MAX_PARTY; i++) {
        PartyMemberState *p = &s_save.party[i];
        if (!p->active) continue;
        p->xp += (s16)xp;
        while (p->xp >= p->xp_next) {
            p->xp -= p->xp_next;
            p->lv++;
            p->xp_next = (s16)((p->xp_next * 5) / 4);
            p->max_hp += 16; p->hp = p->max_hp;
            p->max_sp += 6;  p->sp = p->max_sp;
            p->atk += 3; p->def += 2; p->spd += 1;
            show_toast("¡Nivel subido!", g_party_base[i].name);
            audio_sfx(SFX_LEVELUP);
            if (p->lv >= 10) unlock_ach(ACH_NIVEL_10);
        }
    }
}

static void start_dialogue(DialogueId id, NpcAction after_action) {
    if (id == DLG_NONE || id >= DLG_COUNT || g_dialogues[id].count == 0) {
        if (after_action != ACT_NONE) trigger_action(after_action);
        return;
    }
    s_dlg_id = id;
    s_dlg_idx = 0;
    s_dlg_chars = 0;
    s_dlg_choice = 0;
    s_dlg_after_action = after_action;
    s_state = STATE_DIALOGUE;
    const DialogueLine *l = &g_dialogues[id].lines[0];
    if (l->asterisk >= 0) discover_ast((AsteriskId)l->asterisk);
    if (l->sfx == 1) { audio_sfx(SFX_THUNDER); s_shake_timer = 18; }
    if (l->sfx == 2) { audio_sfx(SFX_SHOT);    s_shake_timer = 12; }
}

static void trigger_action(NpcAction act) {
    u8 ids[3];
    switch (act) {
        case ACT_REST_HEAL:
            heal_party_full();
            audio_sfx(SFX_HEAL);
            show_toast("Refugio", "PV y FE restaurados.");
            break;
        case ACT_GIVE_EMPANADA:
            if (!(s_save.flags & 1)) {
                s_save.flags |= 1;
                s_save.inv[ITEM_EMPANADA] += 2;
                unlock_ach(ACH_EMPANADA_FAN);
                show_toast("Objeto recibido", "+2 Empanadas de la Doña");
            }
            break;
        case ACT_FIND_NINI:
            unlock_ach(ACH_HOMENAJE_NINI);
            break;
        case ACT_UNI_THUNDER:
            unlock_ach(ACH_PRIMER_LLAMADO);
            if (s_save.act < 2) s_save.act = 2;
            save_write(&s_save);
            break;
        case ACT_MEET_SAMUEL:
            unlock_ach(ACH_LA_GRIETA);
            s_save.flags |= 2;
            break;
        case ACT_FIGHT_SOMBRA:
            ids[0] = EN_BOSS_SOMBRA;
            start_battle(ids, 1, 1, ACT_MEET_JONAS); /* Post-sombra handled below */
            s_bafter_win = ACT_FIGHT_SOMBRA;
            break;
        case ACT_MEET_JONAS:
            unlock_ach(ACH_DUDA_Y_FE);
            recruit(2);
            if (s_save.act < 4) s_save.act = 4;
            save_write(&s_save);
            break;
        case ACT_FIGHT_JINETES:
            unlock_ach(ACH_SIETE_SONADORES);
            ids[0] = EN_BOSS_JINETE_BLANCO;
            ids[1] = EN_BOSS_JINETE_ROJO;
            ids[2] = EN_BOSS_JINETE_PALIDO;
            start_battle(ids, 3, 1, ACT_FIGHT_JINETES);
            break;
        case ACT_SEE_RAPTURE:
            unlock_ach(ACH_ARREBATO_DIGITAL);
            break;
        case ACT_MEET_DANIEL:
            recruit(3);
            unlock_ach(ACH_ALIADO_DANIEL);
            break;
        case ACT_FIGHT_OPERADOR:
            ids[0] = EN_BOSS_OPERADOR;
            start_battle(ids, 1, 1, ACT_FIGHT_OPERADOR);
            break;
        case ACT_FIGHT_DIMITRI:
            ids[0] = EN_BOSS_DIMITRI;
            start_battle(ids, 1, 1, ACT_FIGHT_DIMITRI);
            break;
        case ACT_SEE_PROPHETS:
            unlock_ach(ACH_ELIAS_MOISES);
            break;
        case ACT_FIGHT_BESTIA:
            unlock_ach(ACH_UNICO_NINO);
            ids[0] = EN_BOSS_BESTIA;
            start_battle(ids, 1, 1, ACT_FIGHT_BESTIA);
            break;
        default:
            break;
    }
}

static void handle_boss_win(NpcAction which) {
    switch (which) {
        case ACT_FIGHT_SOMBRA:
            unlock_ach(ACH_SOMBRA_ESPEJO);
            recruit(1);
            if (s_save.act < 3) s_save.act = 3;
            start_dialogue(DLG_POST_SOMBRA, ACT_NONE);
            break;
        case ACT_FIGHT_JINETES:
            unlock_ach(ACH_JINETES_VENCIDOS);
            if (s_save.act < 5) s_save.act = 5;
            show_toast("Nuevo sector", "Distrito del Caos abierto");
            save_write(&s_save);
            s_state = STATE_WORLD;
            break;
        case ACT_FIGHT_OPERADOR:
            if (s_save.act < 6) s_save.act = 6;
            s_save.inv[ITEM_PAN_DESIERTO] += 2;
            show_toast("Ciudad de Cristal", "Avanza al sur hacia Dimitri");
            save_write(&s_save);
            s_state = STATE_WORLD;
            break;
        case ACT_FIGHT_DIMITRI:
            unlock_ach(ACH_DISPARO_OJO);
            if (s_save.act < 7) s_save.act = 7;
            unlock_ach(ACH_TERCER_DIA);
            start_dialogue(DLG_POST_DIMITRI, ACT_NONE);
            break;
        case ACT_FIGHT_BESTIA:
            unlock_ach(ACH_BOSS_RUSH);
            unlock_ach(ACH_ESPERA_FINAL);
            save_write(&s_save);
            start_dialogue(DLG_FINAL_ESPERA, ACT_NONE);
            s_dlg_after_action = ACT_NONE;
            break;
        default:
            /* Random encounter drop */
            if ((rng_next() % 100) < 45) s_save.inv[ITEM_CAFE]++;
            s_state = STATE_WORLD;
            break;
    }
}

/* ======================== BATTLE LOGIC ======================== */
static void start_battle(const u8 *ids, int count, u8 is_boss, NpcAction after_win) {
    s_benemy_count = (count > 3) ? 3 : count;
    s_bxp_total = 0;
    for (int i = 0; i < s_benemy_count; i++) {
        const EnemyDef *e = &g_enemies[ids[i]];
        s_benemies[i].enemy_id = ids[i];
        s_benemies[i].hp = s_benemies[i].max_hp = e->hp;
        s_benemies[i].revived = 0;
        s_benemies[i].flash = 0;
        s_bxp_total += e->xp;
    }
    for (int i = 0; i < MAX_PARTY; i++) s_bdefend[i] = 0;
    s_bis_boss = is_boss;
    s_btarget = 0;
    s_bactor = 0;
    while (s_bactor < MAX_PARTY && (!s_save.party[s_bactor].active || s_save.party[s_bactor].hp <= 0))
        s_bactor++;
    s_bcmd = 0;
    s_bsub = 0;
    s_bsub_cur = 0;
    s_bdef_buff = 0;
    s_bafter_win = after_win;
    s_bmsg_timer = 0;
    s_bfloat_timer = 0;
    copy_str(s_blog, is_boss ? "¡Un jefe se interpone en tu camino!" : "¡Un enemigo emerge de las sombras!", sizeof(s_blog));
    gfx_load_game_palette();
    audio_play_theme(is_boss ? THEME_BOSS : THEME_BATTLE);
    s_state = STATE_BATTLE;
}

static bool all_enemies_dead(void) {
    for (int i = 0; i < s_benemy_count; i++) {
        if (s_benemies[i].hp > 0) return false;
    }
    return true;
}

static bool all_party_dead(void) {
    for (int i = 0; i < MAX_PARTY; i++) {
        if (s_save.party[i].active && s_save.party[i].hp > 0) return false;
    }
    return true;
}

static void ensure_target(void) {
    if (s_btarget < s_benemy_count && s_benemies[s_btarget].hp > 0) return;
    for (int i = 0; i < s_benemy_count; i++) {
        if (s_benemies[i].hp > 0) { s_btarget = i; return; }
    }
}

static void spawn_float(int val, u8 is_heal, int x, int y) {
    s_bfloat_val = val;
    s_bfloat_heal = is_heal;
    s_bfloat_x = x;
    s_bfloat_y = y;
    s_bfloat_timer = 38;
}

static void check_bestia_revive(BattleEnemy *be) {
    const EnemyDef *ed = &g_enemies[be->enemy_id];
    if (be->hp <= 0 && ed->revive_once && !be->revived) {
        be->revived = 1;
        be->hp = ed->hp / 2;
        s_shake_timer = 18;
        audio_sfx(SFX_THUNDER);
        copy_str(s_blog, "¡Al tercer día Dimitri resucita con un ojo!", sizeof(s_blog));
    }
}

static void enemy_turn(void) {
    for (int i = 0; i < s_benemy_count; i++) {
        BattleEnemy *be = &s_benemies[i];
        if (be->hp <= 0) continue;
        /* Pick a living party member */
        int tgt = -1;
        for (int tries = 0; tries < 10; tries++) {
            int r = (int)(rng_next() % MAX_PARTY);
            if (s_save.party[r].active && s_save.party[r].hp > 0) { tgt = r; break; }
        }
        if (tgt < 0) return;
        const EnemyDef *ed = &g_enemies[be->enemy_id];
        PartyMemberState *pm = &s_save.party[tgt];
        int dmg = ed->atk - pm->def / 2 + (int)(rng_next() % 5);
        if (s_bdefend[tgt]) dmg /= 2;
        if (s_bdef_buff > 0) dmg = (dmg * 3) / 4;
        if (dmg < 4) dmg = 4;
        pm->hp -= (s16)dmg;
        if (pm->hp < 0) pm->hp = 0;
        s_shake_timer = 7;
        audio_sfx(SFX_HIT);
        copy_str(s_blog, ed->name, sizeof(s_blog));
        int len = 0; while (s_blog[len]) len++;
        copy_str(s_blog + len, " ataca!", sizeof(s_blog) - len);
        spawn_float(dmg, 0, 40 + tgt * 52, 102);
        break; /* one crisp enemy attack per round for clear pacing on GBA */
    }
    if (s_bdef_buff > 0) s_bdef_buff--;
    for (int i = 0; i < MAX_PARTY; i++) s_bdefend[i] = 0;
}

static void end_actor_turn(void) {
    if (all_enemies_dead()) {
        audio_sfx(SFX_VICTORY);
        award_xp(s_bxp_total);
        NpcAction win_act = s_bafter_win;
        audio_play_theme(g_maps[s_save.map_id].theme);
        handle_boss_win(win_act);
        return;
    }
    s_bactor++;
    while (s_bactor < MAX_PARTY && (!s_save.party[s_bactor].active || s_save.party[s_bactor].hp <= 0)) {
        s_bactor++;
    }
    if (s_bactor >= MAX_PARTY) {
        enemy_turn();
        if (all_party_dead()) {
            /* Revive gracefully at last zone with half HP */
            for (int i = 0; i < MAX_PARTY; i++) {
                if (s_save.party[i].active) {
                    s_save.party[i].hp = s_save.party[i].max_hp / 2;
                    s_save.party[i].sp = s_save.party[i].max_sp / 2;
                }
            }
            show_toast("Derrotado", "Laura despierta y recupera fuerzas.");
            audio_play_theme(g_maps[s_save.map_id].theme);
            s_state = STATE_WORLD;
            return;
        }
        s_bactor = 0;
        while (s_bactor < MAX_PARTY && (!s_save.party[s_bactor].active || s_save.party[s_bactor].hp <= 0)) {
            s_bactor++;
        }
    }
    s_bsub = 0;
    s_bmsg_timer = 18;
}

static void update_battle(void) {
    if (s_bfloat_timer > 0) s_bfloat_timer--;
    for (int i = 0; i < s_benemy_count; i++) {
        if (s_benemies[i].flash > 0) s_benemies[i].flash--;
    }
    if (s_bmsg_timer > 0) { s_bmsg_timer--; return; }

    PartyMemberState *pm = &s_save.party[s_bactor];
    const PartyBase *pb = &g_party_base[s_bactor];

    if (s_bsub == 0) {
        if (s_key_hit & KEY_LEFT)  { s_bcmd = (s_bcmd + 5) % 6; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_RIGHT) { s_bcmd = (s_bcmd + 1) % 6; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_UP)    { s_bcmd = (s_bcmd + 3) % 6; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_DOWN)  { s_bcmd = (s_bcmd + 3) % 6; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_L)     { s_btarget = (s_btarget + 1) % s_benemy_count; ensure_target(); audio_sfx(SFX_SELECT); }

        if (s_key_hit & KEY_A) {
            ensure_target();
            BattleEnemy *be = &s_benemies[s_btarget];
            const EnemyDef *ed = &g_enemies[be->enemy_id];
            if (s_bcmd == 0) { /* Atacar */
                int dmg = pm->atk - ed->def / 2 + (int)(rng_next() % 6);
                if (dmg < 6) dmg = 6;
                be->hp -= (s16)dmg;
                be->flash = 6;
                check_bestia_revive(be);
                s_shake_timer = 5;
                audio_sfx(s_bactor == 3 ? SFX_SHOT : SFX_HIT);
                spawn_float(dmg, 0, 120, 42);
                copy_str(s_blog, "¡Ataque certero!", sizeof(s_blog));
                end_actor_turn();
            } else if (s_bcmd == 1) { /* Habilidades */
                s_bsub = 1; s_bsub_cur = 0; audio_sfx(SFX_SELECT);
            } else if (s_bcmd == 2) { /* Orar */
                int gsp = 12 + pm->lv;
                int ghp = 10 + pm->lv * 2;
                pm->sp += (s16)gsp; if (pm->sp > pm->max_sp) pm->sp = pm->max_sp;
                pm->hp += (s16)ghp; if (pm->hp > pm->max_hp) pm->hp = pm->max_hp;
                audio_sfx(SFX_HEAL);
                spawn_float(ghp, 1, 30 + s_bactor * 55, 102);
                copy_str(s_blog, "Oras en silencio: +FE y +PV.", sizeof(s_blog));
                end_actor_turn();
            } else if (s_bcmd == 3) { /* Objetos */
                s_bsub = 2; s_bsub_cur = 0; audio_sfx(SFX_SELECT);
            } else if (s_bcmd == 4) { /* Defender */
                s_bdefend[s_bactor] = 1;
                audio_sfx(SFX_SELECT);
                copy_str(s_blog, "Te pones en guardia.", sizeof(s_blog));
                end_actor_turn();
            } else if (s_bcmd == 5) { /* Huir */
                if (s_bis_boss) {
                    audio_sfx(SFX_ERROR);
                    copy_str(s_blog, "¡No puedes huir de un jefe!", sizeof(s_blog));
                } else {
                    audio_sfx(SFX_SELECT);
                    audio_play_theme(g_maps[s_save.map_id].theme);
                    s_state = STATE_WORLD;
                }
            }
        }
    } else if (s_bsub == 1) { /* Skills */
        if (s_key_hit & KEY_UP)   { s_bsub_cur = (s_bsub_cur + MAX_SKILLS - 1) % MAX_SKILLS; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_DOWN) { s_bsub_cur = (s_bsub_cur + 1) % MAX_SKILLS; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_B)    { s_bsub = 0; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_A) {
            const SkillDef *sk = &pb->skills[s_bsub_cur];
            if (pm->sp < sk->cost) {
                audio_sfx(SFX_ERROR);
                copy_str(s_blog, "FE insuficiente.", sizeof(s_blog));
            } else {
                pm->sp -= sk->cost;
                ensure_target();
                if (sk->type == SKILL_DMG || sk->type == SKILL_DMG_SHOT) {
                    BattleEnemy *be = &s_benemies[s_btarget];
                    const EnemyDef *ed = &g_enemies[be->enemy_id];
                    int dmg = (pm->atk * sk->power_x10) / 10 - ed->def / 3 + 6;
                    if (sk->type == SKILL_DMG_SHOT) dmg = (dmg * 5) / 4;
                    if (dmg < 12) dmg = 12;
                    be->hp -= (s16)dmg;
                    be->flash = 8;
                    check_bestia_revive(be);
                    s_shake_timer = 9;
                    audio_sfx(sk->type == SKILL_DMG_SHOT ? SFX_SHOT : SFX_CRIT);
                    spawn_float(dmg, 0, 120, 42);
                    copy_str(s_blog, sk->name, sizeof(s_blog));
                } else if (sk->type == SKILL_AOE || sk->type == SKILL_AOE_SHOT) {
                    int tot = 0;
                    for (int i = 0; i < s_benemy_count; i++) {
                        if (s_benemies[i].hp > 0) {
                            int d = (pm->atk * sk->power_x10) / 10;
                            if (d < 10) d = 10;
                            s_benemies[i].hp -= (s16)d;
                            s_benemies[i].flash = 8;
                            check_bestia_revive(&s_benemies[i]);
                            tot += d;
                        }
                    }
                    s_shake_timer = 9;
                    audio_sfx(SFX_CRIT);
                    spawn_float(tot, 0, 120, 42);
                    copy_str(s_blog, sk->name, sizeof(s_blog));
                } else if (sk->type == SKILL_HEAL) {
                    pm->hp += sk->power_x10;
                    if (pm->hp > pm->max_hp) pm->hp = pm->max_hp;
                    audio_sfx(SFX_HEAL);
                    spawn_float(sk->power_x10, 1, 30 + s_bactor * 55, 102);
                    copy_str(s_blog, sk->name, sizeof(s_blog));
                } else if (sk->type == SKILL_HEAL_ALL) {
                    for (int i = 0; i < MAX_PARTY; i++) {
                        if (s_save.party[i].active && s_save.party[i].hp > 0) {
                            s_save.party[i].hp += sk->power_x10;
                            if (s_save.party[i].hp > s_save.party[i].max_hp)
                                s_save.party[i].hp = s_save.party[i].max_hp;
                        }
                    }
                    audio_sfx(SFX_HEAL);
                    spawn_float(sk->power_x10, 1, 110, 102);
                    copy_str(s_blog, sk->name, sizeof(s_blog));
                } else if (sk->type == SKILL_BUFF_DEF) {
                    s_bdef_buff = 3;
                    audio_sfx(SFX_HEAL);
                    copy_str(s_blog, "Defensa del grupo aumentada.", sizeof(s_blog));
                }
                end_actor_turn();
            }
        }
    } else if (s_bsub == 2) { /* Items */
        if (s_key_hit & KEY_UP)   { s_bsub_cur = (s_bsub_cur + MAX_ITEMS - 1) % MAX_ITEMS; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_DOWN) { s_bsub_cur = (s_bsub_cur + 1) % MAX_ITEMS; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_B)    { s_bsub = 0; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_A) {
            if (s_save.inv[s_bsub_cur] == 0) {
                audio_sfx(SFX_ERROR);
                copy_str(s_blog, "No tienes ese objeto.", sizeof(s_blog));
            } else {
                const ItemDef *it = &g_items[s_bsub_cur];
                s_save.inv[s_bsub_cur]--;
                if (it->type == 0) { pm->hp += it->a; if (pm->hp > pm->max_hp) pm->hp = pm->max_hp; audio_sfx(SFX_HEAL); spawn_float(it->a, 1, 110, 102); }
                if (it->type == 1) { pm->sp += it->a; if (pm->sp > pm->max_sp) pm->sp = pm->max_sp; audio_sfx(SFX_HEAL); }
                if (it->type == 2) { pm->hp += it->a; if (pm->hp > pm->max_hp) pm->hp = pm->max_hp; pm->sp += it->b; if (pm->sp > pm->max_sp) pm->sp = pm->max_sp; audio_sfx(SFX_HEAL); }
                if (it->type == 3) {
                    for (int i = 0; i < MAX_PARTY; i++) {
                        if (s_save.party[i].active && s_save.party[i].hp > 0) {
                            s_save.party[i].hp += it->a;
                            if (s_save.party[i].hp > s_save.party[i].max_hp) s_save.party[i].hp = s_save.party[i].max_hp;
                        }
                    }
                    audio_sfx(SFX_HEAL);
                }
                if (it->type == 4) {
                    for (int i = 0; i < MAX_PARTY; i++) {
                        if (s_save.party[i].active && s_save.party[i].hp <= 0) {
                            s_save.party[i].hp = (s16)((s_save.party[i].max_hp * 6) / 10);
                        }
                    }
                    audio_sfx(SFX_HEAL);
                }
                if (it->type == 5) {
                    ensure_target();
                    s_benemies[s_btarget].hp -= it->a;
                    s_benemies[s_btarget].flash = 8;
                    check_bestia_revive(&s_benemies[s_btarget]);
                    audio_sfx(SFX_CRIT);
                    spawn_float(it->a, 0, 120, 42);
                }
                if (it->type == 6) {
                    for (int i = 0; i < MAX_PARTY; i++) {
                        if (s_save.party[i].active) {
                            s_save.party[i].sp += it->a;
                            if (s_save.party[i].sp > s_save.party[i].max_sp) s_save.party[i].sp = s_save.party[i].max_sp;
                        }
                    }
                    audio_sfx(SFX_HEAL);
                }
                copy_str(s_blog, it->name, sizeof(s_blog));
                end_actor_turn();
            }
        }
    }
}

static void render_battle(void) {
    gfx_clear(s_bis_boss ? COL_SHADOW_DK : COL_BABEL_DARK);
    /* Horizon & atmosphere */
    gfx_rect(0, 0, SCREEN_W, 74, s_bis_boss ? COL_INK_DEEP : COL_BABEL_BG);
    gfx_hline(0, 74, SCREEN_W, COL_GOLD_DARK);

    /* Enemies */
    for (int i = 0; i < s_benemy_count; i++) {
        BattleEnemy *be = &s_benemies[i];
        if (be->hp <= 0) continue;
        int ex = (s_benemy_count == 1) ? 120 : (s_benemy_count == 2 ? (80 + i * 80) : (52 + i * 68));
        const EnemyDef *ed = &g_enemies[be->enemy_id];
        draw_enemy_sprite(ex, 40, ed->sprite_id, ed->is_boss, be->flash > 0, s_frame);
        /* Target marker */
        if (i == s_btarget) {
            gfx_draw_text_center(6, ed->name, COL_GOLD_BRIGHT, COL_BLACK);
        }
        /* Mini HP bar */
        int bw = 44;
        int fill = (be->hp > 0) ? (be->hp * bw) / be->max_hp : 0;
        gfx_rect(ex - bw / 2, 66, bw, 4, COL_HP_BG);
        gfx_rect(ex - bw / 2, 66, fill, 4, COL_HP_RED);
    }

    if (s_bfloat_timer > 0) {
        gfx_draw_int(s_bfloat_x, s_bfloat_y - (38 - s_bfloat_timer) / 2, s_bfloat_val, s_bfloat_heal ? COL_HP_GRN : COL_FIRE_Y);
    }

    /* Party status row */
    int active_n = 0;
    for (int i = 0; i < MAX_PARTY; i++) if (s_save.party[i].active) active_n++;
    int card_w = (active_n > 0) ? (SCREEN_W - 8) / active_n : 58;
    int col_i = 0;
    for (int i = 0; i < MAX_PARTY; i++) {
        if (!s_save.party[i].active) continue;
        PartyMemberState *p = &s_save.party[i];
        int cx = 4 + col_i * card_w;
        gfx_panel(cx, 78, card_w - 2, 30, (i == s_bactor) ? COL_INK_SOFT : COL_INK_DEEP,
                  (i == s_bactor) ? COL_GOLD_BRIGHT : COL_GOLD_DARK, COL_BLACK);
        gfx_draw_text(cx + 3, 81, g_party_base[i].name, p->hp > 0 ? COL_CREAM : COL_GRAY_M);
        gfx_rect(cx + 3, 91, card_w - 10, 4, COL_HP_BG);
        gfx_rect(cx + 3, 91, (p->hp * (card_w - 10)) / p->max_hp, 4, COL_HP_GRN);
        gfx_rect(cx + 3, 97, card_w - 10, 3, COL_HP_BG);
        gfx_rect(cx + 3, 97, (p->sp * (card_w - 10)) / p->max_sp, 3, COL_SP_BLU);
        col_i++;
    }

    /* Battle command box */
    gfx_panel(2, 110, 236, 48, COL_PARCHMENT, COL_INK_DEEP, COL_GOLD_DARK);
    if (s_bsub == 0) {
        static const char *cmds[6] = { "Atacar", "Habilid.", "Orar", "Objeto", "Defend.", "Huir" };
        for (int i = 0; i < 6; i++) {
            int r = i / 3, c = i % 3;
            int tx = 14 + c * 74;
            int ty = 117 + r * 14;
            if (i == s_bcmd) gfx_draw_text(tx - 8, ty, ">", COL_CRIMSON);
            gfx_draw_text(tx, ty, cmds[i], (i == s_bcmd) ? COL_CRIMSON : COL_INK_DEEP);
        }
        gfx_hline(8, 144, 224, COL_PARCH_EDGE);
        gfx_draw_text(10, 147, s_blog, COL_INK_SOFT);
    } else if (s_bsub == 1) {
        const PartyBase *pb = &g_party_base[s_bactor];
        for (int i = 0; i < MAX_SKILLS; i++) {
            int ty = 116 + i * 12;
            if (i == s_bsub_cur) gfx_draw_text(8, ty, ">", COL_CRIMSON);
            gfx_draw_text(16, ty, pb->skills[i].name, (i == s_bsub_cur) ? COL_CRIMSON : COL_INK_DEEP);
            gfx_draw_int(180, ty, pb->skills[i].cost, COL_SP_BLU);
            gfx_draw_text(196, ty, "FE", COL_INK_SOFT);
        }
    } else if (s_bsub == 2) {
        int start = (s_bsub_cur >= 3) ? s_bsub_cur - 2 : 0;
        for (int k = 0; k < 3; k++) {
            int idx = start + k;
            if (idx >= MAX_ITEMS) break;
            int ty = 116 + k * 12;
            if (idx == s_bsub_cur) gfx_draw_text(8, ty, ">", COL_CRIMSON);
            gfx_draw_text(16, ty, g_items[idx].name, (idx == s_bsub_cur) ? COL_CRIMSON : COL_INK_DEEP);
            gfx_draw_text(176, ty, "x", COL_INK_SOFT);
            gfx_draw_int(183, ty, s_save.inv[idx], COL_INK_DEEP);
        }
    }
}

/* ======================== WORLD LOGIC & RENDER ======================== */
static bool is_solid(const MapDef *m, int x, int y) {
    if (x < 0 || y < 0 || x >= m->w || y >= m->h) return true;
    char t = m->rows[y][x];
    if (t == 'W' || t == 'T' || t == 'A' || t == 'C') return true;
    for (int i = 0; i < m->npc_count; i++) {
        if (m->npcs[i].x == x && m->npcs[i].y == y) return true;
    }
    return false;
}

static void interact_world(void) {
    const MapDef *m = &g_maps[s_save.map_id];
    int dx = 0, dy = 0;
    if (s_dir == 0) dy = 1;
    else if (s_dir == 1) dy = -1;
    else if (s_dir == 2) dx = -1;
    else if (s_dir == 3) dx = 1;

    int tx = s_save.x + dx;
    int ty = s_save.y + dy;

    /* Check facing tile, then adjacent tiles for easy playability */
    int found = -1;
    for (int i = 0; i < m->npc_count; i++) {
        if (m->npcs[i].x == tx && m->npcs[i].y == ty) { found = i; break; }
    }
    if (found < 0) {
        for (int i = 0; i < m->npc_count; i++) {
            int adx = (int)m->npcs[i].x - (int)s_save.x;
            int ady = (int)m->npcs[i].y - (int)s_save.y;
            if (adx < 0) adx = -adx;
            if (ady < 0) ady = -ady;
            if (adx + ady <= 1) { found = i; break; }
        }
    }
    if (found < 0) return;

    const NpcDef *npc = &m->npcs[found];
    audio_sfx(SFX_SELECT);
    if (npc->asterisk >= 0) discover_ast((AsteriskId)npc->asterisk);
    if (npc->action == ACT_ASTERISK_ONLY && npc->asterisk >= 0) {
        s_ast_cur = (AsteriskId)npc->asterisk;
        s_prev_state = STATE_WORLD;
        s_state = STATE_ASTERISK;
        return;
    }
    if (npc->dialogue != DLG_NONE) {
        start_dialogue(npc->dialogue, npc->action);
    } else if (npc->action != ACT_NONE) {
        trigger_action(npc->action);
    }
}

static void update_world(void) {
    if (s_key_hit & KEY_START) { s_state = STATE_MENU; s_menu_tab = 0; s_menu_cur = 0; audio_sfx(SFX_SELECT); return; }
    if (s_key_hit & KEY_B)     { s_state = STATE_MENU; s_menu_tab = 0; s_menu_cur = 0; audio_sfx(SFX_SELECT); return; }
    if (s_key_hit & KEY_A)     { interact_world(); return; }

    if (s_move_cd > 0) { s_move_cd--; return; }

    int dx = 0, dy = 0;
    if (s_key_curr & KEY_UP)         { dy = -1; s_dir = 1; }
    else if (s_key_curr & KEY_DOWN)  { dy =  1; s_dir = 0; }
    else if (s_key_curr & KEY_LEFT)  { dx = -1; s_dir = 2; }
    else if (s_key_curr & KEY_RIGHT) { dx =  1; s_dir = 3; }

    if (dx == 0 && dy == 0) return;

    const MapDef *m = &g_maps[s_save.map_id];
    int nx = (int)s_save.x + dx;
    int ny = (int)s_save.y + dy;
    s_move_cd = 7;

    if (is_solid(m, nx, ny)) return;

    s_save.x = (u8)nx;
    s_save.y = (u8)ny;
    s_walk_frame++;

    /* Portal check */
    for (int i = 0; i < m->portal_count; i++) {
        const PortalDef *p = &m->portals[i];
        if (p->x == s_save.x && p->y == s_save.y) {
            if (p->require_act && s_save.act < p->require_act) {
                if (s_save.y > 0) s_save.y--;
                start_dialogue(DLG_BLOCKED, ACT_NONE);
                return;
            }
            load_zone(p->to_map, p->tx, p->ty, true);
            return;
        }
    }

    /* Random encounter check */
    if (m->encounter_rate > 0 && (int)(rng_next() & 255) < m->encounter_rate) {
        u8 eid = m->encounters[rng_next() & 1];
        start_battle(&eid, 1, 0, ACT_NONE);
    }
}

static void render_world(void) {
    const MapDef *m = &g_maps[s_save.map_id];
    int world_w = m->w * 16;
    int world_h = m->h * 16;
    int cam_x = (int)s_save.x * 16 - SCREEN_W / 2 + 8;
    int cam_y = (int)s_save.y * 16 - SCREEN_H / 2 + 8;
    if (cam_x < 0) cam_x = 0;
    if (cam_y < 0) cam_y = 0;
    if (cam_x > world_w - SCREEN_W) cam_x = (world_w > SCREEN_W) ? world_w - SCREEN_W : 0;
    if (cam_y > world_h - SCREEN_H) cam_y = (world_h > SCREEN_H) ? world_h - SCREEN_H : 0;

    gfx_clear(COL_BLACK);
    for (int y = 0; y < m->h; y++) {
        int sy = y * 16 - cam_y;
        if (sy + 16 < 0 || sy >= SCREEN_H) continue;
        for (int x = 0; x < m->w; x++) {
            int sx = x * 16 - cam_x;
            if (sx + 16 < 0 || sx >= SCREEN_W) continue;
            draw_tile(sx, sy, m->rows[y][x], s_save.map_id, s_frame);
        }
    }

    for (int i = 0; i < m->npc_count; i++) {
        const NpcDef *n = &m->npcs[i];
        draw_npc(n->x * 16 - cam_x, n->y * 16 - cam_y, n->body_col, n->is_spark, s_frame);
    }

    draw_player(s_save.x * 16 - cam_x, s_save.y * 16 - cam_y, s_dir, s_walk_frame);

    /* Top HUD strip (Códice Caribeño ink + gold) */
    gfx_rect(0, 0, SCREEN_W, 13, COL_INK_DEEP);
    gfx_hline(0, 13, SCREEN_W, COL_GOLD);
    const ActDef *act = &g_acts[(s_save.act >= 1 && s_save.act <= MAX_ACTS) ? s_save.act - 1 : 0];
    gfx_draw_text(4, 3, act->label, COL_GOLD_BRIGHT);
    gfx_draw_text(52, 3, m->name, COL_CREAM);
    gfx_draw_text(210, 3, audio_is_muted() ? "M" : "♪", COL_GOLD);

    /* Bottom tiny prompt bar */
    gfx_rect(0, 148, SCREEN_W, 12, COL_INK_DEEP);
    gfx_hline(0, 147, SCREEN_W, COL_GOLD_DARK);
    gfx_draw_text(4, 150, "A:Hablar  START:Menú  R:Audio", COL_PARCHMENT);
}

/* ======================== DIALOGUE & ASTERISK ======================== */
static void update_dialogue(void) {
    const DialogueDef *dd = &g_dialogues[s_dlg_id];
    const DialogueLine *l = &dd->lines[s_dlg_idx];
    int len = 0; while (l->text[len]) len++;

    if (s_dlg_chars < len) {
        s_dlg_chars++;
        if ((s_dlg_chars & 3) == 0) audio_sfx(SFX_TEXT);
    }

    if ((s_key_hit & (KEY_SELECT | KEY_L)) && l->asterisk >= 0) {
        s_ast_cur = (AsteriskId)l->asterisk;
        discover_ast(s_ast_cur);
        s_prev_state = STATE_DIALOGUE;
        s_state = STATE_ASTERISK;
        audio_sfx(SFX_SELECT);
        return;
    }

    if (l->choice_kind != 0 && s_dlg_chars >= len) {
        if (s_key_hit & (KEY_UP | KEY_DOWN)) {
            s_dlg_choice ^= 1;
            audio_sfx(SFX_SELECT);
        }
    }

    if (s_key_hit & KEY_A) {
        if (s_dlg_chars < len) {
            s_dlg_chars = len;
            return;
        }
        /* Apply choice effect */
        if (l->choice_kind == 1) {
            if (s_dlg_choice == 0) {
                s_save.faith += 2;
                for (int i = 0; i < MAX_PARTY; i++) { s_save.party[i].max_sp += 5; s_save.party[i].sp += 5; }
            } else {
                s_save.curiosity += 2;
                for (int i = 0; i < MAX_PARTY; i++) { s_save.party[i].atk += 2; }
            }
        } else if (l->choice_kind == 2) {
            unlock_ach(ACH_SIN_CHIP);
            if (s_dlg_choice == 0) s_save.faith += 3;
            else { for (int i = 0; i < MAX_PARTY; i++) s_save.party[i].atk += 4; }
        }

        s_dlg_idx++;
        if (s_dlg_idx >= dd->count) {
            NpcAction act = s_dlg_after_action;
            DialogueId finished = s_dlg_id;
            s_dlg_after_action = ACT_NONE;
            gfx_load_game_palette();
            if (finished == DLG_FINAL_ESPERA) {
                s_state = STATE_ENDING;
            } else {
                s_state = STATE_WORLD;
                if (act != ACT_NONE) trigger_action(act);
            }
            return;
        }
        s_dlg_chars = 0;
        s_dlg_choice = 0;
        const DialogueLine *nl = &dd->lines[s_dlg_idx];
        if (nl->asterisk >= 0) discover_ast((AsteriskId)nl->asterisk);
        if (nl->sfx == 1) { audio_sfx(SFX_THUNDER); s_shake_timer = 18; }
        if (nl->sfx == 2) { audio_sfx(SFX_SHOT);    s_shake_timer = 12; }
    }
}

static void render_dialogue(void) {
    render_world();
    const DialogueLine *l = &g_dialogues[s_dlg_id].lines[s_dlg_idx];
    /* Watercolor parchment dialogue panel */
    gfx_panel(2, 96, 236, 62, COL_PARCHMENT, COL_INK_DEEP, COL_GOLD);
    /* Speaker nameplate */
    gfx_panel(54, 86, 118, 13, COL_TERRACOTTA, COL_INK_DEEP, COL_GOLD_BRIGHT);
    gfx_draw_text(60, 89, l->speaker, COL_CREAM);
    if (l->asterisk >= 0) {
        gfx_panel(176, 86, 60, 13, COL_GOLD_DARK, COL_INK_DEEP, COL_GOLD_BRIGHT);
        gfx_draw_text(182, 89, "L:Nota *", COL_CREAM);
    }
    /* Portrait */
    gfx_blit_portrait(l->portrait, 8, 105);
    /* Wrapped dialogue text */
    gfx_draw_wrapped(58, 104, 174, 10, l->text, COL_INK_DEEP, s_dlg_chars);
    /* Choices */
    int len = 0; while (l->text[len]) len++;
    if (l->choice_kind != 0 && s_dlg_chars >= len) {
        gfx_panel(18, 52, 204, 30, COL_INK_DEEP, COL_GOLD_BRIGHT, COL_GOLD_DARK);
        gfx_draw_text(26, 57, s_dlg_choice == 0 ? "> " : "  ", COL_GOLD_BRIGHT);
        gfx_draw_text(36, 57, l->choice1, s_dlg_choice == 0 ? COL_GOLD_BRIGHT : COL_CREAM);
        gfx_draw_text(26, 68, s_dlg_choice == 1 ? "> " : "  ", COL_GOLD_BRIGHT);
        gfx_draw_text(36, 68, l->choice2, s_dlg_choice == 1 ? COL_GOLD_BRIGHT : COL_CREAM);
    } else if (s_dlg_chars >= len && ((s_frame / 14) & 1)) {
        gfx_draw_text(224, 146, "v", COL_CRIMSON);
    }
}

static void update_asterisk(void) {
    if (s_key_hit & (KEY_A | KEY_B | KEY_SELECT | KEY_L)) {
        audio_sfx(SFX_SELECT);
        s_state = s_prev_state;
    }
}

static void render_asterisk(void) {
    if (s_prev_state == STATE_DIALOGUE) render_dialogue();
    else render_world();
    const AsteriskDef *a = &g_asterisks[s_ast_cur];
    gfx_panel(12, 26, 216, 104, COL_PARCHMENT, COL_INK_DEEP, COL_GOLD);
    gfx_panel(18, 18, 108, 13, COL_INK_DEEP, COL_GOLD_BRIGHT, COL_GOLD_DARK);
    gfx_draw_text(24, 21, a->category, COL_GOLD_BRIGHT);
    gfx_draw_text(22, 36, a->title, COL_CRIMSON);
    gfx_hline(20, 46, 200, COL_PARCH_EDGE);
    gfx_draw_wrapped(22, 52, 196, 11, a->body, COL_INK_DEEP, -1);
    gfx_draw_text(136, 118, "A/B: Cerrar", COL_INK_SOFT);
}

/* ======================== PAUSE MENU ======================== */
static void update_menu(void) {
    if (s_key_hit & KEY_B)     { s_state = STATE_WORLD; audio_sfx(SFX_SELECT); return; }
    if (s_key_hit & KEY_START) { s_state = STATE_WORLD; audio_sfx(SFX_SELECT); return; }
    if (s_key_hit & KEY_LEFT)  { s_menu_tab = (s_menu_tab + 5) % 6; s_menu_cur = 0; audio_sfx(SFX_SELECT); }
    if (s_key_hit & KEY_RIGHT) { s_menu_tab = (s_menu_tab + 1) % 6; s_menu_cur = 0; audio_sfx(SFX_SELECT); }

    if (s_menu_tab == 1) { /* Objetos */
        if (s_key_hit & KEY_UP)   { s_menu_cur = (s_menu_cur + MAX_ITEMS - 1) % MAX_ITEMS; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_DOWN) { s_menu_cur = (s_menu_cur + 1) % MAX_ITEMS; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_A && s_save.inv[s_menu_cur] > 0) {
            const ItemDef *it = &g_items[s_menu_cur];
            if (it->type <= 4 || it->type == 6) {
                s_save.inv[s_menu_cur]--;
                for (int i = 0; i < MAX_PARTY; i++) {
                    if (!s_save.party[i].active) continue;
                    if (it->type == 0 || it->type == 3) s_save.party[i].hp = (s16)((s_save.party[i].hp + it->a > s_save.party[i].max_hp) ? s_save.party[i].max_hp : s_save.party[i].hp + it->a);
                    if (it->type == 1 || it->type == 6) s_save.party[i].sp = (s16)((s_save.party[i].sp + it->a > s_save.party[i].max_sp) ? s_save.party[i].max_sp : s_save.party[i].sp + it->a);
                    if (it->type == 2) {
                        s_save.party[i].hp = (s16)((s_save.party[i].hp + it->a > s_save.party[i].max_hp) ? s_save.party[i].max_hp : s_save.party[i].hp + it->a);
                        s_save.party[i].sp = (s16)((s_save.party[i].sp + it->b > s_save.party[i].max_sp) ? s_save.party[i].max_sp : s_save.party[i].sp + it->b);
                    }
                    if (it->type == 4 && s_save.party[i].hp <= 0) s_save.party[i].hp = s_save.party[i].max_hp / 2;
                    if (it->type == 0 || it->type == 1 || it->type == 2) break;
                }
                audio_sfx(SFX_HEAL);
                show_toast("Objeto usado", it->name);
            }
        }
    } else if (s_menu_tab == 2) { /* Asteriscos */
        if (s_key_hit & KEY_UP)   { s_menu_cur = (s_menu_cur + MAX_ASTERISKS - 1) % MAX_ASTERISKS; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_DOWN) { s_menu_cur = (s_menu_cur + 1) % MAX_ASTERISKS; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_A && (s_save.ast_mask & (1u << s_menu_cur))) {
            s_ast_cur = (AsteriskId)s_menu_cur;
            s_prev_state = STATE_MENU;
            s_state = STATE_ASTERISK;
            audio_sfx(SFX_SELECT);
        }
    } else if (s_menu_tab == 3) { /* Logros */
        if (s_key_hit & KEY_UP)   { s_menu_cur = (s_menu_cur + MAX_ACHIEVEMENTS - 1) % MAX_ACHIEVEMENTS; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_DOWN) { s_menu_cur = (s_menu_cur + 1) % MAX_ACHIEVEMENTS; audio_sfx(SFX_SELECT); }
    } else if (s_menu_tab == 4) { /* Mapa */
        if (s_key_hit & KEY_UP)   { s_menu_cur = (s_menu_cur + MAX_MAPS - 1) % MAX_MAPS; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_DOWN) { s_menu_cur = (s_menu_cur + 1) % MAX_MAPS; audio_sfx(SFX_SELECT); }
        if (s_key_hit & KEY_A && (s_save.visited_mask & (1u << s_menu_cur))) {
            const MapDef *dest = &g_maps[s_menu_cur];
            load_zone((u8)s_menu_cur, dest->start_x, dest->start_y, true);
        }
    } else if (s_menu_tab == 5) { /* Guardar */
        if (s_key_hit & KEY_A) {
            save_write(&s_save);
            s_has_save = true;
            audio_sfx(SFX_VICTORY);
            show_toast("Guardado", "Partida guardada en SRAM.");
        }
    }
}

static void render_menu(void) {
    render_world();
    gfx_panel(6, 6, 228, 148, COL_PARCHMENT, COL_INK_DEEP, COL_GOLD);
    static const char *tabs[6] = { "Grupo", "Obj", "Notas", "Logro", "Mapa", "Save" };
    for (int i = 0; i < 6; i++) {
        int tx = 10 + i * 37;
        if (i == s_menu_tab) gfx_rect(tx - 1, 10, 35, 11, COL_TERRACOTTA);
        gfx_draw_text(tx + 2, 12, tabs[i], (i == s_menu_tab) ? COL_CREAM : COL_INK_DEEP);
    }
    gfx_hline(10, 23, 220, COL_GOLD_DARK);

    if (s_menu_tab == 0) {
        int y = 28;
        for (int i = 0; i < MAX_PARTY; i++) {
            if (!s_save.party[i].active) continue;
            PartyMemberState *p = &s_save.party[i];
            gfx_panel(14, y, 212, 24, COL_CREAM, COL_PARCH_EDGE, COL_PARCH_DARK);
            gfx_draw_text(20, y + 3, g_party_base[i].name, COL_INK_DEEP);
            gfx_draw_text(74, y + 3, "Nv.", COL_INK_SOFT);
            gfx_draw_int(92, y + 3, p->lv, COL_CRIMSON);
            gfx_draw_text(118, y + 3, "PV:", COL_INK_SOFT);
            gfx_draw_int(134, y + 3, p->hp, COL_HP_GRN);
            gfx_draw_text(168, y + 3, "FE:", COL_INK_SOFT);
            gfx_draw_int(184, y + 3, p->sp, COL_SP_BLU);
            gfx_draw_text(20, y + 13, g_party_base[i].role, COL_INK_SOFT);
            gfx_draw_text(118, y + 13, "ATQ:", COL_INK_SOFT);
            gfx_draw_int(142, y + 13, p->atk, COL_INK_DEEP);
            gfx_draw_text(168, y + 13, "DEF:", COL_INK_SOFT);
            gfx_draw_int(192, y + 13, p->def, COL_INK_DEEP);
            y += 27;
        }
        gfx_draw_text(16, 138, "Fe:", COL_INK_SOFT);
        gfx_draw_int(36, 138, s_save.faith, COL_CRIMSON);
        gfx_draw_text(76, 138, "Cur:", COL_INK_SOFT);
        gfx_draw_int(102, 138, s_save.curiosity, COL_INK_DEEP);
    } else if (s_menu_tab == 1) {
        for (int i = 0; i < MAX_ITEMS; i++) {
            int y = 28 + i * 15;
            if (i == s_menu_cur) gfx_draw_text(12, y, ">", COL_CRIMSON);
            gfx_draw_text(20, y, g_items[i].name, (i == s_menu_cur) ? COL_CRIMSON : COL_INK_DEEP);
            gfx_draw_text(192, y, "x", COL_INK_SOFT);
            gfx_draw_int(199, y, s_save.inv[i], COL_INK_DEEP);
        }
        gfx_draw_text(16, 138, g_items[s_menu_cur].desc, COL_INK_SOFT);
    } else if (s_menu_tab == 2) {
        int start = (s_menu_cur >= 8) ? s_menu_cur - 7 : 0;
        for (int k = 0; k < 8; k++) {
            int idx = start + k;
            if (idx >= MAX_ASTERISKS) break;
            int y = 28 + k * 12;
            bool found = (s_save.ast_mask & (1u << idx)) != 0;
            if (idx == s_menu_cur) gfx_draw_text(12, y, ">", COL_CRIMSON);
            gfx_draw_text(20, y, found ? g_asterisks[idx].title : "??? (no descubierto)",
                          found ? COL_INK_DEEP : COL_GRAY_M);
        }
        gfx_draw_text(16, 138, "Descubiertos:", COL_INK_SOFT);
        gfx_draw_int(98, 138, count_bits(s_save.ast_mask), COL_CRIMSON);
        gfx_draw_text(114, 138, "/ 18", COL_INK_SOFT);
    } else if (s_menu_tab == 3) {
        int start = (s_menu_cur >= 8) ? s_menu_cur - 7 : 0;
        for (int k = 0; k < 8; k++) {
            int idx = start + k;
            if (idx >= MAX_ACHIEVEMENTS) break;
            int y = 28 + k * 12;
            bool ok = (s_save.ach_mask & (1u << idx)) != 0;
            if (idx == s_menu_cur) gfx_draw_text(12, y, ">", COL_CRIMSON);
            gfx_draw_text(20, y, ok ? "[*]" : "[ ]", ok ? COL_GOLD_DARK : COL_GRAY_M);
            gfx_draw_text(42, y, g_achievements[idx].title, ok ? COL_INK_DEEP : COL_GRAY_M);
        }
        gfx_draw_text(16, 138, "Logros:", COL_INK_SOFT);
        gfx_draw_int(62, 138, count_bits(s_save.ach_mask), COL_CRIMSON);
        gfx_draw_text(80, 138, "/ 22", COL_INK_SOFT);
    } else if (s_menu_tab == 4) {
        for (int i = 0; i < MAX_MAPS; i++) {
            int y = 28 + i * 13;
            bool vis = (s_save.visited_mask & (1u << i)) != 0;
            if (i == s_menu_cur) gfx_draw_text(12, y, ">", COL_CRIMSON);
            gfx_draw_text(20, y, vis ? g_maps[i].name : "--- (sin visitar)",
                          vis ? COL_INK_DEEP : COL_GRAY_M);
        }
        gfx_draw_text(16, 138, "A: Viaje rápido a zona visitada", COL_INK_SOFT);
    } else if (s_menu_tab == 5) {
        gfx_draw_text_center(46, "GUARDADO EN SRAM GBA", COL_INK_DEEP, COL_TRANSP);
        gfx_draw_text_center(64, "Progreso persistente real", COL_INK_SOFT, COL_TRANSP);
        gfx_panel(62, 84, 116, 20, COL_TERRACOTTA, COL_INK_DEEP, COL_GOLD_BRIGHT);
        gfx_draw_text_center(91, "A: Guardar Partida", COL_CREAM, COL_BLACK);
    }
}

/* ======================== TITLE / SPLASH / ENDING ======================== */
static void update_title(void) {
    if (s_key_hit & KEY_UP)   { s_title_cur = (s_title_cur + 2) % 3; audio_sfx(SFX_SELECT); }
    if (s_key_hit & KEY_DOWN) { s_title_cur = (s_title_cur + 1) % 3; audio_sfx(SFX_SELECT); }
    if (s_key_hit & (KEY_A | KEY_START)) {
        audio_sfx(SFX_SELECT);
        if (s_title_cur == 0) {
            reset_new_game();
            enter_splash(&g_splash_revelacion, "Introducción — ¿Revelación?", "El llamado", STATE_WORLD, DLG_INTRO);
        } else if (s_title_cur == 1) {
            if (s_has_save && save_read(&s_save)) {
                load_zone(s_save.map_id, s_save.x, s_save.y, true);
            } else {
                audio_sfx(SFX_ERROR);
                show_toast("Sin partida", "Inicia una nueva partida.");
            }
        } else {
            reset_new_game();
            s_state = STATE_MENU;
            s_menu_tab = 2;
        }
    }
}

static void render_title(void) {
    /* Full-screen converted splash_revelacion already in g_fb! Re-blit fast */
    dma3_copy32(g_fb, g_splash_revelacion.pixels, (SCREEN_W * SCREEN_H) / 4);
    /* Subtle dark header/footer bands using palette indices that stay legible */
    for (int i = 0; i < 16; i++) {
        /* Keep title text super readable by overlaying clean dark bars with black index lookup?
           Simpler: draw bold drop-shadowed typography using brightest/darkest colors?
           No, remember palette is splash's 256 colors! So find near-white/gold/black dynamically once or draw cleanly. */
    }
    /* Wait: load a quick contrast index lookup from splash palette */
    static u8 c_dark = 0, c_light = 255, c_gold = 200;
    static bool pal_scanned = false;
    if (!pal_scanned) {
        int best_d = 999, best_l = -1, best_g = -1;
        for (int i = 0; i < 256; i++) {
            u16 c = g_splash_revelacion.pal[i];
            int r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;
            int lum = r + g + b;
            if (lum < best_d) { best_d = lum; c_dark = (u8)i; }
            if (lum > best_l) { best_l = lum; c_light = (u8)i; }
            int gs = r * 2 + g - b * 2;
            if (gs > best_g) { best_g = gs; c_gold = (u8)i; }
        }
        pal_scanned = true;
    }

    gfx_rect(0, 12, SCREEN_W, 34, c_dark);
    gfx_hline(0, 12, SCREEN_W, c_gold);
    gfx_hline(0, 46, SCREEN_W, c_gold);
    gfx_draw_text_center(18, "REVELACION", c_gold, c_dark);
    gfx_draw_text_center(31, "Un Apocalipsis Dominicano - GBA", c_light, c_dark);

    gfx_rect(54, 96, 132, 48, c_dark);
    gfx_rect_outline(54, 96, 132, 48, c_gold);
    static const char *opts[3] = { "Nueva Partida", "Continuar", "Notas / Lore" };
    for (int i = 0; i < 3; i++) {
        int ty = 104 + i * 13;
        if (i == s_title_cur) gfx_draw_text(64, ty, ">", c_gold);
        gfx_draw_text(74, ty, opts[i], (i == s_title_cur) ? c_gold : c_light);
    }
    gfx_draw_text_center(149, "Luis Soto  |  A / START", c_light, c_dark);
}

static void render_splash(void) {
    dma3_copy32(g_fb, s_splash_img->pixels, (SCREEN_W * SCREEN_H) / 4);
    u8 c_dark = 0, c_light = 255, c_gold = 200;
    int best_d = 999, best_l = -1, best_g = -1;
    for (int i = 0; i < 256; i++) {
        u16 c = s_splash_img->pal[i];
        int r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;
        int lum = r + g + b;
        if (lum < best_d) { best_d = lum; c_dark = (u8)i; }
        if (lum > best_l) { best_l = lum; c_light = (u8)i; }
        int gs = r * 2 + g - b * 2;
        if (gs > best_g) { best_g = gs; c_gold = (u8)i; }
    }
    gfx_rect(10, 56, 220, 48, c_dark);
    gfx_rect_outline(10, 56, 220, 48, c_gold);
    gfx_draw_text_center(63, s_splash_kicker, c_gold, c_dark);
    gfx_draw_text_center(76, s_splash_title, c_light, c_dark);
    int pct = (78 - s_splash_timer) * 180 / 78;
    if (pct < 0) pct = 0;
    if (pct > 180) pct = 180;
    gfx_rect(30, 91, 180, 5, c_light);
    gfx_rect(30, 91, pct, 5, c_gold);
}

static void render_ending(void) {
    gfx_clear(COL_INK_DEEP);
    gfx_panel(14, 20, 212, 120, COL_PARCHMENT, COL_GOLD_BRIGHT, COL_GOLD_DARK);
    gfx_draw_text_center(32, "LA ESPERA FINAL", COL_CRIMSON, COL_TRANSP);
    gfx_draw_wrapped(24, 50, 192, 11,
        "Has completado Revelación: Un Apocalipsis Dominicano (Edición GBA). "
        "Basado en la obra original de Luis Soto. Dedicado a Nini.",
        COL_INK_DEEP, -1);
    gfx_draw_text(30, 102, "Asteriscos:", COL_INK_SOFT);
    gfx_draw_int(104, 102, count_bits(s_save.ast_mask), COL_CRIMSON);
    gfx_draw_text(132, 102, "Logros:", COL_INK_SOFT);
    gfx_draw_int(180, 102, count_bits(s_save.ach_mask), COL_CRIMSON);
    gfx_draw_text_center(122, "Pulsa A para volver al inicio", COL_INK_SOFT, COL_TRANSP);
}

int main(void) {
    gfx_init();
    audio_init();
    s_has_save = save_exists();
    gfx_load_splash(&g_splash_revelacion);
    audio_play_theme(THEME_BARRIO);

    while (1) {
        s_frame++;
        input_poll();
        audio_update();

        if (s_key_hit & KEY_R) {
            audio_toggle_mute();
        }

        switch (s_state) {
            case STATE_TITLE:
                update_title();
                render_title();
                break;

            case STATE_SPLASH:
                s_splash_timer--;
                render_splash();
                if (s_splash_timer <= 0 || (s_key_hit & KEY_A)) {
                    gfx_load_game_palette();
                    s_state = s_splash_next;
                    if (s_splash_dlg != DLG_NONE) {
                        DialogueId d = s_splash_dlg;
                        s_splash_dlg = DLG_NONE;
                        start_dialogue(d, ACT_NONE);
                    }
                }
                break;

            case STATE_WORLD:
                update_world();
                if (s_state == STATE_WORLD) render_world();
                break;

            case STATE_DIALOGUE:
                update_dialogue();
                if (s_state == STATE_DIALOGUE) render_dialogue();
                break;

            case STATE_ASTERISK:
                update_asterisk();
                render_asterisk();
                break;

            case STATE_BATTLE:
                update_battle();
                if (s_state == STATE_BATTLE) render_battle();
                break;

            case STATE_MENU:
                update_menu();
                if (s_state == STATE_MENU) render_menu();
                break;

            case STATE_ENDING:
                render_ending();
                if (s_key_hit & (KEY_A | KEY_START)) {
                    s_state = STATE_TITLE;
                    gfx_load_splash(&g_splash_revelacion);
                    audio_play_theme(THEME_BARRIO);
                }
                break;
        }

        /* Toast overlay (only when in game palette modes) */
        if (s_toast_timer > 0 && s_state != STATE_TITLE && s_state != STATE_SPLASH) {
            s_toast_timer--;
            gfx_panel(30, 18, 180, 28, COL_INK_DEEP, COL_GOLD_BRIGHT, COL_GOLD_DARK);
            gfx_draw_text_center(23, s_toast_title, COL_GOLD_BRIGHT, COL_BLACK);
            gfx_draw_text_center(33, s_toast_body, COL_CREAM, COL_BLACK);
        }

        s16 sx = 0, sy = 0;
        if (s_shake_timer > 0) {
            s_shake_timer--;
            sx = (s16)((rng_next() % 5) - 2);
            sy = (s16)((rng_next() % 5) - 2);
        }
        gfx_present_shake(sx, sy);
    }

    return 0;
}
