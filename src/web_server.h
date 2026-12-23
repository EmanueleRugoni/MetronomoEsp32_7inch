#pragma once
// ============================================================
//  SERVER WEB: pagina di gestione + API JSON
//    GET  /                 pagina HTML
//    GET  /api/library      libreria completa (JSON)
//    POST /api/library      sostituisce la libreria (JSON nel corpo)
//    GET  /api/screen       schermo (tasselli RLE) ; POST /api/touch?x=&y= tocco remoto
//    GET  /api/state        stato di riproduzione
//    POST /api/cmd?c=...    toggle | start | stop | next | prev
//                           bpm&v=120 | song&v=<id> | play&pl=<n>&pos=<n> | live&v=1/0 | sync (scarica dal foglio Google) | out&v=0/1/2 (sala+mixer / sala / mixer)
// ============================================================
#include <WiFi.h>
#include <WiFiMulti.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include "web_page.h"

WebServer server(80);
WiFiMulti wifiMulti;

void sendJson(JsonDocument& d) {
  String out;
  serializeJson(d, out);
  server.send(200, "application/json", out);
}

void sendState() {
  JsonDocument d;
  stateJson(d);
  sendJson(d);
}

// ---- reti Wi-Fi salvate (fino a 6, l'ultima usata in testa) ----
void wifiSaveNet(const String& ssid, const String& pass) {
  prefs.begin("metro", false);
  JsonDocument d;
  deserializeJson(d, prefs.getString("wlist", "[]"));
  JsonDocument n;
  JsonArray a = n.to<JsonArray>();
  JsonObject f = a.add<JsonObject>();
  f["s"] = ssid; f["p"] = pass;
  for (JsonObject o : d.as<JsonArray>()) {
    if (a.size() >= 6) break;
    if (ssid == o["s"].as<String>()) continue;
    JsonObject c = a.add<JsonObject>();
    c["s"] = o["s"].as<String>(); c["p"] = o["p"].as<String>();
  }
  String out; serializeJson(n, out);
  prefs.putString("wlist", out);
  prefs.putString("wssid", ssid);       // ultima rete usata
  prefs.putString("wpass", pass);
  prefs.end();
  wifiMulti.addAP(ssid.c_str(), pass.c_str());
}

// Collega a una rete (a runtime). Se riesce la salva; altrimenti torna alla rete propria.
bool wifiReconnect(const String& ssid, const String& pass) {
  WiFi.disconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid.c_str(), pass.length() ? pass.c_str() : nullptr);
  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(250);
  MDNS.end();
  if (WiFi.status() == WL_CONNECTED) {
    apMode  = false;
    pageUrl = "http://" + WiFi.localIP().toString();
    netInfo = pageUrl;
    wifiSaveNet(ssid, pass);
    if (MDNS.begin(MDNS_NAME)) MDNS.addService("http", "tcp", 80);
    return true;
  }
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  apMode  = true;
  pageUrl = "http://" + WiFi.softAPIP().toString();
  netInfo = String("Rete ") + AP_SSID + "  " + pageUrl;
  if (MDNS.begin(MDNS_NAME)) MDNS.addService("http", "tcp", 80);
  return false;
}

void wifiStart() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  static bool added = false;
  if (!added) { added = true;
  // all'avvio: cerca le reti salvate e si collega subito alla prima che trova
  {
    prefs.begin("metro", true);
    String list = prefs.getString("wlist", "[]");
    String ss = prefs.getString("wssid", ""), pw = prefs.getString("wpass", "");
    prefs.end();
    JsonDocument d;
    deserializeJson(d, list);
    for (JsonObject o : d.as<JsonArray>()) {
      String s1 = o["s"].as<String>(), p1 = o["p"].as<String>();
      if (s1.length()) wifiMulti.addAP(s1.c_str(), p1.c_str());
    }
    if (ss.length()) wifiMulti.addAP(ss.c_str(), pw.c_str());
  }
  // reti di config.h (ignorate se la password e' ancora quella di esempio)
  if (strcmp(WIFI_PASS_1, "LA_TUA_PASSWORD")) wifiMulti.addAP(WIFI_SSID_1, WIFI_PASS_1);
  if (strcmp(WIFI_PASS_2, "LA_TUA_PASSWORD")) wifiMulti.addAP(WIFI_SSID_2, WIFI_PASS_2);
  }
  uint32_t t0 = millis();
  while (wifiMulti.run() != WL_CONNECTED && millis() - t0 < WIFI_TIMEOUT_MS) delay(250);

  if (WiFi.status() == WL_CONNECTED) {
    pageUrl = "http://" + WiFi.localIP().toString();
    netInfo = pageUrl;
  } else {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASS);
    apMode  = true;
    pageUrl = "http://" + WiFi.softAPIP().toString();
    netInfo = String("Rete ") + AP_SSID + "  " + pageUrl;
  }
  if (MDNS.begin(MDNS_NAME)) MDNS.addService("http", "tcp", 80);
}

