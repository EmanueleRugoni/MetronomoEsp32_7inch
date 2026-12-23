#pragma once
// ============================================================
//  SINCRONIZZAZIONE DAL FOGLIO GOOGLE "Metronomo - Brani e Playlist"
//  Colonne (riga 1 = intestazioni):
//    A Playlist (UNA sola per cella: un brano in piu' playlist = una riga per playlist)
//    B Titolo   C BPM
//    D Misura   E Suddivisione (1-4)   F Accenti (facoltativo)
//  - brano con lo stesso titolo (maiuscole ignorate): aggiornati BPM, misura, suddivisione, accenti
//  - brano nuovo: aggiunto
//  - playlist nominate nel foglio: ricreate nell'ordine delle righe
//  - brani e playlist che erano nel foglio e poi sono stati tolti dal foglio vengono tolti anche qui
//  - tutto il resto (brani e playlist creati sul pannello) resta com'e'
// ============================================================
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

String syncMsg = "";

static uint32_t fnv1a(const String& s) {
  uint32_t h = 2166136261u;
  for (size_t i = 0; i < s.length(); i++) { h ^= (uint8_t)s[i]; h *= 16777619u; }
  return h;
}

// divide il CSV in righe e campi (virgolette, virgole e a capo dentro le virgolette)
static void csvParse(const String& s, std::vector<std::vector<String>>& rows) {
  std::vector<String> row; String cur; bool q = false, any = false;
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (q) {
      if (c == '"') { if (i + 1 < s.length() && s[i + 1] == '"') { cur += '"'; i++; } else q = false; }
      else cur += c;
    } else if (c == '"') { q = true; any = true; }
    else if (c == ',') { row.push_back(cur); cur = ""; any = true; }
    else if (c == '\n' || c == '\r') {
      if (c == '\r' && i + 1 < s.length() && s[i + 1] == '\n') i++;
      if (any || cur.length()) { row.push_back(cur); rows.push_back(row); }
      row.clear(); cur = ""; any = false;
    } else { cur += c; any = true; }
  }
  if (any || cur.length()) { row.push_back(cur); rows.push_back(row); }
}

static bool sameName(const String& a, const String& b) {
  if (a.length() != b.length()) return false;
  for (size_t i = 0; i < a.length(); i++) if (tolower(a[i]) != tolower(b[i])) return false;
  return true;
}

// elenco di cio' che l'ultima sincronizzazione ha preso dal foglio (per accorgersi di cio' che viene tolto)
#define SHEET_TRACK_FILE "/sheet_items.json"
static bool inList(const std::vector<String>& v, const String& n) {
  for (auto& x : v) if (sameName(x, n)) return true;
  return false;
}
static void loadTracked(std::vector<String>& songs, std::vector<String>& pls) {
  File f = LittleFS.open(SHEET_TRACK_FILE, "r");
  if (!f) return;
  JsonDocument d;
  if (!deserializeJson(d, f)) {
    for (JsonVariant v : d["songs"].as<JsonArray>()) songs.push_back(v.as<String>());
    for (JsonVariant v : d["pls"].as<JsonArray>())   pls.push_back(v.as<String>());
  }
  f.close();
}
static void saveTracked(const std::vector<String>& songs, const std::vector<String>& pls) {
  JsonDocument d;
  JsonArray a = d["songs"].to<JsonArray>(); for (auto& x : songs) a.add(x);
  JsonArray b = d["pls"].to<JsonArray>();   for (auto& x : pls) b.add(x);
  File f = LittleFS.open(SHEET_TRACK_FILE, "w");
  if (f) { serializeJson(d, f); f.close(); }
}

static bool validSigLabel(const String& l) {
  for (uint8_t i = 0; i < SIG_COUNT; i++) if (l == SIGS[i].label) return true;
  return false;
}

