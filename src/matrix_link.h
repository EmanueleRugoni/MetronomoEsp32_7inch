#pragma once
// ============================================================
//  MATRICE ESTERNA BLUETOOTH (ESP32-C3 + MAX7219 4x8x8)
//  Il pannello cerca la matrice "MetroMatrix", si collega e le
//  manda ogni colpo con l'istante esatto in cui il click si sente.
//  Ping continui stimano l'orologio della matrice (errore ~1 ms):
//  il lampo cade insieme al click, la radio non aggiunge ritardo.
// ============================================================
#include <NimBLEDevice.h>
#include "matrix_proto.h"

struct MatrixCfg {
  bool    on        = true;   // matrice esterna attiva
  int16_t delayMs   = 0;      // anticipo(-)/ritardo(+) del lampo rispetto al click
  uint8_t intensity = 6;      // luminosita' MAX7219 0..15
  bool    subs      = true;   // puntino sulle suddivisioni
  // setup della matrice (pagina MATRICE ESTERNA): inviato alla matrice, che lo salva
  bool    flipX     = false;
  bool    flipY     = false;
  bool    hwGeneric = false;  // false = modulo FC-16
  bool    idleBpm   = true;   // BPM a metronomo fermo
  uint8_t rectPct   = 60;     // (non piu' usato)
  uint8_t bleLum    = 3;      // luminosita' della scritta BLE lampeggiante
  bool    idleClock = true;   // orologio a metronomo fermo
  uint8_t txPwr     = 7;      // potenza Bluetooth 0..7 = -12 ... +9 dBm
};
MatrixCfg MC;

enum MtxStatus : uint8_t { MTX_OFF, MTX_SEARCH, MTX_LINKED };
volatile uint8_t matrixStatus = MTX_OFF;
volatile bool     mtxCfgDirty  = false;  // il setup va mandato alla matrice (solo dopo una modifica sul pannello)
volatile bool     mtxCfgAdopted = false; // la matrice ha mandato il suo setup: salvarlo e ridisegnare
volatile bool     mtxTestReq   = false;  // pulsante "Prova"
volatile int      mtxRssi      = 0;      // segnale in dBm (0 = sconosciuto)
volatile uint32_t mtxRttUs     = 0;      // giro piu' veloce del ping (la sincronia vale circa la meta')

// ---- titolo del brano: loadSong() lo deposita qui, il task lo manda alla matrice ----
static char              mtxTitleBuf[49] = "";
static volatile uint32_t mtxTitleVer = 0;
static portMUX_TYPE      mtxTitleMux = portMUX_INITIALIZER_UNLOCKED;
// UTF-8 -> ASCII (la matrice ha solo il font base): accenti tolti, il resto diventa '?'
void mtxTitleReq(const String& name) {
  char out[49]; int n = 0;
  for (size_t i = 0; i < name.length() && n < 48; i++) {
    uint8_t c = name[i];
    if (c < 0x80) { out[n++] = c < 32 ? ' ' : c; continue; }
    uint8_t c2 = (c >= 0xC2 && c <= 0xC3 && i + 1 < name.length()) ? (uint8_t)name[i + 1] : 0;
    if (c == 0xC3 && c2) {                              // lettere latine accentate (U+00C0..U+00FF)
      static const char* m = "AAAAAAACEEEEIIIIDNOOOOO*OUUUUYTsaaaaaaaceeeeiiiidnooooo/ouuuuyty";
      uint8_t k = c2 - 0x80;
      if (k < 64) out[n++] = m[k]; else out[n++] = '?';
      i++;
    } else {
      if (c >= 0xC0 && i + 1 < name.length()) i++;       // salto il resto del carattere
      else if (c >= 0xE0) { i += (c >= 0xF0) ? 3 : 2; if (i >= name.length()) i = name.length(); }
      out[n++] = '?';
    }
  }
  out[n] = 0;
  portENTER_CRITICAL(&mtxTitleMux);
  memcpy(mtxTitleBuf, out, n + 1);
  mtxTitleVer++;
  portEXIT_CRITICAL(&mtxTitleMux);
}

