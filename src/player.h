#pragma once
// ============================================================
//  STATO DI RIPRODUZIONE: brano corrente, playlist, comandi
//  (usati sia dal touch sia dalla pagina web)
// ============================================================

volatile bool uiNeedsRedraw = false;

struct Player {
  int      pl = -1;          // playlist attiva (-1 = brano singolo)
  int      pos = 0;          // posizione nella playlist
  uint32_t songId = 0;
  String   songName = "";
  uint8_t  sig = DEFAULT_SIG;
} P;

void applySig(uint8_t sig, const String& acc) {
  P.sig = sig;
  uint8_t n = SIGS[sig].beats;
  const char* a = (acc.length() == n) ? acc.c_str() : SIGS[sig].acc;
  for (uint8_t i = 0; i < 12; i++) S.accents[i] = i < n ? a[i] - '0' : 1;
  S.beats = n;
  S.restart = true;
}

String currentAccents() {
  String s;
  for (uint8_t i = 0; i < S.beats; i++) s += char('0' + S.accents[i]);
  return s == SIGS[P.sig].acc ? String("") : s;
}

void setBpm(int v) { S.bpm = constrain(v, 30, 250); }

void loadSong(const Song& s) {
  S.bpm = s.bpm;
  S.subdiv = s.sub;
  applySig(s.sig, s.acc);
  P.songId = s.id;
  P.songName = s.name;
  mtxTitleReq(s.name);       // la matrice fa scorrere il titolo
}

void loadSongId(uint32_t id) {
  Song* s = lib.byId(id);
  if (!s) return;
  P.pl = -1;
  loadSong(*s);
}

void playPlaylist(int pl, int pos) {
  if (pl < 0 || pl >= (int)lib.playlists.size()) return;
  auto& p = lib.playlists[pl];
  if (p.ids.empty()) return;
  pos = constrain(pos, 0, (int)p.ids.size() - 1);
  Song* s = lib.byId(p.ids[pos]);
  if (!s) return;
  P.pl = pl;
  P.pos = pos;
  loadSong(*s);
}

void stepSong(int d) {
  if (P.pl >= 0 && P.pl < (int)lib.playlists.size()) {
    int n = lib.playlists[P.pl].ids.size();
    if (n) playPlaylist(P.pl, (P.pos + d + n) % n);
  } else if (!lib.songs.empty()) {
    int n = lib.songs.size();
    int i = lib.indexOf(P.songId);
    i = (i < 0) ? 0 : (i + d + n) % n;
    loadSong(lib.songs[i]);
  }
}

void toggleRun() {
  if (S.running) S.running = false;
  else { S.restart = true; S.running = true; }
}

// Dopo modifiche alla libreria (touch o web) riallinea lo stato
void fixPlayer() {
  if (P.pl >= (int)lib.playlists.size()) P.pl = -1;
  if (P.pl >= 0) {
    int n = lib.playlists[P.pl].ids.size();
    if (n == 0) P.pl = -1;
    else if (P.pos >= n) P.pos = n - 1;
  }
  Song* s = lib.byId(P.songId);
  if (s) P.songName = s->name;
}

void stateJson(JsonDocument& d) {
  d["running"] = (bool)S.running;
  d["bpm"]     = (int)S.bpm;
  d["sig"]     = SIGS[P.sig].label;
  d["sub"]     = (int)S.subdiv;
  d["song"]    = P.songName;
  d["songId"]  = P.songId;
  d["sound"]   = SOUND_NAMES[S.sound];
  d["output"]  = outputName();
  d["spk"]     = (bool)S.spkOn;
  d["dac"]     = (bool)S.dacOn;
  d["lineOut"] = (bool)LINE_OUT;
  d["mtx"]     = MC.on;
  d["msub"]    = MC.subs;
  d["mtxState"] = matrixStatusName();
  d["volume"]  = (int)S.volume;
  if (P.pl >= 0 && P.pl < (int)lib.playlists.size()) {
    d["playlist"]   = lib.playlists[P.pl].name;
    d["playlistId"] = P.pl;
    d["pos"]        = P.pos;
    d["count"]      = (int)lib.playlists[P.pl].ids.size();
  }
}
