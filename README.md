# Revelación: Un Apocalipsis Dominicano — Port Nativo GBA

Port nativo para **Game Boy Advance (GBA)** del RPG **«Revelación: Un Apocalipsis Dominicano»** de **Luis Soto**, basado en el repositorio original [`luissoto13256-creator/revelacion-rpg`](https://github.com/luissoto13256-creator/revelacion-rpg).

Compilado en **C bare-metal (ARM7TDMI / Thumb)** con gráfico nativo **Mode 4 (240×160, 256 colores con doble búfer sin parpadeo)**, retratos dinámicos de **59 colores**, audio procedural por hardware **PSG**, y guardado real en **SRAM**.

## Descargar ROM lista para jugar

- **Archivo directo en el repositorio:** [`rom/revelacion-rpg.gba`](rom/revelacion-rpg.gba) (`1024 KB`)
- **Título interno:** `REVELACION` · **Código:** `BRVE` · **Maker:** `LS`
- **Checksum de cabecera:** válido y parcheado con el logo oficial de Nintendo para arranque en emuladores y hardware real (flashcarts).

### Emuladores compatibles

- **PC / Mac / Linux:** [mGBA](https://mgba.io/), VisualBoyAdvance-M, RetroArch (core `mgba`)
- **iOS:** Delta, RetroArch
- **Android:** Pizza Boy A, My Boy!, RetroArch
- **Consola real:** EZ-Flash Omega / EverDrive-GBA Mini

## Controles

| Botón GBA | Acción |
| --- | --- |
| **Cruceta (D-Pad)** | Moverse por el mapa / navegar menús y combate |
| **A** | Hablar, interactuar, confirmar, avanzar diálogo |
| **B** | Abrir/cerrar Menú de pausa o volver atrás |
| **START** | Abrir Menú (Grupo, Objetos, Notas `*`, Logros, Mapa, Guardar) |
| **L / SELECT** | Abrir nota **Asterisco (`*`)** durante diálogos |
| **L** (en combate) | Cambiar objetivo enemigo |
| **R** | Silenciar / activar música y efectos |

## Características incluidas

- **Pantalla de título y transiciones (*splash art*)** convertidas a 240×160 / 256 colores desde el arte original.
- **8 zonas interconectadas** con tiles 16×16 pixel-art:
  1. Parada Mella & Charles
  2. Universidad & Aula de Historia
  3. Barrio & Habitación de Laura
  4. Pequeña Iglesia de Barrio
  5. Casa Abandonada de los Siete
  6. Distrito del Caos & Chip Babel
  7. Ciudad de Cristal de Dimitri
  8. Desierto de Dunas y Ojos
- **14 retratos ilustrados** (44×44, paleta dinámica dedicada de 59 colores por personaje sin conflicto con el mapa ni la interfaz).
- **Fuente bitmap UTF-8 en español** con tildes y signos (`á é í ó ú ñ Ñ ¿ ¡ « » “ ” …`).
- **Sistema de combate por turnos** con 4 héroes (**Laura**, **Samuel**, **Jonás**, **Daniel**), habilidades, objetos culturales, oración, encuentros aleatorios y **7 jefes** (incluyendo la resurrección al tercer día de **La Bestia de Un Solo Ojo**).
- **18 Asteriscos de la Historia** y **22 Logros desbloqueables**.
- **Audio procedural PSG** (6 temas adaptativos + 10 efectos de sonido).
- **Guardado persistente en SRAM** con verificación de firma y checksum FNV-1a.

## Compilar desde el código fuente

No requiere devkitPro; solo necesitas `gcc-arm-none-eabi`, `binutils-arm-none-eabi` y `python3` (con `Pillow` si regeneras el arte).

```bash
# Ubuntu / Debian
sudo apt-get install gcc-arm-none-eabi binutils-arm-none-eabi python3 python3-pil

# Compilar ROM
make clean && make

# (Opcional) Regenerar assets desde assets_src/
python3 tools/convert_assets.py && make
```

La ROM generada quedará en `rom/revelacion-rpg.gba`.

## Créditos

- **Obra original, guion e historia:** Luis Soto (dedicado con cariño a Nini).
- **Repositorio original web/Android:** [`revelacion-rpg`](https://github.com/luissoto13256-creator/revelacion-rpg).
