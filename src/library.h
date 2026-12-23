#pragma once
// ============================================================
//  LIBRERIA BRANI + PLAYLIST  (salvata in /library.json su LittleFS)
//
//  Formato JSON (lo stesso usato da pagina web, import ed export):
//  {
//    "songs": [ {"id":1,"name":"Titolo","bpm":104,"sig":"4/4","sub":1,"acc":"2111"} ],
//    "playlists": [ {"name":"Concerto","songs":[1,3,2]} ]
//  }
//  "acc" (facoltativo): un carattere per battito, 2=accento 1=normale 0=muto
// ============================================================
#include <Arduino.h>
#include <vector>
#include <algorithm>
#include <LittleFS.h>
#include <ArduinoJson.h>

struct Sig { const char* label; uint8_t beats; const char* acc; };
const Sig SIGS[] = {
  {"2/4", 2, "21"},
  {"3/4", 3, "211"},
  {"4/4", 4, "2111"},
  {"5/4", 5, "21111"},
  {"6/8", 6, "211211"},
  {"7/8", 7, "2121211"},
  {"9/8", 9, "211211211"},
  {"12/8", 12, "211211211211"},
  {"1/4", 1, "2"},
  {"6/4", 6, "211111"},
  {"7/4", 7, "2111111"},
  {"8/4", 8, "21111111"},
  {"9/4", 9, "211111111"},
  {"10/4", 10, "2111111111"},
  {"11/4", 11, "21111111111"},
  {"12/4", 12, "211111111111"},
  {"1/8", 1, "2"},
  {"2/8", 2, "21"},
  {"3/8", 3, "211"},
  {"4/8", 4, "2111"},
  {"5/8", 5, "21111"},
  {"8/8", 8, "21111111"},
  {"10/8", 10, "2111111111"},
  {"11/8", 11, "21111111111"},
  {"1/2", 1, "2"},
  {"2/2", 2, "21"},
  {"3/2", 3, "211"},
  {"4/2", 4, "2111"},
  {"5/2", 5, "21111"},
  {"6/2", 6, "211111"},
  {"7/2", 7, "2111111"},
  {"8/2", 8, "21111111"},
  {"9/2", 9, "211111111"},
  {"10/2", 10, "2111111111"},
  {"11/2", 11, "21111111111"},
  {"12/2", 12, "211111111111"},
  {"1/16", 1, "2"},
  {"2/16", 2, "21"},
  {"3/16", 3, "211"},
  {"4/16", 4, "2111"},
  {"5/16", 5, "21111"},
  {"6/16", 6, "211111"},
  {"7/16", 7, "2111111"},
  {"8/16", 8, "21111111"},
  {"9/16", 9, "211111111"},
  {"10/16", 10, "2111111111"},
  {"11/16", 11, "21111111111"},
  {"12/16", 12, "211111111111"}
};
const uint8_t SIG_COUNT   = sizeof(SIGS) / sizeof(SIGS[0]);
const uint8_t SIG_QUICK   = 8;     // misure del tocco rapido; le altre si inseriscono a mano (pressione lunga)
const uint8_t DEFAULT_SIG = 2;

uint8_t sigFromLabel(const String& l) {
  for (uint8_t i = 0; i < SIG_COUNT; i++) if (l == SIGS[i].label) return i;
  return DEFAULT_SIG;
}

struct Song {
  uint32_t id = 0;
  String   name;
  uint16_t bpm = 100;
  uint8_t  sig = DEFAULT_SIG;
  uint8_t  sub = 1;
  String   acc;                 // vuoto = accenti standard della misura
};

struct Playlist {
  String name;
  std::vector<uint32_t> ids;
};

struct Library {
  std::vector<Song>     songs;
  std::vector<Playlist> playlists;
  uint32_t nextId = 1;

  int indexOf(uint32_t id) const {
    for (size_t i = 0; i < songs.size(); i++) if (songs[i].id == id) return i;
    return -1;
  }
  Song* byId(uint32_t id) { int i = indexOf(id); return i < 0 ? nullptr : &songs[i]; }

  // ordine "naturale": i numeri contano per valore (2 prima di 10), cosi' "1 Titolo", "2a ...", "10 ..." seguono la scaletta
  static int natCmp(const String& a, const String& b) {
    size_t i = 0, j = 0;
    while (i < a.length() && j < b.length()) {
      char c = a[i], d = b[j];
      if (isdigit(c) && isdigit(d)) {
        unsigned long x = 0, y = 0;
        while (i < a.length() && isdigit(a[i])) x = x * 10 + (a[i++] - '0');
        while (j < b.length() && isdigit(b[j])) y = y * 10 + (b[j++] - '0');
        if (x != y) return x < y ? -1 : 1;
      } else {
        c = tolower(c); d = tolower(d);
        if (c != d) return c < d ? -1 : 1;
        i++; j++;
      }
    }
    return (int)(a.length() - i) - (int)(b.length() - j);
  }

  void sortSongs() {
    std::stable_sort(songs.begin(), songs.end(), [](const Song& a, const Song& b) {
      return natCmp(a.name, b.name) < 0;
    });
  }

  uint32_t addSong(Song s) {
    s.id = nextId++;
    songs.push_back(s);
    sortSongs();
    return s.id;
  }

