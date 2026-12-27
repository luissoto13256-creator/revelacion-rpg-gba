#!/usr/bin/env python3
"""
Converts Revelación RPG artwork into native GBA Mode 4 (8bpp paletted, BGR555)
C data arrays:
  - 3 full-screen 240x160 splash screens (256 colors each)
  - 14 speaker portraits at 44x44 (59 colors + 1 border/bg color, loaded into
    palette slots 196..255 at runtime so zero clash with UI/world!)
Outputs:
  include/assets_data.h
  src/assets_data.c
"""
import os
from PIL import Image, ImageOps, ImageEnhance

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC_DIR = os.path.join(ROOT, "assets_src")
OUT_H = os.path.join(ROOT, "include", "assets_data.h")
OUT_C = os.path.join(ROOT, "src", "assets_data.c")

SPLASHES = [
    ("splash_revelacion", "splash_revelacion.jpg"),
    ("splash_sellos",     "splash_sellos.jpg"),
    ("splash_babel",      "splash_babel.jpg"),
]

PORTRAITS = [
    ("PORTRAIT_LAURA",       "portrait_laura.jpg"),
    ("PORTRAIT_SAMUEL",      "portrait_samuel.jpg"),
    ("PORTRAIT_JONAS",       "portrait_jonas.jpg"),
    ("PORTRAIT_DANIEL",      "portrait_daniel.png"),
    ("PORTRAIT_DIMITRI",     "portrait_dimitri.jpg"),
    ("PORTRAIT_BESTIA",      "portrait_dimitri_beast.png"),
    ("PORTRAIT_ANGEL",       "portrait_angel.png"),
    ("PORTRAIT_NARRADOR",    "portrait_narrador.png"),
    ("PORTRAIT_PROFESORA",   "portrait_profesora.png"),
    ("PORTRAIT_DONA",        "portrait_dona.png"),
    ("PORTRAIT_ANCIANA",     "portrait_anciana.png"),
    ("PORTRAIT_EMBARAZADA",  "portrait_embarazada.png"),
    ("PORTRAIT_JOVEN",       "portrait_joven.png"),
    ("PORTRAIT_PROFETA",     "portrait_profeta.png"),
]

PORTRAIT_SIZE = 44
PORTRAIT_PAL_START = 196
PORTRAIT_PAL_COUNT = 59  # 196 = dark ink backdrop, 197..255 = 59 colors


def rgb_to_bgr555(r: int, g: int, b: int) -> int:
    return ((r >> 3) & 0x1F) | (((g >> 3) & 0x1F) << 5) | (((b >> 3) & 0x1F) << 10)


def load_rgb(path: str, bg=(34, 24, 20)) -> Image.Image:
    im = Image.open(path)
    if im.mode in ("RGBA", "LA") or (im.mode == "P" and "transparency" in im.info):
        rgba = im.convert("RGBA")
        canvas = Image.new("RGBA", rgba.size, (*bg, 255))
        canvas.alpha_composite(rgba)
        return canvas.convert("RGB")
    return im.convert("RGB")


def fmt_u16_array(vals, per_line=12):
    lines = []
    for i in range(0, len(vals), per_line):
        chunk = ", ".join(f"0x{v:04X}" for v in vals[i:i + per_line])
        lines.append("    " + chunk)
    return ",\n".join(lines)


def fmt_u8_array(vals, per_line=20):
    lines = []
    for i in range(0, len(vals), per_line):
        chunk = ", ".join(f"{v:3d}" for v in vals[i:i + per_line])
        lines.append("    " + chunk)
    return ",\n".join(lines)


def convert_splash(filename: str):
    path = os.path.join(SRC_DIR, filename)
    im = load_rgb(path, bg=(20, 14, 12))
    im = ImageOps.fit(im, (240, 160), method=Image.Resampling.LANCZOS, centering=(0.5, 0.42))
    im = ImageEnhance.Contrast(im).enhance(1.08)
    im = ImageEnhance.Color(im).enhance(1.08)
    q = im.quantize(colors=256, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.FLOYDSTEINBERG)
    raw_pal = q.getpalette()[:256 * 3]
    pal = [rgb_to_bgr555(raw_pal[i * 3], raw_pal[i * 3 + 1], raw_pal[i * 3 + 2]) for i in range(256)]
    px = list(q.getdata())
    return pal, px