static const esp_power_level_t MTX_PWR[8] = {ESP_PWR_LVL_N12, ESP_PWR_LVL_N9, ESP_PWR_LVL_N6, ESP_PWR_LVL_N3,
                                             ESP_PWR_LVL_N0, ESP_PWR_LVL_P3, ESP_PWR_LVL_P6, ESP_PWR_LVL_P9};
static const int8_t mtxPwrDbm[8] = {-12, -9, -6, -3, 0, 3, 6, 9};

static NimBLEClient*               mClient = nullptr;
static NimBLERemoteCharacteristic* mRx = nullptr;
static NimBLERemoteCharacteristic* mTx = nullptr;

// ---- stima dell'orologio della matrice: offset = orologio matrice - orologio pannello ----
struct ClkSample { uint32_t rtt; int32_t off; };
static ClkSample clk[8];
static uint8_t   clkN = 0, clkI = 0;
static volatile int32_t clkOffset = 0;
static volatile bool    clkValid  = false;
static volatile uint32_t lastPongMs = 0;

static inline uint32_t panelUs() { return (uint32_t)esp_timer_get_time(); }

static void onPong(NimBLERemoteCharacteristic*, uint8_t* d, size_t n, bool) {
  const uint32_t t2 = panelUs();
  if (n >= sizeof(MtxCfg) && d[0] == MTX_CFGR) {      // setup deciso sulla matrice (pagina web): il pannello si adegua
    MtxCfg c; memcpy(&c, d, sizeof(c));
    MC.flipX = c.flipX; MC.flipY = c.flipY; MC.hwGeneric = c.hwGeneric; MC.idleBpm = c.idleBpm;
    MC.bleLum = min<uint8_t>(c.bleLum, 15); MC.idleClock = c.idleClock; MC.txPwr = min<uint8_t>(c.txPwr, 7);
    mtxCfgAdopted = true;
    return;
  }
  if (n < sizeof(MtxPong) || d[0] != MTX_PONG) return;
  MtxPong p; memcpy(&p, d, sizeof(p));
  uint32_t rtt = t2 - p.t1;
  if (rtt > 200000) return;                          // risposta troppo lenta: scartata
  clk[clkI] = {rtt, (int32_t)(p.tm - p.t1 - rtt / 2)};
  clkI = (clkI + 1) % 8; if (clkN < 8) clkN++;
  // il campione col giro piu' breve e' il piu' preciso
  uint8_t best = 0;
  for (uint8_t i = 1; i < clkN; i++) if (clk[i].rtt < clk[best].rtt) best = i;
  clkOffset = clk[best].off;
  mtxRttUs  = clk[best].rtt;
  lastPongMs = millis();
  if (clkN >= 3) clkValid = true;
}

static bool mtxWrite(const void* data, size_t len) {
  return mRx && mClient && mClient->isConnected() && mRx->writeValue((const uint8_t*)data, len, false);
}

static uint32_t mtxFails = 0;       // tentativi a vuoto: la ricerca si fa sempre piu' rada (scan e Wi-Fi si contendono la radio)
static bool connectToMatrix() {
  NimBLEScan* sc = NimBLEDevice::getScan();
  sc->setActiveScan(true);
  bool slow = mtxFails > 15;                         // matrice assente da un po': ricerca leggera
  if (slow) { sc->setInterval(160); sc->setWindow(24); }   // ~15% della radio
  else      { sc->setInterval(45);  sc->setWindow(30); }
  NimBLEScanResults res = sc->start(slow ? 1 : 2, false);
  NimBLEAddress addr; bool found = false;
  for (int i = 0; i < res.getCount(); i++) {
    NimBLEAdvertisedDevice d = res.getDevice(i);
    if (d.isAdvertisingService(NimBLEUUID(MTX_SVC_UUID))) { addr = d.getAddress(); found = true; break; }
  }
  sc->clearResults();
  if (!found) return false;

  if (!mClient) {
    mClient = NimBLEDevice::createClient();
    mClient->setConnectionParams(6, 6, 0, 100);      // 7,5 ms, nessuna latenza, timeout 1 s
    mClient->setConnectTimeout(3);
  }
  if (!mClient->connect(addr)) return false;
  NimBLERemoteService* s = mClient->getService(MTX_SVC_UUID);
  mRx = s ? s->getCharacteristic(MTX_RX_UUID) : nullptr;
  mTx = s ? s->getCharacteristic(MTX_TX_UUID) : nullptr;
  if (!mRx || !mTx || !mTx->canNotify() || !mTx->subscribe(true, onPong)) {
    mClient->disconnect();
    return false;
  }
  clkN = clkI = 0; clkValid = false;
  return true;
}

