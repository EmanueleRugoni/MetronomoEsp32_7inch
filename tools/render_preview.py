# Ricostruisce le schermate del metronomo (800x480) con le stesse coordinate di src/ui.h
from PIL import Image, ImageDraw, ImageFont
import qrcode, math, pathlib

OUT = pathlib.Path(__file__).resolve().parent.parent / "docs" / "preview"; OUT.mkdir(exist_ok=True)
FS = "/usr/share/fonts/truetype/freefont/"
def F(bold, px): return ImageFont.truetype(FS + ("FreeSansBold.ttf" if bold else "FreeSans.ttf"), px)
F_S, F_SB, F_M, F_MB, F_L = F(0,18), F(1,18), F(0,24), F(1,24), F(1,35)

C_BG=(12,14,20); C_PANEL=(30,34,46); C_PANEL2=(48,54,72); C_TEXT=(236,236,242); C_MUTED=(140,146,162)
C_ACCENT=(255,150,30); C_BLUE=(60,130,230); C_GREEN=(40,170,90); C_RED=(210,60,60); C_SEL=(50,85,150)
C_DIM=(70,74,88); WHITE=(255,255,255)

class Scr:
    def __init__(s, bg=C_BG):
        s.im = Image.new("RGB", (800,480), bg); s.d = ImageDraw.Draw(s.im)
    def text(s, t, x, y, f, col, anchor="lm"): s.d.text((x,y), t, font=f, fill=col, anchor=anchor)
    def fit(s, t, w, f):
        if s.d.textlength(t, font=f) <= w: return t
        while len(t)>1 and s.d.textlength(t+"...", font=f) > w: t=t[:-1]
        return t+"..."
    def btn(s, x,y,w,h,label,bg,f=F_MB,fg=C_TEXT):
        s.d.rounded_rectangle((x,y,x+w-1,y+h-1),10,fill=bg)
        if label: s.text(label, x+w/2, y+h/2+1, f, fg, "mm")
    def arrow(s,x,y,w,h,up):
        s.btn(x,y,w,h,"",C_PANEL2); cx,cy=x+w/2,y+h/2
        pts=[(cx-14,cy+8),(cx+14,cy+8),(cx,cy-12)] if up else [(cx-14,cy-8),(cx+14,cy-8),(cx,cy+12)]
        s.d.polygon(pts, fill=C_TEXT)
    def topbar(s, title, back=True, maxw=630):
        s.d.rectangle((0,0,799,55), fill=C_PANEL)
        if back: s.btn(8,6,130,44,"< Indietro",C_PANEL2,F_SB)
        s.text(s.fit(title, maxw if back else maxw+130, F_L), 152 if back else 16, 30, F_L, C_ACCENT)
    def action(s,k,label,col=C_PANEL2): s.btn(660,66+k*72,130,62,label,col,F_SB)
    def save(s, name): s.im.save(OUT/name); return OUT/name

# ---- cifre a 7 segmenti (come Font7 di LovyanGFX) ----
SEG = {'0':"abcdef",'1':"bc",'2':"abged",'3':"abgcd",'4':"fgbc",'5':"afgcd",'6':"afgedc",'7':"abc",'8':"abcdefg",'9':"abcfgd"}
def seg7(d, txt, cx, top, h, col):
    w = h*0.55; t = h*0.11; gap = w*0.30; total = len(txt)*w + (len(txt)-1)*gap
    x0 = cx - total/2
    for i,ch in enumerate(txt):
        x = x0 + i*(w+gap); y=top; m=y+h/2
        segs = {'a':(x+t,y,x+w-t,y+t),'g':(x+t,m-t/2,x+w-t,m+t/2),'d':(x+t,y+h-t,x+w-t,y+h),
                'f':(x,y+t,x+t,m-t/2),'b':(x+w-t,y+t,x+w,m-t/2),'e':(x,m+t/2,x+t,y+h-t),'c':(x+w-t,m+t/2,x+w,y+h-t)}
        for sname in SEG[ch]: d.rounded_rectangle(segs[sname], radius=int(t/2), fill=col)

