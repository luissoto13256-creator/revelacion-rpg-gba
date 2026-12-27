#include "game_data.h"
#include "gfx.h"
#include <stddef.h>

const ActDef g_acts[MAX_ACTS] = {
    { "Acto I",   "El llamado",             "Ve a la Universidad y regresa al barrio." },
    { "Acto II",  "La grieta",              "Habla con Samuel y mira tu espejo." },
    { "Acto III", "Los sueños",             "Visita la iglesia y habla con Jonás." },
    { "Acto IV",  "El despertar",           "Acude a la Casa de los Siete." },
    { "Acto V",   "Arrebato Digital",       "Cruza al Distrito del Caos por Daniel." },
    { "Acto VI",  "Ciudad de Cristal",      "Confronta a Dimitri Candelop." },
    { "Acto VII", "La Espera Final",        "Protege al único niño en el desierto." },
};

const AsteriskDef g_asterisks[MAX_ASTERISKS] = {
    { "Cultura RD", "* La guagua y cobradores",
      "En RD, guagua es el autobús público. Los cobradores vocean la ruta: Mella, Megacentro, Charles." },
    { "Cultura RD", "* Habichuelas Semana Santa",
      "Alude a las tradicionales habichuelas con dulce dominicanas, infaltables en Semana Santa." },
    { "Cultura RD", "* Yendo al play",
      "En el habla dominicana, el play es el campo de béisbol o softball del barrio." },
    { "Símbolo", "* La grieta de fuego",
      "Fractura ardiente en el pecho de Laura. Es lo único que la IA de Babel no puede hackear." },
    { "Símbolo", "* El ángel sin rostro",
      "Figura alta y luminosa sin rostro visible que habla sin mover los labios en el espejo." },
    { "Personajes", "* Samuel y el llamado",
      "Inspirado en el profeta bíblico. Sabe de antemano que Laura llegaría: el tiempo está cerca." },
    { "Apocalipsis", "* Los cuatro jinetes",
      "Mano invisible rompe sellos antiguos: jinete blanco, rojo, negro y pálido sobre la Muerte." },
    { "Personajes", "* Jonás, guía sin sotana",
      "Dios elige a los que dudan para que la fe no sea costumbre, sino fuego que nace dentro." },
    { "Escenario", "* Casa de los Siete",
      "Vieja casa con mantas oscuras donde se reúnen siete soñadores con insomnio profético." },
    { "Símbolo", "* Marca digital vs espiritual",
      "La verdadera marca es espiritual: se elige al entregar la voluntad al miedo o al poder." },
    { "Trama", "* Arrebato Digital 144,000",
      "144,000 personas desaparecen dejando su ropa. Dimitri lo llama deepfakes y fake news." },
    { "Trama", "* El Chip Babel",
      "El régimen usa bandas criminales para forzar el Chip Babel bajo promesa falsa de seguridad." },
    { "Giro", "* El disparo de Daniel",
      "Daniel acierta a Dimitri en el ojo. Al tercer día Dimitri resucita con un solo ojo." },
    { "Tribulación", "* Elías y Moisés",
      "Durante 3.5 años de persecución, ambos testigos se manifiestan en Jerusalén." },
    { "Milagro", "* El único niño del mundo",
      "En medio de la esterilidad global, Laura da a luz en el desierto al único niño de la Tierra." },
    { "Meta", "* El Narrador secreto",
      "Luis Soto confirma que El Narrador fue uno de los primeros en recibir las visiones." },
    { "Autor", "* El cómic hecho RPG",
      "Nació como storyboard y guion de Luis Soto. Hoy cobra vida como RPG nativo de GBA." },
    { "Dedicatoria", "* Gracias a Nini",
      "Agradecimiento del autor a los amigos que leían y daban ideas, en especial Nini." },
};

const AchievementDef g_achievements[MAX_ACHIEVEMENTS] = {
    { "¿Me llamas?",          "Escucha el trueno en la Universidad." },
    { "La Grieta",            "Descubre la grieta hablando con Samuel." },
    { "Tras el Espejo",       "Vence a La Sombra de la Pared." },
    { "Fuego interior",       "Encuentra a Jonás en la iglesia." },
    { "Siete Soñadores",      "Reúnete en la casa abandonada." },
    { "Sellos Rotos",         "Vence a los Jinetes del Apocalipsis." },
    { "144,000 Silencios",    "Ve las ropas tras el Arrebato." },
    { "El Francotirador",     "Recluta a Daniel en el Caos." },
    { "Ciudad de Cristal",    "Llega a la torre de Dimitri." },
    { "Disparo en el Ojo",    "Confronta a Dimitri Candelop." },
    { "Tercer Día",           "Sobrevive al magnicidio." },
    { "Testigos Jerusalén",   "Contempla a Elías y Moisés." },
    { "El Único Niño",        "Protege el milagro en el desierto." },
    { "La Espera Final",      "Completa la historia principal." },
    { "Lector Atento",        "Descubre 5 Asteriscos (*)." },
    { "Archivista",           "Descubre los 18 Asteriscos (*)." },
    { "Para Nini",            "Encuentra la dedicatoria del autor." },
    { "Empanada Doña",        "Recibe la empanada en Mella." },
    { "Explorador RD",        "Visita las 8 zonas del mapa." },
    { "Despertar Pleno",      "Alcanza el nivel 10." },
    { "Inhackeable",          "Rechaza el Chip Babel." },
    { "Vencedor Sellos",      "Derrota a La Bestia de Un Ojo." },
};

