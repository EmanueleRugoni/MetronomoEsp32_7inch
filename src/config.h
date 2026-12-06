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

// ---- Uscita di linea per il mixer: DAC PCM5102 collegato allo slot microSD
//      tramite un adattatore "microSD sniffer" (nessuna saldatura).
//      Lo slot microSD non e' usato dal progetto: i suoi pin sono liberi.
//        DAC BCK -> CLK/SCK (IO12)   DAC LCK -> DAT3/CS (IO10)   DAC DIN -> CMD/DI (IO11)
//        DAC SCK -> GND              DAC VIN -> VCC 3,3 V        DAC GND -> GND
#define LINE_OUT        1        // 0 se il DAC non e' collegato
#define LO_BCLK         12
#define LO_LRCK         10
#define LO_DOUT         11
#define LINE_OUT_LEVEL  80       // livello fisso in %: il volume si regola sul mixer

// ---- Display ----
#define PIN_BACKLIGHT 2
