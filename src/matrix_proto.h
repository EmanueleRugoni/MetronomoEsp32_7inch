#pragma once
// ============================================================
//  PROTOCOLLO BLE  pannello CrowPanel  <->  matrice esterna MAX7219
//  (file identico in src/ e in matrix_c3/src/)
//
//  La matrice e' la periferica, il pannello si collega a lei.
//  Minima latenza: il pannello NON manda "accendi adesso" ma
//  "accendi all'istante T dell'orologio della matrice".
//  Il click si sente ~25 ms dopo essere stato calcolato (buffer
//  audio): il pacchetto parte subito e arriva prima dell'istante T,
//  cosi' il ritardo radio (7,5 ms di intervallo BLE) non si vede.
//  L'orologio della matrice viene stimato con dei "ping" continui.
// ============================================================
#include <stdint.h>

#define MTX_BLE_NAME   "MetroMatrix"
#define MTX_SVC_UUID   "8f2a0001-6d65-7472-6f6e-6f6d6f000001"
#define MTX_RX_UUID    "8f2a0002-6d65-7472-6f6e-6f6d6f000001"   // pannello -> matrice (write senza risposta)
#define MTX_TX_UUID    "8f2a0003-6d65-7472-6f6e-6f6d6f000001"   // matrice -> pannello (notify)

enum : uint8_t {
  MTX_PING  = 'P',   // pannello -> matrice   MtxPing
  MTX_PONG  = 'p',   // matrice  -> pannello  MtxPong
  MTX_BEAT  = 'B',   // pannello -> matrice   MtxBeat
  MTX_STATE = 'S',   // pannello -> matrice   MtxState
  MTX_CFG   = 'C',   // pannello -> matrice   MtxCfg  (setup della matrice, salvato anche sul C3)
  MTX_TEST  = 'T',   // pannello -> matrice   MtxTest (prova: numeri dei moduli + tutto acceso)
  MTX_CLOCK = 'K',   // pannello -> matrice   MtxClock (ora locale, per l'orologio a riposo)
  MTX_CFGR  = 'c',   // matrice -> pannello   MtxCfg  (setup cambiato dalla pagina web della matrice: il pannello lo adotta)
  MTX_TITLE = 'N',   // pannello -> matrice   MtxTitle (titolo del brano, a pezzi da 16 caratteri)
};

// livello del colpo
enum : uint8_t { MTX_SUB = 0, MTX_NORMAL = 1, MTX_ACCENT = 2, MTX_MUTED = 3 };

#pragma pack(push, 1)
struct MtxPing  { uint8_t type; uint8_t seq; uint32_t t1; };              // t1 = orologio pannello (us)
struct MtxPong  { uint8_t type; uint8_t seq; uint32_t t1; uint32_t tm; }; // tm = orologio matrice all'arrivo
struct MtxBeat  {
  uint8_t  type;
  uint32_t t;        // istante del colpo, orologio della MATRICE (us)
  uint8_t  beat;     // 0 = battere
  uint8_t  beats;    // battiti per misura
  uint8_t  sub;      // 0 = colpo sul battito, 1..3 suddivisioni
  uint8_t  level;    // MTX_SUB / NORMAL / ACCENT / MUTED
  uint16_t flashMs;  // durata del lampo
};
struct MtxState {
  uint8_t  type;
  uint8_t  running;
  uint16_t bpm;
  uint8_t  beats;
  uint8_t  subdiv;
  uint8_t  intensity;   // 0..15
  uint8_t  showSubs;    // 1 = puntino sulle suddivisioni
};
struct MtxCfg {
  uint8_t type;
  uint8_t flipX;      // 1 = specchia sinistra/destra
  uint8_t flipY;      // 1 = capovolgi sopra/sotto
  uint8_t hwGeneric;  // 0 = modulo FC-16 (blu, 4 in 1), 1 = modulo generico (la matrice si riavvia)
  uint8_t idleBpm;    // 1 = a metronomo fermo mostra BPM e battiti, 0 = spenta
  uint8_t rectPct;    // (non piu' usato: i battiti non accentati ora sono segmenti del display)
  uint8_t bleLum;     // luminosita' (0..15) della scritta "BLE" lampeggiante, salvata sul C3
  uint8_t idleClock;  // 1 = a riposo mostra l'ora (se il pannello la conosce), 0 = BPM / spenta
  uint8_t txPwr;      // potenza Bluetooth 0..7 = -12 -9 -6 -3 0 +3 +6 +9 dBm (pannello e matrice)
};
struct MtxClock { uint8_t type; uint32_t sod; };   // secondi dalla mezzanotte locale, 0xFFFFFFFF = ora sconosciuta
struct MtxTitle { uint8_t type; uint8_t part; char text[16]; };   // part: bit0..6 = numero del pezzo (0 = primo), bit7 = ultimo
struct MtxTest { uint8_t type; uint8_t pattern; };
#pragma pack(pop)