const ItemDef g_items[MAX_ITEMS] = {
    { "Empanada Doña",   "Cura 55 PV a un aliado.",         0, 55,  0 },
    { "Café Dominicano", "Cura 30 FE a un aliado.",         1, 30,  0 },
    { "Agua del Play",   "Cura 45 PV y 15 FE.",             2, 45, 15 },
    { "Pan del Refugio", "Cura 90 PV a todo el grupo.",     3, 90,  0 },
    { "Aceite de Fe",    "Revive aliado con 60% PV.",       4, 60,  0 },
    { "Frag. de Sello",  "Inflige 140 daño espiritual.",    5, 140, 0 },
    { "Oración Escrita", "Cura 40 FE a todo el grupo.",     6, 40,  0 },
};

const PartyBase g_party_base[MAX_PARTY] = {
    { "Laura", "La Elegida", 1, 110, 45, 18, 12, 16, {
        { "Grieta de Fuego", 12, 20, SKILL_DMG },
        { "Chispa Certeza",  10, 55, SKILL_HEAL },
        { "Eco del Trueno",  18, 16, SKILL_AOE },
    }},
    { "Samuel", "Resistencia", 1, 100, 52, 15, 13, 14, {
        { "Tiempo Cerca",    10, 18, SKILL_DMG },
        { "Mano Consuelo",   14, 68, SKILL_HEAL_ALL },
        { "Vigilia Noct.",   12,  1, SKILL_BUFF_DEF },
    }},
    { "Jonás", "Guía Esp.", 2, 118, 60, 14, 15, 11, {
        { "Fuego Interior",  12, 19, SKILL_DMG },
        { "Oración Serena",  16, 85, SKILL_HEAL_ALL },
        { "Palabra Firme",   15, 15, SKILL_AOE },
    }},
    { "Daniel", "Francotir.", 5, 145, 58, 30, 16, 20, {
        { "Tiro Certero",    14, 25, SKILL_DMG_SHOT },
        { "Fuego Cobert.",   16, 17, SKILL_AOE_SHOT },
        { "Mira en Ojo",     18, 28, SKILL_DMG_SHOT },
    }},
};

const EnemyDef g_enemies[EN_COUNT] = {
    [EN_SOMBRA]            = { "Sombra Errante",     "Susurro",           0, 0, 0,  58, 12,  4, 10,  24 },
    [EN_ESPIRAL]           = { "Espiral de Duda",    "Vértigo",           1, 0, 0,  72, 15,  6, 12,  34 },
    [EN_BANDA]             = { "Banda del Caos",     "Emboscada",         2, 0, 0,  96, 20,  8, 13,  48 },
    [EN_DRON_BABEL]        = { "Dron Babel",         "Pulso IA",          3, 0, 0, 108, 22, 11, 16,  56 },
    [EN_BOSS_SOMBRA]       = { "Sombra de la Pared", "Susurro Helado",    0, 1, 0, 145, 18,  6, 12,  90 },
    [EN_BOSS_JINETE_BLANCO]= { "Jinete Blanco",      "Corona Falsa",      4, 1, 0, 160, 20,  9, 13, 100 },
    [EN_BOSS_JINETE_ROJO]  = { "Jinete Rojo",        "Espada de Fuego",   5, 1, 0, 185, 23, 10, 14, 115 },
    [EN_BOSS_JINETE_PALIDO]= { "Jinete Pálido",      "Sombra Mortal",     6, 1, 0, 235, 25, 11, 15, 150 },
    [EN_BOSS_OPERADOR]     = { "Operador Babel",     "Pulso Chip Babel",  3, 1, 0, 280, 27, 13, 16, 185 },
    [EN_BOSS_DIMITRI]      = { "Dimitri Candelop",   "Deepfake Masivo",   7, 1, 0, 360, 32, 15, 17, 240 },
    [EN_BOSS_BESTIA]       = { "Bestia Un Solo Ojo", "Culto de Babel",    8, 1, 1, 500, 38, 17, 18, 400 },
};

