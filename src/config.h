#pragma once
// Reti Wi-Fi, ID del foglio e indirizzo Apps Script stanno in secrets.h (escluso da Git).
// Se manca, si compila con i valori di esempio.
#if __has_include("secrets.h")
#include "secrets.h"
#else
#warning "Manca src/secrets.h: copia secrets.example.h e compilalo. Uso i valori di esempio."
#include "secrets.example.h"
#endif
// ============================================================
//  CONFIGURAZIONE - Metronomo CrowPanel 7" (DIS08070H V3.0)
// ============================================================

// ---- Wi-Fi (prova le reti in ordine; se nessuna risponde
//      il pannello crea una sua rete "Metronomo") ----
#define WIFI_TIMEOUT_MS 10000

#define AP_SSID       "Metronomo"
#define AP_PASS       "metronomo"      // almeno 8 caratteri
#define MDNS_NAME     "metronomo"      // -> http://metronomo.local

// ---- Foglio Google "Metronomo - Brani e Playlist": brani, BPM e playlist.
//      LIBRERIA > DOWNLOAD CLOUD scarica brani, BPM e playlist dal foglio; UPLOAD CLOUD li carica sul foglio.
//      Il foglio deve essere condiviso come "Chiunque abbia il link: Visualizzatore".
#define SHEET_SYNC      1
#define SHEET_GID       "0"        // prima scheda del foglio
#define SHEET_EDIT_URL  "https://docs.google.com/spreadsheets/d/" SHEET_ID "/edit"
//      UPLOAD CLOUD scrive sul foglio tramite una "Web App" di Google Apps Script (vedi tools/apps_script_upload.gs).
//      Scrivi l'indirizzo della Web App (.../exec) in SHEET_UPLOAD_URL di secrets.h, oppure impostalo dalla pagina web del pannello (sezione Foglio Google).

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
#define LINE_OUT_LEVEL  100      // livello massimo del DAC in %; il volume si regola da IMPOSTAZIONI

// ---- Matrice esterna Bluetooth (ESP32-C3 + MAX7219 4x8x8, firmware in matrix_c3/) ----
//      Replica battere e levare; si accende/spegne da IMPOSTAZIONI.
#define MATRIX_BLE      1        // 0 = nessun Bluetooth sul pannello

// ---- Display ----
#define PIN_BACKLIGHT 2
