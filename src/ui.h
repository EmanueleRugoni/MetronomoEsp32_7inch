#pragma once
// ============================================================
//  INTERFACCIA TOUCH 800x480
//  Schermate: Metronomo, Libreria (Brani / Playlist), Playlist,
//  Scegli brani, Editor brano, Tastiera
//  Tutto viene disegnato su una tela in PSRAM e copiato in un
//  colpo solo sul display (niente sfarfallio).
// ============================================================
#include <functional>
#include <Preferences.h>
#include <WiFi.h>
#include <algorithm>
#include "splash_images.h"
#include "dejavu_fonts.h"

LGFX tft;
LGFX_Sprite canvas(&tft);
LGFX_Sprite sprBpm(&tft);
LGFX_Sprite sprBeat(&tft);
Preferences prefs;
String netInfo = "";
String pageUrl = "";               // indirizzo della pagina del pannello
bool   apMode  = false;            // true se il pannello ha creato la sua rete
bool   standby = false;            // schermo spento (resta solo un pallino blu che fluttua)
volatile uint32_t lastActivity = 0;   // ultimo tocco / comando
bool   tapWide = false;            // pressione lunga su LIBRERIA: TAP largo, senza brano e frecce
bool   wifiEnabled = true;         // Wi-Fi acceso/spento (menu WI-FI)
String pinCode = "6459";           // password dei menu protetti (modificabile da IMPOSTAZIONI)
bool syncFromSheet(bool force = true);   // in sheet_sync.h (foglio Google)
bool uploadToSheet();
extern String syncMsg;

constexpr uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}
const uint16_t C_BG     = rgb(12, 14, 20);
const uint16_t C_PANEL  = rgb(30, 34, 46);
const uint16_t C_PANEL2 = rgb(48, 54, 72);
const uint16_t C_TEXT   = rgb(236, 236, 242);
const uint16_t C_MUTED  = rgb(140, 146, 162);
uint16_t C_ACCENT = rgb(255, 150, 30);      // modificabili da CONFIGURAZIONE > DISPLAY
uint16_t C_BLUE   = rgb(60, 130, 230);
uint16_t C_DIM    = rgb(70, 74, 88);        // testi LIVE a riposo (discreti / leggibili)
const uint16_t C_GREEN  = rgb(40, 170, 90);
const uint16_t C_RED    = rgb(210, 60, 60);
const uint16_t C_SEL    = rgb(50, 85, 150);
const uint16_t C_ORANGE = rgb(255, 150, 30);   // stato "non connesso" (fisso, non segue il colore principale)

// tutti i riquadri e i pulsanti hanno gli angoli vivi (il raggio e' ignorato)
static inline void fillBox(int x, int y, int w, int h, int /*r*/, uint16_t col);

uint8_t fontSet = 0;                                   // serie di font della schermata (0 = 100%, 1 = 120%, 2 = 130%)
#define FN(i) (DJV_SETS[fontSet][i])
#define F_S  FN(0)
#define F_SB FN(1)
#define F_M  FN(2)
#define F_MB FN(3)
#define F_L  FN(4)

// ---------------- schermate e pulsanti ----------------
enum ScreenId { SCR_MAIN, SCR_LIB, SCR_PL, SCR_PICK, SCR_EDIT, SCR_KBD, SCR_LIVE, SCR_QR, SCR_SET, SCR_MTX, SCR_DISP, SCR_MENU, SCR_WIFI, SCR_WSCAN, SCR_PIN, SCR_SIG };
ScreenId qrReturn = SCR_MAIN;
ScreenId dispReturn = SCR_MENU;     // da dove si e' aperta la pagina DISPLAY
ScreenId screen = SCR_MAIN;

enum BtnId : uint8_t {
  B_NONE, B_BPM, B_TAP, B_PREV, B_NEXT, B_SONGINFO, B_SIG, B_SUB, B_SOUND, B_VOLM, B_VOLP,
  B_LIB, B_RUN, B_SAVESONG, B_BEAT,
  B_BACK, B_TAB_SONGS, B_TAB_PL, B_ROW, B_UP, B_DOWN,
  B_LOAD, B_NEW, B_EDIT, B_DEL, B_OPEN, B_RENAME,
  B_PL_PLAY, B_PL_ADD, B_PL_MUP, B_PL_MDOWN, B_PL_REMOVE, B_PICK_DONE,
  B_ED_NAME, B_ED_BPM, B_ED_SIG, B_ED_SUB, B_ED_SAVE,
  B_KEY, B_KBD_OK, B_KBD_BS, B_KBD_SHIFT, B_KBD_SPACE,
  B_LIVE, B_LIVE_EXIT, B_SHEETSYNC, B_QR,
  B_SET, B_SET_SPK, B_SET_DAC,
  B_SET_MTX, B_MTX_SUBS, B_MTX_LUMM, B_MTX_LUMP, B_MTX_DLYM, B_MTX_DLYP,
  B_MENU, B_ONLYDAC, B_DVOLM, B_DVOLP, B_TESTDAC, B_DISP, B_ROT, B_ACC_M, B_ACC_P, B_BEAT_M, B_BEAT_P,
  B_LIVETXT, B_BL_M, B_BL_P,
  B_WIFI, B_WF_SSID, B_WF_PASS, B_WF_SCAN, B_WF_GO, B_KBD_SYM,
  B_MTXPAGE, B_MTX_FX, B_MTX_FY, B_MTX_HW, B_MTX_IDLE, B_MTX_RPM, B_MTX_RPP, B_MTX_TEST, B_MTX_BLEM, B_MTX_BLEP, B_MTX_CLK, B_MTX_PWRM, B_MTX_PWRP,
  B_QRMENU, B_PINKEY, B_PINDEL, B_PINOK, B_CLICK, B_WIFIPWR, B_CHGPIN,
  B_SIG_NM, B_SIG_NP, B_SIG_DM, B_SIG_DP, B_SIG_PRESET, B_STB_M, B_STB_P, B_MTX_ROT, B_CLOUD_UL
};

// kind: 0 = zona sensibile senza aspetto proprio, 1 = pulsante col testo, 2/3 = freccia su/giu, 4 = pulsante foglio Google
struct Btn { int16_t x, y, w, h; uint8_t id; int16_t arg; uint8_t kind; uint16_t bg, fg; const lgfx::IFont* font; String label; };
std::vector<Btn> btns;

// ---------------- stato schermate ----------------
uint8_t  libTab = 0;              // 0 brani, 1 playlist
int      listTop = 0, listSel = -1;
int      openPl = -1;             // playlist aperta
uint32_t delPendingUntil = 0;     // conferma eliminazione
String   hint = "";               // messaggio in basso

Song     editSong;
uint32_t editId = 0;              // 0 = nuovo brano
ScreenId editReturn = SCR_MAIN;

enum KbdTarget { KB_SONG_NAME, KB_PL_NEW, KB_PL_RENAME, KB_WIFI_SSID, KB_WIFI_PASS };
bool kbdSym = false;
String wSsid, wPass, wifiMsg;     // dati Wi-Fi in modifica
struct WScan { String ssid; int rssi; bool open; };
std::vector<WScan> wscan;
void goScreen(ScreenId s);
void drawScreen();
bool wifiReconnect(const String& ssid, const String& pass);   // in web_server.h
void wifiSetEnabled(bool on);                                  // in web_server.h
KbdTarget kbdTarget;
String   kbdText;
bool     kbdShift = true;

const int ROW_H = 52, ROWS = 7, LIST_X = 10, LIST_Y = 66, LIST_W = 580;

// ---------------- utilita' testo ----------------
// Il font del display e' ASCII: le lettere accentate diventano semplici
String fold(const String& s) {
  String o;
  for (size_t i = 0; i < s.length(); i++) {
    uint8_t c = s[i];
    if (c < 0x80) { o += (char)c; continue; }
    if (c == 0xC3 && i + 1 < s.length()) {
      uint8_t d = s[++i]; char r = '?';
      if (d >= 0xA0 && d <= 0xA5) r = 'a'; else if (d >= 0xA8 && d <= 0xAB) r = 'e';
      else if (d >= 0xAC && d <= 0xAF) r = 'i'; else if (d >= 0xB2 && d <= 0xB6) r = 'o';
      else if (d >= 0xB9 && d <= 0xBC) r = 'u'; else if (d >= 0x80 && d <= 0x85) r = 'A';
      else if (d >= 0x88 && d <= 0x8B) r = 'E'; else if (d >= 0x8C && d <= 0x8F) r = 'I';
      else if (d >= 0x92 && d <= 0x96) r = 'O'; else if (d >= 0x99 && d <= 0x9C) r = 'U';
      else if (d == 0xA7) r = 'c'; else if (d == 0xB1) r = 'n';
      o += r;
    } else if (c == 0xE2 && i + 2 < s.length() && (uint8_t)s[i + 1] == 0x80 &&
               ((uint8_t)s[i + 2] == 0x98 || (uint8_t)s[i + 2] == 0x99)) {
      o += '\''; i += 2;
    } else {
      while (i + 1 < s.length() && ((uint8_t)s[i + 1] & 0xC0) == 0x80) i++;
      o += '?';
    }
  }
  return o;
}

String fit(const String& s, int maxW, const lgfx::IFont* f) {
  canvas.setFont(f);
  String o = fold(s);
  if (canvas.textWidth(o) <= maxW) return o;
  while (o.length() > 1 && canvas.textWidth(o + "...") > maxW) o.remove(o.length() - 1);
  return o + "...";
}

void text(const String& s, int x, int y, const lgfx::IFont* f, uint16_t col,
          textdatum_t d = textdatum_t::middle_left) {
  canvas.setFont(f); canvas.setTextColor(col); canvas.setTextDatum(d);
  canvas.drawString(s, x, y);
}

static inline void fillBox(int x, int y, int w, int h, int, uint16_t col) { canvas.fillRect(x, y, w, h, col); }

// colore di un pulsante premuto: segue il COLORE PRINCIPALE (se il pulsante e' gia' del colore
// principale diventa una sua versione scura)
static uint16_t darker(uint16_t c) { return rgb(((c >> 11) & 31) * 8 / 2, ((c >> 5) & 63) * 4 / 2, (c & 31) * 8 / 2); }
static void pressedColors(uint16_t bg, uint16_t& pbg, uint16_t& pfg) {
  if (bg == C_ACCENT) { pbg = darker(C_ACCENT); pfg = C_TEXT; }
  else                { pbg = C_ACCENT;         pfg = C_BG;   }
}

// aspetto di un pulsante, su canvas (normale) o direttamente sul display (premuto)
void drawBtnFace(lgfx::LGFXBase& g, const Btn& b, bool pressed) {
  uint16_t bg = b.bg, fg = b.fg, pbg, pfg;
  if (pressed) { pressedColors(b.bg, pbg, pfg); bg = pbg; fg = pfg; }
  g.fillRect(b.x, b.y, b.w, b.h, bg);
  int cx = b.x + b.w / 2, cy = b.y + b.h / 2;
  g.setTextDatum(textdatum_t::middle_center);
  if (b.kind == 1 && b.label.length()) {
    g.setFont(b.font); g.setTextColor(fg);
    g.drawString(b.label, cx, cy + 1);
  } else if (b.kind == 2 || b.kind == 3) {
    uint16_t ac = pressed ? pfg : C_TEXT;
    if (b.kind == 2) g.fillTriangle(cx - 14, cy + 8, cx + 14, cy + 8, cx, cy - 12, ac);
    else             g.fillTriangle(cx - 14, cy - 8, cx + 14, cy - 8, cx, cy + 12, ac);
  } else if (b.kind == 4) {
    uint16_t tc = pressed ? pfg : C_TEXT;
    g.setTextColor(tc);
    int nl = b.label.indexOf('\n');                  // due righe: riga 1 piccola, riga 2 in grassetto
    g.setFont(F_S);  g.drawString(b.label.substring(0, nl), cx, b.y + b.h / 2 - 11);
    g.setFont(F_SB); g.drawString(b.label.substring(nl + 1), cx, b.y + b.h / 2 + 11);
  }
}

