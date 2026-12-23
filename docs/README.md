# Documentazione - Metronomo CrowPanel 7"

Le funzioni del firmware sono descritte in `../SCHEMA_FUNZIONI.md`, le note sul DAC in `../NOTE_DAC.md`.

## Collegamenti
- `schema_completo_collegamenti_v3.png` - pannello, sniffer microSD, DAC PCM5102 (ponticelli H1L-H4L), altoparlante, mixer, matrice Bluetooth.
- `schema_modulo_matrice.png` - modulo esterno ESP32-C3 + MAX7219 4x8x8 (il firmware e' in `Progetti AI/Matrix_C3_Metronomo`).

### Riepilogo
| Sniffer | DAC | Pannello |
|---|---|---|
| CLK | BCK | IO12 |
| CD | LRCK | IO10 |
| CMD | DIN | IO11 |
| VCC | VIN | 3,3 V |
| GND | GND | massa |

DAC: SCK a GND; ponticelli H1L (FLT) = L, H2L (DEMP) = L, H3L (XSMT) = H, H4L (FMT) = L. Uscita dal jack 3,5 mm stereo (stesso click su L e R).

## Case stampabile 3D (Creality K1, PETG)
Cartella `case_stl/`, file gia' orientati per la stampa:

| File | Cosa | Note |
|---|---|---|
| T_prova_misure.stl | cornice di prova | stampala per prima e controlla vetro e PCB |
| A_frontale.stl | cornice + griglia altoparlante | layer 0,2, 3 perimetri, 25 %, senza supporti |
| B_posteriore.stl | guscio posteriore | come sopra |
| C_piastra_asta.stl | piastra per l'asta | 4 perimetri |
| D_snodo_5-8.stl | snodo con filetto 5/8"-27 | layer 0,12-0,16, 4-5 perimetri |
| E_pomello_M6.stl | pomello | |

Viti: 4 x M3x16 (gusci), 4 x M3x12 svasate (piastra), 1 x M6x50 + dado + 2 rondelle (snodo).
Le misure del pannello, dell'altoparlante e del DAC non sono ancora state verificate col calibro: se T_prova_misure non va bene, misura spessore vetro-PCB, vetro, altoparlante, DAC e sporgenza dello sniffer.
I modelli SketchUp sono nella cartella principale (`Case_Metronomo_CrowPanel7.skp`, `Pezzi_da_stampare_K1.skp`).
