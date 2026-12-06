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

LGFX tft;
LGFX_Sprite canvas(&tft);
LGFX_Sprite sprBpm(&tft);
LGFX_Sprite sprBeat(&tft);
Preferences prefs;
String netInfo = "";
String pageUrl = "";               // indirizzo della pagina del pannello
bool   apMode  = false;            // true se il pannello ha creato la sua rete
bool syncFromGithub(bool force);   // in github_sync.h
extern String syncMsg;

constexpr uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}
const uint16_t C_BG     = rgb(12, 14, 20);
const uint16_t C_PANEL  = rgb(30, 34, 46);
const uint16_t C_PANEL2 = rgb(48, 54, 72);
const uint16_t C_TEXT   = rgb(236, 236, 242);
const uint16_t C_MUTED  = rgb(140, 146, 162);
const uint16_t C_ACCENT = rgb(255, 150, 30);
const uint16_t C_BLUE   = rgb(60, 130, 230);
const uint16_t C_GREEN  = rgb(40, 170, 90);
const uint16_t C_RED    = rgb(210, 60, 60);
const uint16_t C_SEL    = rgb(50, 85, 150);

#define F_S  (&fonts::FreeSans9pt7b)
#define F_SB (&fonts::FreeSansBold9pt7b)
#define F_M  (&fonts::FreeSans12pt7b)
#define F_MB (&fonts::FreeSansBold12pt7b)
#define F_L  (&fonts::FreeSansBold18pt7b)

// ---------------- schermate e pulsanti ----------------
enum ScreenId { SCR_MAIN, SCR_LIB, SCR_PL, SCR_PICK, SCR_EDIT, SCR_KBD, SCR_LIVE, SCR_QR };
ScreenId qrReturn = SCR_MAIN;
ScreenId screen = SCR_MAIN;

enum BtnId : uint8_t {
  B_NONE, B_BPM, B_TAP, B_PREV, B_NEXT, B_SONGINFO, B_SIG, B_SUB, B_SOUND, B_OUT, B_VOLM, B_VOLP,
  B_LIB, B_RUN, B_SAVESONG, B_BEAT,
  B_BACK, B_TAB_SONGS, B_TAB_PL, B_ROW, B_UP, B_DOWN,
  B_LOAD, B_NEW, B_EDIT, B_DEL, B_OPEN, B_RENAME,
  B_PL_PLAY, B_PL_ADD, B_PL_MUP, B_PL_MDOWN, B_PL_REMOVE, B_PICK_DONE,
  B_ED_NAME, B_ED_BPM, B_ED_SIG, B_ED_SUB, B_ED_SAVE,
  B_KEY, B_KBD_OK, B_KBD_BS, B_KBD_SHIFT, B_KBD_SPACE,
  B_LIVE, B_LIVE_EXIT, B_GHSYNC, B_QR
};

struct Btn { int16_t x, y, w, h; uint8_t id; int16_t arg; };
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

enum KbdTarget { KB_SONG_NAME, KB_PL_NEW, KB_PL_RENAME };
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