/* Dialogues */
static const DialogueLine d_intro[] = {
    { "El Narrador", PORTRAIT_NARRADOR, AST_STORYBOARD, 0,
      "Si las cosas grandes comienzan en lo pequeño, como brisa que se vuelve huracán...", NULL, NULL, 0 },
    { "El Narrador", PORTRAIT_NARRADOR, AST_NARRADOR, 0,
      "Laura vivía entre paredes grises en RD. Para ella, el mundo era solo lo visible.", NULL, NULL, 0 },
    { "Voz en el Eco", PORTRAIT_ANGEL, AST_NONE, 0,
      "“Tú fuiste elegida...”", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "¿Me llamas? Seguro fue la guagua. Pero esa grieta en mi pecho todavía arde.", NULL, NULL, 0 },
};
static const DialogueLine d_cobrador[] = {
    { "Cobrador", PORTRAIT_DONA, AST_GUAGUA, 0,
      "¡Mella, Megacentro, Charles! ¡Sube rápido que vamos llenos!", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "Todo sigue igual afuera... como si el cielo no anunciara nada.", NULL, NULL, 0 },
};
static const DialogueLine d_dona[] = {
    { "Doña Empanadas", PORTRAIT_DONA, AST_HABICHUELAS, 0,
      "¡Ay mija! Tienes cara como sin habichuelas en Semana Santa. Toma esta empanada.", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "Gracias, doña. De verdad necesitaba algo normal hoy.", NULL, NULL, 0 },
};
static const DialogueLine d_ninos[] = {
    { "Niño del Play", PORTRAIT_JOVEN, AST_PLAY, 0,
      "¡Vamos pal play antes que llueva! El cielo está gris pero no cae una gota.", NULL, NULL, 0 },
};
static const DialogueLine d_profesora[] = {
    { "Profesora", PORTRAIT_PROFESORA, AST_NONE, 0,
      "...y el choque entre Colón y los taínos cambió esta isla para siempre.", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "Sus palabras suenan lejanas. Saldré al patio, siento un peso en el aire.", NULL, NULL, 0 },
};
static const DialogueLine d_trueno[] = {
    { "El Narrador", PORTRAIT_NARRADOR, AST_NONE, 1,
      "Al salir, el cielo tronó fuerte. Un relámpago cruzó sin dejar caer lluvia.", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "Nadie le hizo caso... pero ese trueno dijo mi nombre sin una voz.", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "¿Qué hago con esto que siento?",
      "Escuchar el llamado (+FE)", "Buscar explicación (+ATQ)", 1 },
    { "El Narrador", PORTRAIT_NARRADOR, AST_NONE, 0,
      "Porque algo dentro de ella ya estaba despierto... la curiosidad.", NULL, NULL, 0 },
};
static const DialogueLine d_samuel[] = {
    { "Samuel", PORTRAIT_SAMUEL, AST_SAMUEL, 0,
      "Te estaba esperando. Mi nombre es Samuel. El tiempo está cerca.", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_GRIETA, 0,
      "¿Cómo sabes quién soy? Esta grieta en mi pecho sigue ardiendo.", NULL, NULL, 0 },
    { "Samuel", PORTRAIT_SAMUEL, AST_NONE, 0,
      "Ve a tu habitación esta noche. Cuando el bombillo parpadee, no corras.", NULL, NULL, 0 },
};
static const DialogueLine d_espejo[] = {
    { "El Narrador", PORTRAIT_NARRADOR, AST_NONE, 0,
      "El abanico zumbaba y el bombillo amarillento parpadeó dos veces.", NULL, NULL, 0 },
    { "Voz en Pared", PORTRAIT_ANGEL, AST_ANGEL, 0,
      "“Es tu tiempo, Laura... Ven.”", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "¡En el espejo hay una figura sin rostro! ¡Y una sombra cruza la pared!", NULL, NULL, 0 },
};
static const DialogueLine d_post_sombra[] = {
    { "Samuel", PORTRAIT_SAMUEL, AST_NONE, 0,
      "La sombra cedió ante tu luz. No estás loca. Caminaré contigo.", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "Vi una mano romper sellos y cuatro jinetes cruzar el horizonte.", NULL, NULL, 0 },
    { "Samuel", PORTRAIT_SAMUEL, AST_NONE, 0,
      "Ve a la pequeña iglesia del barrio. Allí nos espera Jonás.", NULL, NULL, 0 },
};
static const DialogueLine d_jonas[] = {
    { "Jonás", PORTRAIT_JONAS, AST_JONAS, 0,
      "¿Eres creyente? Dios elige a los que dudan para que la fe sea fuego vivo.", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "¿Y si solo estoy perdiendo la cabeza?", NULL, NULL, 0 },
    { "Jonás", PORTRAIT_JONAS, AST_JINETES, 0,
      "¿Y si estás despertando? Iré con ustedes a la Casa de los Siete.", NULL, NULL, 0 },
};
static const DialogueLine d_casa_siete[] = {
    { "El Narrador", PORTRAIT_NARRADOR, AST_SIETE, 0,
      "Paredes cubiertas con mantas oscuras. Siete personas compartían el sueño.", NULL, NULL, 0 },
    { "Embarazada", PORTRAIT_EMBARAZADA, AST_NONE, 0,
      "Una mujer tenía una espiral negra en la frente. La muerte la seguía.", NULL, NULL, 0 },
    { "Anciana", PORTRAIT_ANCIANA, AST_MARCA, 0,
      "La verdadera marca es espiritual. Algo que se ve con el alma.", NULL, NULL, 0 },
    { "Voz en Mente", PORTRAIT_ANGEL, AST_NONE, 0,
      "“Prepárate... los jinetes y la bestia han despertado.”", NULL, NULL, 0 },
};
static const DialogueLine d_arrebato[] = {
    { "El Narrador", PORTRAIT_NARRADOR, AST_ARREBATO, 0,
      "144,000 personas desaparecieron súbitamente dejando solo su ropa.", NULL, NULL, 0 },
    { "Pantalla Babel", PORTRAIT_DIMITRI, AST_NONE, 0,
      "“Son deepfakes y fake news. Adquieran el Chip Babel.” — Dimitri.", NULL, NULL, 0 },
    { "Samuel", PORTRAIT_SAMUEL, AST_CHIP_BABEL, 0,
      "Las bandas controlan la calle. Debemos encontrar a Daniel.", NULL, NULL, 0 },
};
static const DialogueLine d_daniel[] = {
    { "Daniel", PORTRAIT_DANIEL, AST_NONE, 0,
      "¡Agáchense! Esos drones barren el sector. ¿Son los de la casa?", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "Sí. Esta grieta impide que la IA me rastree. No aceptaremos el chip.", NULL, NULL, 0 },
    { "Control Babel", PORTRAIT_DIMITRI, AST_NONE, 0,
      "“Ciudadana Laura: acepte el Chip Babel para su seguridad.”",
      "Rechazar el Chip (+FE)", "Destruir altavoz (+ATQ)", 2 },
    { "Daniel", PORTRAIT_DANIEL, AST_NONE, 0,
      "Me uno a ustedes. Voy a detener a Dimitri con mis propias manos.", NULL, NULL, 0 },
};
static const DialogueLine d_dimitri[] = {
    { "Dimitri", PORTRAIT_DIMITRI, AST_NONE, 0,
      "Bienvenidos a mi Ciudad de Cristal, guiada por la red Babel.", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "¡Borraste a 144,000 personas! ¡Nos estás robando la voluntad!", NULL, NULL, 0 },
    { "Dimitri", PORTRAIT_DIMITRI, AST_NONE, 0,
      "Mi sistema no puede leer esa grieta en tu pecho. La apagaré ahora.", NULL, NULL, 0 },
};
static const DialogueLine d_post_dimitri[] = {
    { "El Narrador", PORTRAIT_NARRADOR, AST_MAGNICIDIO, 2,
      "Daniel levantó su rifle. Un disparo certero alcanzó a Dimitri en el ojo.", NULL, NULL, 0 },
    { "Daniel", PORTRAIT_DANIEL, AST_NONE, 0,
      "¡Vámonos al desierto ahora! ¡Sus fuerzas cerrarán toda la ciudad!", NULL, NULL, 0 },
    { "El Narrador", PORTRAIT_NARRADOR, AST_NONE, 0,
      "Pero al tercer día, Dimitri resucitó marcado con un solo ojo.", NULL, NULL, 0 },
};
static const DialogueLine d_elias[] = {
    { "Elías y Moisés", PORTRAIT_PROFETA, AST_PROFETAS, 0,
      "En Jerusalén, durante 3.5 años, ambos testigos alzaron su voz.", NULL, NULL, 0 },
    { "Jonás", PORTRAIT_JONAS, AST_NONE, 0,
      "No caminamos solos en estas dunas de ojos. La promesa vive.", NULL, NULL, 0 },
};
static const DialogueLine d_unico_nino[] = {
    { "El Narrador", PORTRAIT_NARRADOR, AST_UNICO_NINO, 0,
      "En medio de la esterilidad global y el hambre, ocurrió un milagro.", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "Es el único niño nacido en la Tierra desde la resurrección...", NULL, NULL, 0 },
    { "Daniel", PORTRAIT_DANIEL, AST_NONE, 0,
      "Lo protegeremos. ¡Ahí viene Dimitri Resucitado con Babel!", NULL, NULL, 0 },
};
static const DialogueLine d_final[] = {
    { "Bestia / Dimitri", PORTRAIT_BESTIA, AST_NONE, 0,
      "¡Mi red no alcanza esa luz! ¿Qué fuego es ese que no puedo borrar?", NULL, NULL, 0 },
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "La verdadera marca es del alma. El amor no puede ser hackeado.", NULL, NULL, 0 },
    { "El Narrador", PORTRAIT_NARRADOR, AST_NONE, 0,
      "Orando en el desierto, el grupo aguarda la victoria final de Cristo.", NULL, NULL, 0 },
    { "Luis Soto", PORTRAIT_NARRADOR, AST_NINI, 0,
      "Gracias por jugar Revelación GBA. Dedicado con cariño a Nini.", NULL, NULL, 0 },
};
static const DialogueLine d_nota_nini[] = {
    { "Nota del Autor", PORTRAIT_NARRADOR, AST_NINI, 0,
      "Cuaderno original de Luis Soto: gracias a los amigos que apoyaron, en especial Nini.", NULL, NULL, 0 },
};
static const DialogueLine d_nota_narrador[] = {
    { "El Narrador", PORTRAIT_NARRADOR, AST_NARRADOR, 0,
      "Yo también vi los primeros sellos antes de que Laura bajara de la guagua.", NULL, NULL, 0 },
};
static const DialogueLine d_blocked[] = {
    { "Laura", PORTRAIT_LAURA, AST_NONE, 0,
      "El paso está cerrado. Primero sigue las señales en la iglesia y la casa.", NULL, NULL, 0 },
};