// accende / spegne il Wi-Fi (e la rete propria)
void wifiSetEnabled(bool on) {
  wifiEnabled = on;
  saveWifiPower();
  if (on) { wifiStart(); return; }
  MDNS.end();
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  apMode = false;
  pageUrl = "";
  netInfo = "Wi-Fi spento";
}


// ---- schermo remoto: il display a tasselli 40x40, si inviano solo quelli cambiati (RLE) ----
//  Risponde solo quando la pagina lo chiede. Una sola lettura del display per richiesta,
//  confronto riga per riga con l'ultima immagine inviata.
constexpr int RT_W = 40, RT_H = 40, RT_COLS = 20, RT_ROWS = 12, RT_PIX = RT_W * RT_H, RT_BYTES = RT_PIX * 2;
constexpr int RT_SW = 800, RT_SH = 480;
static uint16_t* rtShadow = nullptr;     // ultima immagine inviata (800x480)
static uint16_t* rtFrame  = nullptr;     // immagine attuale
static uint8_t*  rtOut = nullptr;

void sendScreen() {
  const size_t outMax = (size_t)RT_COLS * RT_ROWS * (RT_BYTES * 3 / 2 + 8) + 16;
  const size_t fb = (size_t)RT_SW * RT_SH * 2;
  if (!rtShadow) rtShadow = (uint16_t*)ps_malloc(fb);
  if (!rtFrame)  rtFrame  = (uint16_t*)ps_malloc(fb);   // serve solo a schermo ruotato
  if (!rtOut)    rtOut    = (uint8_t*)ps_malloc(outMax);
  if (!rtShadow || !rtFrame || !rtOut) { server.send(503, "text/plain", "Memoria insufficiente"); return; }
  bool full = server.arg("full") == "1";
  uint32_t t0 = micros();
  // righe del framebuffer lette direttamente (nessuna conversione); a 180 gradi si rigirano in rtFrame
  bool flip = tft.getRotation() == 2;
  if (!tft.fbRow(0)) { server.send(503, "text/plain", "Display non leggibile"); return; }
  if (flip) for (int y = 0; y < RT_SH; y++) {
    const uint16_t* src = tft.fbRow(RT_SH - 1 - y);
    uint16_t* dst = rtFrame + (size_t)y * RT_SW;
    for (int x = 0; x < RT_SW; x++) dst[x] = src[RT_SW - 1 - x];
  }
  auto rowp = [&](int y) -> const uint16_t* { return flip ? rtFrame + (size_t)y * RT_SW : tft.fbRow(y); };
  size_t n = 0;
  for (int ty = 0; ty < RT_ROWS; ty++) for (int tx = 0; tx < RT_COLS; tx++) {
    bool diff = full;
    for (int r = 0; r < RT_H && !diff; r++) {
      size_t o = (size_t)(ty * RT_H + r) * RT_SW + tx * RT_W;
      diff = memcmp(rtShadow + o, rowp(ty * RT_H + r) + tx * RT_W, RT_W * 2) != 0;
    }
    if (!diff) continue;
    uint8_t* hdr = rtOut + n; n += 4;
    size_t start = n;
    uint16_t raw[RT_PIX];
    for (int r = 0; r < RT_H; r++) {
      size_t o = (size_t)(ty * RT_H + r) * RT_SW + tx * RT_W;
      const uint16_t* src = rowp(ty * RT_H + r) + tx * RT_W;
      memcpy(raw + r * RT_W, src, RT_W * 2);
      memcpy(rtShadow + o, src, RT_W * 2);
    }
    for (int i = 0; i < RT_PIX; ) {                         // RLE: conteggio (1) + colore (2)
      int j = i + 1;
      while (j < RT_PIX && j - i < 255 && raw[j] == raw[i]) j++;
      rtOut[n++] = j - i; rtOut[n++] = raw[i] & 0xFF; rtOut[n++] = raw[i] >> 8;
      i = j;
      if (n - start >= RT_BYTES) break;
    }
    uint8_t mode = 1;
    if (n - start >= RT_BYTES) {                            // non conviene: pixel grezzi
      mode = 0; n = start;
      for (int i = 0; i < RT_PIX; i++) { rtOut[n++] = raw[i] & 0xFF; rtOut[n++] = raw[i] >> 8; }
    }
    uint16_t len = n - start;
    hdr[0] = ty * RT_COLS + tx; hdr[1] = mode; hdr[2] = len & 0xFF; hdr[3] = len >> 8;
  }
  server.sendHeader("X-Scan-us", String(micros() - t0));
  server.sendHeader("Cache-Control", "no-store");
  server.setContentLength(n);
  server.send(200, "application/octet-stream", "");
  if (n) server.sendContent((const char*)rtOut, n);
}