void button(int x, int y, int w, int h, const String& label, uint16_t bg, uint8_t id,
            int16_t arg = 0, const lgfx::IFont* f = F_MB, uint16_t fg = C_TEXT) {
  canvas.fillRoundRect(x, y, w, h, 10, bg);
  if (label.length()) text(label, x + w / 2, y + h / 2 + 1, f, fg, textdatum_t::middle_center);
  btns.push_back({(int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h, id, arg});
}

void arrowButton(int x, int y, int w, int h, bool up, uint8_t id) {
  button(x, y, w, h, "", C_PANEL2, id);
  int cx = x + w / 2, cy = y + h / 2;
  if (up) canvas.fillTriangle(cx - 14, cy + 8, cx + 14, cy + 8, cx, cy - 12, C_TEXT);
  else    canvas.fillTriangle(cx - 14, cy - 8, cx + 14, cy - 8, cx, cy + 12, C_TEXT);
}

// maxW: spazio per il titolo (ridotto solo dove a destra ci sono altri pulsanti)
void topBar(const String& title, bool back, int maxW = 630) {
  canvas.fillRect(0, 0, 800, 56, C_PANEL);
  if (back) button(8, 6, 130, 44, "< Indietro", C_PANEL2, B_BACK, 0, F_SB);
  text(fit(title, back ? maxW : maxW + 130, F_L), back ? 152 : 16, 30, F_L, C_ACCENT);
}

void actionBtn(int k, const String& label, uint8_t id, uint16_t col = C_PANEL2) {
  button(660, 66 + k * 72, 130, 62, label, col, id, 0, F_SB);
}

const char* tempoName(int b) {
  if (b < 40) return "Grave";     if (b < 60) return "Largo";
  if (b < 66) return "Larghetto"; if (b < 76) return "Adagio";
  if (b < 108) return "Andante";  if (b < 120) return "Moderato";
  if (b < 156) return "Allegro";  if (b < 176) return "Vivace";
  if (b < 200) return "Presto";   return "Prestissimo";
}

void saveAudioPrefs() {
  prefs.begin("metro", false);
  prefs.putUChar("snd", S.sound);
  prefs.putUChar("vol", S.volume);
  prefs.putUChar("out", S.outMode);
  prefs.end();
}

// ============================================================
//  SCHERMATA METRONOMO
// ============================================================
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

void drawMain() {
  canvas.fillScreen(C_BG);
  canvas.fillRect(0, 0, 800, 56, C_PANEL);
  text("METRONOMO", 16, 30, F_L, C_ACCENT);
  button(264, 6, 166, 44, "+ Salva brano", C_PANEL2, B_SAVESONG, 0, F_SB);
  button(440, 6, 120, 44, "LIVE", C_ACCENT, B_LIVE, 0, F_MB, C_BG);
  String addr = pageUrl; addr.replace("http://", "");
  button(570, 6, 220, 44, fit(String("QR  ") + (apMode ? String("rete ") + AP_SSID : addr), 200, F_SB),
         C_PANEL2, B_QR, 0, F_SB);

  button(10, 95, 70, 90, "-5", C_PANEL2, B_BPM, -5);
  button(85, 95, 70, 90, "-1", C_PANEL2, B_BPM, -1);
  button(425, 95, 70, 90, "+1", C_PANEL2, B_BPM, 1);
  button(500, 95, 70, 90, "+5", C_PANEL2, B_BPM, 5);

  // aree dei cerchi (tocca per cambiare accento)
  float slot = (float)BEAT_W / S.beats;
  for (uint8_t i = 0; i < S.beats; i++)
    btns.push_back({(int16_t)(BEAT_X + slot * i), (int16_t)BEAT_Y, (int16_t)slot, (int16_t)120, B_BEAT, (int16_t)i});

  // riga in basso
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

  // colonna destra
  button(590, 66, 200, 62, String("Misura  ") + SIGS[P.sig].label, C_PANEL2, B_SIG, 0, F_MB);
  button(590, 136, 200, 62, SUB_NAMES[S.subdiv], C_PANEL2, B_SUB, 0, F_MB);
#if LINE_OUT
  button(590, 206, 98, 62, SOUND_NAMES[S.sound], C_PANEL2, B_SOUND, 0, F_SB);
  button(692, 206, 98, 62, OUT_NAMES[S.outMode], S.outMode == OUT_MIXER ? C_ACCENT : C_PANEL2, B_OUT, 0, F_SB,
         S.outMode == OUT_MIXER ? C_BG : C_TEXT);
#else
  button(590, 206, 200, 62, SOUND_NAMES[S.sound], C_PANEL2, B_SOUND, 0, F_MB);
#endif
  button(590, 276, 60, 62, "-", C_PANEL2, B_VOLM, 0, F_L);
  text(String("Vol ") + S.volume, 690, 308, F_SB, C_TEXT, textdatum_t::middle_center);
  button(730, 276, 60, 62, "+", C_PANEL2, B_VOLP, 0, F_L);
  button(590, 346, 200, 52, "Libreria", C_BLUE, B_LIB, 0, F_MB);
  button(590, 406, 200, 64, S.running ? "STOP" : "START", S.running ? C_RED : C_GREEN, B_RUN, 0, F_L);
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
    canvas.fillRoundRect(LIST_X, y + 2, LIST_W, ROW_H - 4, 8, idx == listSel ? C_SEL : C_PANEL);
    drawRow(idx, LIST_X, y);
    btns.push_back({(int16_t)LIST_X, (int16_t)y, (int16_t)LIST_W, (int16_t)ROW_H, B_ROW, (int16_t)idx});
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
    actionBtn(4, "Da GitHub", B_GHSYNC, C_BLUE);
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
    actionBtn(4, "Da GitHub", B_GHSYNC, C_BLUE);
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

void drawKbd() {
  canvas.fillScreen(C_BG);
  topBar(kbdTarget == KB_SONG_NAME ? "Titolo brano" : "Nome playlist", true);
  canvas.fillRoundRect(10, 64, 780, 60, 8, C_PANEL);
  text(fit(kbdText + "_", 750, F_MB), 26, 95, F_MB, C_TEXT);
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 10; c++) {
      char ch = KB_ROWS[r][c];
      if (kbdShift && ch >= 'a' && ch <= 'z') ch -= 32;
      button(12 + c * 78, 136 + r * 68, 72, 62, String(ch), C_PANEL2, B_KEY, (int16_t)ch);
    }
  }
  button(12, 408, 150, 62, "Maiusc", kbdShift ? C_ACCENT : C_PANEL2, B_KBD_SHIFT, 0, F_SB,
         kbdShift ? C_BG : C_TEXT);
  button(168, 408, 300, 62, "spazio", C_PANEL2, B_KBD_SPACE, 0, F_SB);
  button(474, 408, 150, 62, "Cancella", C_PANEL2, B_KBD_BS, 0, F_SB);
  button(630, 408, 158, 62, "OK", C_GREEN, B_KBD_OK, 0, F_L);
}

