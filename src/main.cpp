/*
 * ============================================================
 *  METRONOMO TOUCH - Elecrow CrowPanel ESP32-S3 7" (DIS08070H)
 * ============================================================
 *  - Click generato in I2S sull'altoparlante del connettore SPK
 *    (4 suoni, accenti, suddivisioni, volume)
 *  - Grafica 800x480: BPM, cerchi dei battiti, cornice lampeggiante
 *  - Libreria brani + playlist salvate in LittleFS
 *  - Gestione da touch e da pagina web (http://metronomo.local)
 *    con import/export di file .json e .txt
 *  - Libreria sincronizzata da GitHub (docs/library.json)
 * ============================================================
 */
#include <Arduino.h>
#include "config.h"
#include "gfx_conf.h"
#include "audio_engine.h"
#include "library.h"
#include "player.h"
#include "ui.h"
#include "github_sync.h"
#include "web_server.h"

void setup() {
  Serial.begin(115200);
  uiBegin();
  splash("Avvio...");

  if (!LittleFS.begin(true)) Serial.println("LittleFS non disponibile");
  if (!lib.load()) { lib.seed(); lib.save(); }

  prefs.begin("metro", true);
  S.sound  = prefs.getUChar("snd", SND_WOOD) % SND_COUNT;
  S.volume = min(100, (int)prefs.getUChar("vol", 70));
  S.outMode = prefs.getUChar("out", OUT_BOTH) % OUT_COUNT;
  prefs.end();

  // all'avvio: prima playlist, primo brano
  if (!lib.playlists.empty() && !lib.playlists[0].ids.empty()) playPlaylist(0, 0);
  else if (!lib.songs.empty()) loadSong(lib.songs[0]);

  audioBegin();

  splash("Connessione Wi-Fi...");
  setupWeb();
  Serial.println("Pagina web: " + netInfo);

  // libreria pubblicata online: se e' cambiata la scarico e riparto dalla prima playlist
  splash("Controllo libreria su GitHub...");
  if (syncFromGithub(false)) {
    if (!lib.playlists.empty() && !lib.playlists[0].ids.empty()) playPlaylist(0, 0);
    else if (!lib.songs.empty()) loadSong(lib.songs[0]);
  }
  Serial.println(syncMsg);
  splash(syncMsg);
  delay(1200);

  screen = SCR_MAIN;
  drawScreen();
}

void loop() {
  server.handleClient();
  handleTouch();
  updateUi();
  delay(1);
}
