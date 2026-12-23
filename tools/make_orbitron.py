# Genera src/orbitron_fonts.h (font GFX 1 bit, ASCII 32..126) dal TTF Orbitron (OFL, Google Fonts).
# Uso: python make_orbitron.py DIR   (DIR contiene Orbitron-500.ttf e Orbitron-800.ttf, istanze statiche ricavate dal TTF variabile
#      con: fonttools varLib.instancer Orbitron.ttf wght=500 -o Orbitron-500.ttf ; serve freetype-py)
import sys, freetype
ttf = sys.argv[1]
FONTS = [  # nome, pixel, peso
    ("ORB_S", 14, 500), ("ORB_SB", 14, 800), ("ORB_M", 19, 500), ("ORB_MB", 19, 800), ("ORB_L", 28, 800), ("ORB_XL", 44, 800),
    ("ORB_SB20", 17, 800), ("ORB_MB20", 23, 800), ("ORB_L20", 34, 800),   # +20% (BPM -5/-1/+1/+5, START, CONFIGURAZIONE, LIVE)
]
if len(sys.argv) > 2:   # prova: sovrascrive le dimensioni  nome=px,peso ...
    d = {a.split('=')[0]: a.split('=')[1].split(',') for a in sys.argv[2:]}
    FONTS = [(n, int(d[n][0]), int(d[n][1])) if n in d else (n, p, w) for n, p, w in FONTS]
out = ["#pragma once", "// Generato da tools/make_orbitron.py - font Orbitron (SIL Open Font License 1.1)", "#include <LovyanGFX.hpp>", ""]
for name, px, wght in FONTS:
    face = freetype.Face(f"{ttf}/Orbitron-{wght}.ttf")
    face.set_pixel_sizes(0, px)
    bm = bytearray(); glyphs = []
    bits = 0; nb = 0
    def pushbit(b):
        global bits, nb
        bits = (bits << 1) | b; nb += 1
        if nb == 8: bm.append(bits); bits = 0; nb = 0
    for c in range(32, 127):
        face.load_char(chr(c), freetype.FT_LOAD_RENDER)
        g = face.glyph; b = g.bitmap
        off = len(bm)
        for y in range(b.rows):
            for x in range(b.width):
                pushbit(1 if b.buffer[y * b.pitch + x] >= 110 else 0)
        if nb: bm.append(bits << (8 - nb)); bits = 0; nb = 0     # ogni glifo parte da un byte
        glyphs.append((off, b.width, b.rows, int(round(g.advance.x / 64)), g.bitmap_left, -g.bitmap_top))
    asc = face.size.ascender / 64; desc = -face.size.descender / 64
    yadv = int(round(face.size.height / 64))
    out.append(f"const uint8_t {name}_bm[] = {{" + ",".join(str(v) for v in bm) + "};")
    out.append(f"const lgfx::GFXglyph {name}_gl[] = {{" + ",".join("{%d,%d,%d,%d,%d,%d}" % gg for gg in glyphs) + "};")
    out.append(f"lgfx::GFXfont {name}((uint8_t*){name}_bm, (lgfx::GFXglyph*){name}_gl, 32, 126, {yadv});")
    out.append("")
    print(name, px, wght, "bytes", len(bm), "yAdv", yadv)
open(__file__.replace("tools/make_orbitron.py", "src/orbitron_fonts.h").replace("tools\\make_orbitron.py", "src\\orbitron_fonts.h"), "w").write("\n".join(out) + "\n")