void button(int x, int y, int w, int h, const String& label, uint16_t bg, uint8_t id,
            int16_t arg = 0, const lgfx::IFont* f = F_MB, uint16_t fg = C_TEXT) {
  Btn b = {(int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h, id, arg, 1, bg, fg, f, label};
  drawBtnFace(canvas, b, false);
  btns.push_back(b);
}

void arrowButton(int x, int y, int w, int h, bool up, uint8_t id) {
  Btn b = {(int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h, id, 0, (uint8_t)(up ? 2 : 3), C_PANEL2, C_TEXT, F_MB, String("")};
  drawBtnFace(canvas, b, false);
  btns.push_back(b);
}

// maxW: spazio per il titolo (ridotto solo dove a destra ci sono altri pulsanti)
void topBar(const String& title, bool back, int maxW = 630) {
  canvas.fillRect(0, 0, 800, 56, C_PANEL);
  if (back) button(8, 6, 130, 44, "< Indietro", C_PANEL2, B_BACK, 0, F_SB);
  text(fit(title, back ? maxW : maxW + 130, F_L), back ? 152 : 16, 30, F_L, C_ACCENT);
}

void actionBtn(int k, const String& label, uint8_t id, uint16_t col = C_PANEL2) {
  button(660, 66 + k * 68, 130, 58, label, col, id, 0, F_SB);
}

// pulsante del foglio Google: due righe di testo
void sheetBtn(int k, const String& label, uint8_t id, uint16_t col) {
  Btn b = {660, (int16_t)(66 + k * 68), 130, 58, id, 0, 4, col, C_TEXT, F_S, label};
  drawBtnFace(canvas, b, false);
  btns.push_back(b);
}

const char* tempoName(int b) {
  if (b < 40) return "Grave";     if (b < 60) return "Largo";
  if (b < 66) return "Larghetto"; if (b < 76) return "Adagio";
  if (b < 108) return "Andante";  if (b < 120) return "Moderato";
  if (b < 156) return "Allegro";  if (b < 176) return "Vivace";
  if (b < 200) return "Presto";   return "Prestissimo";
}

// ---------------- impostazioni display (CONFIGURAZIONE > DISPLAY) ----------------
struct DispCfg { uint8_t rot = 0; uint8_t acc = 0; uint8_t beat = 0; bool liveBright = false; uint8_t bl = 100; bool click = true; uint8_t stby = 2; } DC;   // stby: 0 = 30 s, 1 = 1 min, 2 = 5 min
const int N_ACC = 7, N_BEAT = 6;
const char* ACC_NAMES[N_ACC]   = {"Arancio", "Giallo", "Rosso", "Verde", "Azzurro", "Magenta", "Bianco"};
const uint16_t ACC_COLS[N_ACC] = {rgb(255,150,30), rgb(255,210,40), rgb(235,70,70), rgb(60,200,110),
                                  rgb(60,190,230), rgb(220,80,200), rgb(240,240,240)};
const char* BEAT_NAMES[N_BEAT]   = {"Blu", "Verde", "Azzurro", "Viola", "Giallo", "Bianco"};
const uint16_t BEAT_COLS[N_BEAT] = {rgb(60,130,230), rgb(40,170,90), rgb(60,190,230), rgb(150,100,240),
                                    rgb(255,210,40), rgb(240,240,240)};

// cap: tetto per il risparmio a riposo; non supera mai il livello scelto nel menu DISPLAY
void applyBacklight(int cap = 100) {
  static bool init = false;
  if (!init) { ledcSetup(7, 5000, 8); ledcAttachPin(PIN_BACKLIGHT, 7); init = true; }
  ledcWrite(7, map(constrain(min((int)DC.bl, cap), 10, 100), 0, 100, 0, 255));
}

void applyTheme() {
  C_ACCENT = ACC_COLS[DC.acc % N_ACC];
  C_BLUE   = BEAT_COLS[DC.beat % N_BEAT];
  C_DIM    = DC.liveBright ? rgb(170, 174, 188) : rgb(70, 74, 88);
}

void loadDispPrefs() {
  prefs.begin("metro", true);
  DC.rot = prefs.getUChar("rot", 0) ? 2 : 0;
  DC.acc = prefs.getUChar("acc", 0) % N_ACC;
  DC.beat = prefs.getUChar("bcol", 0) % N_BEAT;
  DC.liveBright = prefs.getBool("lvb", false);
  DC.bl = constrain((int)prefs.getUChar("bl", 100), 10, 100);
  DC.click = prefs.getBool("uclk", true);
  DC.stby = min(2, (int)prefs.getUChar("stby", 2));
  wifiEnabled = prefs.getBool("wifion", true);
  tapWide = prefs.getBool("tapw", false);
  pinCode = prefs.getString("pin", "6459");
  if (pinCode.length() != 4) pinCode = "6459";
  prefs.end();
  applyTheme();
}

void saveDispPrefs() {
  prefs.begin("metro", false);
  prefs.putUChar("rot", DC.rot);
  prefs.putUChar("acc", DC.acc);
  prefs.putUChar("bcol", DC.beat);
  prefs.putBool("lvb", DC.liveBright);
  prefs.putUChar("bl", DC.bl);
  prefs.putBool("uclk", DC.click);
  prefs.putUChar("stby", DC.stby);
  prefs.end();
  applyTheme();
}

void saveWifiPower() {
  prefs.begin("metro", false);
  prefs.putBool("wifion", wifiEnabled);
  prefs.end();
}

void savePin() {
  prefs.begin("metro", false);
  prefs.putString("pin", pinCode);
  prefs.end();
}

void saveAudioPrefs() {
  prefs.begin("metro", false);
  prefs.putUChar("snd", S.sound);
  prefs.putUChar("vol", S.volume);
  prefs.putUChar("dvol", S.dacVolume);
  prefs.putBool("spk", S.spkOn);
  prefs.putBool("dac", S.dacOn);
  prefs.putBool("mtx", MC.on);
  prefs.putBool("msub", MC.subs);
  prefs.putUChar("mlum", MC.intensity);
  prefs.putShort("mdly", MC.delayMs);
  prefs.putBool("mfx", MC.flipX);
  prefs.putBool("mfy", MC.flipY);
  prefs.putBool("mhw", MC.hwGeneric);
  prefs.putBool("midl", MC.idleBpm);
  prefs.putUChar("mrp", MC.rectPct);
  prefs.putUChar("mble", MC.bleLum);
  prefs.putUChar("mpwr", MC.txPwr);
  prefs.putBool("mclk", MC.idleClock);
  prefs.end();
}

// ============================================================
//  SCHERMATA METRONOMO
// ============================================================
// ---- simboli di stato in alto: Wi-Fi (verde, con intensita') e Bluetooth (verde / arancio) ----
//  Wi-Fi: 3 archi accesi in base al segnale; grigio con barra rossa = non collegato;
//         arancio = rete propria del pannello
//  Bluetooth (matrice): verde = collegata, grigio chiaro = non collegata
int iconX = 200;                                  // inizio icone, dopo il titolo
int wifiLevel() {                                 // -3 spento, -2 rete propria, -1 non collegato, 0..3 segnale
  if (!wifiEnabled) return -3;
  if (apMode) return -2;
  if (WiFi.status() != WL_CONNECTED) return -1;
  int r = WiFi.RSSI();
  return r >= -55 ? 3 : (r >= -67 ? 2 : (r >= -80 ? 1 : 0));
}
uint8_t btState() { return matrixStatus == MTX_LINKED ? 2 : (MATRIX_BLE ? 1 : 0); }   // 0 assente, 1 non collegato, 2 collegato

void drawStatusIcons(lgfx::LGFXBase& g) {
  const uint16_t dim = rgb(64, 68, 82);
  g.fillRect(iconX - 4, 6, 76, 44, C_PANEL);
  // Wi-Fi: punto + 3 archi
  int lv = wifiLevel();
  int cx = iconX + 16, cy = 41;
  uint16_t on = lv == -2 ? C_ORANGE : C_GREEN;
  int lit = lv == -2 ? 3 : (lv < 0 ? 0 : lv);
  g.fillCircle(cx, cy, 3, lv >= 0 || lv == -2 ? on : dim);
  const int r0[3] = {7, 13, 19};
  for (int i = 0; i < 3; i++) g.fillArc(cx, cy, r0[i] + 3, r0[i], 227.0f, 313.0f, i < lit ? on : dim);
  if (lv == -1) g.drawWideLine(cx - 15, cy + 1, cx + 15, cy - 27, 1.5f, C_RED);
  // Bluetooth
  uint8_t bt = btState();
  if (bt) {
    uint16_t bc = bt == 2 ? C_GREEN : rgb(80, 84, 98);   // verde collegata, grigio scuro no
    int bx = iconX + 52, by = 28;
    g.drawWideLine(bx, by - 13, bx, by + 13, 1.5f, bc);
    g.drawWideLine(bx - 7, by - 7, bx + 7, by + 7, 1.5f, bc);
    g.drawWideLine(bx + 7, by + 7, bx, by + 13, 1.5f, bc);
    g.drawWideLine(bx - 7, by + 7, bx + 7, by - 7, 1.5f, bc);
    g.drawWideLine(bx + 7, by - 7, bx, by - 13, 1.5f, bc);
  }
}

const int BPM_X = 160, BPM_Y = 62, BPM_W = 260, BPM_H = 150;
const int BEAT_X = 10, BEAT_Y = 218, BEAT_W = 560, BEAT_H = 150;

void drawBpmSprite() {
  sprBpm.fillSprite(C_BG);
  sprBpm.setFont(&fonts::Font7);
  sprBpm.setTextSize(2);
  sprBpm.setTextColor(C_TEXT);
  sprBpm.setTextDatum(textdatum_t::top_center);
  sprBpm.drawNumber(S.bpm, BPM_W / 2, 4);
  sprBpm.setTextSize(1);
  sprBpm.setFont(F_M);
  sprBpm.setTextColor(C_ACCENT);
  sprBpm.setTextDatum(textdatum_t::middle_center);
  sprBpm.drawString(String("BPM  ") + tempoName(S.bpm), BPM_W / 2, 130);
  sprBpm.pushSprite(BPM_X, BPM_Y);
}

void drawBeatSprite() {
  uint8_t n = S.beats;
  float slot = (float)BEAT_W / n;
  int r = min(34, (int)(slot / 2) - 6);
  sprBeat.fillSprite(C_BG);
  for (uint8_t i = 0; i < n; i++) {
    int cx = slot * i + slot / 2, cy = 58;
    uint8_t a = S.accents[i];
    uint16_t col = a == 2 ? C_ACCENT : (a == 1 ? C_BLUE : C_PANEL2);
    bool cur = S.running && i == S.currentBeat;
    if (cur) {
      sprBeat.fillCircle(cx, cy, r + 5, a == 0 ? C_MUTED : col);
    } else {
      for (int t = 0; t < 4; t++) sprBeat.drawCircle(cx, cy, r - t, col);
      if (a == 2) sprBeat.fillCircle(cx, cy, r / 3, col);
      if (a == 0) sprBeat.drawLine(cx - r / 2, cy + r / 2, cx + r / 2, cy - r / 2, col);
    }
    sprBeat.setFont(F_SB);
    sprBeat.setTextColor(cur ? C_TEXT : C_MUTED);
    sprBeat.setTextDatum(textdatum_t::middle_center);
    sprBeat.drawNumber(i + 1, cx, cy + r + 22);
  }
  // suddivisioni del battito corrente
  uint8_t sub = S.subdiv;
  if (sub > 1) {
    int cx = BEAT_W / 2;
    for (uint8_t k = 0; k < sub; k++) {
      int x = cx - (sub - 1) * 16 + k * 32;
      bool on = S.running && k <= S.currentSub;
      if (on) sprBeat.fillCircle(x, 136, 7, C_ACCENT);
      else    sprBeat.drawCircle(x, 136, 7, C_PANEL2);
    }
  }
  sprBeat.pushSprite(BEAT_X, BEAT_Y);
}

const uint16_t HOLD_BORDER = rgb(120, 185, 235);
void drawMain() {
  canvas.fillScreen(C_BG);
  canvas.fillRect(0, 0, 800, 56, C_PANEL);
  text("METRONOMO", 16, 30, F_MB, C_ACCENT);
  canvas.setFont(F_MB);
  iconX = min(228, 16 + (int)canvas.textWidth("METRONOMO") + 14);
  drawStatusIcons(canvas);
  button(292, 6, 142, 44, "+ Salva brano", C_PANEL2, B_SAVESONG, 0, F_S);
  button(440, 6, 100, 44, "LIVE", C_ACCENT, B_LIVE, 0, FN(7), C_BG);
  // CONFIGURAZIONE: arancione se un'uscita audio e' spenta, cosi' non ci si dimentica
  bool allOn = S.spkOn && (S.dacOn || !LINE_OUT);
  button(546, 6, 244, 44, "CONFIGURAZIONE", allOn ? C_PANEL2 : C_ACCENT, B_MENU, 0, FN(6),
         allOn ? C_TEXT : C_BG);

  button(10, 95, 70, 90, "-5", C_PANEL2, B_BPM, -5, FN(7));
  button(85, 95, 70, 90, "-1", C_PANEL2, B_BPM, -1, FN(7));
  button(425, 95, 70, 90, "+1", C_PANEL2, B_BPM, 1, FN(7));
  button(500, 95, 70, 90, "+5", C_PANEL2, B_BPM, 5, FN(7));

  // aree dei cerchi (tocca per cambiare accento)
  float slot = (float)BEAT_W / S.beats;
  for (uint8_t i = 0; i < S.beats; i++)
    btns.push_back({(int16_t)(BEAT_X + slot * i), (int16_t)BEAT_Y, (int16_t)slot, (int16_t)120, B_BEAT, (int16_t)i, 0});

  // riga in basso
  if (tapWide) button(10, 378, 560, 92, "TAP", C_PANEL2, B_TAP, 0, F_L);      // modalita' TAP largo
  else {
  button(10, 378, 170, 92, "TAP", C_PANEL2, B_TAP, 0, F_L);
  button(190, 378, 70, 92, "<", C_PANEL2, B_PREV, 0, F_L);
  button(265, 378, 230, 92, "", C_PANEL, B_SONGINFO);
  String line1 = "Brano singolo";
  if (P.pl >= 0 && P.pl < (int)lib.playlists.size())
    line1 = lib.playlists[P.pl].name + "  " + (P.pos + 1) + "/" + lib.playlists[P.pl].ids.size();
  text(fit(line1, 210, F_S), 380, 402, F_S, C_MUTED, textdatum_t::middle_center);
  text(fit(P.songName.length() ? P.songName : String("(nessun brano)"), 210, F_MB), 380, 440, F_MB,
       C_TEXT, textdatum_t::middle_center);
  button(500, 378, 70, 92, ">", C_PANEL2, B_NEXT, 0, F_L);
  }

  // colonna destra
  button(590, 66, 200, 62, String("Misura  ") + SIGS[P.sig].label, C_PANEL2, B_SIG, 0, F_MB);
  button(590, 136, 200, 62, SUB_NAMES[S.subdiv], C_PANEL2, B_SUB, 0, F_MB);
  button(590, 206, 200, 62, S.sound == SND_COWBELL ? String(SOUND_NAMES[S.sound]) : String("Suono  ") + SOUND_NAMES[S.sound], C_PANEL2, B_SOUND, 0, F_MB);
  button(590, 276, 60, 62, "-", C_PANEL2, B_VOLM, 0, F_L);
  if (S.volume == S.dacVolume) text(String("Vol ") + S.volume, 690, 308, F_SB, C_TEXT, textdatum_t::middle_center);
  else {                                                        // volumi diversi: SPK sopra, DAC sotto
    text(String("SPK ") + S.volume, 690, 296, F_S, C_TEXT, textdatum_t::middle_center);
    text(String("DAC ") + S.dacVolume, 690, 320, F_S, C_TEXT, textdatum_t::middle_center);
  }
  button(730, 276, 60, 62, "+", C_PANEL2, B_VOLP, 0, F_L);
  button(590, 346, 200, 52, "Libreria", C_BLUE, B_LIB, 0, F_MB);
  // cornice azzurrina leggera: il pulsante ha anche la funzione "tieni premuto 1 secondo"
  for (int k = 0; k < 2; k++) {
    canvas.drawRect(590 + k, 346 + k, 200 - 2 * k, 52 - 2 * k, HOLD_BORDER);
    canvas.drawRect(590 + k, 66 + k, 200 - 2 * k, 62 - 2 * k, HOLD_BORDER);
  }
  button(590, 406, 200, 64, S.running ? "STOP" : "START", S.running ? C_RED : C_GREEN, B_RUN, 0, FN(8));
}

// Cornice lampeggiante su tutto lo schermo (si vede da lontano)
void drawFrame(uint16_t col) {
  tft.fillRect(0, 0, 800, 8, col);   tft.fillRect(0, 472, 800, 8, col);
  tft.fillRect(0, 0, 8, 480, col);   tft.fillRect(792, 0, 8, 480, col);
}
void clearFrame() {
  tft.fillRect(0, 0, 800, 8, C_PANEL);
  tft.fillRect(0, 8, 8, 48, C_PANEL);   tft.fillRect(792, 8, 8, 48, C_PANEL);
  tft.fillRect(0, 56, 8, 424, C_BG);    tft.fillRect(792, 56, 8, 424, C_BG);
  tft.fillRect(0, 472, 800, 8, C_BG);
}

// ============================================================
//  LISTE (libreria, playlist, scelta brani)
// ============================================================
void drawList(int count, std::function<void(int, int, int)> drawRow, const char* empty) {
  if (listTop > max(0, count - 1)) listTop = max(0, count - ROWS);
  for (int r = 0; r < ROWS; r++) {
    int idx = listTop + r;
    if (idx >= count) break;
    int y = LIST_Y + r * ROW_H;
    fillBox(LIST_X, y + 2, LIST_W, ROW_H - 4, 8, idx == listSel ? C_SEL : C_PANEL);
    drawRow(idx, LIST_X, y);
    btns.push_back({(int16_t)LIST_X, (int16_t)y, (int16_t)LIST_W, (int16_t)ROW_H, B_ROW, (int16_t)idx, 0});
  }
  if (count == 0) text(empty, LIST_X + LIST_W / 2, LIST_Y + 120, F_M, C_MUTED, textdatum_t::middle_center);
  arrowButton(600, 66, 50, 175, true, B_UP);
  arrowButton(600, 251, 50, 175, false, B_DOWN);
  if (count > ROWS)
    text(String(listTop + 1) + "-" + min(count, listTop + ROWS) + " di " + count, 300, 452, F_S, C_MUTED,
         textdatum_t::middle_center);
  if (hint.length()) text(hint, 10, 452, F_SB, C_ACCENT);
}

void songRow(const Song& s, int x, int y, const String& prefix = "") {
  text(fit(prefix + s.name, 400, F_MB), x + 16, y + ROW_H / 2, F_MB, C_TEXT);
  text(String(s.bpm) + " bpm  " + SIGS[s.sig].label, x + LIST_W - 14, y + ROW_H / 2, F_S, C_MUTED,
       textdatum_t::middle_right);
}

String delLabel() { return millis() < delPendingUntil ? "Conferma?" : "Elimina"; }

void drawLib() {
  canvas.fillScreen(C_BG);
  topBar("Libreria", true, 220);
  button(700, 6, 90, 44, "QR", C_PANEL2, B_QR, 0, F_MB);
  button(380, 6, 150, 44, "Brani", libTab == 0 ? C_ACCENT : C_PANEL2, B_TAB_SONGS, 0, F_MB,
         libTab == 0 ? C_BG : C_TEXT);
  button(540, 6, 150, 44, "Playlist", libTab == 1 ? C_ACCENT : C_PANEL2, B_TAB_PL, 0, F_MB,
         libTab == 1 ? C_BG : C_TEXT);
  if (libTab == 0) {
    drawList(lib.songs.size(), [](int i, int x, int y) { songRow(lib.songs[i], x, y); },
             "Nessun brano: premi + Nuovo");
    actionBtn(0, "Carica", B_LOAD, C_GREEN);
    actionBtn(1, "+ Nuovo", B_NEW);
    actionBtn(2, "Modifica", B_EDIT);
    actionBtn(3, delLabel(), B_DEL, C_RED);
    sheetBtn(4, "UPLOAD\nCLOUD", B_CLOUD_UL, C_BLUE);
    sheetBtn(5, "DOWNLOAD\nCLOUD", B_SHEETSYNC, C_GREEN);
  } else {
    drawList(lib.playlists.size(), [](int i, int x, int y) {
      auto& p = lib.playlists[i];
      text(fit(p.name, 400, F_MB), x + 16, y + ROW_H / 2, F_MB, C_TEXT);
      text(String(p.ids.size()) + " brani", x + LIST_W - 14, y + ROW_H / 2, F_S, C_MUTED,
           textdatum_t::middle_right);
    }, "Nessuna playlist: premi + Nuova");
    actionBtn(0, "Apri", B_OPEN, C_GREEN);
    actionBtn(1, "+ Nuova", B_NEW);
    actionBtn(2, "Rinomina", B_RENAME);
    actionBtn(3, delLabel(), B_DEL, C_RED);
    sheetBtn(4, "UPLOAD\nCLOUD", B_CLOUD_UL, C_BLUE);
    sheetBtn(5, "DOWNLOAD\nCLOUD", B_SHEETSYNC, C_GREEN);
  }
}

void drawPl() {
  canvas.fillScreen(C_BG);
  if (openPl < 0 || openPl >= (int)lib.playlists.size()) { screen = SCR_LIB; drawLib(); return; }
  auto& p = lib.playlists[openPl];
  topBar(p.name, true);
  drawList(p.ids.size(), [](int i, int x, int y) {
    Song* s = lib.byId(lib.playlists[openPl].ids[i]);
    if (s) songRow(*s, x, y, String(i + 1) + ". ");
  }, "Playlist vuota: premi + Aggiungi");
  actionBtn(0, "Suona", B_PL_PLAY, C_GREEN);
  actionBtn(1, "+ Aggiungi", B_PL_ADD);
  actionBtn(2, "Su", B_PL_MUP);
  actionBtn(3, "Giu", B_PL_MDOWN);
  actionBtn(4, "Rimuovi", B_PL_REMOVE, C_RED);
}

void drawPick() {
  canvas.fillScreen(C_BG);
  topBar("Aggiungi brani", true, 470);
  button(640, 6, 150, 44, "Fine", C_GREEN, B_PICK_DONE, 0, F_MB);
  drawList(lib.songs.size(), [](int i, int x, int y) { songRow(lib.songs[i], x, y); },
           "Libreria vuota");
  text("Tocca un brano per aggiungerlo", 660, 100, F_S, C_MUTED);
}

// ============================================================
//  EDITOR BRANO
// ============================================================
void drawEdit() {
  canvas.fillScreen(C_BG);
  topBar(editId ? "Modifica brano" : "Nuovo brano", true);

  text("Titolo", 30, 110, F_MB, C_MUTED);
  button(200, 80, 580, 60, "", C_PANEL, B_ED_NAME);
  text(editSong.name.length() ? fit(editSong.name, 540, F_MB) : String("tocca per scrivere"),
       220, 111, F_MB, editSong.name.length() ? C_TEXT : C_MUTED);

  text("BPM", 30, 190, F_MB, C_MUTED);
  button(200, 160, 80, 60, "-5", C_PANEL2, B_ED_BPM, -5);
  button(290, 160, 80, 60, "-1", C_PANEL2, B_ED_BPM, -1);
  text(String(editSong.bpm), 440, 191, F_L, C_TEXT, textdatum_t::middle_center);
  button(510, 160, 80, 60, "+1", C_PANEL2, B_ED_BPM, 1);
  button(600, 160, 80, 60, "+5", C_PANEL2, B_ED_BPM, 5);

  text("Misura", 30, 270, F_MB, C_MUTED);
  button(200, 240, 250, 60, SIGS[editSong.sig].label, C_PANEL2, B_ED_SIG);
  text("Suddivisione", 30, 350, F_MB, C_MUTED);
  button(200, 320, 250, 60, SUB_NAMES[editSong.sub], C_PANEL2, B_ED_SUB);

  button(200, 404, 250, 64, "Annulla", C_PANEL2, B_BACK);
  button(530, 404, 250, 64, "Salva", C_GREEN, B_ED_SAVE, 0, F_L);
}

// ============================================================
//  TASTIERA
// ============================================================
const char* KB_ROWS[4] = {"1234567890", "qwertyuiop", "asdfghjkl'", "zxcvbnm-.,"};
const char* KB_SYMS[4] = {"1234567890", "!@#$%^&*()", "-_=+/\\:;'\"", "[]{}<>?.,~"};
int kbdMax() { return kbdTarget >= KB_WIFI_SSID ? 63 : 40; }
const char* kbdTitle() {
  switch (kbdTarget) {
    case KB_SONG_NAME: return "Titolo brano";
    case KB_WIFI_SSID: return "Nome rete Wi-Fi";
    case KB_WIFI_PASS: return "Password Wi-Fi";
    default: return "Nome playlist";
  }
}

void drawKbd() {
  canvas.fillScreen(C_BG);
  topBar(kbdTitle(), true);
  fillBox(10, 64, 780, 60, 8, C_PANEL);
  text(fit(kbdText + "_", 750, F_MB), 26, 95, F_MB, C_TEXT);
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 10; c++) {
      char ch = kbdSym ? KB_SYMS[r][c] : KB_ROWS[r][c];
      if (!kbdSym && kbdShift && ch >= 'a' && ch <= 'z') ch -= 32;
      button(12 + c * 78, 136 + r * 68, 72, 62, String(ch), C_PANEL2, B_KEY, (int16_t)ch);
    }
  }
  button(12, 408, 110, 62, "Maiusc", kbdShift ? C_ACCENT : C_PANEL2, B_KBD_SHIFT, 0, F_SB,
         kbdShift ? C_BG : C_TEXT);
  button(128, 408, 110, 62, kbdSym ? "abc" : "!@#", kbdSym ? C_ACCENT : C_PANEL2, B_KBD_SYM, 0, F_SB,
         kbdSym ? C_BG : C_TEXT);
  button(244, 408, 224, 62, "spazio", C_PANEL2, B_KBD_SPACE, 0, F_SB);
  button(474, 408, 150, 62, "Cancella", C_PANEL2, B_KBD_BS, 0, F_SB);
  button(630, 408, 158, 62, "OK", C_GREEN, B_KBD_OK, 0, F_L);
}