void setupWeb() {
  if (wifiEnabled) wifiStart();
  else { WiFi.mode(WIFI_STA); WiFi.mode(WIFI_OFF); netInfo = "Wi-Fi spento"; }   // avvia comunque lo stack di rete

  server.enableCORS(true);   // la pagina funziona anche aperta dal PC come file

  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
  });

  server.on("/api/library", HTTP_GET, []() {
    JsonDocument d;
    lib.toJson(d);
    sendJson(d);
  });

  server.on("/api/library", HTTP_POST, []() {
    JsonDocument d;
    if (deserializeJson(d, server.arg("plain"))) {
      server.send(400, "text/plain", "JSON non valido");
      return;
    }
    if (!lib.fromJson(d)) {
      server.send(400, "text/plain", "Manca l'elenco \"songs\"");
      return;
    }
    lib.save();
    fixPlayer();
    uiNeedsRedraw = true;
    JsonDocument r;
    lib.toJson(r);
    sendJson(r);
  });

  server.on("/api/state", HTTP_GET, sendState);
  server.on("/api/sheeturl", HTTP_GET, []() { JsonDocument d; d["set"] = sheetUploadUrl().startsWith("https://"); sendJson(d); });
  server.on("/api/screen", HTTP_GET, sendScreen);        // schermo della MAIN UNIT (REMOTE CONTROL)
  server.on("/api/touch", HTTP_POST, []() {              // tocco a distanza
    remX = constrain(server.arg("x").toInt(), 0, 799);
    remY = constrain(server.arg("y").toInt(), 0, 479);
    remPhase = server.arg("long") == "1" ? 3 : 1;
    server.send(200, "text/plain", "ok");
  });

  server.on("/api/cmd", HTTP_POST, []() {
    String c = server.arg("c");
    lastActivity = millis();             // un comando dalla pagina conta come uso
    int v = server.arg("v").toInt();
    if (c == "toggle")      toggleRun();
    else if (c == "start")  { if (!S.running) toggleRun(); }
    else if (c == "stop")   S.running = false;
    else if (c == "next")   stepSong(1);
    else if (c == "prev")   stepSong(-1);
    else if (c == "bpm")    setBpm(v);
    else if (c == "song")   loadSongId(v);
    else if (c == "play")   playPlaylist(server.arg("pl").toInt(), server.arg("pos").toInt());
    else if (c == "sync") {
      syncFromSheet(true);
      uiNeedsRedraw = true;
      JsonDocument d; stateJson(d); d["msg"] = syncMsg; sendJson(d);
      return;
    }
    else if (c == "sheetup") {
      uploadToSheet();
      JsonDocument d; stateJson(d); d["msg"] = syncMsg; sendJson(d);
      return;
    }
    else if (c == "shurl") {                       // indirizzo della Web App di Apps Script (UPLOAD CLOUD)
      prefs.begin("metro", false); prefs.putString("shurl", server.arg("u")); prefs.end();
    }
    else if (c == "spk")    { S.spkOn = v != 0; saveAudioPrefs(); }   // altoparlante esterno ON/OFF
    else if (c == "dac")    { S.dacOn = v != 0; saveAudioPrefs(); }   // DAC mixer ON/OFF
    else if (c == "mtx")    { MC.on = v != 0; saveAudioPrefs(); }     // matrice Bluetooth ON/OFF
    else if (c == "msub")   { MC.subs = v != 0; saveAudioPrefs(); }   // puntino suddivisioni ON/OFF
    else if (c == "out")    { S.spkOn = v != 2; S.dacOn = v != 1; saveAudioPrefs(); } // vecchio comando
    else if (c == "live")   screen = v ? SCR_LIVE : SCR_MAIN;   // modalita' concerto on/off
    else { server.send(400, "text/plain", "Comando sconosciuto"); return; }
    uiNeedsRedraw = true;
    sendState();
  });

  server.onNotFound([]() { server.send(404, "text/plain", "Non trovato"); });
  server.begin();
}

// Se il Wi-Fi cade, riprova a collegarsi alle reti salvate (non in modalita' rete propria)
void wifiKeepAlive() {
  static uint32_t last = 0;
  if (!wifiEnabled || apMode || WiFi.status() == WL_CONNECTED || millis() - last < 30000) return;
  last = millis();
  if (S.running) return;                 // niente ricerche (bloccanti) mentre si suona
  wifiMulti.run(4000);
}
