#!/usr/bin/env python3
# =====================================================================
#  CASE METRONOMO - CrowPanel 7" (DIS08070H) + altoparlante + DAC PCM5102
#  + attacco per asta microfonica (filetto 5/8"-27, standard aste da palco)
#
#  Genera gli STL in case/stl/ :
#    A_frontale.stl      cornice frontale + "mento" con griglia altoparlante
#    B_posteriore.stl    guscio posteriore (DAC, passaggi USB-C e jack)
#    C_piastra_asta.stl  piastra con alette di snodo, si avvita al retro
#    D_snodo_5-8.stl     snodo con filetto femmina 5/8"-27 per l'asta
#    E_pomello_M6.stl    pomello con sede per dado M6 (blocca l'inclinazione)
#    T_prova_misure.stl  cornice sottile di prova (~45 min) per verificare le misure
#
#  Uso:  pip install manifold3d trimesh numpy  &&  python3 build_case.py
#  Tutte le misure sono in mm e si cambiano qui sotto.
#  Sistema di riferimento: vista FRONTALE, x verso destra, y verso l'alto,
#  z dal vetro (z=0) verso il retro.
# =====================================================================
import math, pathlib
import numpy as np
import trimesh
from manifold3d import Manifold, CrossSection, JoinType, set_circular_segments

set_circular_segments(64)
OUT = pathlib.Path(__file__).resolve().parent / "stl"
OUT.mkdir(exist_ok=True)

# ------------------------------- MISURE ------------------------------
# Pannello (dati Elecrow: scheda 181 x 104, area attiva 153.84 x 85.63)
PCB_W, PCB_H, PCB_T = 181.0, 104.0, 1.6
LCD_W, LCD_H = 165.0, 100.0          # modulo LCD+touch incollato sul PCB (da verificare)
LCD_T = 6.8                          # spessore vetro+LCD fino al PCB   <-- MISURA!
LCD_OFF_X, LCD_OFF_Y = 0.0, 0.0      # spostamento del LCD rispetto al centro del PCB
WIN_W, WIN_H = 156.0, 88.0           # finestra (area attiva + margine)
CLR = 0.5                            # gioco attorno al PCB
BACK_CLR = 12.0                      # spazio dietro al PCB (componenti alti ~9 mm)

# Involucro
WT = 2.4        # pareti laterali
FT = 2.0        # spessore frontale
BT = 2.4        # spessore retro
R_OUT = 6.0     # raggio spigoli esterni
CHIN = 42.0     # "mento" sotto lo schermo: altoparlante, DAC, sniffer microSD
TOPB = 8.0      # fascia sopra il PCB per le viti superiori

# Posizioni sul PCB in VISTA FRONTALE (misurate dalla foto del retro, ribaltate)
TF_X = 30.0            # centro slot microSD dal bordo sinistro del PCB
SPK_CONN_X = 136.0     # connettore SPK
USB_Y_FROM_TOP = 52.0  # USB-C sul lato sinistro, dal bordo superiore del PCB

# Altoparlante 3 W 8 ohm (corpo quadrato)                       <-- MISURA!
SPK_W, SPK_H, SPK_D = 32.0, 32.0, 17.0
SPK_GRILL_D = 26.0
SPK_X = 134.0          # centro altoparlante (x interna)

# DAC PCM5102 (Hailege, viola) in verticale, jack verso il basso   <-- MISURA!
DAC_W, DAC_L = 21.0, 32.5
DAC_X = 66.0           # centro DAC (x interna)

# Attacco asta
M6 = 6.5               # foro bullone M6
NUT_M6_AF = 10.2       # chiave dado M6 (+ gioco)
LUG_GAP = 20.4         # spazio tra le alette
LUG_T = 6.0
THREAD_MAJOR = 15.875  # 5/8"
THREAD_PITCH = 25.4 / 27
THREAD_CLR = 0.35      # gioco sul diametro del filetto stampato