def tempo_name(b):
    for lim,n in [(40,"Grave"),(60,"Largo"),(66,"Larghetto"),(76,"Adagio"),(108,"Andante"),(120,"Moderato"),(156,"Allegro"),(176,"Vivace"),(200,"Presto")]:
        if b<lim: return n
    return "Prestissimo"

SONGS=[("Amazing Grace",72,"3/4"),("Esempio - Ballad",72,"4/4"),("Esempio - Shuffle",120,"12/8"),("Esempio - Up tempo",140,"4/4"),
       ("Esempio - Valzer",96,"3/4"),("Happy Day",104,"4/4"),("Joyful Joyful",132,"4/4"),("Oh Freedom",88,"6/8"),("Total Praise",66,"4/4")]

# ============ METRONOMO ============
def main_screen(bpm=104, beats=4, cur=1, acc="2111", sub=2, cursub=1, running=True, frame=None):
    s=Scr()
    s.d.rectangle((0,0,799,55),fill=C_PANEL)
    s.text("METRONOMO",16,30,F_L,C_ACCENT)
    s.btn(264,6,166,44,"+ Salva brano",C_PANEL2,F_SB)
    s.btn(440,6,120,44,"LIVE",C_ACCENT,F_MB,C_BG)
    s.btn(570,6,220,44,"QR  192.168.1.57",C_PANEL2,F_SB)
    for x,l in [(10,"-5"),(85,"-1"),(425,"+1"),(500,"+5")]: s.btn(x,95,70,90,l,C_PANEL2)
    seg7(s.d,str(bpm),160+130,62+4,96,C_TEXT)
    s.text("BPM  "+tempo_name(bpm),160+130,62+130,F_M,C_ACCENT,"mm")
    slot=560/beats; r=min(34,int(slot/2)-6)
    for i in range(beats):
        cx=10+slot*i+slot/2; cy=218+58; a=int(acc[i]); col=C_ACCENT if a==2 else C_BLUE if a==1 else C_PANEL2
        if running and i==cur: s.d.ellipse((cx-r-5,cy-r-5,cx+r+5,cy+r+5),fill=C_MUTED if a==0 else col)
        else:
            s.d.ellipse((cx-r,cy-r,cx+r,cy+r),outline=col,width=4)
            if a==2: s.d.ellipse((cx-r/3,cy-r/3,cx+r/3,cy+r/3),fill=col)
        s.text(str(i+1),cx,cy+r+22,F_SB,C_TEXT if (running and i==cur) else C_MUTED,"mm")
    if sub>1:
        for k in range(sub):
            x=10+280-(sub-1)*16+k*32; y=218+136
            if running and k<=cursub: s.d.ellipse((x-7,y-7,x+7,y+7),fill=C_ACCENT)
            else: s.d.ellipse((x-7,y-7,x+7,y+7),outline=C_PANEL2,width=2)
    s.btn(10,378,170,92,"TAP",C_PANEL2,F_L); s.btn(190,378,70,92,"<",C_PANEL2,F_L)
    s.btn(265,378,230,92,"",C_PANEL)
    s.text("Concerto Natale  3/12",380,402,F_S,C_MUTED,"mm"); s.text("Happy Day",380,440,F_MB,C_TEXT,"mm")
    s.btn(500,378,70,92,">",C_PANEL2,F_L)
    s.btn(590,66,200,62,"Misura  4/4",C_PANEL2); s.btn(590,136,200,62,["","Semplice","Crome","Terzine","Semicrome"][sub],C_PANEL2)
    s.btn(590,206,98,62,"Legno",C_PANEL2,F_SB); s.btn(692,206,98,62,"Sala + Mixer",C_PANEL2,F_SB); s.btn(590,276,60,62,"-",C_PANEL2,F_L)
    s.text("Vol 70",690,308,F_SB,C_TEXT,"mm"); s.btn(730,276,60,62,"+",C_PANEL2,F_L)
    s.btn(590,346,200,52,"Libreria",C_BLUE); s.btn(590,406,200,64,"STOP" if running else "START",C_RED if running else C_GREEN,F_L)
    if frame:
        for box in [(0,0,799,7),(0,472,799,479),(0,0,7,479),(792,0,799,479)]: s.d.rectangle(box,fill=frame)
    return s

