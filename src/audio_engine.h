#pragma once
// ============================================================
//  MOTORE AUDIO - il tempo lo comanda il flusso I2S:
//  ogni click cade esattamente sul campione giusto,
//  indipendentemente da quanto e' occupato il display.
// ============================================================
#include <Arduino.h>
#include <driver/i2s.h>
#include <esp_timer.h>
#include "config.h"

enum SoundId { SND_WOOD, SND_CLAVE, SND_BEEP, SND_COWBELL, SND_COUNT };
const char* const SOUND_NAMES[SND_COUNT] = {"Legno", "Clave", "Beep", "Campanaccio"};
// Uscite audio (pagina IMPOSTAZIONI): altoparlante esterno su SPK e DAC per il mixer,
// ognuna accesa o spenta per conto suo. Tutte e due spente = metronomo solo visivo.
const char* const SUB_NAMES[5] = {"", "Semplice", "Crome", "Terzine", "Semicrome"};

struct AudioShared {
  volatile bool     running     = false;
  volatile bool     restart     = false;
  volatile uint16_t bpm         = 100;
  volatile uint8_t  beats       = 4;
  volatile uint8_t  subdiv      = 1;       // 1..4
  volatile uint8_t  accents[12] = {2,1,1,1,1,1,1,1,1,1,1,1}; // 0 muto, 1 normale, 2 accento
  volatile uint8_t  sound       = SND_WOOD;
  volatile uint8_t  volume      = 70;      // 0..100 (altoparlante)
  volatile uint8_t  dacVolume   = 80;      // 0..100 (uscita DAC -> mixer/cuffia)
  volatile bool     spkOn       = true;    // altoparlante esterno (connettore SPK)
  volatile bool     dacOn       = true;    // DAC PCM5102 -> mixer (solo se LINE_OUT 1)
  volatile bool     testDac     = false;   // tono di prova 1 kHz sul DAC (sinistro/destro alternati)
  volatile uint32_t testUntil   = 0;       // millis() di fine prova
  volatile bool     uiClick     = false;   // click leggero al tocco dei pulsanti (solo altoparlante)
  volatile uint32_t beatCounter = 0;       // +1 ad ogni battito (per la grafica)
  volatile uint8_t  currentBeat = 0;
  volatile uint8_t  currentSub  = 0;
};
AudioShared S;

// ---- colpi per la matrice esterna (matrix_link.h) ----
// Ogni colpo porta l'istante in cui si SENTIRA' (orologio del pannello, us):
// il blocco calcolato ora esce dopo quelli gia' nel buffer DMA.
const int DMA_BUFS = 4, DMA_LEN = 128;
const int AUDIO_LEAD_FRAMES = DMA_BUFS * DMA_LEN;     // ~23 ms a 22050 Hz
struct BeatEvent { uint32_t t; uint8_t beat, beats, sub, level; uint16_t tickMs; };
QueueHandle_t beatQueue = nullptr;                     // creata da matrixBegin()
volatile bool matrixLinked = false;                    // true = matrice collegata e orologio sincronizzato

const char* outputName() {
  const bool dac = S.dacOn && LINE_OUT;
  if (S.spkOn && dac) return "Sala + Mixer";
  if (S.spkOn)        return "Solo sala";
  if (dac)            return "Solo mixer";
  return "Muto (visivo)";
}
// versione corta per il pulsante della schermata principale
const char* outputShort() {
  const bool dac = S.dacOn && LINE_OUT;
  if (S.spkOn && dac) return "SPK + DAC";
  if (S.spkOn)        return "Solo SPK";
  if (dac)            return "Solo DAC";
  return "Muto";
}

const int CLICK_LEN = SAMPLE_RATE * 45 / 1000;           // 45 ms
static int16_t clickBuf[SND_COUNT][3][CLICK_LEN];
const int UI_CLICK_LEN = SAMPLE_RATE * 9 / 1000;          // 9 ms
static int16_t uiClickBuf[UI_CLICK_LEN];                  // "tic" leggero dei pulsanti         // [suono][0 sudd. | 1 normale | 2 accento]

