/*
 * ============================================================
 *  METRONOMO TOUCH - Elecrow CrowPanel ESP32-S3 7" (DIS08070H)
 * ============================================================
 *  - Click generato in I2S sull'altoparlante del connettore SPK
 *    e, se LINE_OUT 1, sul DAC PCM5102 per il mixer
 *    (IMPOSTAZIONI: altoparlante e DAC ON/OFF separati)
 *  - Matrice esterna Bluetooth MAX7219 (firmware in matrix_c3/):
 *    battere e levare sincronizzati col click
 *    (4 suoni, accenti, suddivisioni, volume)
 *  - Grafica 800x480: BPM, cerchi dei battiti, cornice lampeggiante
 *  - Libreria brani + playlist salvate in LittleFS
 *  - Gestione da touch e da pagina web (http://metronomo.local)
 *    con import/export di file .json e .txt
 *  - Libreria sincronizzata dal foglio Google (brani, BPM, playlist)
 * ============================================================
 */
#include <Arduino.h>
#include "config.h"
#include "gfx_conf.h"
#include "audio_engine.h"
#include "matrix_link.h"
#include "library.h"
#include "player.h"
#include "ui.h"
#include "sheet_sync.h"
#include "web_server.h"

void setup() {
  Serial.begin(115200);
  uiBegin();
  const uint32_t splashT0 = millis();
  showSplashImage(1);
  splash("Avvio...");

  if (!LittleFS.begin(true)) Serial.println("LittleFS non disponibile");
  if (!lib.load()) { lib.seed(); lib.save(); }

  prefs.begin("metro", true);
  S.sound  = prefs.getUChar("snd", SND_WOOD) % SND_COUNT;
  S.volume = min(100, (int)prefs.getUChar("vol", 70));
  S.dacVolume = min(100, (int)prefs.getUChar("dvol", 80));
  // vecchia impostazione "out" (0 sala+mixer, 1 solo sala, 2 solo mixer) come valore iniziale
  uint8_t oldOut = prefs.getUChar("out", 0);
  S.spkOn = prefs.getBool("spk", oldOut != 2);
  S.dacOn = prefs.getBool("dac", oldOut != 1);
  MC.on        = prefs.getBool("mtx", true);
  MC.subs      = prefs.getBool("msub", true);
  MC.intensity = min(15, (int)prefs.getUChar("mlum", 6));
  MC.delayMs   = constrain(prefs.getShort("mdly", 0), -100, 100);
  MC.flipX     = prefs.getBool("mfx", false);
  MC.flipY     = prefs.getBool("mfy", false);
  MC.hwGeneric = prefs.getBool("mhw", false);
  MC.idleBpm   = prefs.getBool("midl", true);
  MC.rectPct   = constrain((int)prefs.getUChar("mrp", 60), 30, 90);
  MC.bleLum    = min(15, (int)prefs.getUChar("mble", 3));
  MC.txPwr     = min(7, (int)prefs.getUChar("mpwr", 7));
  MC.idleClock = prefs.getBool("mclk", true);
  prefs.end();

  // all'avvio: prima playlist, primo brano
  // all'accensione: riprende l'ultima sessione salvata (brano, playlist, BPM, misura, suddivisione, accenti)
  bool restored = false;
  prefs.begin("metro", true);
  bool hasSess = prefs.isKey("lbpm");
  int  lpl = prefs.getInt("lpl", -1), lpos = prefs.getInt("lpos", 0);
  uint32_t lsid = prefs.getUInt("lsid", 0);
  uint16_t lbpm = prefs.getUShort("lbpm", 100);
  uint8_t lsig = prefs.getUChar("lsig", DEFAULT_SIG), lsub = prefs.getUChar("lsub", 1);
  String lacc = prefs.getString("lacc", "");
  prefs.end();
  if (hasSess && lsid) {
    if (lpl >= 0 && lpl < (int)lib.playlists.size() && lpos >= 0 && lpos < (int)lib.playlists[lpl].ids.size()
        && lib.playlists[lpl].ids[lpos] == lsid) { playPlaylist(lpl, lpos); restored = true; }
    else if (lib.byId(lsid)) { P.pl = -1; loadSong(*lib.byId(lsid)); restored = true; }
    if (restored && lsig < SIG_COUNT) {
      S.bpm = constrain((int)lbpm, 30, 250);
      S.subdiv = constrain((int)lsub, 1, 4);
      applySig(lsig, lacc);
    }
  }
  if (!restored) {
    if (!lib.playlists.empty() && !lib.playlists[0].ids.empty()) playPlaylist(0, 0);
    else if (!lib.songs.empty()) loadSong(lib.songs[0]);
  }

  audioBegin();
  matrixBegin();      // matrice esterna Bluetooth (si collega da sola)

  // ora locale da Internet (per l'orologio a riposo della matrice): parte da sola appena c'e' la rete
  configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "pool.ntp.org", "time.google.com");

  // subito Wi-Fi: si collega alla prima rete salvata che trova, mentre la prima immagine resta a video
  splash("Connessione Wi-Fi...");
  setupWeb();
  Serial.println("Pagina web: " + netInfo);

  // la prima immagine resta 5 secondi in tutto, poi compare la seconda
  while (millis() - splashT0 < 5000) delay(20);
  showSplashImage(2);

  // il foglio Google si scarica solo a mano (Libreria > Songs/Playlist Syncro)
  splash("Pronto");
  delay(800);

  screen = SCR_MAIN;
  drawScreen();
  lastActivity = millis();
}

void loop() {
  wifiKeepAlive();
  server.handleClient();
  handleTouch();
  updateUi();
  delay(1);
}