# ============ LISTE ============
def list_rows(s, rows, sel=-1, total=None, hint=""):
    for i,(left,right) in enumerate(rows[:7]):
        y=66+i*52; s.d.rounded_rectangle((10,y+2,589,y+49),8,fill=C_SEL if i==sel else C_PANEL)
        s.text(s.fit(left,400,F_MB),26,y+26,F_MB,C_TEXT); s.text(right,576,y+26,F_S,C_MUTED,"rm")
    s.arrow(600,66,50,175,True); s.arrow(600,251,50,175,False)
    n = total or len(rows)
    if n>7: s.text(f"1-7 di {n}",300,452,F_S,C_MUTED,"mm")
    if hint: s.text(hint,10,452,F_SB,C_ACCENT)

def lib_screen():
    s=Scr(); s.topbar("Libreria", True, 220)
    s.btn(380,6,150,44,"Brani",C_ACCENT,F_MB,C_BG); s.btn(540,6,150,44,"Playlist",C_PANEL2); s.btn(700,6,90,44,"QR",C_PANEL2)
    list_rows(s,[(n,f"{b} bpm  {g}") for n,b,g in SONGS],sel=5,total=len(SONGS))
    s.action(0,"Carica",C_GREEN); s.action(1,"+ Nuovo"); s.action(2,"Modifica"); s.action(3,"Elimina",C_RED); s.action(4,"Da GitHub",C_BLUE)
    return s

def pl_screen():
    s=Scr(); s.topbar("Concerto Natale")
    order=[5,6,0,7,8,3,1]
    list_rows(s,[(f"{i+1}. "+SONGS[k][0],f"{SONGS[k][1]} bpm  {SONGS[k][2]}") for i,k in enumerate(order)],sel=2,total=12)
    s.action(0,"Suona",C_GREEN); s.action(1,"+ Aggiungi"); s.action(2,"Su"); s.action(3,"Giu"); s.action(4,"Rimuovi",C_RED)
    return s

def edit_screen():
    s=Scr(); s.topbar("Nuovo brano")
    s.text("Titolo",30,110,F_MB,C_MUTED); s.btn(200,80,580,60,"",C_PANEL); s.text("Oh Happy Day",220,111,F_MB,C_TEXT)
    s.text("BPM",30,190,F_MB,C_MUTED)
    for x,l in [(200,"-5"),(290,"-1"),(510,"+1"),(600,"+5")]: s.btn(x,160,80,60,l,C_PANEL2)
    s.text("104",440,191,F_L,C_TEXT,"mm")
    s.text("Misura",30,270,F_MB,C_MUTED); s.btn(200,240,250,60,"4/4",C_PANEL2)
    s.text("Suddivisione",30,350,F_MB,C_MUTED); s.btn(200,320,250,60,"Crome",C_PANEL2)
    s.btn(200,404,250,64,"Annulla",C_PANEL2); s.btn(530,404,250,64,"Salva",C_GREEN,F_L)
    return s

def kbd_screen():
    s=Scr(); s.topbar("Titolo brano")
    s.d.rounded_rectangle((10,64,789,123),8,fill=C_PANEL); s.text("Oh Happy D_",26,95,F_MB,C_TEXT)
    rows=["1234567890","qwertyuiop","asdfghjkl'","zxcvbnm-.,"]
    for r,row in enumerate(rows):
        for c,ch in enumerate(row): s.btn(12+c*78,136+r*68,72,62,ch,C_PANEL2)
    s.btn(12,408,150,62,"Maiusc",C_PANEL2,F_SB); s.btn(168,408,300,62,"spazio",C_PANEL2,F_SB)
    s.btn(474,408,150,62,"Cancella",C_PANEL2,F_SB); s.btn(630,408,158,62,"OK",C_GREEN,F_L)
    return s

