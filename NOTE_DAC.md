# Note hardware DAC PCM5102 (verificato sul banco, 2026-12-19)

Collegamento: sniffer microSD nello slot TF -> DAC
- CLK -> BCK (IO12), CD -> LCK (IO10), CMD -> DIN (IO11), VCC -> VIN (3,3 V), GND -> GND
- SCK a GND. DAT0/1/2 liberi. Pin FLT, DEMP, XSMT, FMT, A3V3, AGND, ROUT, LROUT: non collegati.

Ponticelli sul retro (pin e ponticello sono la stessa linea):
- H1L (FLT) = L, H2L (DEMP) = L, H4L (FMT) = L
- **H3L (XSMT) = H, con stagno tra centro e lato H. Se resta aperto il DAC e' MUTO**
  (sintomo: nessun suono; toccando la piazzola si sente solo disturbo).

Funziona con le cuffie Ultrasone 880 (32 ohm): uscita debole su carichi bassi,
per il palco meglio un amplificatore cuffie o l'ingresso LINE del mixer.

Firmware: IMPOSTAZIONI > "Test DAC" (1 kHz, sinistro/destro alternati, 12 s),
"Volume DAC" 0-100%, pagina "Display" (rotazione, colori, luminosita', testo LIVE).