void openKeyboard(KbdTarget t, const String& initial) {
  kbdTarget = t;
  kbdText = fold(initial);
  kbdShift = kbdText.length() == 0;
  screen = SCR_KBD;
}

// ============================================================
//  MODALITA' LIVE (concerti): schermo nero, sul battere tutto
//  bianco, sugli altri battiti un rettangolo bianco ridotto del 40%
// ============================================================
const uint16_t C_DIM   = rgb(70, 74, 88);       // testi discreti a riposo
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
  canvas.fillRoundRect(x, 70, 340, 320, 14, C_WHITE);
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
    drawQrBox(40,  pageUrl, "Pagina del pannello", pageUrl + "  (stessa rete Wi-Fi)");
    drawQrBox(420, ONLINE_URL, "Pagina online", "prepara a casa, pubblica su GitHub");
  }
  // tocca un punto qualsiasi per chiudere
  btns.push_back({0, 56, 800, 424, B_BACK, 0});
}

// ============================================================
//  DISEGNO GENERALE
// ============================================================
void drawScreen() {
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
    case B_SOUND: S.sound = (S.sound + 1) % SND_COUNT; saveAudioPrefs(); drawScreen(); break;
    case B_OUT:   S.outMode = (S.outMode + 1) % OUT_COUNT; saveAudioPrefs(); drawScreen(); break;
    case B_VOLM:  S.volume = max(0, S.volume - 10);  saveAudioPrefs(); drawScreen(); break;
    case B_VOLP:  S.volume = min(100, S.volume + 10); saveAudioPrefs(); drawScreen(); break;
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
    case B_GHSYNC:
      hint = "Scarico da GitHub..."; drawScreen();
      syncFromGithub(true);
      listTop = 0; listSel = -1; hint = syncMsg;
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
      if (screen == SCR_QR) { int keep = openPl; goScreen(qrReturn); openPl = keep; }
      else if (screen == SCR_KBD) { screen = (kbdTarget == KB_SONG_NAME) ? SCR_EDIT : SCR_LIB; drawScreen(); }
      else if (screen == SCR_EDIT) goScreen(editReturn);
      else if (screen == SCR_PL) { libTab = 1; goScreen(SCR_LIB); }
      else if (screen == SCR_PICK) { int keep = openPl; goScreen(SCR_PL); openPl = keep; }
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
      if (kbdText.length() < 40) { kbdText += (char)b.arg; kbdShift = false; }
      drawScreen();
      break;
    case B_KBD_SPACE: if (kbdText.length() < 40) kbdText += ' '; drawScreen(); break;
    case B_KBD_BS:    if (kbdText.length()) kbdText.remove(kbdText.length() - 1); drawScreen(); break;
    case B_KBD_SHIFT: kbdShift = !kbdShift; drawScreen(); break;
    case B_KBD_OK: {
      String t = kbdText; t.trim();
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
void handleTouch() {
  static bool wasDown = false;
  static uint32_t lastT = 0;
  int32_t x, y;
  bool down = tft.getTouch(&x, &y);
  if (down && !wasDown && millis() - lastT > 120) {
    lastT = millis();
    for (int i = btns.size() - 1; i >= 0; i--) {
      const Btn& b = btns[i];
      if (x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h) { onButton(b); break; }
    }
  }
  wasDown = down;
}

void updateUi() {
  static uint32_t lastBeat = 0, flashOffAt = 0;
  static uint8_t lastSub = 255;
  static bool lastRunning = false;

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

void splash(const String& msg) {
  tft.fillScreen(C_BG);
  tft.setFont(F_L); tft.setTextColor(C_ACCENT); tft.setTextDatum(textdatum_t::middle_center);
  tft.drawString("METRONOMO", 400, 200);
  tft.setFont(F_M); tft.setTextColor(C_MUTED);
  tft.drawString(msg, 400, 260);
}

void uiBegin() {
  pinMode(PIN_BACKLIGHT, OUTPUT);
  digitalWrite(PIN_BACKLIGHT, HIGH);
  tft.init();
  tft.setRotation(0);
  for (LGFX_Sprite* s : {&canvas, &sprBpm, &sprBeat}) { s->setPsram(true); s->setColorDepth(16); }
  canvas.createSprite(800, 480);
  sprBpm.createSprite(BPM_W, BPM_H);
  sprBeat.createSprite(BEAT_W, BEAT_H);
}
