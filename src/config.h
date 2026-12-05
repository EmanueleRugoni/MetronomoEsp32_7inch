#pragma once
// ============================================================
//  CONFIGURAZIONE - Metronomo CrowPanel 7" (DIS08070H V3.0)
// ============================================================

// ---- Wi-Fi (prova le reti in ordine; se nessuna risponde
//      il pannello crea una sua rete "Metronomo") ----
#define WIFI_SSID_1   "GS 2,4 Ghz"
#define WIFI_PASS_1   "LA_TUA_PASSWORD"
#define WIFI_SSID_2   "VodafoneER"
#define WIFI_PASS_2   "LA_TUA_PASSWORD"
#define WIFI_TIMEOUT_MS 10000

#define AP_SSID       "Metronomo"
#define AP_PASS       "metronomo"      // almeno 8 caratteri
#define MDNS_NAME     "metronomo"      // -> http://metronomo.local
#define ONLINE_URL    "https://emanuelerugoni.github.io/MetronomoEsp32_7inch/"

// ---- Libreria da GitHub: all'avvio il pannello scarica docs/library.json
//      (pubblicata dalla pagina web) e la usa se e' cambiata ----
#define GITHUB_SYNC     1
#define GITHUB_LIB_URL  "https://raw.githubusercontent.com/EmanueleRugoni/MetronomoEsp32_7inch/main/docs/library.json"

// ---- Audio: amplificatore NS4168 sul connettore SPK ----
#define I2S_BCLK      42
#define I2S_LRCK      18
#define I2S_DOUT      17
#define SAMPLE_RATE   22050

// ---- Display ----
#define PIN_BACKLIGHT 2
