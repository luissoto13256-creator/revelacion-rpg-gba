#ifndef GAME_DATA_H
#define GAME_DATA_H

#include "gba.h"
#include "assets_data.h"
#include "audio.h"

#define MAX_PARTY      4
#define MAX_SKILLS     3
#define MAX_ITEMS      7
#define MAX_MAPS       8
#define MAX_NPCS       4
#define MAX_PORTALS    6
#define MAX_ASTERISKS  18
#define MAX_ACHIEVEMENTS 22
#define MAX_ACTS       7
#define MAX_MAP_W      22
#define MAX_MAP_H      16

typedef enum {
    MAP_MELLA = 0,
    MAP_UNIVERSIDAD,
    MAP_BARRIO,
    MAP_IGLESIA,
    MAP_CASA,
    MAP_CAOS,
    MAP_CRISTAL,
    MAP_DESIERTO
} MapId;

typedef enum {
    ITEM_EMPANADA = 0,
    ITEM_CAFE,
    ITEM_AGUA_PLAY,
    ITEM_PAN_DESIERTO,
    ITEM_ACEITE_FE,
    ITEM_SELLO_ANTIGUO,
    ITEM_ESTAMPA_LUZ
} ItemId;

typedef enum {
    SKILL_DMG = 0,
    SKILL_DMG_SHOT,
    SKILL_AOE,
    SKILL_AOE_SHOT,
    SKILL_HEAL,
    SKILL_HEAL_ALL,
    SKILL_BUFF_DEF
} SkillType;

typedef enum {
    EN_SOMBRA = 0,
    EN_ESPIRAL,
    EN_BANDA,
    EN_DRON_BABEL,
    EN_BOSS_SOMBRA,
    EN_BOSS_JINETE_BLANCO,
    EN_BOSS_JINETE_ROJO,
    EN_BOSS_JINETE_PALIDO,
    EN_BOSS_OPERADOR,
    EN_BOSS_DIMITRI,
    EN_BOSS_BESTIA,
    EN_COUNT
} EnemyId;

typedef enum {
    ACT_NONE = 0,
    ACT_ASTERISK_ONLY,
    ACT_REST_HEAL,
    ACT_GIVE_EMPANADA,
    ACT_FIND_NINI,
    ACT_UNI_CLASS,
    ACT_UNI_THUNDER,
    ACT_MEET_SAMUEL,
    ACT_FIGHT_SOMBRA,
    ACT_MEET_JONAS,
    ACT_FIGHT_JINETES,
    ACT_SEE_RAPTURE,
    ACT_MEET_DANIEL,
    ACT_FIGHT_OPERADOR,
    ACT_FIGHT_DIMITRI,
    ACT_SEE_PROPHETS,
    ACT_FIGHT_BESTIA
} NpcAction;

typedef enum {
    DLG_NONE = 0,
    DLG_INTRO,
    DLG_COBRADOR,
    DLG_DONA,
    DLG_NINOS_PLAY,
    DLG_PROFESORA,
    DLG_TRUENO,
    DLG_SAMUEL,
    DLG_ESPEJO,
    DLG_POST_SOMBRA,
    DLG_JONAS,
    DLG_CASA_SIETE,
    DLG_ARREBATO,
    DLG_DANIEL,
    DLG_DIMITRI,
    DLG_POST_DIMITRI,
    DLG_ELIAS_MOISES,
    DLG_UNICO_NINO,
    DLG_FINAL_ESPERA,
    DLG_NOTA_NINI,
    DLG_NOTA_NARRADOR,
    DLG_BLOCKED,
    DLG_COUNT
} DialogueId;

typedef enum {
    ACH_PRIMER_LLAMADO = 0,
    ACH_LA_GRIETA,
    ACH_SOMBRA_ESPEJO,
    ACH_DUDA_Y_FE,
    ACH_SIETE_SONADORES,
    ACH_JINETES_VENCIDOS,
    ACH_ARREBATO_DIGITAL,
    ACH_ALIADO_DANIEL,
    ACH_CIUDAD_CRISTAL,
    ACH_DISPARO_OJO,
    ACH_TERCER_DIA,
    ACH_ELIAS_MOISES,
    ACH_UNICO_NINO,
    ACH_ESPERA_FINAL,
    ACH_ASTERISCO_5,
    ACH_ASTERISCO_ALL,
    ACH_HOMENAJE_NINI,
    ACH_EMPANADA_FAN,
    ACH_EXPLORADOR,
    ACH_NIVEL_10,
    ACH_SIN_CHIP,
    ACH_BOSS_RUSH
} AchievementId;