# Viti di chiusura M3 (autofilettanti nel frontale)
M3_PILOT, M3_CLEAR, M3_HEAD, M3_HEAD_DEPTH = 2.6, 3.4, 6.2, 6.0

# ---------------------------- DERIVATE -------------------------------
IW = PCB_W + 2 * CLR                     # 182
IH = CHIN + PCB_H + 2 * CLR + TOPB       # 155
OW, OH = IW + 2 * WT, IH + 2 * WT
PCB_X0, PCB_Y0 = CLR, CHIN + CLR         # angolo PCB (coordinate interne)
Z_PCB_F = FT + LCD_T                     # faccia anteriore PCB
Z_SPLIT = Z_PCB_F + PCB_T                # piano di divisione A/B = retro PCB
Z_BACK_IN = Z_SPLIT + BACK_CLR           # faccia interna del retro
DEPTH = Z_BACK_IN + BT

# ------------------------------ AIUTI --------------------------------
def box(x, y, z, w, h, d):
    return Manifold.cube([w, h, d]).translate([x, y, z])

def rbox(x, y, z, w, h, d, r):
    cs = CrossSection.square([w - 2 * r, h - 2 * r]).translate([r, r]).offset(r, JoinType.Round)
    return Manifold.extrude(cs, d).translate([x, y, z])

def cyl_z(x, y, z, d, h):
    return Manifold.cylinder(h, d / 2).translate([x, y, z])

def cyl_y(x, y, z, d, h):      # asse lungo y, parte da y
    return Manifold.cylinder(h, d / 2).rotate([-90, 0, 0]).translate([x, y, z])

def cyl_x(x, y, z, d, h):      # asse lungo x, parte da x
    return Manifold.cylinder(h, d / 2).rotate([0, 90, 0]).translate([x, y, z])

def union(parts):
    out = parts[0]
    for p in parts[1:]:
        out = out + p
    return out

def save(m, name):
    mesh = m.to_mesh()
    t = trimesh.Trimesh(np.array(mesh.vert_properties)[:, :3], np.array(mesh.tri_verts), process=True)
    t.export(OUT / name)
    return t

# Interno: coordinate (0,0) = angolo inferiore sinistro della cavità interna.
outer = rbox(-WT, -WT, 0, OW, OH, DEPTH, R_OUT)

# posizioni viti di chiusura (2 in alto nella fascia, 2 in basso nel mento)
SCREWS = [(5.0, IH - TOPB / 2), (IW - 5.0, IH - TOPB / 2), (5.0, 5.0), (IW - 5.0, 5.0)]
BOSS_D = 7.0