static void matrixTask(void*) {
  bool bleUp = false;
  uint8_t  seq = 0;
  uint32_t linkedAt = 0, lastPing = 0, lastState = 0, stateHash = 0, fails = 0;
  uint32_t lastClock = 0, titleVer = mtxTitleVer;

  for (;;) {
    if (!MC.on) {
      matrixLinked = false;
      if (mClient && mClient->isConnected()) mClient->disconnect();
      matrixStatus = MTX_OFF;
      vTaskDelay(pdMS_TO_TICKS(250));
      continue;
    }
    if (!bleUp) {
      NimBLEDevice::init("MetronomoPanel");
      bleUp = true;
    }
    static uint8_t appliedPwr = 255;                 // potenza del pannello: si applica a ogni cambio
    if (appliedPwr != MC.txPwr) { appliedPwr = MC.txPwr; NimBLEDevice::setPower(MTX_PWR[min<uint8_t>(MC.txPwr, 7)]); }
    if (!mClient || !mClient->isConnected()) {
      matrixLinked = false;
      matrixStatus = MTX_SEARCH;
      if (connectToMatrix()) {
        fails = 0; mtxFails = 0; linkedAt = millis(); lastPing = 0; lastState = 0; stateHash = 0;
        lastClock = 0; titleVer = mtxTitleVer;      // il titolo gia' scelto non scorre al collegamento
        xQueueReset(beatQueue);
      } else {
        // dopo molti tentativi cerco piu' di rado (il Wi-Fi ringrazia)
        fails++; mtxFails = fails;
        vTaskDelay(pdMS_TO_TICKS(fails > 15 ? 12000 : 500));
      }
      continue;
    }

    // ---- collegata ----
    matrixLinked = clkValid;
    matrixStatus = clkValid ? MTX_LINKED : MTX_SEARCH;
    uint32_t now = millis();

    // colpi: partono appena il motore audio li calcola (~23 ms di anticipo)
    BeatEvent e;
    while (xQueueReceive(beatQueue, &e, 0) == pdTRUE) {
      if (!clkValid) continue;
      if (e.sub && !MC.subs) continue;
      uint32_t beatMs = (uint32_t)e.tickMs * max<uint8_t>(1, (uint8_t)S.subdiv);
      MtxBeat b;
      b.type    = MTX_BEAT;
      b.t       = e.t + (uint32_t)clkOffset + (uint32_t)((int32_t)MC.delayMs * 1000);
      b.beat    = e.beat; b.beats = e.beats; b.sub = e.sub; b.level = e.level;
      b.flashMs = e.sub ? (uint16_t)constrain((uint32_t)e.tickMs * 40 / 100, 20UL, 60UL)
                        : (uint16_t)constrain(beatMs * 35 / 100, 60UL, 180UL);   // come la LIVE
      mtxWrite(&b, sizeof(b));
    }

    // ping: fitti appena collegata, poi ogni 300 ms (deriva dei quarzi)
    uint32_t pingEvery = now - linkedAt < 2000 ? 40 : 300;
    if (now - lastPing >= pingEvery) {
      lastPing = now;
      MtxPing p = {MTX_PING, seq++, panelUs()};
      mtxWrite(&p, sizeof(p));
    }
    // matrice muta da troppo tempo: la considero persa
    if (clkValid && now - lastPongMs > 4000) { mClient->disconnect(); continue; }

    // setup della matrice: appena collegata e a ogni modifica dalla pagina MATRICE ESTERNA
    if (mtxCfgDirty) {
      mtxCfgDirty = false;
      MtxCfg c = {MTX_CFG, (uint8_t)MC.flipX, (uint8_t)MC.flipY, (uint8_t)MC.hwGeneric,
                  (uint8_t)MC.idleBpm, (uint8_t)constrain(MC.rectPct, 30, 90),
                  (uint8_t)min<uint8_t>(MC.bleLum, 15), (uint8_t)MC.idleClock,
                  (uint8_t)min<uint8_t>(MC.txPwr, 7)};
      mtxWrite(&c, sizeof(c));
    }
    // ora locale: appena collegata e poi ogni 10 s (l'orologio della matrice conta da solo)
    if (now - lastClock >= 10000 || lastClock == 0) {
      lastClock = now ? now : 1;
      MtxClock k = {MTX_CLOCK, 0xFFFFFFFF};
      time_t tt = time(nullptr);
      if (tt > 1700000000) { struct tm lt; localtime_r(&tt, &lt); k.sod = lt.tm_hour * 3600UL + lt.tm_min * 60 + lt.tm_sec; }
      mtxWrite(&k, sizeof(k));
    }
    // nuovo brano scelto sul pannello: il titolo parte a pezzi da 16 caratteri
    if (titleVer != mtxTitleVer) {
      char t[49];
      portENTER_CRITICAL(&mtxTitleMux);
      titleVer = mtxTitleVer; memcpy(t, mtxTitleBuf, sizeof(t));
      portEXIT_CRITICAL(&mtxTitleMux);
      size_t len = strlen(t);
      for (size_t off = 0, idx = 0; off < len; off += 16, idx++) {
        size_t n = min<size_t>(16, len - off);
        MtxTitle m = {MTX_TITLE, (uint8_t)(idx | (off + n >= len ? 0x80 : 0)), {0}};
        memcpy(m.text, t + off, n);
        mtxWrite(&m, 2 + n);
      }
    }
    if (mtxTestReq) {
      MtxTest tq = {MTX_TEST, 1};
      if (mtxWrite(&tq, sizeof(tq))) mtxTestReq = false;     // se non parte resta richiesta: riprova al giro dopo
    }
    static uint32_t lastRssi = 0;
    if (now - lastRssi > 2000) { lastRssi = now; mtxRssi = mClient->getRssi(); }

    // stato: quando cambia e comunque ogni secondo
    MtxState st = {MTX_STATE, (uint8_t)S.running, S.bpm, S.beats, S.subdiv,
                   (uint8_t)min<uint8_t>(MC.intensity, 15), (uint8_t)MC.subs};
    uint32_t h = st.running | st.bpm << 1 | (uint32_t)st.beats << 10 | (uint32_t)st.subdiv << 14 |
                 (uint32_t)st.intensity << 17 | (uint32_t)st.showSubs << 21;
    if (h != stateHash || now - lastState >= 1000) {
      stateHash = h; lastState = now;
      mtxWrite(&st, sizeof(st));
    }
    // attesa breve: il prossimo colpo parte entro ~2 ms dal calcolo
    if (xQueuePeek(beatQueue, &e, pdMS_TO_TICKS(2)) != pdTRUE) {}
  }
}

const char* matrixStatusName() {
  switch (matrixStatus) {
    case MTX_LINKED: return "collegata";
    case MTX_SEARCH: return "ricerca in corso...";
    default:         return "spenta";
  }
}

void matrixBegin() {
#if MATRIX_BLE
  beatQueue = xQueueCreate(32, sizeof(BeatEvent));
  xTaskCreatePinnedToCore(matrixTask, "matrix", 6144, nullptr, 5, nullptr, 0);
#endif
}