def convert_portrait(filename: str):
    path = os.path.join(SRC_DIR, filename)
    im = load_rgb(path, bg=(38, 28, 22))
    # Crop slightly top-biased to frame faces cleanly
    im = ImageOps.fit(im, (PORTRAIT_SIZE, PORTRAIT_SIZE), method=Image.Resampling.LANCZOS, centering=(0.5, 0.28))
    im = ImageEnhance.Contrast(im).enhance(1.10)
    im = ImageEnhance.Sharpness(im).enhance(1.15)
    q = im.quantize(colors=PORTRAIT_PAL_COUNT, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.FLOYDSTEINBERG)
    raw_pal = q.getpalette()[:PORTRAIT_PAL_COUNT * 3]
    pal = [rgb_to_bgr555(raw_pal[i * 3], raw_pal[i * 3 + 1], raw_pal[i * 3 + 2]) for i in range(PORTRAIT_PAL_COUNT)]
    # Offset pixel indices so they map directly into palette slot 197..255
    px = [p + (PORTRAIT_PAL_START + 1) for p in q.getdata()]
    return pal, px


def main():
    h_lines = [
        "#ifndef ASSETS_DATA_H",
        "#define ASSETS_DATA_H",
        "",
        "#include <stdint.h>",
        "",
        f"#define PORTRAIT_SIZE {PORTRAIT_SIZE}",
        f"#define PORTRAIT_PAL_START {PORTRAIT_PAL_START}",
        f"#define PORTRAIT_PAL_COUNT {PORTRAIT_PAL_COUNT}",
        "",
        "typedef enum {",
    ]
    for enum_name, _ in PORTRAITS:
        h_lines.append(f"    {enum_name},")
    h_lines.extend([
        "    PORTRAIT_COUNT,",
        "    PORTRAIT_NONE = 255",
        "} PortraitId;",
        "",
        "typedef struct {",
        "    const uint16_t *pal;",
        "    const uint8_t  *pixels;",
        "} GbaSplash;",
        "",
        "typedef struct {",
        "    const uint16_t *pal;",
        "    const uint8_t  *pixels;",
        "} GbaPortrait;",
        "",
    ])
    for name, _ in SPLASHES:
        h_lines.append(f"extern const GbaSplash g_{name};")
    h_lines.extend([
        "",
        "extern const GbaPortrait g_portraits[PORTRAIT_COUNT];",
        "",
        "#endif /* ASSETS_DATA_H */",
        "",
    ])

    c_lines = [
        '#include "assets_data.h"',
        "",
    ]

    for name, fname in SPLASHES:
        print(f"Converting splash: {fname} -> 240x160 (256 colors)")
        pal, px = convert_splash(fname)
        c_lines.append(f"static const uint16_t {name}_pal[256] __attribute__((aligned(4))) = {{")
        c_lines.append(fmt_u16_array(pal))
        c_lines.append("};")
        c_lines.append(f"static const uint8_t {name}_px[240 * 160] __attribute__((aligned(4))) = {{")
        c_lines.append(fmt_u8_array(px))
        c_lines.append("};")
        c_lines.append(f"const GbaSplash g_{name} = {{ {name}_pal, {name}_px }};")
        c_lines.append("")

    for idx, (enum_name, fname) in enumerate(PORTRAITS):
        sname = enum_name.lower()
        print(f"Converting portrait: {fname} -> {PORTRAIT_SIZE}x{PORTRAIT_SIZE} ({PORTRAIT_PAL_COUNT} colors)")
        pal, px = convert_portrait(fname)
        c_lines.append(f"static const uint16_t {sname}_pal[{PORTRAIT_PAL_COUNT}] __attribute__((aligned(4))) = {{")
        c_lines.append(fmt_u16_array(pal))
        c_lines.append("};")
        c_lines.append(f"static const uint8_t {sname}_px[{PORTRAIT_SIZE} * {PORTRAIT_SIZE}] __attribute__((aligned(4))) = {{")
        c_lines.append(fmt_u8_array(px))
        c_lines.append("};")
        c_lines.append("")

    c_lines.append("const GbaPortrait g_portraits[PORTRAIT_COUNT] = {")
    for enum_name, _ in PORTRAITS:
        sname = enum_name.lower()
        c_lines.append(f"    [{enum_name}] = {{ {sname}_pal, {sname}_px }},")
    c_lines.append("};")
    c_lines.append("")

    with open(OUT_H, "w", encoding="utf-8") as f:
        f.write("\n".join(h_lines))
    with open(OUT_C, "w", encoding="utf-8") as f:
        f.write("\n".join(c_lines))

    print(f"Done! Wrote {OUT_H} and {OUT_C}")


if __name__ == "__main__":
    main()
