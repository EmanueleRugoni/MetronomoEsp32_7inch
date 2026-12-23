# Schema delle funzioni per pagina (stato al 2026-12-19)

## Navigazione
```
PRINCIPALE ──┬─ Libreria ──┬─ scheda Brani ──── Modifica/+Nuovo → EDITOR BRANO → Tastiera
             │             └─ scheda Playlist ─ Apri → PLAYLIST → + Aggiungi → SCEGLI BRANI
             │                                          (+ Nuova / Rinomina → Tastiera)
             ├─ LIVE (schermo concerto)
             └─ CONFIGURAZIONE ──┬─ IMPOSTAZIONI ──── Display > → DISPLAY
                                 ├─ SOLO DAC (scorciatoia, non ha pagina)
                                 ├─ QR RETE METRONOMO → PASSWORD (6459) → QR
                                 ├─ DISPLAY
                                 ├─ WI-FI
                                 └─ SETUP MATRICE → MATRICE ESTERNA
(Libreria ha anche: QR, Songs/Playlist Syncro)
```

## 1. PRINCIPALE
- Titolo e BPM grandi, cerchi dei battiti (tocca un cerchio: accento / normale / muto)
- BPM: -5, -1, +1, +5, TAP (tap tempo)
- Brano: < precedente, > successivo, riquadro brano/playlist (apre playlist o libreria)
- Misura (cicla tra 48 tempi), Suddivisione (cicla 1-4), Suono (Legno, Clave, Beep, Campanaccio)
- Volume altoparlante - / +
- START / STOP
- + Salva brano (salva le impostazioni correnti come nuovo brano)
- LIVE, Libreria, CONFIGURAZIONE (arancione se un'uscita audio e' spenta)

## 2. LIBRERIA
- Schede Brani / Playlist, elenco con tocco = selezione, secondo tocco = apri/carica
- Brani: Carica, + Nuovo, Modifica, Elimina (conferma), Songs/Playlist Syncro
- Playlist: Apri, + Nuova, Rinomina, Elimina, Songs/Playlist Syncro
- QR (apre la pagina QR)

## 3. PLAYLIST (dentro una playlist)
- Suona, + Aggiungi (-> Scegli brani), Su, Giu, Rimuovi

## 4. SCEGLI BRANI
- Tocco su un brano = lo aggiunge alla playlist; Fine

## 5. EDITOR BRANO
- Titolo (-> Tastiera), BPM -5 -1 +1 +5, Misura, Suddivisione, Annulla, Salva

## 6. TASTIERA
- Lettere/numeri, Maiusc, spazio, Cancella, OK

## 7. LIVE
- Schermo nero: battere tutto bianco, altri battiti rettangolo ridotto, suddivisioni
- Testo grigio: brano, playlist, BPM, misura, prossimo brano
- < , START/STOP, > , Esci

## 8. QR
- Rete propria: QR rete Wi-Fi + QR pagina; stessa rete: QR pagina pannello + QR foglio Google

## 9. CONFIGURAZIONE (menu)
- IMPOSTAZIONI, SOLO DAC (on/off rapido), QR RETE METRONOMO (chiede la password), DISPLAY, WI-FI, SETUP MATRICE

## 10. IMPOSTAZIONI
- Altoparlante esterno ON/OFF (+ pallino attivita'), Uscita DAC ON/OFF, Matrice Bluetooth ON/OFF
- Volume SPK, Volume DAC
- Test DAC (tono 1 kHz sinistro/destro), Display >
- Legenda pallini

## 11. MATRICE ESTERNA
- Matrice ON/OFF con stato e segnale, Luce, Ritardo luce, Specchia, Capovolgi
- Puntino suddivisioni, Rettangolo %, BPM a riposo, Modulo generico, Prova

## 12. DISPLAY
- Rotazione schermo, Colore principale, Colore battiti, Luminosita', Testo LIVE, Click dei pulsanti ON/OFF

## Funzioni senza pagina
- All'accensione: immagine 1 (5 s), immagine 2, Wi-Fi (o rete propria), sincronizzazione foglio Google
- Ogni 5 minuti a metronomo fermo: sincronizzazione foglio
- Pagina web (http://metronomo.local): comandi start/stop, BPM, brano, playlist, LIVE, speaker/DAC/matrice,
  gestione brani e playlist, import/export .json/.txt, scarica dal foglio

## CONFIGURAZIONE > WI-FI (aggiunta)
- Menu CONFIGURAZIONE: 5 card (Impostazioni, Solo DAC, QR rete, Display, **Wi-Fi**).
- Pagina Wi-Fi: stato (rete collegata / rete propria), campo SSID e Password (tastiera con livello simboli `!@#`), "Cerca reti" (elenco con segnale, tocca per scegliere), "Salva e connetti".
- Credenziali salvate in prefs `wssid`/`wpass`; all'avvio `setupWeb()` le prova per prime, poi quelle di config.h, poi rete propria "Metronomo".

## Aggiunte del 2026-12-19 (sera)
- Schermata principale: simboli Wi-Fi (3 archi verdi in base al segnale; grigio+barra rossa = non collegato; arancio = rete propria) e Bluetooth matrice (verde collegata, arancio non collegata).
- Pulsanti con angoli vivi; al tocco diventano del COLORE PRINCIPALE (se gia' di quel colore, versione scura) per ~60 ms.
- Click leggero (9 ms, solo altoparlante SPK, mai sul DAC) al tocco dei pulsanti; non in LIVE; si spegne da DISPLAY > Click dei pulsanti.
- QR RETE METRONOMO dal menu: pagina PASSWORD con tastierino numerico, codice 6459 (costante PIN_CODE in ui.h). Il pulsante QR dentro LIBRERIA resta libero.
- Wi-Fi: elenco di fino a 6 reti salvate (prefs `wlist`); all'avvio la connessione parte subito (durante la prima immagine) e prende la prima rete salvata trovata. Se cade, riprova ogni 30 s (a metronomo fermo).
- Foglio Google: controllo ogni 3 minuti (metronomo fermo, schermate principale/libreria); brani e playlist tolti dal foglio vengono tolti anche dal pannello (elenco in /sheet_items.json); quelli creati sul pannello non si toccano.

## Modifiche successive (2026-12-19)
- Foglio Google: nessun controllo all'avvio ne' periodico; si scarica solo a mano (Libreria > Songs/Playlist Syncro, o dalla pagina web).
- Icona Bluetooth non collegato: grigio chiaro (non piu' arancio). Icona Wi-Fi spento: grigia senza barra.
- WI-FI: interruttore ON/OFF in alto a destra (salvato, vale anche al riavvio); il menu WI-FI e il QR RETE METRONOMO chiedono la password.
- IMPOSTAZIONI: "Cambia password" (chiede quella attuale, poi nuova 4 cifre due volte; salvata in prefs `pin`, default 6459). Tolta da qui la riga MATRICE ESTERNA BLUETOOTH: ON/OFF solo in SETUP MATRICE.
- Pulsante suono: con il campanaccio mostra solo "Campanaccio".
