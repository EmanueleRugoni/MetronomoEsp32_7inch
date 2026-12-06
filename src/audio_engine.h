#pragma once
// ============================================================
//  MOTORE AUDIO - il tempo lo comanda il flusso I2S:
//  ogni click cade esattamente sul campione giusto,
//  indipendentemente da quanto e' occupato il display.
// ============================================================
#include <Arduino.h>
#include <driver/i2s.h>
#include "config.h"

enum SoundId { SND_WOOD, SND_CLAVE, SND_BEEP, SND_COWBELL, SND_COUNT };
const char* const SOUND_NAMES[SND_COUNT] = {"Legno", "Clave", "Beep", "Campanaccio"};
// Dove va il click: altoparlante del pannello, uscita mixer o entrambi
enum OutMode { OUT_BOTH, OUT_SPEAKER, OUT_MIXER, OUT_COUNT };
const char* const OUT_NAMES[OUT_COUNT] = {"Sala + Mixer", "Solo sala", "Solo mixer"};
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
  volatile uint8_t  outMode     = OUT_BOTH;
  volatile uint32_t beatCounter = 0;       // +1 ad ogni battito (per la grafica)
  volatile uint8_t  currentBeat = 0;
  volatile uint8_t  currentSub  = 0;
};
AudioShared S;

const int CLICK_LEN = SAMPLE_RATE * 45 / 1000;           // 45 ms
static int16_t clickBuf[SND_COUNT][3][CLICK_LEN];         // [suono][0 sudd. | 1 normale | 2 accento]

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
        tickIdx++;
        nextTick += samplesPerTick;
      }
      int32_t raw = 0;
      if (voicePos < CLICK_LEN) raw = clickBuf[voiceSnd][voiceLvl][voicePos++];
      const uint8_t mode = S.outMode;
      int16_t spk  = mode == OUT_MIXER   ? 0 : (int16_t)(raw * S.volume / 100);
      int16_t line = mode == OUT_SPEAKER ? 0 : (int16_t)(raw * LINE_OUT_LEVEL / 100);
      out[2 * i] = out[2 * i + 1] = spk;
      lineOut[2 * i] = lineOut[2 * i + 1] = line;
      pos++;
    }
    size_t written;
    i2s_write(I2S_NUM_0, out, sizeof(out), &written, portMAX_DELAY);
#if LINE_OUT
    i2s_write(I2S_NUM_1, lineOut, sizeof(lineOut), &written, portMAX_DELAY);
#endif
  }
}

void audioBegin() {
  for (int s = 0; s < SND_COUNT; s++)
    for (int l = 0; l < 3; l++) makeClick(clickBuf[s][l], s, l);

  i2s_config_t cfg = {};
  cfg.mode                 = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX);
  cfg.sample_rate          = SAMPLE_RATE;
  cfg.bits_per_sample      = I2S_BITS_PER_SAMPLE_16BIT;
  cfg.channel_format       = I2S_CHANNEL_FMT_RIGHT_LEFT;
  cfg.communication_format = I2S_COMM_FORMAT_STAND_I2S;
  cfg.intr_alloc_flags     = 0;
  cfg.dma_buf_count        = 4;      // latenza bassa (~25 ms)
  cfg.dma_buf_len          = 128;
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