// force = false: applica solo se il foglio e' cambiato dall'ultima volta
bool syncFromSheet(bool force) {
#if SHEET_SYNC
  if (WiFi.status() != WL_CONNECTED) { syncMsg = "Foglio: nessuna connessione Internet"; return false; }

  String url = String("https://docs.google.com/spreadsheets/d/") + SHEET_ID +
               "/gviz/tq?tqx=out:csv&gid=" + SHEET_GID;
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(10000);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  if (!http.begin(client, url)) { syncMsg = "Foglio: indirizzo non valido"; return false; }
  int code = http.GET();
  if (code != 200) {
    http.end();
    syncMsg = (code == 401 || code == 403 || code == 404)
      ? String("Foglio non accessibile: condividilo con \"chiunque abbia il link\"")
      : String("Foglio: errore ") + code;
    return false;
  }
  String body = http.getString();
  http.end();
  if (body.startsWith("<")) { syncMsg = "Foglio non accessibile: condividilo con \"chiunque abbia il link\""; return false; }
  body.trim();
  if (!body.length()) { syncMsg = "Foglio vuoto: nessun brano da scaricare"; return false; }

  uint32_t h = fnv1a(body);
  prefs.begin("metro", true);
  uint32_t last = prefs.getUInt("shHash", 0);
  prefs.end();
  if (!force && h == last) { syncMsg = "Foglio: gia' aggiornato"; return false; }

  std::vector<std::vector<String>> rows;
  csvParse(body, rows);
  if (rows.size() < 2 || rows[0].size() < 3) { syncMsg = "Foglio: formato non riconosciuto"; return false; }

  // colonne riconosciute dalle intestazioni (se mancano: ordine A-F)
  int cPl = 0, cTi = 1, cBpm = 2, cSig = 3, cSub = 4, cAcc = 5;
  for (size_t i = 0; i < rows[0].size(); i++) {
    String h = rows[0][i]; h.trim(); h.toLowerCase();
    if (h.startsWith("playlist") || h.startsWith("scaletta")) cPl = i;
    else if (h.startsWith("titol") || h.startsWith("brano") || h == "title" || h == "song") cTi = i;
    else if (h.startsWith("bpm") || h.startsWith("tempo")) cBpm = i;
    else if (h.startsWith("misura") || h.startsWith("time")) cSig = i;
    else if (h.startsWith("suddiv")) cSub = i;
    else if (h.startsWith("accent")) cAcc = i;
  }

  int added = 0, updated = 0, skipped = 0;
  std::vector<String> touched;                       // playlist gia' azzerate in questa sincronizzazione
  std::vector<String> seen;                          // brani presenti nel foglio

  for (size_t r = 1; r < rows.size(); r++) {
    auto& f = rows[r];
    auto col = [&](size_t i) { String v = i < f.size() ? f[i] : String(""); v.trim(); return v; };
    String title = col(cTi);
    if (!title.length()) { skipped++; continue; }
    if (title.length() > 48) title = title.substring(0, 48);
    bool again = inList(seen, title);               // stesso brano su un'altra riga (altra playlist)
    if (!again) seen.push_back(title);

    int bpm = col(cBpm).toInt();
    bool hasBpm = bpm >= 30 && bpm <= 250;
    String sig = col(cSig);
    int sub = col(cSub).toInt();
    String acc = col(cAcc);

    Song* s = nullptr;
    for (auto& x : lib.songs) if (sameName(x.name, title)) { s = &x; break; }
    uint32_t id;
    if (s) {
      if (hasBpm) s->bpm = bpm;
      if (validSigLabel(sig)) s->sig = sigFromLabel(sig);
      if (sub >= 1 && sub <= 4) s->sub = sub;
      id = s->id; if (!again) updated++;
    } else {
      Song n; n.name = title;
      n.bpm = hasBpm ? bpm : 100;
      n.sig = validSigLabel(sig) ? sigFromLabel(sig) : DEFAULT_SIG;
      n.sub = (sub >= 1 && sub <= 4) ? sub : 1;
      id = lib.addSong(n);                           // riordina l'elenco: ripreso per id
      added++;
    }
    s = lib.byId(id);
    if (s) {                                         // accenti: solo se coerenti con la misura
      bool ok = acc.length() == SIGS[s->sig].beats;
      for (size_t k = 0; ok && k < acc.length(); k++) if (acc[k] < '0' || acc[k] > '2') ok = false;
      s->acc = ok ? acc : String("");
    }

    // playlist: una per cella (per compatibilita' accetta ancora i vecchi nomi separati da |)
    String pls = col(cPl);
    int start = 0;
    while (start <= (int)pls.length()) {
      int bar = pls.indexOf('|', start);
      if (bar < 0) bar = pls.length();
      String name = pls.substring(start, bar); name.trim();
      start = bar + 1;
      if (!name.length()) continue;
      int pi = -1;
      for (size_t i = 0; i < lib.playlists.size(); i++) if (sameName(lib.playlists[i].name, name)) { pi = i; break; }
      if (pi < 0) { Playlist np; np.name = name; lib.playlists.push_back(np); pi = lib.playlists.size() - 1; }
      bool fresh = true;
      for (auto& t : touched) if (sameName(t, name)) { fresh = false; break; }
      if (fresh) { lib.playlists[pi].ids.clear(); touched.push_back(name); }
      auto& ids = lib.playlists[pi].ids;
      if (std::find(ids.begin(), ids.end(), id) == ids.end()) ids.push_back(id);
    }
  }
  // cio' che era nel foglio e ora non c'e' piu' sparisce anche dal pannello
  int removedS = 0, removedP = 0;
  {
    std::vector<String> oldSongs, oldPls;
    loadTracked(oldSongs, oldPls);
    for (auto& n : oldSongs) {
      if (inList(seen, n)) continue;
      for (auto& x : lib.songs) if (sameName(x.name, n)) { lib.removeSong(x.id); removedS++; break; }
    }
    for (auto& n : oldPls) {
      if (inList(touched, n)) continue;
      for (size_t i = 0; i < lib.playlists.size(); i++) if (sameName(lib.playlists[i].name, n)) {
        lib.playlists.erase(lib.playlists.begin() + i);
        if (P.pl == (int)i) P.pl = -1; else if (P.pl > (int)i) P.pl--;
        removedP++;
        break;
      }
    }
    saveTracked(seen, touched);
  }
  lib.save();
  fixPlayer();
  prefs.begin("metro", false);
  prefs.putUInt("shHash", h);
  prefs.end();
  syncMsg = String("Foglio: ") + added + " nuovi, " + updated + " aggiornati, " + touched.size() + " playlist";
  if (removedS || removedP) syncMsg += String(", tolti ") + removedS + " brani e " + removedP + " playlist";
  return true;
#else
  syncMsg = "Sincronizzazione foglio disattivata";
  return false;
#endif
}