static void makeClick(int16_t* buf, int snd, int lvl) {
  const float sr = SAMPLE_RATE;
  const float amp = lvl == 2 ? 1.0f : (lvl == 1 ? 0.7f : 0.35f);
  uint32_t seed = 12345;
  for (int i = 0; i < CLICK_LEN; i++) {
    float t = i / sr, v = 0;
    switch (snd) {
      case SND_WOOD: {
        float f = lvl == 2 ? 1800 : (lvl == 1 ? 1250 : 1000);
        v = sinf(2 * PI * f * t) * expf(-t * 70);
        seed = seed * 1664525u + 1013904223u;
        float n = ((int32_t)(seed >> 16) - 32768) / 32768.0f;
        v += n * expf(-t * 600) * 0.4f;
        break;
      }
      case SND_CLAVE: {
        float f = lvl == 2 ? 3000 : (lvl == 1 ? 2400 : 2000);
        v = sinf(2 * PI * f * t) * expf(-t * 40);
        break;
      }
      case SND_BEEP: {
        float f = lvl == 2 ? 1760 : (lvl == 1 ? 1320 : 1100);
        float e = t < 0.03f ? 1.0f : expf(-(t - 0.03f) * 300);
        v = sinf(2 * PI * f * t) * e * 0.8f;
        break;
      }
      case SND_COWBELL: {
        float k = lvl == 2 ? 1.2f : 1.0f;
        float s1 = sinf(2 * PI * 562 * k * t) > 0 ? 1 : -1;
        float s2 = sinf(2 * PI * 845 * k * t) > 0 ? 1 : -1;
        v = (s1 + s2) * 0.3f * expf(-t * 30);
        break;
      }
    }
    float attack = i < 40 ? i / 40.0f : 1.0f;                          // niente "pop"
    float tail   = i > CLICK_LEN - 60 ? (CLICK_LEN - i) / 60.0f : 1.0f;
    int32_t s = (int32_t)(v * amp * attack * tail * 26000);
    buf[i] = (int16_t)constrain(s, -32767, 32767);
  }
}

static void audioTask(void*) {
  const int N = 128;
  static int16_t out[N * 2];
  static int16_t lineOut[N * 2];      // uscita mixer
  double   nextTick = 0;
  uint64_t pos = 0;
  int voiceSnd = 0, voiceLvl = 0, voicePos = CLICK_LEN;
  uint16_t tickIdx = 0;
  bool wasRunning = false;
  bool wasTest = false; uint64_t testPos0 = 0; float testPh = 0;
  int uiPos = UI_CLICK_LEN;
#if LINE_OUT
  bool dacActive = true;              // stato reale della periferica I2S1
#endif

  for (;;) {
    bool run = S.running;
    if (run && (!wasRunning || S.restart)) {     // partenza: battere immediato
      S.restart = false;
      nextTick = (double)pos;
      tickIdx = 0;
    }
    wasRunning = run;

    const uint8_t sub = S.subdiv;
    const double samplesPerTick = (double)SAMPLE_RATE * 60.0 / S.bpm / sub;

    bool test = S.testDac;
    if (test && (int32_t)(millis() - S.testUntil) > 0) { S.testDac = false; test = false; }
    if (test && !wasTest) { testPos0 = pos; testPh = 0; }
    wasTest = test;

    if (S.uiClick) { S.uiClick = false; uiPos = 0; }
    const uint32_t tBlock = (uint32_t)esp_timer_get_time();
    for (int i = 0; i < N; i++) {
      if (run && (double)pos >= nextTick) {
        uint8_t beats = S.beats;
        if (tickIdx >= beats * sub) tickIdx = 0;
        uint8_t b = tickIdx / sub, sd = tickIdx % sub;
        int lvl;
        if (sd == 0) {
          uint8_t a = S.accents[b];
          lvl = a == 0 ? -1 : (a == 2 ? 2 : 1);
          S.currentBeat = b;
          S.currentSub = 0;
          S.beatCounter++;
        } else {
          lvl = S.accents[b] == 0 ? -1 : 0;
          S.currentSub = sd;
        }
        if (lvl >= 0) { voiceSnd = S.sound; voiceLvl = lvl; voicePos = 0; }
        if (matrixLinked && beatQueue) {               // non blocca mai il motore audio
          BeatEvent e;
          e.t      = tBlock + (uint32_t)((uint64_t)(AUDIO_LEAD_FRAMES + i) * 1000000ULL / SAMPLE_RATE);
          e.beat   = b;  e.beats = beats;  e.sub = sd;
          e.level  = lvl < 0 ? 3 : (sd ? 0 : (uint8_t)lvl);   // 3 muto, 0 suddivisione, 1 normale, 2 accento
          e.tickMs = (uint16_t)(samplesPerTick * 1000.0 / SAMPLE_RATE);
          xQueueSend(beatQueue, &e, 0);
        }
        tickIdx++;
        nextTick += samplesPerTick;
      }
      int32_t raw = 0;
      if (voicePos < CLICK_LEN) raw = clickBuf[voiceSnd][voiceLvl][voicePos++];
      // l'I2S0 gira sempre (da lui dipende il tempo): da spento manda solo silenzio
      int32_t spk32 = S.spkOn ? raw * S.volume / 100 : 0;
      if (uiPos < UI_CLICK_LEN) {                  // click dei pulsanti: sempre leggero, solo sull'altoparlante
        if (S.spkOn) spk32 += uiClickBuf[uiPos] * (40 + S.volume * 60 / 100) / 100;
        uiPos++;
      }
      int16_t spk  = (int16_t)constrain(spk32, -32767, 32767);
      int16_t line = (int16_t)(raw * LINE_OUT_LEVEL / 100 * S.dacVolume / 100);
      out[2 * i] = out[2 * i + 1] = spk;
      lineOut[2 * i] = lineOut[2 * i + 1] = line;
      if (test) {                      // 1 s a sinistra, 1 s a destra
        testPh += 2 * PI * 1000.0f / SAMPLE_RATE; if (testPh > 2 * PI) testPh -= 2 * PI;
        int16_t tone = (int16_t)(sinf(testPh) * 16000 * LINE_OUT_LEVEL / 100 * S.dacVolume / 100);
        bool left = (((pos - testPos0) / SAMPLE_RATE) & 1) == 0;
        lineOut[2 * i] = left ? tone : 0;
        lineOut[2 * i + 1] = left ? 0 : tone;
      }
      pos++;
    }
    size_t written;
    i2s_write(I2S_NUM_0, out, sizeof(out), &written, portMAX_DELAY);
#if LINE_OUT
    // DAC spento: periferica ferma (niente clock verso il PCM5102, uscita muta)
    const bool wantDac = S.dacOn || test;
    if (wantDac != dacActive) {
      if (wantDac) { i2s_zero_dma_buffer(I2S_NUM_1); i2s_start(I2S_NUM_1); }
      else         { i2s_stop(I2S_NUM_1); }
      dacActive = wantDac;
    }
    if (dacActive) i2s_write(I2S_NUM_1, lineOut, sizeof(lineOut), &written, portMAX_DELAY);
#endif
  }
}