  void removeSong(uint32_t id) {
    int i = indexOf(id);
    if (i < 0) return;
    songs.erase(songs.begin() + i);
    for (auto& p : playlists)
      p.ids.erase(std::remove(p.ids.begin(), p.ids.end(), id), p.ids.end());
  }

  void toJson(JsonDocument& doc) const {
    JsonArray s = doc["songs"].to<JsonArray>();
    for (const auto& x : songs) {
      JsonObject o = s.add<JsonObject>();
      o["id"] = x.id;  o["name"] = x.name;  o["bpm"] = x.bpm;
      o["sig"] = SIGS[x.sig].label;  o["sub"] = x.sub;
      if (x.acc.length()) o["acc"] = x.acc;
    }
    JsonArray p = doc["playlists"].to<JsonArray>();
    for (const auto& pl : playlists) {
      JsonObject o = p.add<JsonObject>();
      o["name"] = pl.name;
      JsonArray a = o["songs"].to<JsonArray>();
      for (auto id : pl.ids) a.add(id);
    }
  }

  // Valida e sostituisce l'intera libreria. false se il JSON non e' una libreria.
  bool fromJson(JsonDocument& doc) {
    if (!doc["songs"].is<JsonArray>()) return false;
    std::vector<Song> ns;
    std::vector<Playlist> np;
    uint32_t maxId = 0;

    for (JsonObject o : doc["songs"].as<JsonArray>()) {
      Song s;
      s.id   = o["id"] | 0u;
      s.name = (const char*)(o["name"] | "Senza titolo");
      s.name.trim();
      if (!s.name.length()) s.name = "Senza titolo";
      if (s.name.length() > 48) s.name = s.name.substring(0, 48);
      s.bpm  = constrain((int)(o["bpm"] | 100), 30, 250);
      s.sig  = sigFromLabel((const char*)(o["sig"] | "4/4"));
      s.sub  = constrain((int)(o["sub"] | 1), 1, 4);
      s.acc  = (const char*)(o["acc"] | "");
      if (s.acc.length() != SIGS[s.sig].beats) s.acc = "";
      for (size_t k = 0; k < s.acc.length(); k++)
        if (s.acc[k] < '0' || s.acc[k] > '2') { s.acc = ""; break; }
      ns.push_back(s);
      if (s.id > maxId) maxId = s.id;
    }
    // id mancanti o duplicati -> nuovi id
    for (size_t i = 0; i < ns.size(); i++) {
      bool dup = false;
      for (size_t j = 0; j < i; j++) if (ns[j].id == ns[i].id) { dup = true; break; }
      if (ns[i].id == 0 || dup) ns[i].id = ++maxId;
    }
    if (doc["playlists"].is<JsonArray>()) {
      for (JsonObject o : doc["playlists"].as<JsonArray>()) {
        Playlist p;
        p.name = (const char*)(o["name"] | "Playlist");
        if (!p.name.length()) p.name = "Playlist";
        for (JsonVariant v : o["songs"].as<JsonArray>()) {
          uint32_t id = v | 0u;
          for (const auto& s : ns) if (s.id == id) { p.ids.push_back(id); break; }
        }
        np.push_back(p);
      }
    }
    songs = ns;
    playlists = np;
    nextId = maxId + 1;
    sortSongs();
    return true;
  }

  bool loadFile(const char* path) {
    File f = LittleFS.open(path, "r");
    if (!f) return false;
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, f);
    f.close();
    return !err && fromJson(doc);
  }

  // true se esiste almeno un file di libreria (anche illeggibile): in quel caso NON si ricrea quella di esempio
  static bool hasFiles() { return LittleFS.exists("/library.json") || LittleFS.exists("/library.bak"); }

  // legge la libreria; se il file principale e' rovinato usa la copia di sicurezza
  bool load() { return loadFile("/library.json") || loadFile("/library.bak"); }

  // scrittura sicura: file temporaneo + copia di sicurezza, cosi' un reset durante il salvataggio non perde nulla
  bool save() {
    JsonDocument doc;
    toJson(doc);
    File f = LittleFS.open("/library.tmp", "w");
    if (!f) return false;
    size_t n = serializeJson(doc, f);
    f.close();
    if (n == 0) { LittleFS.remove("/library.tmp"); return false; }
    if (LittleFS.exists("/library.json")) {
      LittleFS.remove("/library.bak");
      LittleFS.rename("/library.json", "/library.bak");
    }
    return LittleFS.rename("/library.tmp", "/library.json");
  }

  void seed() {   // libreria di esempio al primo avvio
    songs.clear(); playlists.clear(); nextId = 1;
    Song a; a.name = "Esempio - Ballad";   a.bpm = 72;  a.sig = 2;            addSong(a);
    Song b; b.name = "Esempio - Valzer";   b.bpm = 96;  b.sig = 1;            addSong(b);
    Song c; c.name = "Esempio - Shuffle";  c.bpm = 120; c.sig = 7;            addSong(c);
    Song d; d.name = "Esempio - Up tempo"; d.bpm = 140; d.sig = 2; d.sub = 2; addSong(d);
    Playlist p; p.name = "Prove";
    for (auto& s : songs) p.ids.push_back(s.id);
    playlists.push_back(p);
  }
};
Library lib;