# ============ LIVE ============
def live_screen(flash=None):
    s=Scr((0,0,0))
    s.text("Happy Day",400,36,F_L,C_DIM,"mm"); s.text("Concerto Natale  3/12",400,74,F_S,C_DIM,"mm")
    seg7(s.d,"104",400,220-72,144,C_DIM)
    s.text("4/4   Crome",400,320,F_MB,C_DIM,"mm"); s.text("Prossimo: Joyful Joyful  (132)",400,384,F_S,C_DIM,"mm")
    s.btn(10,410,130,62,"<",C_PANEL,F_L,C_MUTED); s.btn(150,410,300,62,"STOP",C_PANEL,F_L,C_RED)
    s.btn(460,410,130,62,">",C_PANEL,F_L,C_MUTED); s.btn(660,410,130,62,"Esci",C_PANEL,F_MB,C_MUTED)
    if flash=="full": s.d.rectangle((0,0,799,479),fill=WHITE)
    elif flash=="rect": s.d.rectangle((160,96,639,383),fill=WHITE)
    return s

# ============ QR ============
def qr_img(data, size):
    q=qrcode.QRCode(border=0, error_correction=qrcode.constants.ERROR_CORRECT_L); q.add_data(data); q.make(fit=True)
    return q.make_image(fill_color="black", back_color="white").convert("RGB").resize((size,size), Image.NEAREST)

def qr_screen(ap=False):
    s=Scr(); s.topbar("Inquadra col telefono")
    boxes = [("WIFI:T:WPA;S:Metronomo;P:metronomo;;","1. Collegati alla rete","Metronomo  (password metronomo)"),
             ("http://192.168.4.1","2. Apri la pagina","http://192.168.4.1")] if ap else \
            [("http://192.168.1.57","Pagina del pannello","http://192.168.1.57  (stessa rete Wi-Fi)"),
             ("https://emanuelerugoni.github.io/MetronomoEsp32_7inch/","Pagina online","prepara a casa, pubblica su GitHub")]
    for x,(data,title,sub) in zip((40,420),boxes):
        s.d.rounded_rectangle((x,70,x+339,389),14,fill=WHITE); s.im.paste(qr_img(data,280),(x+30,80))
        s.text(title,x+170,416,F_MB,C_TEXT,"mm"); s.text(s.fit(sub,360,F_S),x+170,450,F_S,C_MUTED,"mm")
    return s

shots = [
  ("01_metronomo.png", "Metronomo in funzione (2° battito, crome)", main_screen()),
  ("02_metronomo_battere.png", "Sul battere: cornice arancione", main_screen(cur=0,cursub=0,frame=C_ACCENT)),
  ("03_libreria.png", "Libreria - Brani", lib_screen()),
  ("04_playlist.png", "Playlist aperta", pl_screen()),
  ("05_editor.png", "Editor brano", edit_screen()),
  ("06_tastiera.png", "Tastiera per i titoli", kbd_screen()),
  ("07_live_riposo.png", "LIVE - tra un battito e l'altro", live_screen()),
  ("08_live_battere.png", "LIVE - battere: tutto bianco", live_screen("full")),
  ("09_live_battito.png", "LIVE - altri battiti: rettangolo -40%", live_screen("rect")),
  ("10_qr.png", "QR - stessa rete Wi-Fi", qr_screen()),
  ("11_qr_rete_propria.png", "QR - rete propria del pannello", qr_screen(True)),
]
for name,_,sc in shots: sc.save(name)

# foglio riassuntivo con cornice "pannello"
cols, tw, th, pad, lab = 3, 400, 240, 24, 34
rows = math.ceil(len(shots)/cols)
sheet = Image.new("RGB", (cols*(tw+pad)+pad, rows*(th+lab+pad)+pad+60), (24,26,32))
sd = ImageDraw.Draw(sheet)
sd.text((pad, 22), "Metronomo CrowPanel 7\" - anteprima schermate (800x480)", font=F(1,26), fill=C_ACCENT)
for i,(name,label,sc) in enumerate(shots):
    x = pad + (i%cols)*(tw+pad); y = 60 + pad + (i//cols)*(th+lab+pad)
    sd.rounded_rectangle((x-6,y-6,x+tw+5,y+th+5), 10, fill=(5,5,6))
    sheet.paste(sc.im.resize((tw,th), Image.LANCZOS), (x,y))
    sd.text((x, y+th+12), label, font=F(0,18), fill=(220,220,228))
sheet.save(OUT/"00_anteprima.png")
print("ok", len(shots))