void audioBegin() {
  for (int i = 0; i < UI_CLICK_LEN; i++) {
    float t = i / (float)SAMPLE_RATE;
    float att = i < 20 ? i / 20.0f : 1.0f;
    uiClickBuf[i] = (int16_t)(sinf(2 * PI * 2600 * t) * expf(-t * 600) * att * 5500);
  }
  for (int s = 0; s < SND_COUNT; s++)
    for (int l = 0; l < 3; l++) makeClick(clickBuf[s][l], s, l);

  i2s_config_t cfg = {};
  cfg.mode                 = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX);
  cfg.sample_rate          = SAMPLE_RATE;
  cfg.bits_per_sample      = I2S_BITS_PER_SAMPLE_16BIT;
  cfg.channel_format       = I2S_CHANNEL_FMT_RIGHT_LEFT;
  cfg.communication_format = I2S_COMM_FORMAT_STAND_I2S;
  cfg.intr_alloc_flags     = 0;
  cfg.dma_buf_count        = DMA_BUFS;   // latenza bassa (~25 ms)
  cfg.dma_buf_len          = DMA_LEN;
  cfg.use_apll             = false;
  cfg.tx_desc_auto_clear   = true;
  i2s_driver_install(I2S_NUM_0, &cfg, 0, nullptr);

  i2s_pin_config_t pins = {};
  pins.mck_io_num   = I2S_PIN_NO_CHANGE;
  pins.bck_io_num   = I2S_BCLK;
  pins.ws_io_num    = I2S_LRCK;
  pins.data_out_num = I2S_DOUT;
  pins.data_in_num  = I2S_PIN_NO_CHANGE;
  i2s_set_pin(I2S_NUM_0, &pins);
  i2s_zero_dma_buffer(I2S_NUM_0);

#if LINE_OUT
  // seconda periferica I2S, stesso formato e stessa frequenza: uscita per il DAC del mixer
  i2s_driver_install(I2S_NUM_1, &cfg, 0, nullptr);
  i2s_pin_config_t lo = {};
  lo.mck_io_num   = I2S_PIN_NO_CHANGE;
  lo.bck_io_num   = LO_BCLK;
  lo.ws_io_num    = LO_LRCK;
  lo.data_out_num = LO_DOUT;
  lo.data_in_num  = I2S_PIN_NO_CHANGE;
  i2s_set_pin(I2S_NUM_1, &lo);
  i2s_zero_dma_buffer(I2S_NUM_1);
#endif

  xTaskCreatePinnedToCore(audioTask, "audio", 4096, nullptr, 10, nullptr, 1);
}