typedef enum {
    AST_NONE = -1,
    AST_GUAGUA = 0,
    AST_HABICHUELAS,
    AST_PLAY,
    AST_GRIETA,
    AST_ANGEL,
    AST_SAMUEL,
    AST_JINETES,
    AST_JONAS,
    AST_SIETE,
    AST_MARCA,
    AST_ARREBATO,
    AST_CHIP_BABEL,
    AST_MAGNICIDIO,
    AST_PROFETAS,
    AST_UNICO_NINO,
    AST_NARRADOR,
    AST_STORYBOARD,
    AST_NINI
} AsteriskId;

typedef struct {
    const char *label;
    const char *title;
    const char *objective;
} ActDef;

typedef struct {
    const char *category;
    const char *title;
    const char *body;
} AsteriskDef;

typedef struct {
    const char *title;
    const char *desc;
} AchievementDef;

typedef struct {
    const char *name;
    const char *desc;
    u8 type; /* 0=hp, 1=sp, 2=both, 3=allHp, 4=revive, 5=dmg, 6=allSp */
    s16 a;
    s16 b;
} ItemDef;

typedef struct {
    const char *name;
    u8 cost;
    u8 power_x10; /* e.g. 20 = 2.0x atk, or flat heal value */
    SkillType type;
} SkillDef;

typedef struct {
    const char *name;
    const char *role;
    u8 lv;
    s16 hp, sp, atk, def, spd;
    SkillDef skills[MAX_SKILLS];
} PartyBase;

typedef struct {
    const char *name;
    const char *skill_name;
    u8 sprite_id; /* 0=sombra,1=espiral,2=banda,3=dron,4=jb,5=jr,6=jp,7=dimitri,8=bestia */
    u8 is_boss;
    u8 revive_once;
    s16 hp, atk, def, spd, xp;
} EnemyDef;

typedef struct {
    const char *speaker;
    PortraitId portrait;
    s8 asterisk; /* AsteriskId or -1 */
    u8 sfx;      /* 0=none, 1=thunder, 2=shot */
    const char *text;
    const char *choice1;
    const char *choice2;
    u8 choice_kind; /* 0=none, 1=uni_thunder, 2=babel_chip */
} DialogueLine;

typedef struct {
    const DialogueLine *lines;
    u8 count;
} DialogueDef;

typedef struct {
    u8 x, y;
    u8 to_map;
    u8 tx, ty;
    u8 require_act;
} PortalDef;

typedef struct {
    const char *name;
    u8 x, y;
    u8 body_col;
    u8 is_spark;
    NpcAction action;
    DialogueId dialogue;
    s8 asterisk;
} NpcDef;

typedef struct {
    const char *name;
    const char *kicker;
    MusicTheme theme;
    const GbaSplash *splash;
    u8 w, h;
    u8 start_x, start_y;
    u8 encounter_rate; /* out of 255 per step */
    u8 encounters[2];
    char rows[MAX_MAP_H][MAX_MAP_W + 1];
    u8 portal_count;
    PortalDef portals[MAX_PORTALS];
    u8 npc_count;
    NpcDef npcs[MAX_NPCS];
} MapDef;

extern const ActDef g_acts[MAX_ACTS];
extern const AsteriskDef g_asterisks[MAX_ASTERISKS];
extern const AchievementDef g_achievements[MAX_ACHIEVEMENTS];
extern const ItemDef g_items[MAX_ITEMS];
extern const PartyBase g_party_base[MAX_PARTY];
extern const EnemyDef g_enemies[EN_COUNT];
extern const DialogueDef g_dialogues[DLG_COUNT];
extern const MapDef g_maps[MAX_MAPS];

#endif /* GAME_DATA_H */