# ============================ A: FRONTALE ============================
def part_A():
    a = outer ^ box(-50, -50, 0, 400, 400, Z_SPLIT)          # parte fino al piano di divisione
    # cavità del mento e della fascia superiore (dietro al frontale)
    a = a - box(0, 0, FT, IW, CHIN, 50)
    a = a - box(0, IH - TOPB, FT, IW, TOPB, 50)
    # sede LCD e sede PCB
    lcx = PCB_X0 + PCB_W / 2 + LCD_OFF_X
    lcy = PCB_Y0 + PCB_H / 2 + LCD_OFF_Y
    a = a - box(lcx - (LCD_W + 1) / 2, lcy - (LCD_H + 1) / 2, FT, LCD_W + 1, LCD_H + 1, 50)
    a = a - box(0, CHIN, Z_PCB_F, IW, PCB_H + 2 * CLR, 50)
    # finestra schermo con smusso a 45° verso l'esterno
    win = rbox(lcx - WIN_W / 2, lcy - WIN_H / 2, -1, WIN_W, WIN_H, 50, 1.5)
    cham = Manifold.hull(rbox(lcx - WIN_W / 2 - 1.2, lcy - WIN_H / 2 - 1.2, -0.01, WIN_W + 2.4, WIN_H + 2.4, 0.01, 2.5)
                         + rbox(lcx - WIN_W / 2, lcy - WIN_H / 2, 1.2, WIN_W, WIN_H, 0.01, 1.5))
    a = a - win - cham
    # griglia altoparlante (fori esagonali sfalsati)
    scy = CHIN / 2
    holes = []
    p = 3.4
    for j in range(-6, 7):
        for i in range(-6, 7):
            x = SPK_X + i * p + (p / 2 if j % 2 else 0)
            y = scy + j * p * 0.866
            if (x - SPK_X) ** 2 + (y - scy) ** 2 <= (SPK_GRILL_D / 2 - 1.2) ** 2:
                holes.append(cyl_z(x, y, -1, 2.4, FT + 2))
    a = a - union(holes)
    # cornice per l'altoparlante
    f_in_w, f_in_h = SPK_W + 1.2, SPK_H + 1.2
    frame = box(SPK_X - f_in_w / 2 - 1.6, scy - f_in_h / 2 - 1.6, FT, f_in_w + 3.2, f_in_h + 3.2, 6) \
        - box(SPK_X - f_in_w / 2, scy - f_in_h / 2, FT - 1, f_in_w, f_in_h, 10) \
        - box(SPK_X - 4, scy - f_in_h / 2 - 3, FT - 1, 8, 4, 10)          # passaggio cavo
    a = a + frame
    # torrette per le viti di chiusura
    for (x, y) in SCREWS:
        a = a + (cyl_z(x, y, FT, BOSS_D, Z_SPLIT - FT) - cyl_z(x, y, FT + 1.0, M3_PILOT, 50))
    # incavo USB-C sul lato sinistro (metà nel frontale, metà nel retro)
    usb_y = PCB_Y0 + PCB_H - USB_Y_FROM_TOP
    a = a - rbox(-WT - 1, usb_y - 7, Z_SPLIT - 2.6, WT + 2, 14, 10, 1.5)
    return a

# =========================== B: POSTERIORE ===========================
def part_B():
    b = outer ^ box(-50, -50, Z_SPLIT, 400, 400, 100)
    b = b - box(0, 0, Z_SPLIT - 1, IW, IH, Z_BACK_IN - Z_SPLIT + 1)
    # torrette viti con svasatura per la testa
    for (x, y) in SCREWS:
        b = b + cyl_z(x, y, Z_SPLIT, BOSS_D, Z_BACK_IN - Z_SPLIT)
        b = b - cyl_z(x, y, Z_SPLIT - 1, M3_CLEAR, 100) - cyl_z(x, y, DEPTH - M3_HEAD_DEPTH, M3_HEAD, 10)
    # 4 perni che tengono premuto il PCB agli angoli
    for (x, y) in [(PCB_X0 + 6, PCB_Y0 + 6), (PCB_X0 + PCB_W - 6, PCB_Y0 + 6),
                   (PCB_X0 + 6, PCB_Y0 + PCB_H - 6), (PCB_X0 + PCB_W - 6, PCB_Y0 + PCB_H - 6)]:
        b = b + cyl_z(x, y, Z_SPLIT + 0.1, 5.0, Z_BACK_IN - Z_SPLIT)
    # perno che preme il retro dell'altoparlante
    z_spk_back = FT + SPK_D + 0.3
    b = b + cyl_z(SPK_X, CHIN / 2, z_spk_back, 10, Z_BACK_IN - z_spk_back + 0.5)
    # guide per il DAC (in verticale, jack verso il basso)
    for sx in (-1, 1):
        x = DAC_X + sx * (DAC_W / 2 + 0.4) + (0 if sx > 0 else -1.6)
        b = b + box(x, 1.0, Z_BACK_IN - 3.0, 1.6, DAC_L, 3.0)
    b = b + box(DAC_X - DAC_W / 2 - 2, DAC_L + 1.6, Z_BACK_IN - 3.0, DAC_W + 4, 1.6, 3.0)  # battuta in alto
    # foro jack nel fondo (asola larga: tollera la posizione del jack)
    z_jack = Z_BACK_IN - 1.6 - 3.0
    b = b - box(DAC_X - 8, -WT - 1, z_jack - 4.5, 16, WT + 2.5, 9)
    # incavo USB-C (metà nel retro)
    usb_y = PCB_Y0 + PCB_H - USB_Y_FROM_TOP
    b = b - rbox(-WT - 1, usb_y - 7, Z_SPLIT - 1, WT + 2, 14, 6.0 + 1, 1.5)
    # feritoie di ventilazione sul retro (zona ESP32, lato destro in vista frontale)
    for k in range(6):
        b = b - rbox(IW - 60 + k * 8, PCB_Y0 + 30, DEPTH - BT - 1, 3.5, 40, BT + 2, 1.7)
    # 4 torrette per la piastra dell'asta (al centro del retro)
    for (x, y) in MOUNT_HOLES:
        b = b + cyl_z(x, y, Z_BACK_IN - 6, 7.5, 6.1)
        b = b - cyl_z(x, y, Z_BACK_IN - 7, M3_PILOT, 20)
    return b

