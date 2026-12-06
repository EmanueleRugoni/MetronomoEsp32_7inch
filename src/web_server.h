#pragma once
// ============================================================
//  SERVER WEB: pagina di gestione + API JSON
//    GET  /                 pagina HTML
//    GET  /api/library      libreria completa (JSON)
//    POST /api/library      sostituisce la libreria (JSON nel corpo)
//    GET  /api/state        stato di riproduzione
//    POST /api/cmd?c=...    toggle | start | stop | next | prev
//                           bpm&v=120 | song&v=<id> | play&pl=<n>&pos=<n> | live&v=1/0 | sync (scarica da GitHub) | out&v=0/1/2 (sala+mixer / sala / mixer)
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

void setupWeb() {
  WiFi.mode(WIFI_STA);
  wifiMulti.addAP(WIFI_SSID_1, WIFI_PASS_1);
  wifiMulti.addAP(WIFI_SSID_2, WIFI_PASS_2);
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

  server.on("/api/cmd", HTTP_POST, []() {
    String c = server.arg("c");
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
      syncFromGithub(true);
      uiNeedsRedraw = true;
      JsonDocument d; stateJson(d); d["msg"] = syncMsg; sendJson(d);
      return;
    }
    else if (c == "out")    { S.outMode = constrain(v, 0, OUT_COUNT - 1); saveAudioPrefs(); }
    else if (c == "live")   screen = v ? SCR_LIVE : SCR_MAIN;   // modalita' concerto on/off
    else { server.send(400, "text/plain", "Comando sconosciuto"); return; }
    uiNeedsRedraw = true;
    sendState();
  });

  server.onNotFound([]() { server.send(404, "text/plain", "Non trovato"); });
  server.begin();
}