void openKeyboard(KbdTarget t, const String& initial) {
  kbdTarget = t;
  kbdText = fold(initial);
  kbdShift = kbdText.length() == 0 && t < KB_WIFI_SSID;
  kbdSym = false;
  screen = SCR_KBD;
}

// ============================================================
//  MODALITA' LIVE (concerti): schermo nero, sul battere tutto
//  bianco, sugli altri battiti un rettangolo bianco ridotto del 40%
// ============================================================
const uint16_t C_WHITE = 0xFFFF;
const int LIVE_RX = 160, LIVE_RY = 96, LIVE_RW = 480, LIVE_RH = 288;  // 60% di 800x480, centrato

void drawLive() {
  canvas.fillScreen(0x0000);
  // brano e playlist in alto
  text(fit(P.songName.length() ? P.songName : String("(nessun brano)"), 760, F_L), 400, 36, F_L, C_DIM,
       textdatum_t::middle_center);
  if (P.pl >= 0 && P.pl < (int)lib.playlists.size()) {
    auto& p = lib.playlists[P.pl];
    text(fit(p.name + "  " + (P.pos + 1) + "/" + p.ids.size(), 600, F_S), 400, 74, F_S, C_DIM,
         textdatum_t::middle_center);
    if (P.pos + 1 < (int)p.ids.size()) {
      Song* nx = lib.byId(p.ids[P.pos + 1]);
      if (nx) text(fit(String("Prossimo: ") + nx->name + "  (" + nx->bpm + ")", 760, F_S), 400, 384,
                   F_S, C_DIM, textdatum_t::middle_center);
    }
  }
  // BPM e misura al centro, in grigio scuro
  canvas.setFont(&fonts::Font7); canvas.setTextSize(3);
  canvas.setTextColor(C_DIM); canvas.setTextDatum(textdatum_t::middle_center);
  canvas.drawNumber(S.bpm, 400, 220);
  canvas.setTextSize(1);
  text(String(SIGS[P.sig].label) + "   " + SUB_NAMES[S.subdiv], 400, 320, F_MB, C_DIM, textdatum_t::middle_center);
  // comandi in basso, scuri per non disturbare
  button(10, 410, 130, 62, "<", C_PANEL, B_PREV, 0, F_L, C_MUTED);
  button(150, 410, 300, 62, S.running ? "STOP" : "START", C_PANEL, B_RUN, 0, F_L,
         S.running ? C_RED : C_GREEN);
  button(460, 410, 130, 62, ">", C_PANEL, B_NEXT, 0, F_L, C_MUTED);
  button(660, 410, 130, 62, "Esci", C_PANEL, B_LIVE_EXIT, 0, F_MB, C_MUTED);
}

