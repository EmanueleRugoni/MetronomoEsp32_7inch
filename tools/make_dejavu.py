# Genera src/dejavu_fonts.h (font GFX 1 bit, ASCII 32..126) da DejaVu Sans e DejaVu Sans Bold (licenza libera Bitstream Vera/DejaVu).
# Uso: python make_dejavu.py CARTELLA_TTF   (contiene DejaVuSans.ttf e DejaVuSans-Bold.ttf; serve freetype-py)
import sys, pathlib, freetype
ttf = pathlib.Path(sys.argv[1])
# Misure base (px): testi secondari (S, SB) min 16; primari (M, MB, L, XL) max 22; poi 3 serie in scala: 100%, 120%, 130%
BASE = [("S", 16, 0), ("SB", 16, 1), ("M", 20, 0), ("MB", 20, 1), ("L", 22, 1), ("XL", 22, 1),
        ("SB20", 18, 1), ("MB20", 22, 1), ("L20", 22, 1)]     # pulsanti BPM, START, CONFIGURAZIONE, LIVE
SCALES = [("", 1.0), ("_120", 1.2), ("_130", 1.3)]
FONTS = [("DJV_" + n + suf, int(round(px * k)), bold) for suf, k in SCALES for n, px, bold in BASE]
out = ["#pragma once", "// Generato da tools/make_dejavu.py - font DejaVu Sans (licenza libera)", "#include <LovyanGFX.hpp>", ""]
for name, px, bold in FONTS:
    face = freetype.Face(str(ttf / ("DejaVuSans-Bold.ttf" if bold else "DejaVuSans.ttf")))
    face.set_pixel_sizes(0, px)
    bm = bytearray(); glyphs = []; bits = 0; nb = 0
    for c in range(32, 127):
        face.load_char(chr(c), freetype.FT_LOAD_RENDER)
        g = face.glyph; b = g.bitmap
        off = len(bm)
        for y in range(b.rows):
            for x in range(b.width):
                bits = (bits << 1) | (1 if b.buffer[y * b.pitch + x] >= 110 else 0); nb += 1
                if nb == 8: bm.append(bits); bits = 0; nb = 0
        if nb: bm.append(bits << (8 - nb)); bits = 0; nb = 0     # ogni glifo parte da un byte
        glyphs.append((off, b.width, b.rows, int(round(g.advance.x / 64)), g.bitmap_left, -g.bitmap_top))
    yadv = int(round(face.size.height / 64))
    out.append(f"const uint8_t {name}_bm[] = {{" + ",".join(str(v) for v in bm) + "};")
    out.append(f"const lgfx::GFXglyph {name}_gl[] = {{" + ",".join("{%d,%d,%d,%d,%d,%d}" % gg for gg in glyphs) + "};")
    out.append(f"lgfx::GFXfont {name}((uint8_t*){name}_bm, (lgfx::GFXglyph*){name}_gl, 32, 126, {yadv});")
    out.append("")
    print(name, px, "bold" if bold else "", "bytes", len(bm), "yAdv", yadv)
out.append("// serie[scala][indice]: indici S, SB, M, MB, L, XL, SB20, MB20, L20;  scala 0 = 100%, 1 = 120%, 2 = 130%")
out.append("lgfx::GFXfont* const DJV_SETS[3][9] = {")
for suf, k in SCALES:
    out.append("  {" + ", ".join("&DJV_" + n + suf for n, px, bold in BASE) + "},")
out.append("};")
(pathlib.Path(__file__).resolve().parent.parent / "src" / "dejavu_fonts.h").write_text("\n".join(out) + "\n")