MCX, MCY = IW / 2, IH / 2 - 6        # centro piastra (leggermente in basso: baricentro col mento)
MP_W, MP_H = 56.0, 46.0
MOUNT_HOLES = [(MCX + sx * 21, MCY + sy * 16) for sx in (-1, 1) for sy in (-1, 1)]
HINGE = 20.0           # distanza dell'asse dello snodo dalla faccia della piastra
HINGE_BELOW = 10.0     # l'asse sta 10 mm sotto il centro della piastra: la linguetta lavora libera sotto
LUG_R = 12.0           # raggio alette / linguetta
HINGE_Y = MCY - HINGE_BELOW

# ====================== C: PIASTRA CON ALETTE ========================
def part_C():
    # coordinate locali: (0,0) = proiezione dell'asse dello snodo sulla piastra; z=0 appoggio sul case
    plate = rbox(-MP_W / 2, -MP_H / 2 + HINGE_BELOW, 0, MP_W, MP_H, 5, 5)
    for (x, y) in MOUNT_HOLES:
        hx, hy = x - MCX, y - HINGE_Y
        plate = plate - cyl_z(hx, hy, -1, M3_CLEAR, 10) - Manifold.cylinder(1.8, M3_CLEAR / 2, 3.3).translate([hx, hy, 5 - 1.8 + 0.01])
    lugs = []
    for sx in (-1, 1):
        x0 = sx * (LUG_GAP / 2) + (0 if sx > 0 else -LUG_T)
        lug = box(x0, -LUG_R, 4, LUG_T, 2 * LUG_R, 5 + HINGE - 4) + cyl_x(x0, 0, 5 + HINGE, 2 * LUG_R, LUG_T)
        lug = lug - cyl_x(x0 - 1, 0, 5 + HINGE, M6, LUG_T + 2)
        lugs.append(lug)
    return plate + union(lugs)

# =================== D: SNODO CON FILETTO 5/8"-27 ====================
def thread_solid(major_d, pitch, length, depth):
    """Vite (filetto destro) come estrusione con torsione di un profilo polare."""
    n = 96
    r_maj = major_d / 2
    pts = []
    for i in range(n):
        th = 2 * math.pi * i / n
        u = i / n
        tri = 1 - abs(2 * u - 1)                 # profilo triangolare
        tri = min(1.0, tri * 1.25)               # cresta leggermente piatta
        r = r_maj - depth + depth * tri
        pts.append((r * math.cos(th), r * math.sin(th)))
    cs = CrossSection([pts])
    turns = length / pitch
    return Manifold.extrude(cs, length, int(turns * 24), turns * 360.0)