// ============================================================
//  QR CODE: inquadrali con la fotocamera del telefono
//  - stessa rete:   pagina del pannello  +  pagina online
//  - rete propria:  collegati alla rete  +  pagina del pannello
// ============================================================
void drawQrBox(int x, const String& data, const String& title, const String& sub) {
  fillBox(x, 70, 340, 320, 14, C_WHITE);
  canvas.qrcode(data.c_str(), x + 30, 80, 280, 2);        // la versione cresce da sola
  text(fit(title, 360, F_MB), x + 170, 416, F_MB, C_TEXT, textdatum_t::middle_center);
  text(fit(sub, 360, F_S), x + 170, 450, F_S, C_MUTED, textdatum_t::middle_center);
}

void drawQr() {
  canvas.fillScreen(C_BG);
  topBar("Inquadra col telefono", true);
  if (apMode) {
    drawQrBox(40,  String("WIFI:T:WPA;S:") + AP_SSID + ";P:" + AP_PASS + ";;", "1. Collegati alla rete",
              String(AP_SSID) + "  (password " + AP_PASS + ")");
    drawQrBox(420, pageUrl, "2. Apri la pagina", pageUrl);
  } else {
    drawQrBox(40,  pageUrl, "Pagina della MAIN UNIT", pageUrl + "  (stessa rete Wi-Fi)");
    drawQrBox(420, SHEET_EDIT_URL, "Foglio brani e playlist", "compila i brani dal telefono");
  }
  // tocca un punto qualsiasi per chiudere
  btns.push_back({0, 56, 800, 424, B_BACK, 0, 0});
}

