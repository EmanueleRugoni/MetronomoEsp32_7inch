#pragma once
// ============================================================
//  SINCRONIZZAZIONE DA GITHUB
//  Scarica docs/library.json dal repository. La applica solo se
//  e' cambiata dall'ultima volta (oppure sempre, se force=true),
//  cosi' le modifiche fatte sul pannello non vengono perse a ogni avvio.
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

bool syncFromGithub(bool force) {
#if GITHUB_SYNC
  if (WiFi.status() != WL_CONNECTED) { syncMsg = "GitHub: nessuna connessione Internet"; return false; }

  WiFiClientSecure client;
  client.setInsecure();                 // nessun certificato da aggiornare
  HTTPClient http;
  http.setTimeout(8000);
  if (!http.begin(client, GITHUB_LIB_URL)) { syncMsg = "GitHub: indirizzo non valido"; return false; }
  int code = http.GET();
  if (code != 200) {
    http.end();
    syncMsg = code == 404 ? String("GitHub: library.json non ancora pubblicata")
                          : String("GitHub: errore ") + code;
    return false;
  }
  String body = http.getString();
  http.end();

  uint32_t h = fnv1a(body);
  prefs.begin("metro", true);
  uint32_t last = prefs.getUInt("ghHash", 0);
  prefs.end();
  if (!force && h == last) { syncMsg = "GitHub: libreria gia' aggiornata"; return false; }

  JsonDocument d;
  if (deserializeJson(d, body) || !lib.fromJson(d)) { syncMsg = "GitHub: file non valido"; return false; }
  lib.save();
  fixPlayer();
  prefs.begin("metro", false);
  prefs.putUInt("ghHash", h);
  prefs.end();
  syncMsg = String("Da GitHub: ") + lib.songs.size() + " brani, " + lib.playlists.size() + " playlist";
  return true;
#else
  syncMsg = "Sincronizzazione GitHub disattivata";
  return false;
#endif
}