def part_D():
    boss_d, boss_h = 32.0, 20.0
    tongue_t, tongue_w, tongue_h = LUG_GAP - 0.6, 2 * LUG_R, 19.0 + LUG_R
    boss = cyl_z(0, 0, 0, boss_d, boss_h)
    # raccordo verso la linguetta
    neck = Manifold.hull(cyl_z(0, 0, boss_h - 0.01, boss_d, 0.01) +
                         box(-tongue_t / 2, -tongue_w / 2, boss_h + 8, tongue_t, tongue_w, 0.01))
    tongue = box(-tongue_t / 2, -tongue_w / 2, boss_h + 8, tongue_t, tongue_w, tongue_h - LUG_R) \
        + cyl_x(-tongue_t / 2, 0, boss_h + 8 + tongue_h - LUG_R, tongue_w, tongue_t)
    d = boss + neck + tongue
    d = d - cyl_x(-tongue_t / 2 - 1, 0, boss_h + 8 + tongue_h - LUG_R, M6, tongue_t + 2)
    # filetto femmina: si sottrae una vite leggermente maggiorata
    depth = 0.62 * THREAD_PITCH
    screw = thread_solid(THREAD_MAJOR + THREAD_CLR, THREAD_PITCH, boss_h - 2 + 1, depth).translate([0, 0, -1])
    core = cyl_z(0, 0, -1, THREAD_MAJOR + THREAD_CLR - 2 * depth, boss_h - 2 + 1)
    entry = Manifold.cylinder(1.5, (THREAD_MAJOR + 2.0) / 2, (THREAD_MAJOR - 0.6) / 2).translate([0, 0, -0.01])
    d = d - screw - core - entry
    return d

# ======================= E: POMELLO PER DADO M6 ======================
def part_E():
    knob = cyl_z(0, 0, 0, 30, 12)
    for k in range(10):                               # zigrinatura
        a = 2 * math.pi * k / 10
        knob = knob - cyl_z(15.8 * math.cos(a), 15.8 * math.sin(a), -1, 6, 14)
    hexagon = CrossSection([[((NUT_M6_AF / math.sqrt(3)) * math.cos(math.pi / 3 * i + math.pi / 6),
                               (NUT_M6_AF / math.sqrt(3)) * math.sin(math.pi / 3 * i + math.pi / 6)) for i in range(6)]])
    knob = knob - Manifold.extrude(hexagon, 5.5).translate([0, 0, 12 - 5.5 + 0.01]) - cyl_z(0, 0, -1, M6, 20)
    return knob

# ============================ T: PROVA ===============================
def part_T():
    a = part_A()
    ring = box(-10, -10, -1, IW + 20, IH + 20, 100) - box(PCB_X0 + 12, PCB_Y0 + 12, -2, PCB_W - 24, PCB_H - 24, 200) \
        - box(10, -20, -2, IW - 20, CHIN + 15, 200)
    return a ^ ring

if __name__ == "__main__":
    parts = {
        # Il progetto usa x a destra, y in alto, z verso il retro (vista frontale): e' un sistema
        # "sinistrorso", quindi ogni pezzo va riflesso una volta per avere l'oggetto reale.
        # A e T: riflessione in x (vetro sul piatto). B: riflessione in z (retro sul piatto).
        "A_frontale.stl": part_A().mirror([1, 0, 0]),
        "B_posteriore.stl": part_B().mirror([0, 0, 1]).translate([0, 0, DEPTH]),   # retro sul piatto
        "C_piastra_asta.stl": part_C(),
        "D_snodo_5-8.stl": part_D(),
        "E_pomello_M6.stl": part_E(),
        "T_prova_misure.stl": part_T().mirror([1, 0, 0]),
    }
    for name, m in parts.items():
        t = save(m, name)
        ext = t.bounds[1] - t.bounds[0]
        print(f"{name:22s} {ext[0]:6.1f} x {ext[1]:6.1f} x {ext[2]:5.1f} mm  watertight={t.is_watertight}")
    print(f"Ingombro case: {OW:.1f} x {OH:.1f} x {DEPTH:.1f} mm (+ attacco asta)")