// ============================================================
//  IMPOSTAZIONI: uscite audio
// ============================================================
void toggleSwitch(int x, int y, bool on, bool enabled, uint8_t id, int w = 150, int h = 56) {
  uint16_t bg = !enabled ? C_PANEL : (on ? C_GREEN : C_PANEL2);
  fillBox(x, y, w, h, 0, bg);
  int kx = on ? x + w - h / 2 : x + h / 2;
  canvas.fillRect(kx - (h / 2 - 6), y + 6, h - 12, h - 12, enabled ? C_TEXT : C_MUTED);
  text(on ? "ON" : "OFF", on ? x + 40 : x + w - 40, y + h / 2 + 1, F_MB,
       enabled ? C_TEXT : C_MUTED, textdatum_t::middle_center);
  if (enabled) btns.push_back({(int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h, id, 0, 0});
}

// riga con interruttore (alta 80)
void settingRow(int y, const String& title, const String& sub, bool on, bool enabled, uint8_t id,
                uint16_t subCol = C_MUTED) {
  fillBox(10, y, 780, 80, 12, C_PANEL);
  text(title, 28, y + 27, F_MB, enabled ? C_TEXT : C_MUTED);
  text(fit(sub, 580, F_S), 28, y + 58, F_S, subCol);
  toggleSwitch(624, y + 12, on, enabled, id);
}

// mezza riga con  -  valore  +   (x = 10 oppure 405)
void stepperBox(int x, int y, int h, const char* title, const String& val, uint8_t idM, uint8_t idP, bool en = true) {
  fillBox(x, y, 385, h, 12, C_PANEL);
  { String t = title; int nl = t.indexOf('\n');       // "\n" = titolo su due righe
    if (nl < 0) text(t, x + 16, y + h / 2, F_SB, en ? C_TEXT : C_MUTED);
    else { text(t.substring(0, nl), x + 16, y + h / 2 - 11, F_SB, en ? C_TEXT : C_MUTED);
           text(t.substring(nl + 1), x + 16, y + h / 2 + 12, F_SB, en ? C_TEXT : C_MUTED); } }
  int bh = h - 16;
  button(x + 175, y + 8, 56, bh, "-", C_PANEL2, idM, 0, F_L);
  text(val, x + 277, y + h / 2 + 1, F_SB, C_TEXT, textdatum_t::middle_center);
  button(x + 321, y + 8, 56, bh, "+", C_PANEL2, idP, 0, F_L);
}

// ---- indicatori di attivita' (pallino accanto agli interruttori) ----
//  grigio = spento   verde scuro = pronto   verde acceso = sta suonando/lampeggiando
//  arancio lampeggiante = matrice in ricerca
struct Ind { int16_t x, y; uint8_t kind; };    // kind: 0 altoparlante, 1 DAC, 2 matrice, 3 puntino suddivisioni
const Ind IND_SET[] = {{596, 104, 0}, {596, 190, 1}};
const Ind IND_MTX[] = {{596, 104, 2}, {245, 377, 3}};
const int IND_R = 11;
const uint16_t C_IND_OFF = rgb(60, 64, 78), C_IND_RDY = rgb(25, 80, 45), C_IND_ON = rgb(90, 255, 140);
uint32_t indFlashUntil[4] = {0, 0, 0, 0};

const Ind* screenInds(int& n) {
  if (screen == SCR_SET) { n = 2; return IND_SET; }
  if (screen == SCR_MTX) { n = 2; return IND_MTX; }
  n = 0; return nullptr;
}

uint16_t indColor(uint8_t k) {
  bool flash = millis() < indFlashUntil[k];
  bool mtxOk = MATRIX_BLE && MC.on && matrixStatus == MTX_LINKED;
  switch (k) {
    case 0: if (!S.spkOn || S.volume == 0) return C_IND_OFF; break;
    case 1: if (!S.dacOn || !LINE_OUT) return C_IND_OFF; break;
    case 2: if (!MC.on || !MATRIX_BLE) return C_IND_OFF;
            if (!mtxOk) return (millis() / 400) % 2 ? C_ACCENT : C_IND_OFF;
            break;
    case 3: if (!MC.subs || !mtxOk) return C_IND_OFF; break;
  }
  return flash ? C_IND_ON : C_IND_RDY;
}

void drawIndicators() {                         // sul canvas, insieme al resto della pagina
  int n; const Ind* in = screenInds(n);
  for (int i = 0; i < n; i++) canvas.fillCircle(in[i].x, in[i].y, IND_R, indColor(in[i].kind));
}

// chiamata ad ogni colpo: accende i pallini delle uscite che stanno davvero lavorando
void flashIndicators(bool isSub, bool muted) {
  if (muted) return;
  uint32_t dur = isSub ? 50 : constrain(60000UL / max<uint16_t>(30, (uint16_t)S.bpm) * 35 / 100, 60UL, 160UL);
  uint32_t until = millis() + dur;
  if (!isSub) { indFlashUntil[0] = until; indFlashUntil[1] = until; indFlashUntil[2] = until; }
  else if (S.subdiv > 1) { indFlashUntil[0] = until; indFlashUntil[1] = until; indFlashUntil[3] = until; }
}

// mezza riga con interruttore (x = 10 oppure 405)
void toggleBox(int x, int y, int h, const char* title, const char* sub, bool on, uint8_t id) {
  fillBox(x, y, 385, h, 12, C_PANEL);
  if (sub && *sub) { text(title, x + 16, y + h / 2 - 11, F_SB, C_TEXT); text(sub, x + 16, y + h / 2 + 14, F_S, C_MUTED); }
  else text(title, x + 16, y + h / 2, F_SB, C_TEXT);
  toggleSwitch(x + 257, y + (h - 48) / 2, on, true, id, 118, 48);
}

void drawSet() {
  canvas.fillScreen(C_BG);
  topBar("IMPOSTAZIONI", true, 330);
  button(500, 6, 140, 44, S.testDac ? "Stop test" : "Test DAC", S.testDac ? C_RED : C_GREEN, B_TESTDAC, 0, F_SB);
  button(650, 6, 140, 44, "Display >", C_BLUE, B_DISP, 0, F_SB);
  settingRow(64, "Altoparlante esterno", "connettore SPK - click in sala", S.spkOn, true, B_SET_SPK);
#if LINE_OUT
  settingRow(150, "Uscita DAC (mixer)", "PCM5102 sullo slot TF - jack verso il mixer", S.dacOn, true, B_SET_DAC);
#else
  settingRow(150, "Uscita DAC (mixer)", "non attiva: LINE_OUT 1 in config.h", false, false, B_SET_DAC);
#endif
  stepperBox(10, 240, 74, "Volume SPK", String(S.volume) + "%", B_VOLM, B_VOLP, S.spkOn);
  stepperBox(405, 240, 74, "Volume DAC", String(S.dacVolume) + "%", B_DVOLM, B_DVOLP, S.dacOn && LINE_OUT);
  button(10, 326, 780, 74, "Cambia password", C_PANEL2, B_CHGPIN, 0, F_MB);
  // legenda dei pallini
  fillBox(10, 414, 780, 56, 12, C_PANEL);
  const uint16_t lc[4] = {C_IND_OFF, C_IND_RDY, C_IND_ON, C_ACCENT};
  const char* lt[4] = {"spento", "pronto", "suona", "ricerca"};
  for (int i = 0; i < 4; i++) {
    int lx = 40 + i * 190, ly = 442;
    canvas.fillCircle(lx, ly, 8, lc[i]);
    text(lt[i], lx + 18, ly, F_S, C_MUTED);
  }
  drawIndicators();
}

// ============================================================
//  MATRICE ESTERNA: setup del modulo Bluetooth
// ============================================================
void drawMtx() {
  canvas.fillScreen(C_BG);
  topBar("EXTERNAL UNIT", true, 450);
  { bool rot = MC.flipX && MC.flipY;                              // 180 gradi = specchia + capovolgi
    button(428, 8, 172, 46, rot ? "Ruota 180: ON" : "Ruota 180", rot ? C_GREEN : C_PANEL2, B_MTX_ROT, 0, F_SB); }
  button(610, 8, 180, 46, "Prova", C_BLUE, B_MTX_TEST, 0, F_MB);    // numeri dei moduli, poi tutto acceso
  bool ok = matrixStatus == MTX_LINKED;
  uint16_t stCol = ok ? C_GREEN : (matrixStatus == MTX_SEARCH ? C_ACCENT : C_MUTED);
  String info = String("External Unit: ") + matrixStatusName();
  if (ok) {
    if (mtxRssi) info += String("   segnale ") + mtxRssi + " dBm";
    info += String("   sincronia +-") + String(mtxRttUs / 2000.0, 1) + " ms";
  }
  settingRow(64, "External Unit Bluetooth", info, MC.on, true, B_SET_MTX, stCol);
  const int H = 58, Y0 = 150, DY = 66;           // 5 righe di riquadri
  stepperBox(10, Y0, H, "Luce", String(MC.intensity) + "/15", B_MTX_LUMM, B_MTX_LUMP);
  String d = MC.delayMs > 0 ? String("+") + MC.delayMs : String(MC.delayMs);
  stepperBox(405, Y0, H, "Ritardo luce", d + " ms", B_MTX_DLYM, B_MTX_DLYP);
  stepperBox(10, Y0 + DY, H, "Luce scritta\nBLE", String(MC.bleLum) + "/15", B_MTX_BLEM, B_MTX_BLEP);
  toggleBox(405, Y0 + DY, H, "Orologio a riposo", "a metronomo fermo", MC.idleClock, B_MTX_CLK);
  toggleBox(10, Y0 + 2 * DY, H, "Specchia", "sinistra / destra", MC.flipX, B_MTX_FX);
  toggleBox(405, Y0 + 2 * DY, H, "Capovolgi", "sopra / sotto", MC.flipY, B_MTX_FY);
  toggleBox(10, Y0 + 3 * DY, H, "Puntino suddiv.", "", MC.subs, B_MTX_SUBS);
  toggleBox(405, Y0 + 3 * DY, H, "BPM a riposo", "se l'orologio e' spento", MC.idleBpm, B_MTX_IDLE);
  stepperBox(405, Y0 + 4 * DY, H, "Potenza\nBluetooth", (mtxPwrDbm[min<uint8_t>(MC.txPwr, 7)] > 0 ? String("+") : String("")) + mtxPwrDbm[min<uint8_t>(MC.txPwr, 7)] + " dBm", B_MTX_PWRM, B_MTX_PWRP);
  toggleBox(10, Y0 + 4 * DY, H, "Modulo generico", MC.hwGeneric ? "non FC-16: si riavvia" : "OFF = FC-16 blu 4 in 1",
            MC.hwGeneric, B_MTX_HW);
  drawIndicators();
}

// ---- pagina Display: rotazione, colori, luminosita', click ----
const int DSP_Y0 = 62, DSP_STEP = 59, DSP_H = 55;
void choiceBox(int y, const char* title, const String& val, uint8_t idM, uint8_t idP, uint16_t col = 0) {
  fillBox(10, y, 780, DSP_H, 0, C_PANEL);
  text(title, 28, y + DSP_H / 2, F_MB, C_TEXT);
  button(400, y + 7, 70, DSP_H - 14, "-", C_PANEL2, idM, 0, F_L);
  if (col) fillBox(486, y + 15, 34, 34, 0, col);
  text(val, col ? 534 : 560, y + DSP_H / 2 + 1, F_MB, C_TEXT, col ? textdatum_t::middle_left : textdatum_t::middle_center);
  button(720, y + 7, 60, DSP_H - 14, "+", C_PANEL2, idP, 0, F_L);
}

void switchRow(int y, const char* title, const char* sub, bool on, uint8_t id) {
  fillBox(10, y, 780, DSP_H, 0, C_PANEL);
  text(title, 28, y + 21, F_MB, C_TEXT);
  text(sub, 28, y + 48, F_S, C_MUTED);
  toggleSwitch(640, y + 7, on, true, id, 140, DSP_H - 14);
}

void drawDisp() {
  canvas.fillScreen(C_BG);
  topBar("DISPLAY", true);
  int y = DSP_Y0;
  fillBox(10, y, 780, DSP_H, 0, C_PANEL);
  text("Rotazione schermo", 28, y + 21, F_MB, C_TEXT);
  text("tocca per girare di 180 gradi", 28, y + 48, F_S, C_MUTED);
  button(560, y + 4, 220, DSP_H - 8, DC.rot ? "180 gradi" : "Normale", C_PANEL2, B_ROT, 0, F_MB);
  choiceBox(y += DSP_STEP, "Colore principale", ACC_NAMES[DC.acc], B_ACC_M, B_ACC_P, C_ACCENT);
  choiceBox(y += DSP_STEP, "Colore battiti", BEAT_NAMES[DC.beat], B_BEAT_M, B_BEAT_P, C_BLUE);
  choiceBox(y += DSP_STEP, "Luminosita' schermo", String(DC.bl) + "%", B_BL_M, B_BL_P);
  switchRow(y += DSP_STEP, "Testo in modalita' LIVE", DC.liveBright ? "ben leggibile (palco illuminato)" : "discreto (grigio scuro)",
            DC.liveBright, B_LIVETXT);
  switchRow(y += DSP_STEP, "Click dei pulsanti", DC.click ? "leggero, dall'altoparlante esterno" : "disattivato",
            DC.click, B_CLICK);
  { const char* nm[3] = {"30 secondi", "1 minuto", "5 minuti"};
    choiceBox(y += DSP_STEP, "Standby schermo", nm[DC.stby], B_STB_M, B_STB_P); }
}

// ============================================================
//  CONFIGURAZIONE: impostazioni, Solo DAC, QR rete Metronomo, display
// ============================================================
bool onlyDac() { return LINE_OUT && S.dacOn && !S.spkOn; }

void menuCard(int x, int y, const String& title, const String& sub, uint16_t col, uint8_t id,
              uint16_t fg = C_TEXT, bool enabled = true) {
  const int H = 120;
  if (enabled) button(x, y, 385, H, "", col, id);
  else fillBox(x, y, 385, H, 10, C_PANEL);
  if (!enabled) fg = C_MUTED;
  text(fit(title, 360, F_L), x + 192, y + 44, F_L, fg, textdatum_t::middle_center);
  text(fit(sub, 360, F_S), x + 192, y + 88, F_S, enabled ? fg : C_MUTED, textdatum_t::middle_center);
}

// ============================================================
//  WI-FI
// ============================================================
void drawWifi() {
  canvas.fillScreen(C_BG);
  topBar("WI-FI", true);
  toggleSwitch(640, 6, wifiEnabled, true, B_WIFIPWR, 150, 44);
  fillBox(10, 66, 780, 78, 10, C_PANEL);
  if (!wifiEnabled) {
    text("Wi-Fi spento", 26, 92, F_MB, C_MUTED);
    text("accendilo con l'interruttore in alto a destra", 26, 124, F_S, C_MUTED);
  } else if (apMode) {
    text("Rete propria della MAIN UNIT: " + String(AP_SSID), 26, 92, F_MB, C_ACCENT);
    text("Password " + String(AP_PASS) + "   indirizzo " + pageUrl, 26, 124, F_S, C_MUTED);
  } else if (WiFi.status() == WL_CONNECTED) {
    text(fit("Collegato a " + WiFi.SSID(), 750, F_MB), 26, 92, F_MB, C_GREEN);
    text("Indirizzo " + WiFi.localIP().toString() + "   segnale " + String(WiFi.RSSI()) + " dBm", 26, 124, F_S, C_MUTED);
  } else {
    text("Non collegato", 26, 92, F_MB, C_RED);
  }
  text("Rete (SSID)", 14, 166, F_SB, C_MUTED);
  button(10, 180, 590, 60, "", C_PANEL2, B_WF_SSID);
  text(fit(wSsid.length() ? wSsid : String("tocca per scrivere"), 560, F_M), 26, 210, F_M, wSsid.length() ? C_TEXT : C_MUTED);
  button(610, 180, 180, 60, "Cerca reti", C_BLUE, B_WF_SCAN, 0, F_SB);
  text("Password", 14, 262, F_SB, C_MUTED);
  button(10, 276, 780, 60, "", C_PANEL2, B_WF_PASS);
  String mask; for (size_t i = 0; i < wPass.length(); i++) mask += '*';
  text(fit(mask.length() ? mask : String("tocca per scrivere (vuota = rete aperta)"), 750, F_M), 26, 306, F_M, mask.length() ? C_TEXT : C_MUTED);
  button(10, 356, 780, 74, "Salva e connetti", C_GREEN, B_WF_GO, 0, F_L);
  if (wifiMsg.length()) text(fit(wifiMsg, 780, F_SB), 10, 452, F_SB, C_ACCENT);
}

void drawWScan() {
  canvas.fillScreen(C_BG);
  topBar("Reti Wi-Fi trovate", true);
  drawList((int)wscan.size(), [](int i, int x, int y) {
    text(fit(wscan[i].ssid, 400, F_MB), x + 16, y + ROW_H / 2, F_MB, C_TEXT);
    text(String(wscan[i].open ? "aperta  " : "") + wscan[i].rssi + " dBm", x + LIST_W - 14, y + ROW_H / 2, F_S, C_MUTED,
         textdatum_t::middle_right);
  }, "Nessuna rete trovata");
}

void doWifiScan() {
  wifiMsg = "";
  if (!wifiEnabled) { wifiMsg = "Accendi prima il Wi-Fi"; drawScreen(); return; }
  fillBox(150, 200, 500, 80, 12, C_PANEL2);
  text("Ricerca reti...", 400, 240, F_MB, C_TEXT, textdatum_t::middle_center);
  canvas.pushSprite(0, 0);
  if (apMode) WiFi.mode(WIFI_AP_STA);
  int n = WiFi.scanNetworks();
  wscan.clear();
  for (int i = 0; i < n; i++) {
    String ss = WiFi.SSID(i);
    if (!ss.length()) continue;
    bool dup = false;
    for (auto& w : wscan) if (w.ssid == ss) { dup = true; break; }
    if (dup) continue;
    wscan.push_back({ss, (int)WiFi.RSSI(i), WiFi.encryptionType(i) == WIFI_AUTH_OPEN});
  }
  WiFi.scanDelete();
  std::sort(wscan.begin(), wscan.end(), [](const WScan& a, const WScan& b) { return a.rssi > b.rssi; });
  goScreen(SCR_WSCAN);
}

void doWifiConnect() {
  fillBox(100, 190, 600, 100, 12, C_PANEL2);
  text("Connessione a", 400, 220, F_M, C_TEXT, textdatum_t::middle_center);
  text(fit(wSsid, 560, F_MB), 400, 255, F_MB, C_ACCENT, textdatum_t::middle_center);
  canvas.pushSprite(0, 0);
  if (!wifiEnabled) { wifiEnabled = true; saveWifiPower(); }
  if (wifiReconnect(wSsid, wPass)) wifiMsg = "Collegato. Rete salvata.";
  else wifiMsg = "Connessione non riuscita: controlla nome e password";
  drawScreen();
}

void openWifi() {
  prefs.begin("metro", true);
  wSsid = prefs.getString("wssid", "");
  wPass = prefs.getString("wpass", "");
  prefs.end();
  if (!wSsid.length() && WiFi.status() == WL_CONNECTED) wSsid = WiFi.SSID();
  wifiMsg = "";
  goScreen(SCR_WIFI);
}

void drawMenu() {
  canvas.fillScreen(C_BG);
  topBar("CONFIGURAZIONE", true);
  String addr = pageUrl; addr.replace("http://", "");
  menuCard(10, 66, "IMPOSTAZIONI", String("uscite: ") + outputName(), C_BLUE, B_SET);
  menuCard(405, 66, onlyDac() ? "SOLO DAC: ATTIVO" : "SOLO DAC",
           onlyDac() ? "tocca per riattivare anche l'altoparlante" : "altoparlante spento, click solo al mixer/cuffia",
           onlyDac() ? C_GREEN : C_PANEL2, B_ONLYDAC, C_TEXT, LINE_OUT);
  menuCard(10, 196, "QR RETE METRONOMO", String("protetto da password"), C_PANEL2, B_QRMENU);
  menuCard(405, 196, "DISPLAY", "rotazione, colori, luminosita'", C_PANEL2, B_DISP);
  menuCard(10, 326, "WI-FI", !wifiEnabled ? String("spento") : apMode ? String("rete propria ") + AP_SSID : (WiFi.status() == WL_CONNECTED ? WiFi.SSID() : String("non collegato")),
           C_PANEL2, B_WIFI);
  menuCard(405, 326, "SETUP EXTERNAL UNIT", String("External Unit Bluetooth: ") + matrixStatusName(), C_PANEL2, B_MTXPAGE);
}

// ============================================================
//  PASSWORD (tastierino numerico) per aprire il QR rete Metronomo
// ============================================================
enum PinStepT { PM_OPEN, PM_CUR, PM_NEW, PM_CONF };
PinStepT  pinStep = PM_OPEN;
ScreenId pinTarget = SCR_QR, pinBack = SCR_MENU;
String   pinText = "", pinMsg = "", pinNew = "";
bool     pinMsgOk = false;

void openPin(PinStepT m, ScreenId target, ScreenId back) {
  pinStep = m; pinTarget = target; pinBack = back;
  pinText = ""; pinMsg = ""; pinNew = ""; pinMsgOk = false;
  goScreen(SCR_PIN);
}

void drawPin() {
  canvas.fillScreen(C_BG);
  topBar(pinStep == PM_CUR ? "Password attuale" : pinStep == PM_NEW ? "Nuova password (4 cifre)" :
         pinStep == PM_CONF ? "Ripeti la nuova password" : "Password", true);
  fillBox(250, 66, 300, 64, 0, C_PANEL);
  String dots; for (size_t i = 0; i < pinText.length(); i++) dots += "* ";
  text(dots.length() ? dots : String("- - - -"), 400, 98, F_L, dots.length() ? C_TEXT : C_MUTED, textdatum_t::middle_center);
  if (pinMsg.length()) text(pinMsg, 400, 148, F_SB, pinMsgOk ? C_GREEN : C_RED, textdatum_t::middle_center);
  const char* keys = "123456789";
  for (int i = 0; i < 9; i++)
    button(250 + (i % 3) * 104, 164 + (i / 3) * 76, 92, 68, String(keys[i]), C_PANEL2, B_PINKEY, (int16_t)keys[i], F_L);
  button(250, 392, 92, 68, "<", C_PANEL2, B_PINDEL, 0, F_L);
  button(354, 392, 92, 68, "0", C_PANEL2, B_PINKEY, (int16_t)'0', F_L);
  button(458, 392, 92, 68, "OK", C_GREEN, B_PINOK, 0, F_L);
}

// ============================================================
//  DISEGNO GENERALE
// ============================================================
// ============================================================
//  MISURA AVANZATA (pressione lunga 2 s su MISURA): numeratore, denominatore e preset
// ============================================================
int sigNum() { return SIGS[P.sig].beats; }
int sigDen() { const char* p = strchr(SIGS[P.sig].label, '/'); return p ? atoi(p + 1) : 4; }
void setSigND(int n, int d) {
  for (uint8_t i = 0; i < SIG_COUNT; i++) {
    const char* p = strchr(SIGS[i].label, '/');
    if (SIGS[i].beats == n && p && atoi(p + 1) == d) { applySig(i, ""); return; }
  }
}
void drawSig() {
  canvas.fillScreen(C_BG);
  topBar("MISURA AVANZATA", true);
  fillBox(10, 66, 780, 110, 0, C_PANEL);
  text(SIGS[P.sig].label, 400, 112, FN(5), C_ACCENT, textdatum_t::middle_center);
  text(String(sigNum()) + (sigNum() == 1 ? " battito" : " battiti") + " per misura", 400, 156, F_S, C_MUTED, textdatum_t::middle_center);
  stepperBox(10, 190, 90, "Numeratore", String(sigNum()), B_SIG_NM, B_SIG_NP);
  stepperBox(405, 190, 90, "Denominatore", String(sigDen()), B_SIG_DM, B_SIG_DP);
  text("Preset", 14, 316, F_SB, C_MUTED);
  for (uint8_t i = 0; i < 5; i++) {                      // SIGS[0..4] = 2/4 3/4 4/4 5/4 6/8
    bool cur = P.sig == i;
    button(10 + i * 158, 336, 148, 90, SIGS[i].label, cur ? C_ACCENT : C_PANEL2, B_SIG_PRESET, i, F_L, cur ? C_BG : C_TEXT);
  }
  text("Tieni premuto MISURA per 1 secondo per tornare qui", 400, 452, F_S, C_MUTED, textdatum_t::middle_center);
}

// dimensione dei testi per schermata: CONFIGURAZIONE +30%, principale / IMPOSTAZIONI / DISPLAY / EXTERNAL UNIT +20%
uint8_t fontSetFor(ScreenId sc) {
  switch (sc) {
    case SCR_MENU: return 2;
    case SCR_MAIN: case SCR_SET: case SCR_DISP: case SCR_MTX: return 1;
    default: return 0;
  }
}
void drawScreen() {
  fontSet = fontSetFor(screen);
  btns.clear();
  switch (screen) {
    case SCR_MAIN: drawMain(); break;
    case SCR_LIB:  drawLib();  break;
    case SCR_PL:   drawPl();   break;
    case SCR_PICK: drawPick(); break;
    case SCR_EDIT: drawEdit(); break;
    case SCR_KBD:  drawKbd();  break;
    case SCR_LIVE: drawLive(); break;
    case SCR_QR:   drawQr();   break;
    case SCR_SET:  drawSet();  break;
    case SCR_MTX:  drawMtx();  break;
    case SCR_DISP: drawDisp(); break;
    case SCR_MENU: drawMenu(); break;
    case SCR_WIFI: drawWifi(); break;
    case SCR_WSCAN: drawWScan(); break;
    case SCR_PIN:  drawPin();  break;
    case SCR_SIG:  drawSig();  break;
  }
  canvas.pushSprite(0, 0);
  if (screen == SCR_MAIN) { drawBpmSprite(); drawBeatSprite(); }
}

void goScreen(ScreenId s) {
  screen = s;
  listTop = 0; listSel = -1; hint = ""; delPendingUntil = 0;
  drawScreen();
}

void ensureVisible() {
  if (listSel < listTop) listTop = listSel;
  if (listSel >= listTop + ROWS) listTop = listSel - ROWS + 1;
  if (listTop < 0) listTop = 0;
}

// ============================================================
//  AZIONI
// ============================================================
void startEdit(const Song& s, uint32_t id, ScreenId ret) {
  editSong = s; editId = id; editReturn = ret;
  screen = SCR_EDIT;
  drawScreen();
}

void tapTempo() {
  static uint32_t taps[5]; static uint8_t nTaps = 0;
  uint32_t now = millis();
  if (nTaps && now - taps[nTaps - 1] > 2000) nTaps = 0;
  if (nTaps == 5) { memmove(taps, taps + 1, 4 * sizeof(uint32_t)); nTaps = 4; }
  taps[nTaps++] = now;
  if (nTaps >= 2) {
    uint32_t avg = (taps[nTaps - 1] - taps[0]) / (nTaps - 1);
    if (avg > 0) setBpm((60000 + avg / 2) / avg);
    drawBpmSprite();
  }
}

void onRowTap(int idx) {
  if (screen == SCR_WSCAN) {
    if (idx < (int)wscan.size()) { wSsid = wscan[idx].ssid; wPass = ""; wifiMsg = ""; if (wscan[idx].open) { screen = SCR_WIFI; drawScreen(); } else { openKeyboard(KB_WIFI_PASS, ""); drawScreen(); } }
    return;
  }
  bool again = idx == listSel;
  listSel = idx;
  hint = "";
  if (screen == SCR_PICK) {
    lib.playlists[openPl].ids.push_back(lib.songs[idx].id);
    lib.save();
    hint = "Aggiunto: " + fit(lib.songs[idx].name, 380, F_SB);
  } else if (again) {
    if (screen == SCR_LIB && libTab == 0) { P.pl = -1; loadSong(lib.songs[idx]); goScreen(SCR_MAIN); return; }
    if (screen == SCR_LIB && libTab == 1) { openPl = idx; goScreen(SCR_PL); return; }
    if (screen == SCR_PL) { playPlaylist(openPl, idx); goScreen(SCR_MAIN); return; }
  }
  drawScreen();
}

void onButton(Btn b) {
  switch (b.id) {
    // ---- metronomo ----
    case B_BPM:   setBpm(S.bpm + b.arg); drawBpmSprite(); break;
    case B_TAP:   tapTempo(); break;
    case B_PREV:  stepSong(-1); drawScreen(); break;
    case B_NEXT:  stepSong(1);  drawScreen(); break;
    case B_SIG:   applySig((P.sig + 1) % SIG_COUNT, ""); drawScreen(); break;
    case B_SUB:   S.subdiv = S.subdiv % 4 + 1; drawScreen(); break;
    case B_SIG_NM: setSigND(constrain(sigNum() - 1, 1, 12), sigDen()); drawScreen(); break;
    case B_SIG_NP: setSigND(constrain(sigNum() + 1, 1, 12), sigDen()); drawScreen(); break;
    case B_SIG_DM: setSigND(sigNum(), sigDen() > 2 ? sigDen() / 2 : 2);  drawScreen(); break;
    case B_SIG_DP: setSigND(sigNum(), sigDen() < 16 ? sigDen() * 2 : 16); drawScreen(); break;
    case B_SIG_PRESET: applySig(b.arg, ""); drawScreen(); break;
    case B_SOUND: S.sound = (S.sound + 1) % SND_COUNT; saveAudioPrefs(); drawScreen(); break;
    case B_SET:     goScreen(SCR_SET); break;
    case B_MENU:    goScreen(SCR_MENU); break;
    case B_WIFI:    openPin(PM_OPEN, SCR_WIFI, SCR_MENU); break;
    case B_WIFIPWR:
      if (!wifiEnabled) {
        fillBox(150, 200, 500, 80, 0, C_PANEL2);
        text("Accensione Wi-Fi...", 400, 240, F_MB, C_TEXT, textdatum_t::middle_center);
        canvas.pushSprite(0, 0);
      }
      wifiSetEnabled(!wifiEnabled); wifiMsg = ""; drawScreen(); break;
    case B_WF_SSID: openKeyboard(KB_WIFI_SSID, wSsid); drawScreen(); break;
    case B_WF_PASS: openKeyboard(KB_WIFI_PASS, wPass); drawScreen(); break;
    case B_WF_SCAN: doWifiScan(); break;
    case B_WF_GO:   doWifiConnect(); break;
    case B_ONLYDAC:
      if (!LINE_OUT) break;
      if (onlyDac()) { S.spkOn = true; } else { S.spkOn = false; S.dacOn = true; }
      saveAudioPrefs(); drawScreen(); break;
    case B_TESTDAC: S.testUntil = millis() + 12000; S.testDac = !S.testDac; drawScreen(); break;
    case B_DVOLM:   S.dacVolume = max(0, S.dacVolume - 10);   saveAudioPrefs(); drawScreen(); break;
    case B_DVOLP:   S.dacVolume = min(100, S.dacVolume + 10); saveAudioPrefs(); drawScreen(); break;
    case B_DISP:    dispReturn = screen; goScreen(SCR_DISP); break;
    case B_CLICK:   DC.click = !DC.click; saveDispPrefs(); drawScreen(); break;
    case B_QRMENU:  openPin(PM_OPEN, SCR_QR, SCR_MENU); break;
    case B_CHGPIN:  openPin(PM_CUR, SCR_SET, SCR_SET); break;
    case B_PINKEY:
      if (pinText.length() < 4) pinText += (char)b.arg;
      pinMsg = "";
      if (pinText.length() == 4) { onButton({0, 0, 0, 0, B_PINOK, 0, 0}); break; }
      drawScreen(); break;
    case B_PINDEL:  if (pinText.length()) pinText.remove(pinText.length() - 1); pinMsg = ""; drawScreen(); break;
    case B_PINOK: {
      String t = pinText; pinText = "";
      if (pinStep == PM_OPEN || pinStep == PM_CUR) {
        if (t != pinCode) { pinMsg = "Password errata"; drawScreen(); break; }
        pinMsg = "";
        if (pinStep == PM_CUR) { pinStep = PM_NEW; drawScreen(); break; }
        if (pinTarget == SCR_QR) { qrReturn = SCR_MENU; screen = SCR_QR; drawScreen(); }
        else openWifi();
      } else if (pinStep == PM_NEW) {
        if (t.length() != 4) { pinMsg = "Servono 4 cifre"; drawScreen(); break; }
        pinNew = t; pinStep = PM_CONF; pinMsg = ""; drawScreen();
      } else {
        if (t != pinNew) { pinStep = PM_NEW; pinMsg = "Non coincidono: riprova"; drawScreen(); break; }
        pinCode = t; savePin();
        pinMsg = "Password cambiata"; pinMsgOk = true; drawScreen();
        delay(1200);
        pinMsgOk = false; goScreen(SCR_SET);
      }
      break;
    }
    case B_ROT:     DC.rot = DC.rot ? 0 : 2; saveDispPrefs(); tft.setRotation(DC.rot); drawScreen(); break;
    case B_ACC_M:   DC.acc = (DC.acc + N_ACC - 1) % N_ACC; saveDispPrefs(); drawScreen(); break;
    case B_ACC_P:   DC.acc = (DC.acc + 1) % N_ACC; saveDispPrefs(); drawScreen(); break;
    case B_BEAT_M:  DC.beat = (DC.beat + N_BEAT - 1) % N_BEAT; saveDispPrefs(); drawScreen(); break;
    case B_BEAT_P:  DC.beat = (DC.beat + 1) % N_BEAT; saveDispPrefs(); drawScreen(); break;
    case B_LIVETXT: DC.liveBright = !DC.liveBright; saveDispPrefs(); drawScreen(); break;
    case B_STB_M:   DC.stby = DC.stby ? DC.stby - 1 : 0; saveDispPrefs(); drawScreen(); break;
    case B_STB_P:   DC.stby = min(2, DC.stby + 1);       saveDispPrefs(); drawScreen(); break;
    case B_BL_M:    DC.bl = max(10, DC.bl - 10); saveDispPrefs(); applyBacklight(); drawScreen(); break;
    case B_BL_P:    DC.bl = min(100, DC.bl + 10); saveDispPrefs(); applyBacklight(); drawScreen(); break;
    case B_SET_SPK: S.spkOn = !S.spkOn; saveAudioPrefs(); drawScreen(); break;
    case B_SET_DAC: S.dacOn = !S.dacOn; saveAudioPrefs(); drawScreen(); break;
    case B_SET_MTX:  MC.on = !MC.on; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_SUBS: MC.subs = !MC.subs; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_LUMM: MC.intensity = MC.intensity ? MC.intensity - 1 : 0; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_LUMP: MC.intensity = min(15, MC.intensity + 1); saveAudioPrefs(); drawScreen(); break;
    case B_MTX_DLYM: MC.delayMs = max(-100, MC.delayMs - 5); saveAudioPrefs(); drawScreen(); break;
    case B_MTX_DLYP: MC.delayMs = min(100, MC.delayMs + 5); saveAudioPrefs(); drawScreen(); break;
    case B_MTXPAGE:  goScreen(SCR_MTX); break;
    case B_MTX_ROT: { bool r = MC.flipX && MC.flipY; MC.flipX = MC.flipY = !r; mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break; }
    case B_MTX_FX:   MC.flipX = !MC.flipX;         mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_FY:   MC.flipY = !MC.flipY;         mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_HW:   MC.hwGeneric = !MC.hwGeneric; mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_IDLE: MC.idleBpm = !MC.idleBpm;     mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_BLEM: MC.bleLum = MC.bleLum ? MC.bleLum - 1 : 0; mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_BLEP: MC.bleLum = min(15, MC.bleLum + 1);        mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_CLK:  MC.idleClock = !MC.idleClock;              mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_PWRM: MC.txPwr = MC.txPwr ? MC.txPwr - 1 : 0;   mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_PWRP: MC.txPwr = min(7, MC.txPwr + 1);          mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_RPM:  MC.rectPct = max(30, MC.rectPct - 10); mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_RPP:  MC.rectPct = min(90, MC.rectPct + 10); mtxCfgDirty = true; saveAudioPrefs(); drawScreen(); break;
    case B_MTX_TEST: mtxTestReq = true; break;     // la matrice mostra 1-2-3-4 sui moduli, poi tutto acceso
    case B_VOLM:  S.volume = max(0, S.volume - 10);
                  if (screen == SCR_MAIN) S.dacVolume = max(0, S.dacVolume - 10);     // schermata principale: SPK e DAC insieme
                  saveAudioPrefs(); drawScreen(); break;
    case B_VOLP:  S.volume = min(100, S.volume + 10);
                  if (screen == SCR_MAIN) S.dacVolume = min(100, S.dacVolume + 10);
                  saveAudioPrefs(); drawScreen(); break;
    case B_RUN:   toggleRun(); drawScreen(); break;
    case B_BEAT: {
      uint8_t a = S.accents[b.arg];
      S.accents[b.arg] = a == 2 ? 1 : (a == 1 ? 0 : 2);
      drawBeatSprite();
      break;
    }
    case B_LIB:   libTab = 0; goScreen(SCR_LIB); break;
    case B_LIVE:      goScreen(SCR_LIVE); break;
    case B_QR:
      qrReturn = screen; screen = SCR_QR; drawScreen();
      break;
    case B_SHEETSYNC:
      hint = "Scarico dal foglio Google..."; drawScreen();
      syncFromSheet();
      listTop = 0; listSel = -1; hint = syncMsg;
      drawScreen();
      break;
    case B_CLOUD_UL:
      hint = "Carico sul foglio Google..."; drawScreen();
      uploadToSheet();
      hint = syncMsg;
      drawScreen();
      break;
    case B_LIVE_EXIT: goScreen(SCR_MAIN); break;
    case B_SONGINFO:
      if (P.pl >= 0) { openPl = P.pl; goScreen(SCR_PL); }
      else { libTab = 0; goScreen(SCR_LIB); }
      break;
    case B_SAVESONG: {
      Song s; s.bpm = S.bpm; s.sig = P.sig; s.sub = S.subdiv; s.acc = currentAccents();
      editSong = s; editId = 0; editReturn = SCR_MAIN;
      openKeyboard(KB_SONG_NAME, "");      // prima il titolo, poi l'editor
      drawScreen();
      break;
    }

    // ---- liste ----
    case B_ROW:  onRowTap(b.arg); break;
    case B_UP:   listTop = max(0, listTop - ROWS); drawScreen(); break;
    case B_DOWN: {
      int count = screen == SCR_PL ? lib.playlists[openPl].ids.size()
                : (screen == SCR_LIB && libTab == 1) ? lib.playlists.size() : lib.songs.size();
      if (listTop + ROWS < count) listTop += ROWS;
      drawScreen();
      break;
    }
    case B_TAB_SONGS: libTab = 0; goScreen(SCR_LIB); break;
    case B_TAB_PL:    libTab = 1; goScreen(SCR_LIB); break;
    case B_BACK:
      S.testDac = false;
      if (screen == SCR_QR) { int keep = openPl; goScreen(qrReturn); openPl = keep; }
      else if (screen == SCR_KBD) { screen = (kbdTarget == KB_SONG_NAME) ? SCR_EDIT : (kbdTarget >= KB_WIFI_SSID) ? SCR_WIFI : SCR_LIB; drawScreen(); }
      else if (screen == SCR_WIFI) goScreen(SCR_MENU);
      else if (screen == SCR_WSCAN) goScreen(SCR_WIFI);
      else if (screen == SCR_EDIT) goScreen(editReturn);
      else if (screen == SCR_PL) { libTab = 1; goScreen(SCR_LIB); }
      else if (screen == SCR_PICK) { int keep = openPl; goScreen(SCR_PL); openPl = keep; }
      else if (screen == SCR_MTX) goScreen(SCR_MENU);
      else if (screen == SCR_DISP) goScreen(dispReturn);
      else if (screen == SCR_PIN) { pinText = ""; goScreen(pinBack); }
      else if (screen == SCR_SET) goScreen(SCR_MENU);
      else goScreen(SCR_MAIN);
      break;

    // ---- libreria ----
    case B_LOAD:
      if (listSel >= 0) { P.pl = -1; loadSong(lib.songs[listSel]); goScreen(SCR_MAIN); }
      break;
    case B_OPEN:
      if (listSel >= 0) { openPl = listSel; goScreen(SCR_PL); }
      break;
    case B_NEW:
      if (libTab == 0) { Song s; s.bpm = S.bpm; s.sig = P.sig; s.sub = S.subdiv; startEdit(s, 0, SCR_LIB); }
      else { openKeyboard(KB_PL_NEW, ""); drawScreen(); }
      break;
    case B_EDIT:
      if (listSel >= 0) startEdit(lib.songs[listSel], lib.songs[listSel].id, SCR_LIB);
      break;
    case B_RENAME:
      if (listSel >= 0) { openKeyboard(KB_PL_RENAME, lib.playlists[listSel].name); drawScreen(); }
      break;
    case B_DEL:
      if (listSel < 0) break;
      if (millis() < delPendingUntil) {
        if (libTab == 0) lib.removeSong(lib.songs[listSel].id);
        else {
          lib.playlists.erase(lib.playlists.begin() + listSel);
          if (P.pl == listSel) P.pl = -1; else if (P.pl > listSel) P.pl--;
        }
        lib.save(); fixPlayer();
        listSel = -1; delPendingUntil = 0;
      } else {
        delPendingUntil = millis() + 3000;
      }
      drawScreen();
      break;

    // ---- playlist ----
    case B_PL_PLAY: playPlaylist(openPl, max(0, listSel)); goScreen(SCR_MAIN); break;
    case B_PL_ADD:  { int keep = openPl; goScreen(SCR_PICK); openPl = keep; } break;
    case B_PICK_DONE: { int keep = openPl; goScreen(SCR_PL); openPl = keep; } break;
    case B_PL_MUP:
    case B_PL_MDOWN: {
      auto& ids = lib.playlists[openPl].ids;
      int j = listSel + (b.id == B_PL_MUP ? -1 : 1);
      if (listSel >= 0 && j >= 0 && j < (int)ids.size()) {
        std::swap(ids[listSel], ids[j]);
        if (P.pl == openPl) { if (P.pos == listSel) P.pos = j; else if (P.pos == j) P.pos = listSel; }
        listSel = j; ensureVisible(); lib.save();
      }
      drawScreen();
      break;
    }
    case B_PL_REMOVE: {
      auto& ids = lib.playlists[openPl].ids;
      if (listSel >= 0 && listSel < (int)ids.size()) {
        ids.erase(ids.begin() + listSel);
        if (listSel >= (int)ids.size()) listSel = ids.size() - 1;
        lib.save(); fixPlayer();
      }
      drawScreen();
      break;
    }

    // ---- editor ----
    case B_ED_NAME: openKeyboard(KB_SONG_NAME, editSong.name); drawScreen(); break;
    case B_ED_BPM:  editSong.bpm = constrain(editSong.bpm + b.arg, 30, 250); drawScreen(); break;
    case B_ED_SIG:  editSong.sig = (editSong.sig + 1) % SIG_COUNT; editSong.acc = ""; drawScreen(); break;
    case B_ED_SUB:  editSong.sub = editSong.sub % 4 + 1; drawScreen(); break;
    case B_ED_SAVE: {
      editSong.name.trim();
      if (!editSong.name.length()) editSong.name = "Senza titolo";
      uint32_t id = editId;
      Song* s = editId ? lib.byId(editId) : nullptr;
      if (s) { uint32_t keepId = s->id; *s = editSong; s->id = keepId; lib.sortSongs(); }
      else id = lib.addSong(editSong);
      lib.save();
      if (P.songId == id || editReturn == SCR_MAIN) { Song* cur = lib.byId(id); if (cur) { P.songId = id; P.songName = cur->name; } }
      goScreen(editReturn);
      break;
    }

    // ---- tastiera ----
    case B_KEY:
      if ((int)kbdText.length() < kbdMax()) { kbdText += (char)b.arg; kbdShift = false; }
      drawScreen();
      break;
    case B_KBD_SPACE: if ((int)kbdText.length() < kbdMax()) kbdText += ' '; drawScreen(); break;
    case B_KBD_BS:    if (kbdText.length()) kbdText.remove(kbdText.length() - 1); drawScreen(); break;
    case B_KBD_SHIFT: kbdShift = !kbdShift; drawScreen(); break;
    case B_KBD_SYM:   kbdSym = !kbdSym; drawScreen(); break;
    case B_KBD_OK: {
      String t = kbdText;
      if (kbdTarget == KB_WIFI_SSID) { wSsid = t; screen = SCR_WIFI; drawScreen(); break; }
      if (kbdTarget == KB_WIFI_PASS) { wPass = t; screen = SCR_WIFI; drawScreen(); break; }
      t.trim();
      if (kbdTarget == KB_SONG_NAME) { editSong.name = t; screen = SCR_EDIT; drawScreen(); break; }
      if (!t.length()) t = "Playlist";
      if (kbdTarget == KB_PL_NEW) { Playlist p; p.name = t; lib.playlists.push_back(p); }
      else if (listSel >= 0 && listSel < (int)lib.playlists.size()) lib.playlists[listSel].name = t;
      lib.save();
      libTab = 1; goScreen(SCR_LIB);
      break;
    }
  }
}

// ============================================================
//  LOOP UI
// ============================================================
// tocco remoto (pagina web REMOTE CONTROL): 1 = premi alle coordinate, 2 = rilascia
volatile int16_t remX = 0, remY = 0;
void longPressBtn(uint8_t id) {            // azioni a pressione lunga (1 s)
  if (id == B_SIG) goScreen(SCR_SIG);
  else if (id == B_LIB) {                  // TAP largo <-> normale
    tapWide = !tapWide;
    prefs.begin("metro", false); prefs.putBool("tapw", tapWide); prefs.end();
    drawScreen();
  }
}
volatile uint8_t remPhase = 0;      // 3 = pressione lunga (1 s) alle coordinate
static bool     sigHold = false;     // MISURA premuto: tocco breve = cambia misura, 2 s = modalita' avanzata
static uint32_t sigT = 0;
static Btn      sigBtn;

// ---- standby: schermo nero con un pallino blu che fluttua; basta toccare per riattivare ----
static const uint32_t STBY_MS[3] = {30000, 60000, 300000};
static const int      BL_STBY = 30, BL_STBY_LONG = 20;   // luminosita' % col salvaschermo
static const uint32_t BL_STBY_LONG_MS = 60000;           // dopo 1 min di salvaschermo
static uint32_t       standbyT = 0;
void enterStandby() { standby = true; standbyT = millis(); tft.fillScreen(rgb(0, 0, 0)); applyBacklight(BL_STBY); }
void exitStandby()  { standby = false; lastActivity = millis(); drawScreen(); applyBacklight(); }
void standbyDot() {
  static uint32_t last = 0; static int px = -100, py = -100;
  if (millis() - last < 33) return;
  last = millis();
  float t = millis() / 1000.0f;
  int x = 400 + (int)(330 * sinf(t * 0.37f)), y = 240 + (int)(190 * sinf(t * 0.53f + 1.0f));
  if (px >= 0) tft.fillCircle(px, py, 16, rgb(0, 0, 0));
  tft.fillCircle(x, y, 14, C_BLUE);
  px = x; py = y;
}

void handleTouch() {
  static bool wasDown = false;
  static uint32_t lastT = 0;
  int32_t x, y;
  bool down = tft.getTouch(&x, &y);
  if (standby && remPhase == 3) remPhase = 1;      // da standby ogni tocco sveglia soltanto
  if (remPhase == 3) {
    remPhase = 0;
    bool hit = false;
    if (screen == SCR_MAIN) for (auto& q : btns) if ((q.id == B_SIG || q.id == B_LIB) && remX >= q.x && remX < q.x + q.w && remY >= q.y && remY < q.y + q.h) hit = true;
    if (hit) {
      if (DC.click) S.uiClick = true;
      bool lib = false;
      for (auto& q : btns) if (q.id == B_LIB && remX >= q.x && remX < q.x + q.w && remY >= q.y && remY < q.y + q.h) lib = true;
      longPressBtn(lib ? B_LIB : B_SIG);
    }
    else remPhase = 1;
  }
  if (remPhase == 1)      { down = true; x = remX; y = remY; remPhase = 2; lastT = 0; }
  else if (remPhase == 2) { remPhase = 0; if (!down) wasDown = true; }   // un giro con il dito "alzato" tra due tocchi
  if (down) lastActivity = millis();
  if (standby) { if (down) exitStandby(); wasDown = down; return; }   // il tocco che sveglia non preme nulla
  if (down && !wasDown && millis() - lastT > 120) {
    lastT = millis();
    for (int i = btns.size() - 1; i >= 0; i--) {
      Btn b = btns[i];
      if (x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h) {
        if ((b.id == B_SIG || b.id == B_LIB) && screen == SCR_MAIN) {      // si decide al rilascio (breve) o dopo 2 s (lunga)
          sigHold = true; sigT = millis(); sigBtn = b;
          if (DC.click) S.uiClick = true;
          drawBtnFace(tft, b, true);
          break;
        }
        if (screen != SCR_LIVE) {                       // in concerto niente click ne' lampi sui pulsanti
          if (DC.click) S.uiClick = true;               // click leggero
          if (b.kind) {                                 // il pulsante cambia colore (segue il colore principale)
            drawBtnFace(tft, b, true);
            delay(60);
            canvas.pushSprite(0, 0);                    // torna com'era (l'azione ridisegna se serve)
            if (screen == SCR_MAIN) { drawBpmSprite(); drawBeatSprite(); }
          }
        }
        onButton(b);
        break;
      }
    }
  }
  wasDown = down;
  if (sigHold) {
    if (down && millis() - sigT >= 1000) { sigHold = false; if (DC.click) S.uiClick = true; longPressBtn(sigBtn.id); }
    else if (!down) {
      sigHold = false;
      canvas.pushSprite(0, 0);
      if (screen == SCR_MAIN) { drawBpmSprite(); drawBeatSprite(); }
      onButton(sigBtn);
    }
  }
}

// ultima sessione (brano, playlist, BPM, misura, suddivisione, accenti): salvata a metronomo fermo, ripresa all'accensione
void saveSessionIfChanged() {
  static String last = "";
  String snap = String(P.pl) + "|" + P.pos + "|" + P.songId + "|" + S.bpm + "|" + P.sig + "|" + S.subdiv + "|" + currentAccents();
  if (snap == last) return;
  last = snap;
  prefs.begin("metro", false);
  prefs.putInt("lpl", P.pl); prefs.putInt("lpos", P.pos); prefs.putUInt("lsid", P.songId);
  prefs.putUShort("lbpm", S.bpm); prefs.putUChar("lsig", P.sig); prefs.putUChar("lsub", S.subdiv);
  prefs.putString("lacc", currentAccents());
  prefs.end();
}

void updateUi() {
  if (!standby) {
    if (S.running || S.testDac) lastActivity = millis();
    else if (millis() - lastActivity > STBY_MS[DC.stby]) enterStandby();
  } else {
    if (S.running) exitStandby();
    else {
      standbyDot();
      if (millis() - standbyT >= BL_STBY_LONG_MS) applyBacklight(BL_STBY_LONG);
      if (mtxCfgAdopted) { mtxCfgAdopted = false; saveAudioPrefs(); }
      return;
    }
  }
  static uint32_t lastSess = 0;
  if (!S.running && millis() - lastSess > 2000) { lastSess = millis(); saveSessionIfChanged(); }
  static uint32_t lastBeat = 0, flashOffAt = 0;
  static uint8_t lastSub = 255;
  static bool lastRunning = false;

  if (screen == SCR_MAIN) {                         // simboli Wi-Fi / Bluetooth: solo se cambiano
    static uint32_t lastIco = 0; static int lastW = 99; static uint8_t lastB = 99;
    if (millis() - lastIco > 1500) {
      lastIco = millis();
      int w = wifiLevel(); uint8_t bt = btState();
      if (w != lastW || bt != lastB) { lastW = w; lastB = bt; drawStatusIcons(tft); }
    }
  }
  if (screen == SCR_MAIN) {
    uint32_t bc = S.beatCounter;
    uint8_t sb = S.currentSub;
    bool run = S.running;
    if (bc != lastBeat || sb != lastSub || run != lastRunning) {
      bool newBeat = bc != lastBeat && run;
      lastBeat = bc; lastSub = sb; lastRunning = run;
      drawBeatSprite();
      if (newBeat && S.accents[S.currentBeat] != 0) {
        drawFrame(S.currentBeat == 0 && S.beats > 1 ? C_ACCENT : C_BLUE);
        flashOffAt = millis() + 90;
      }
    }
    if (flashOffAt && millis() > flashOffAt) { flashOffAt = 0; clearFrame(); }
  }

  if (screen == SCR_LIVE) {
    static uint32_t liveBeat = 0, liveOffAt = 0;
    uint32_t bc = S.beatCounter;
    if (bc != liveBeat) {
      liveBeat = bc;
      uint8_t b = S.currentBeat;
      if (S.running && S.accents[b] != 0) {
        if (b == 0) tft.fillScreen(C_WHITE);                              // battere
        else        tft.fillRect(LIVE_RX, LIVE_RY, LIVE_RW, LIVE_RH, C_WHITE); // altri battiti
        // durata del lampo: 35% del battito, tra 60 e 180 ms
        uint32_t dur = constrain(60000UL / S.bpm * 35 / 100, 60UL, 180UL);
        liveOffAt = millis() + dur;
      }
    }
    if (liveOffAt && millis() > liveOffAt) { liveOffAt = 0; canvas.pushSprite(0, 0); }
  }

  // pagine IMPOSTAZIONI e MATRICE: pallini che si accendono a ogni colpo
  if (screen == SCR_SET || screen == SCR_MTX) {
    static uint32_t setBeat = 0, lastInd = 0;
    static uint8_t setSub = 255, lastScr = 255;
    static uint16_t shown[4] = {0, 0, 0, 0};
    if (screen != lastScr) { lastScr = screen; for (auto& s : shown) s = 0xFFFF; }
    uint32_t bc = S.beatCounter; uint8_t sb = S.currentSub;
    if (S.running && (bc != setBeat || sb != setSub)) {
      bool isSub = bc == setBeat;                       // stesso battito, cambia la suddivisione
      flashIndicators(isSub && sb > 0, S.accents[S.currentBeat] == 0);
    }
    setBeat = bc; setSub = sb;
    // ridisegno solo i pallini che cambiano colore (pochi pixel, nessun ritardo)
    if (millis() - lastInd >= 15) {
      lastInd = millis();
      int n; const Ind* in = screenInds(n);
      for (int i = 0; i < n; i++) {
        uint16_t c = indColor(in[i].kind);
        if (c != shown[i]) { shown[i] = c; tft.fillCircle(in[i].x, in[i].y, IND_R, c); }
      }
    }
    // pagina MATRICE: segnale e sincronia aggiornati ogni 2 s
    static uint32_t lastInfo = 0;
    if (screen == SCR_MTX && millis() - lastInfo > 2000) { lastInfo = millis(); drawScreen(); }
  }

  // la matrice ha cambiato il setup dalla sua pagina web: salvo e ridisegno
  if (mtxCfgAdopted) { mtxCfgAdopted = false; saveAudioPrefs(); if (screen == SCR_MTX) drawScreen(); }

  // stato della matrice cambiato: aggiorno la pagina impostazioni
  static bool lastTest = false;
  if (S.testDac != lastTest) { lastTest = S.testDac; if (screen == SCR_SET) drawScreen(); }
  static uint8_t lastMtx = 255;
  if (matrixStatus != lastMtx) { lastMtx = matrixStatus; if (screen == SCR_SET || screen == SCR_MTX || screen == SCR_MENU) drawScreen(); }

  // la conferma di eliminazione scade dopo 3 s
  if (delPendingUntil && millis() > delPendingUntil) { delPendingUntil = 0; drawScreen(); }

  if (uiNeedsRedraw) {
    uiNeedsRedraw = false;
    if (listSel >= 0) listSel = -1;
    if (screen == SCR_PL || screen == SCR_PICK) {
      if (openPl >= (int)lib.playlists.size()) screen = SCR_LIB;
    }
    if (screen != SCR_KBD && screen != SCR_EDIT) drawScreen();
  }
}

// Immagini di apertura: 1 = "METRONOMO system Pro", 2 = "G studio"
void showSplashImage(int n) {
  if (n == 1) tft.drawJpg(splashImg1, splashImg1_len, 0, 0);
  else        tft.drawJpg(splashImg2, splashImg2_len, 0, 0);
}

// messaggio di stato in basso, sopra l'immagine di apertura
void splash(const String& msg) {
  tft.fillRoundRect(150, 428, 500, 40, 12, rgb(0, 0, 0));
  tft.setFont(F_M); tft.setTextColor(rgb(235, 190, 90)); tft.setTextDatum(textdatum_t::middle_center);
  tft.drawString(msg, 400, 448);
}

void uiBegin() {
  loadDispPrefs();
  pinMode(PIN_BACKLIGHT, OUTPUT);
  digitalWrite(PIN_BACKLIGHT, HIGH);
  tft.init();
  tft.setRotation(DC.rot);
  applyBacklight();
  for (LGFX_Sprite* s : {&canvas, &sprBpm, &sprBeat}) { s->setPsram(true); s->setColorDepth(16); }
  canvas.createSprite(800, 480);
  sprBpm.createSprite(BPM_W, BPM_H);
  sprBeat.createSprite(BEAT_W, BEAT_H);
}