const DialogueDef g_dialogues[DLG_COUNT] = {
    [DLG_NONE]         = { NULL, 0 },
    [DLG_INTRO]        = { d_intro,        sizeof(d_intro) / sizeof(d_intro[0]) },
    [DLG_COBRADOR]     = { d_cobrador,     sizeof(d_cobrador) / sizeof(d_cobrador[0]) },
    [DLG_DONA]         = { d_dona,         sizeof(d_dona) / sizeof(d_dona[0]) },
    [DLG_NINOS_PLAY]   = { d_ninos,        sizeof(d_ninos) / sizeof(d_ninos[0]) },
    [DLG_PROFESORA]    = { d_profesora,    sizeof(d_profesora) / sizeof(d_profesora[0]) },
    [DLG_TRUENO]       = { d_trueno,       sizeof(d_trueno) / sizeof(d_trueno[0]) },
    [DLG_SAMUEL]       = { d_samuel,       sizeof(d_samuel) / sizeof(d_samuel[0]) },
    [DLG_ESPEJO]       = { d_espejo,       sizeof(d_espejo) / sizeof(d_espejo[0]) },
    [DLG_POST_SOMBRA]  = { d_post_sombra,  sizeof(d_post_sombra) / sizeof(d_post_sombra[0]) },
    [DLG_JONAS]        = { d_jonas,        sizeof(d_jonas) / sizeof(d_jonas[0]) },
    [DLG_CASA_SIETE]   = { d_casa_siete,   sizeof(d_casa_siete) / sizeof(d_casa_siete[0]) },
    [DLG_ARREBATO]     = { d_arrebato,     sizeof(d_arrebato) / sizeof(d_arrebato[0]) },
    [DLG_DANIEL]       = { d_daniel,       sizeof(d_daniel) / sizeof(d_daniel[0]) },
    [DLG_DIMITRI]      = { d_dimitri,      sizeof(d_dimitri) / sizeof(d_dimitri[0]) },
    [DLG_POST_DIMITRI] = { d_post_dimitri, sizeof(d_post_dimitri) / sizeof(d_post_dimitri[0]) },
    [DLG_ELIAS_MOISES] = { d_elias,        sizeof(d_elias) / sizeof(d_elias[0]) },
    [DLG_UNICO_NINO]   = { d_unico_nino,   sizeof(d_unico_nino) / sizeof(d_unico_nino[0]) },
    [DLG_FINAL_ESPERA] = { d_final,        sizeof(d_final) / sizeof(d_final[0]) },
    [DLG_NOTA_NINI]    = { d_nota_nini,    sizeof(d_nota_nini) / sizeof(d_nota_nini[0]) },
    [DLG_NOTA_NARRADOR]= { d_nota_narrador,sizeof(d_nota_narrador) / sizeof(d_nota_narrador[0]) },
    [DLG_BLOCKED]      = { d_blocked,      sizeof(d_blocked) / sizeof(d_blocked[0]) },
};

