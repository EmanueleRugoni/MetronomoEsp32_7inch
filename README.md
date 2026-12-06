# Metronomo touch – CrowPanel ESP32-S3 7" (DIS08070H)

## Anteprima
![Schermate del metronomo](docs/preview/00_anteprima.png)

Le immagini sono ricostruite dal codice dell'interfaccia (stesse coordinate e colori) con `python3 tools/render_preview.py`; servono Pillow e qrcode.

## Hardware
- Altoparlante passivo 8 Ω (2–3 W) sul connettore **SPK** (amplificatore NS4168 già sulla scheda).
- Pin I2S: BCLK 42, LRCK 18, DOUT 17 (`src/config.h`).

## Prima di compilare
1. In `src/config.h` scrivi le password Wi-Fi.
2. Apri la cartella con VSCode + PlatformIO e premi Upload.
3. Se il display non si accende, copia in `src/gfx_conf.h` la classe LGFX del tuo progetto orologio che funziona già.

## Uso dal pannello
- **Metronomo**: −5/−1/+1/+5, TAP, misura, suddivisione, suono, volume, START/STOP.
- **Cerchi dei battiti**: tocca un cerchio per cambiarlo: accento → normale → muto.
- **< >**: brano precedente/successivo della playlist attiva.
- **+ Salva brano**: salva le impostazioni attuali come nuovo brano.
- **Libreria**: schede Brani e Playlist. Tocca una riga per selezionarla, toccala di nuovo per aprirla o caricarla.
- **LIVE**: modalità concerto a tutto schermo. Il battere diventa tutto bianco, gli altri battiti un rettangolo bianco al 60%. I comandi restano in basso, scuri.

## Pagina web
Il modo più rapido: tocca l'indirizzo in alto nella schermata principale, oppure **QR** in Libreria, e inquadra il QR code con la fotocamera del telefono.
Se il pannello ha creato la sua rete, il primo QR collega il telefono alla rete e il secondo apre la pagina.

Apri l'indirizzo mostrato in alto a destra sul pannello (oppure `http://metronomo.local`).
Se il Wi-Fi non c'è, il pannello crea la rete **Metronomo** (password `metronomo`) e la pagina è su `http://192.168.4.1`.

Dalla pagina puoi:
- aggiungere, modificare e cercare brani;
- inserirne tanti insieme con righe `Titolo;BPM;Misura;Suddivisione`;
- creare, rinominare, duplicare e riordinare playlist;
- esportare e importare la libreria (`.json`) o una playlist (`.txt`/`.csv`);
- comandare il pannello: start/stop, BPM, brano successivo, LIVE.

Il file `web/index.html` funziona anche aperto direttamente dal PC.
Scrivi l'indirizzo del pannello in alto e premi Collega.
Senza pannello lavori offline e poi premi "Invia al pannello".

Se modifichi la pagina, rigenera `src/web_page.h` con `python3 tools/make_page.py`.

## Case stampabile 3D
Case per Creality K1 con altoparlante, DAC e attacco per asta microfonica 5/8": vedi [case/README.md](case/README.md).

![Case](case/preview/00_anteprima_case.png)

## Uscita per il mixer (senza saldare)
![Collegamenti ESP32 > DAC > mixer](docs/preview/illustrazione_esp32_dac.png)

Un DAC **PCM5102** collegato allo **slot microSD** tramite un adattatore *microSD sniffer*: lo slot non è usato dal progetto e i suoi pin sono liberi.

| Adattatore microSD | Segnale ESP32 | Modulo PCM5102 |
|---|---|---|
| CLK / SCK | IO12 | BCK |
| DAT3 / CS | IO10 | LCK |
| CMD / DI (MOSI) | IO11 | DIN |
| VCC (3,3 V) | – | VIN |
| GND | – | GND e SCK |

- Sul retro del PCM5102 i ponticelli vanno su **1=L, 2=L, 3=H, 4=L**.
- Il pulsante accanto a "Suono" sceglie dove va il click: **Sala + Mixer**, **Solo sala** oppure **Solo mixer** (in cuffia ai musicisti, sala silenziosa).
- L'uscita mixer ha un livello fisso (`LINE_OUT_LEVEL` in `config.h`): il volume si regola sul mixer. Il volume del pannello agisce solo sull'altoparlante.
- Senza DAC metti `LINE_OUT 0`. Con `LINE_OUT 1` non inserire microSD nello slot.

## Libreria da GitHub
- Pagina online (GitHub Pages): https://emanuelerugoni.github.io/MetronomoEsp32_7inch/
- Da lì prepari brani e playlist e premi **Pubblica su GitHub**: viene aggiornato `docs/library.json`. Serve un token *fine-grained* con permesso Contents: Read and write sul solo questo repository.
- All'accensione il pannello scarica `docs/library.json` e lo usa **solo se è cambiato** dall'ultima volta, così le modifiche fatte sul pannello non si perdono.
- Per scaricarlo subito: **Libreria → Da GitHub** sul pannello, oppure **Pannello: scarica ora** dalla pagina del pannello.
- Per disattivare la funzione: `GITHUB_SYNC 0` in `src/config.h`.

## Formato della libreria
```json
{ "songs": [ {"id":1,"name":"Titolo","bpm":104,"sig":"4/4","sub":1,"acc":"2111"} ],
  "playlists": [ {"name":"Concerto","songs":[1,3,2]} ] }
```
- `sig` (misura): 2/4 3/4 4/4 5/4 6/8 7/8 9/8 12/8
- `sub` (suddivisione): 1–4
- `acc` (accenti, facoltativo): un carattere per battito; 2 = accento, 1 = normale, 0 = muto

## Compilazione automatica
A ogni modifica su `main` GitHub compila il firmware (scheda **Actions** del repository).
Se la compilazione va a buon fine, in fondo alla pagina dell'esecuzione trovi **firmware-crowpanel7**, con i file `.bin` pronti da scaricare.
