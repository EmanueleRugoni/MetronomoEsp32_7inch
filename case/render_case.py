#!/usr/bin/env python3
# Anteprime del case (matplotlib, nessuna scheda grafica richiesta)
import math, pathlib, numpy as np
import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d.art3d import Poly3DCollection
import build_case as bc
from build_case import box

OUT = pathlib.Path(__file__).resolve().parent / "preview"; OUT.mkdir(exist_ok=True)

def tri(m):
    g = m.to_mesh(); v = np.array(g.vert_properties)[:, :3]; f = np.array(g.tri_verts)
    return v, f

def xf(v, R=np.eye(3), t=(0, 0, 0)):
    return v @ np.array(R).T + np.array(t)

from zbuf import render
from PIL import ImageDraw, ImageFont
FONT = ImageFont.truetype("/usr/share/fonts/truetype/freefont/FreeSansBold.ttf", 30)

def W(v):              # case (x, y su, z retro) -> mondo (x, y profondità, z su)
    return np.c_[v[:, 0], v[:, 2], v[:, 1]]

def scene(items, name, elev, azim, title, size=(1400, 1000)):
    its = [(W(v), f, matplotlib.colors.to_rgb(c)) for v, f, c, a in items]
    im = render(its, elev, azim, W=size[0], H=size[1])
    ImageDraw.Draw(im).text((30, 22), title, font=FONT, fill=(40, 40, 40))
    im.save(OUT / name); print("ok", name)

# ---------------- pezzi in coordinate del case ----------------
A = tri(bc.part_A()); B = tri(bc.part_B())
Cv, Cf = tri(bc.part_C()); Cv = xf(Cv, t=(bc.MCX, bc.HINGE_Y, bc.DEPTH))
HINGE_Z_LOCAL = 5 + bc.HINGE
Dv, Df = tri(bc.part_D())
Rx = [[1, 0, 0], [0, 0, 1], [0, -1, 0]]                 # z locale -> y del case
tongue_hole = 20 + 8 + 19
Dv = xf(Dv, Rx, (bc.MCX, bc.HINGE_Y - tongue_hole, bc.DEPTH + HINGE_Z_LOCAL))
Ev, Ef = tri(bc.part_E())
Ry = [[0, 0, 1], [0, 1, 0], [-1, 0, 0]]                 # asse z locale -> asse x del case
Ev = xf(Ev, Ry, (bc.MCX + bc.LUG_GAP / 2 + bc.LUG_T + 0.5, bc.HINGE_Y, bc.DEPTH + HINGE_Z_LOCAL))
pole = tri(bc.cyl_z(0, 0, 0, 16, 90)); Pv = xf(pole[0], Rx, (bc.MCX, bc.HINGE_Y - tongue_hole - 88, bc.DEPTH + HINGE_Z_LOCAL)); Pf = pole[1]

lcx = bc.PCB_X0 + bc.PCB_W / 2; lcy = bc.PCB_Y0 + bc.PCB_H / 2
PCB = tri(box(bc.PCB_X0, bc.PCB_Y0, bc.Z_PCB_F, bc.PCB_W, bc.PCB_H, bc.PCB_T))
LCD = tri(box(lcx - bc.LCD_W / 2, lcy - bc.LCD_H / 2, bc.FT, bc.LCD_W, bc.LCD_H, bc.LCD_T))
SCR = tri(box(lcx - bc.WIN_W / 2 + 1, lcy - bc.WIN_H / 2 + 1, 0.9, bc.WIN_W - 2, bc.WIN_H - 2, 0.2))
SPK = tri(box(bc.SPK_X - bc.SPK_W / 2, bc.CHIN / 2 - bc.SPK_H / 2, bc.FT, bc.SPK_W, bc.SPK_H, bc.SPK_D))
DAC = tri(box(bc.DAC_X - bc.DAC_W / 2, 1.0, bc.Z_BACK_IN - 1.6, bc.DAC_W, bc.DAC_L, 1.6))
JACK = tri(box(bc.DAC_X - 3.5, 1.0, bc.Z_BACK_IN - 1.6 - 5.5, 7, 12, 5.5))
SNF = tri(box(bc.PCB_X0 + bc.TF_X - 13, bc.PCB_Y0 - 32, bc.Z_SPLIT + 0.4, 26, 40, 1.2))

RED, DARK, GREEN, PURP = "#c8372d", "#2b2b30", "#2e7d32", "#7b3fa0"
CASE = "#3a3f4b"; CASE2 = "#4a5060"; ACC = "#ff962a"

# 1) fronte 3/4
scene([(*A, CASE, 1), (*B, CASE2, 1), (Cv, Cf, CASE, 1), (Dv, Df, ACC, 1), (Ev, Ef, ACC, 1),
       (*SCR, "#1d2b44", 1)], "01_fronte.png", 14, -28, "Case montato - vista frontale")
# 2) retro 3/4 con asta
scene([(*A, CASE, 1), (*B, CASE2, 1), (Cv, Cf, CASE, 1), (Dv, Df, ACC, 1), (Ev, Ef, ACC, 1), (Pv, Pf, "#9aa0a6", 1)],
      "02_retro_asta.png", 14, 150, "Retro: piastra, snodo inclinabile e asta microfonica (5/8\")")
# 3) interno: frontale + componenti (senza retro)
scene([(*A, CASE, 1), (*LCD, DARK, 1), (*PCB, GREEN, 1), (*SPK, "#111", 1), (*SNF, RED, 1)],
      "03_interno_frontale.png", 28, 200, "Interno del frontale: schermo, PCB, altoparlante, sniffer microSD")
# 4) interno retro con DAC
scene([(*B, CASE2, 1), (*DAC, PURP, 1), (*JACK, "#222", 1)], "04_interno_retro.png", 30, -18,
      "Interno del retro: guide del DAC (jack verso il basso), perni, torrette viti")
# 5) esploso
off = lambda v, dz: v + np.array([0, 0, dz])
scene([(*A, CASE, 1), (off(LCD[0], 0), LCD[1], DARK, 1), (off(PCB[0], 0), PCB[1], GREEN, 1), (off(SPK[0], 0), SPK[1], "#111", 1),
       (off(B[0], 45), B[1], CASE2, 1), (off(DAC[0], 45), DAC[1], PURP, 1), (off(Cv, 85), Cf, CASE, 1),
       (off(Dv, 120), Df, ACC, 1), (off(Ev, 135), Ef, ACC, 1)],
      "05_esploso.png", 12, -62, "Vista esplosa: frontale, pannello, retro, piastra, snodo, pomello", size=(1600, 1000))