// ============================================================
//  UPLOAD CLOUD: carica brani, BPM e playlist sul foglio (stesso formato dello scarico)
//  Serve la Web App di Apps Script (tools/apps_script_upload.gs): indirizzo in config.h o dalla pagina web.
// ============================================================
String sheetUploadUrl() {
  prefs.begin("metro", true);
  String u = prefs.getString("shurl", "");
  prefs.end();
  u.trim();
  return u.length() ? u : String(SHEET_UPLOAD_URL);
}

bool uploadToSheet() {
#if SHEET_SYNC
  if (WiFi.status() != WL_CONNECTED) { syncMsg = "Upload: nessuna connessione Internet"; return false; }
  String url = sheetUploadUrl();
  if (!url.startsWith("https://")) { syncMsg = "Upload: manca l'indirizzo Apps Script (pagina web > Foglio Google)"; return false; }

  // righe: Playlist (una sola per cella), Titolo, BPM, Misura, Suddivisione, Accenti
  // un brano che sta in piu' playlist viene scritto su una riga per ogni playlist
  JsonDocument d;
  JsonArray rows = d["rows"].to<JsonArray>();
  std::vector<uint32_t> done;                       // brani gia' scritti in almeno una riga
  auto addRow = [&](const Song& sg, const String& pl) {
    JsonArray r = rows.add<JsonArray>();
    r.add(pl); r.add(sg.name); r.add(sg.bpm); r.add(SIGS[sg.sig].label); r.add(sg.sub); r.add(sg.acc);
  };
  for (auto& pl : lib.playlists) {                   // playlist nell'ordine, brani nell'ordine della scaletta
    for (uint32_t id : pl.ids) {
      Song* sg = lib.byId(id);
      if (!sg) continue;
      addRow(*sg, pl.name);
      if (std::find(done.begin(), done.end(), id) == done.end()) done.push_back(id);
    }
  }
  for (auto& sg : lib.songs)                         // brani che non sono in nessuna playlist: Playlist vuota
    if (std::find(done.begin(), done.end(), sg.id) == done.end()) addRow(sg, "");
  String body; serializeJson(d, body);

  WiFiClientSecure client; client.setInsecure();
  HTTPClient http;
  http.setTimeout(20000);
  http.setFollowRedirects(HTTPC_DISABLE_FOLLOW_REDIRECTS);
  const char* hdr[] = {"Location"};
  http.collectHeaders(hdr, 1);
  if (!http.begin(client, url)) { syncMsg = "Upload: indirizzo non valido"; return false; }
  http.addHeader("Content-Type", "text/plain");
  int code = http.POST(body);
  String loc = http.header("Location");
  http.end();
  if (code == 200) { syncMsg = String("Upload: ") + rows.size() + " righe caricate sul foglio"; return true; }
  if (code >= 300 && code < 400 && loc.length()) {   // Apps Script risponde con un reindirizzamento: a quel punto il foglio e' gia' scritto
    WiFiClientSecure c2; c2.setInsecure();
    HTTPClient h2; h2.setTimeout(15000);
    h2.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    String ans;
    if (h2.begin(c2, loc) && h2.GET() == 200) ans = h2.getString();
    h2.end();
    if (ans.indexOf("\"ok\":true") >= 0) { syncMsg = String("Upload: ") + rows.size() + " righe caricate sul foglio"; return true; }
    syncMsg = "Upload: risposta del foglio non confermata";
    return false;
  }
  syncMsg = (code == 401 || code == 403 || code == 404)
    ? String("Upload: Web App non accessibile (pubblica come \"Chiunque\")")
    : String("Upload: errore ") + code;
  return false;
#else
  syncMsg = "Sincronizzazione foglio disattivata";
  return false;
#endif
}