/* 8 Interconnected Maps
 * Tiles: .=grass, #=road, W=wall, T=palm/tree, S=sand, G=glass, F=wood,
 *        A=water, C=furniture/pew, R=rubble/clothes, P=portal
 */
const MapDef g_maps[MAX_MAPS] = {
    [MAP_MELLA] = {
        "Parada Mella & Charles", "Santo Domingo Este", THEME_BARRIO, &g_splash_revelacion,
        22, 16, 10, 8, 5, { EN_SOMBRA, EN_SOMBRA },
        {
            "TTTTTTTTTTTTTTTTTTTTTT",
            "T.........PP.........T",
            "T..WWWWW..##..WWWWW..T",
            "T..WWWWW..##..WWWWW..T",
            "T..WWWWW..##..WWWWW..T",
            "T.........##.........T",
            "T.........##.........T",
            "T####################T",
            "TP##################PT",
            "T####################T",
            "T.........##.........T",
            "T.........##..SSSSSS.T",
            "T.AAAAA...##..SSSSSS.T",
            "T.AAAAA...##..SSSSSS.T",
            "T.........PP.........T",
            "TTTTTTTTTTTTTTTTTTTTTT",
        },
        6, {
            { 10,  1, MAP_UNIVERSIDAD,  9, 12, 0 },
            { 11,  1, MAP_UNIVERSIDAD, 10, 12, 0 },
            { 20,  8, MAP_BARRIO,       2,  7, 0 },
            {  1,  8, MAP_IGLESIA,     16,  7, 0 },
            { 10, 14, MAP_CAOS,        10,  2, 5 },
            { 11, 14, MAP_CAOS,        10,  2, 5 },
        },
        4, {
            { "Cobrador",     12,  6, COL_GOLD,      0, ACT_NONE,          DLG_COBRADOR,      AST_GUAGUA },
            { "Doña Emp.",     5,  5, COL_ROBE_RED,  0, ACT_GIVE_EMPANADA, DLG_DONA,          AST_HABICHUELAS },
            { "Niño Play",    16, 11, COL_ROBE_BLU,  0, ACT_NONE,          DLG_NINOS_PLAY,    AST_PLAY },
            { "Cuaderno (*)",  3, 11, COL_GOLD_BRIGHT,1,ACT_NONE,          DLG_NOTA_NARRADOR, AST_NARRADOR },
        }
    },
    [MAP_UNIVERSIDAD] = {
        "Universidad Historia", "Capítulo 1", THEME_BARRIO, &g_splash_revelacion,
        20, 14, 9, 12, 0, { EN_SOMBRA, EN_SOMBRA },
        {
            "WWWWWWWWWWWWWWWWWWWW",
            "WFFFFFFFFFFFFFFFFFFW",
            "WFFFFFFFFFFFFFFFFFFW",
            "WFFFFFFFFFFFFFFFFFFW",
            "WFFCCFFCCFFCCFFCCFFW",
            "WFFFFFFFFFFFFFFFFFFW",
            "WFFFFFFFFFFFFFFFFFFW",
            "WFFCCFFCCFFCCFFCCFFW",
            "WFFFFFFFFFFFFFFFFFFW",
            "WFFFFFFFFFFFFFFFFFFW",
            "W.......####.......W",
            "W.......####.......W",
            "W.......####.......W",
            "WWWWWWWWWPPWWWWWWWWW",
        },
        2, {
            {  9, 13, MAP_MELLA, 10, 2, 0 },
            { 10, 13, MAP_MELLA, 11, 2, 0 },
        },
        3, {
            { "Profesora",   10,  2, COL_ROBE_BLU,    0, ACT_UNI_CLASS,   DLG_PROFESORA, AST_NONE },
            { "Patio Trueno",10, 10, COL_GOLD_BRIGHT, 1, ACT_UNI_THUNDER, DLG_TRUENO,    AST_NONE },
            { "Borrador (*)",17,  2, COL_GOLD_BRIGHT, 1, ACT_FIND_NINI,   DLG_NOTA_NINI, AST_NINI },
        }
    },
    [MAP_BARRIO] = {
        "Barrio y Hab. Laura", "Capítulo 2 - Grieta", THEME_BARRIO, &g_splash_sellos,
        20, 14, 2, 7, 6, { EN_SOMBRA, EN_SOMBRA },
        {
            "TTTTTTTTTTTTTTTTTTTT",
            "T..................T",
            "T.........WWWWWWW..T",
            "T.........WFFFFFW..T",
            "T.........WFFFCCW..T",
            "T.........WFFFFFW..T",
            "T#########WFFFFFW.#T",
            "TP#########FFFFFW.#T",
            "T.........WFFFFFW..T",
            "T.........WFFFFFW..T",
            "T.........WWWWWWW..T",
            "T..................T",
            "T..................T",
            "TTTTTTTTTTTTTTTTTTTT",
        },
        1, {
            { 1, 7, MAP_MELLA, 19, 8, 0 },
        },
        3, {
            { "Samuel",      6, 5, COL_SAMUEL_COAT, 0, ACT_MEET_SAMUEL,   DLG_SAMUEL, AST_SAMUEL },
            { "Espejo",     13, 3, COL_ANGEL_GLOW,  1, ACT_FIGHT_SOMBRA,  DLG_ESPEJO, AST_NONE },
            { "Abanico (*)",15, 8, COL_GRAY_L,      1, ACT_ASTERISK_ONLY, DLG_NONE,   AST_GRIETA },
        }
    },
    [MAP_IGLESIA] = {
        "Iglesia de Barrio", "Capítulo 3 - Sueños", THEME_SACRED, &g_splash_sellos,
        18, 14, 16, 7, 0, { EN_SOMBRA, EN_SOMBRA },
        {
            "WWWWWWWWPPWWWWWWWW",
            "WFFFFFFF##FFFFFFFW",
            "WFFFFFFF##FFFFFFFW",
            "WFFFFFFF##FFFFFFFW",
            "WFFFFFFF##FFFFFFFW",
            "WFFCCCFF##FFCCCFFW",
            "WFFFFFFF##FFFFFFFW",
            "WFFFFFFF##FFFFFFFP",
            "WFFCCCFF##FFCCCFFW",
            "WFFFFFFF##FFFFFFFW",
            "WFFFFFFF##FFFFFFFW",
            "WFFCCCFF##FFCCCFFW",
            "WFFFFFFF##FFFFFFFW",
            "WWWWWWWWWWWWWWWWWW",
        },
        3, {
            { 17, 7, MAP_MELLA, 2,  8, 0 },
            {  8, 1, MAP_CASA,  9, 12, 0 },
            {  9, 1, MAP_CASA,  9, 12, 0 },
        },
        2, {
            { "Jonás",      9, 3, COL_JONAS_COAT,  0, ACT_MEET_JONAS, DLG_JONAS, AST_JONAS },
            { "Orar (*)",   3, 2, COL_GOLD_BRIGHT, 1, ACT_REST_HEAL,  DLG_NONE,  AST_JONAS },
        }
    },
    [MAP_CASA] = {
        "Casa de los Siete", "Capítulo 4 - Sellos", THEME_SACRED, &g_splash_sellos,
        19, 14, 9, 12, 7, { EN_ESPIRAL, EN_SOMBRA },
        {
            "WWWWWWWWWWWWWWWWWWW",
            "WFFFFFFFFFFFFFFFFFW",
            "WFFFFFFFFFFFFFFFFFW",
            "WFFRFFFFFFFFFFFFFFW",
            "WFFFFFFFFFFFFFRFFFW",
            "WFFFFFFFFFFFFFFFFFW",
            "WFFFFFFFFFFFFFFFFFW",
            "WFFFFFFFFFFFFFFFFFW",
            "WFFFFFFFFFFFFFFFFFW",
            "WFFFRFFFFFFFFFRFFFW",
            "WFFFFFFFFFFFFFFFFFW",
            "WFFFFFFFFFFFFFFFFFW",
            "WFFFFFFFFFFFFFFFFFW",
            "WWWWWWWWWPWWWWWWWWW",
        },
        1, {
            { 9, 13, MAP_IGLESIA, 8, 2, 0 },
        },
        3, {
            { "Anciana",     6, 5, COL_GRAY_L,    0, ACT_FIGHT_JINETES, DLG_CASA_SIETE, AST_NONE },
            { "Embarazada", 12, 5, COL_ROBE_RED,  0, ACT_ASTERISK_ONLY, DLG_NONE,       AST_MARCA },
            { "Joven (*)",  14, 8, COL_TERRACOTTA,0, ACT_ASTERISK_ONLY, DLG_NONE,       AST_SIETE },
        }
    },
    [MAP_CAOS] = {
        "Distrito del Caos", "Acto V - Arrebato", THEME_BABEL, &g_splash_babel,
        22, 16, 10, 2, 10, { EN_BANDA, EN_DRON_BABEL },
        {
            "WWWWWWWWWWWWWWWWWWWWWW",
            "W.........PP.........W",
            "W..WWWW...##..WWWWW..W",
            "W..WWWW...##..WWWWW..W",
            "W...R.....##.........W",
            "W.........##...R.....W",
            "W.........##.........W",
            "W####################W",
            "W####################W",
            "W####################W",
            "W.........##.........W",
            "W.........##.....R...W",
            "W.....R...##.........W",
            "W.........##.........W",
            "W.........PP.........W",
            "WWWWWWWWWWWWWWWWWWWWWW",
        },
        3, {
            { 10,  1, MAP_MELLA,   10, 13, 0 },
            { 10, 14, MAP_CRISTAL, 10,  2, 0 },
            { 11, 14, MAP_CRISTAL, 10,  2, 0 },
        },
        3, {
            { "Ropas 144k",   4,  5, COL_GOLD_BRIGHT,  1, ACT_SEE_RAPTURE,    DLG_ARREBATO, AST_ARREBATO },
            { "Daniel",      16,  7, COL_DANIEL_COAT,  0, ACT_MEET_DANIEL,    DLG_DANIEL,   AST_NONE },
            { "Op. Babel",   10, 12, COL_BABEL_NEON,   1, ACT_FIGHT_OPERADOR, DLG_NONE,     AST_CHIP_BABEL },
        }
    },
    [MAP_CRISTAL] = {
        "Ciudad de Cristal", "Acto VI - Dimitri", THEME_BABEL, &g_splash_babel,
        20, 15, 10, 2, 9, { EN_DRON_BABEL, EN_BANDA },
        {
            "WWWWWWWWWWWWWWWWWWWW",
            "WGGGGGGGPPGGGGGGGGGW",
            "WGGGGGGG####GGGGGGGW",
            "WGGGGGGG####GGGGGGGW",
            "WGGGGGGG####GGGGGGGW",
            "WGGWWWGG####GGWWWGGW",
            "WGGWWWGG####GGWWWGGW",
            "WGGWWWGG####GGWWWGGW",
            "WGGGGGGG####GGGGGGGW",
            "WGGGGGGG####GGGGGGGW",
            "WGGGGGGG####GGGGGGGW",
            "WGGGGGGG####GGGGGGGW",
            "WGGGGGGG####GGGGGGGW",
            "WGGGGGGGPPGGGGGGGGGW",
            "WWWWWWWWWWWWWWWWWWWW",
        },
        2, {
            { 10,  1, MAP_CAOS,     10, 13, 0 },
            { 10, 13, MAP_DESIERTO, 10,  2, 0 },
        },
        2, {
            { "Dimitri",   10, 9, COL_BABEL_NEON,  0, ACT_FIGHT_DIMITRI, DLG_DIMITRI, AST_NONE },
            { "Terminal",   4, 9, COL_GOLD_BRIGHT, 1, ACT_REST_HEAL,     DLG_NONE,    AST_CHIP_BABEL },
        }
    },
    [MAP_DESIERTO] = {
        "Desierto de Ojos", "Acto VII - Espera", THEME_DESERT, &g_splash_sellos,
        22, 16, 10, 2, 8, { EN_ESPIRAL, EN_DRON_BABEL },
        {
            "WWWWWWWWWWWWWWWWWWWWWW",
            "WSSSSSSSSPPSSSSSSSSSSW",
            "WSSSSSSSS####SSSSSSSSW",
            "WSSSSSSSS####SSSSSSSSW",
            "WSSSSSSSS####SSSSSSSSW",
            "WSSSSSSSS####SSSSSSSSW",
            "WSSSSSSSS####SSSSSSSSW",
            "WSSSSSSSS####SSSSSSSSW",
            "WSSSWWSWW####SSSSSSSSW",
            "WSSSFFFFF####SSSSSSSSW",
            "WSSSFFFFF####SSSSSSSSW",
            "WSSSFFFFF####SSSSSSSSW",
            "WSSSSSSSS####SSSSSSSSW",
            "WSSSSSSSS####SSSSSSSSW",
            "WSSSSSSSS####SSSSSSSSW",
            "WWWWWWWWWWWWWWWWWWWWWW",
        },
        1, {
            { 10, 1, MAP_CRISTAL, 10, 12, 0 },
        },
        3, {
            { "Elías/Mois.", 16,  5, COL_GOLD_BRIGHT, 1, ACT_SEE_PROPHETS, DLG_ELIAS_MOISES, AST_PROFETAS },
            { "Cuna Niño",    6, 10, COL_ANGEL_GLOW,  1, ACT_FIGHT_BESTIA, DLG_UNICO_NINO,   AST_UNICO_NINO },
            { "Fogata",      10, 11, COL_FIRE_O,      1, ACT_REST_HEAL,    DLG_NONE,         AST_NONE },
        }
    },
};
