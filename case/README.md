# Case stampabile 3D – Metronomo CrowPanel 7"

![Anteprima](preview/00_anteprima_case.png)

Case in due gusci per il CrowPanel 7" (DIS08070H), con l'altoparlante 3 W, il DAC PCM5102 e lo sniffer microSD nel "mento" sotto lo schermo. Dietro c'è un attacco **inclinabile** per asta microfonica (filetto **5/8"-27**, lo standard delle aste da palco).

Ingombro: **186,8 x 159,8 x 24,8 mm**, più l'attacco. Tutti i pezzi entrano nel piatto della K1 (220 x 220).

## Pezzi (cartella `stl/`, già orientati per la stampa)

| File | Cosa | Orientamento | Note |
|---|---|---|---|
| `T_prova_misure.stl` | cornice di prova, ~45 min | così com'è | **da stampare per prima**: verifica schermo e PCB |
| `A_frontale.stl` | cornice frontale + griglia altoparlante | vetro sul piatto | senza supporti |
| `B_posteriore.stl` | guscio posteriore | retro sul piatto | senza supporti |
| `C_piastra_asta.stl` | piastra con alette di snodo | piastra sul piatto | 4 perimetri; l'asse dello snodo è 10 mm sotto il centro della piastra |
| `D_snodo_5-8.stl` | snodo con filetto femmina 5/8" | filetto in verticale | 4–5 perimetri, layer 0,12–0,16 |
| `E_pomello_M6.stl` | pomello con sede per dado M6 | così com'è | |

Impostazioni consigliate: **PETG**, layer 0,2 mm (0,12–0,16 per lo snodo), 3 perimetri, riempimento 25 %. Il filetto 5/8" stampato ha già il gioco: se è duro, avvitalo un paio di volte avanti e indietro.

## Viteria
- 4 viti **M3 x 16** per chiudere i due gusci (si autofilettano nel frontale)
- 4 viti **M3 x 12** a testa svasata per fissare la piastra al retro
- 1 bullone **M6 x 50** + dado M6 (nel pomello) + 2 rondelle per lo snodo

## Prima di stampare: 5 misure col calibro
Il modello è parametrico (`build_case.py`). Questi valori non sono pubblicati da Elecrow o dai venditori: misurali e, se differiscono, cambiali in cima al file.

| Parametro | Valore attuale | Cosa misurare |
|---|---|---|
| `LCD_T` | 6,8 | spessore dal vetro alla faccia anteriore del PCB |
| `LCD_W`, `LCD_H` | 165 x 100 | larghezza e altezza del vetro/LCD |
| `SPK_W`, `SPK_H`, `SPK_D` | 32 x 32 x 17 | corpo dell'altoparlante (orecchie escluse) |
| `DAC_W`, `DAC_L` | 21 x 32,5 | scheda del PCM5102 |
| sniffer | ≤ 36 mm | quanto sporge sotto il bordo del PCB una volta inserito |

Poi esegui: `pip install manifold3d trimesh numpy && python3 build_case.py`. Per le anteprime: `pip install numba pillow` e `python3 render_case.py`.

## Montaggio
1. Stampa `T_prova_misure` e prova: il vetro deve entrare nella sede e il PCB appoggiare sul gradino.
2. **Frontale:** inserisci il pannello (vetro in giù), l'altoparlante nella sua cornice (membrana verso la griglia) e lo sniffer nello slot microSD.
3. **Retro:** fai scorrere il DAC tra le guide, con il jack verso il foro sul fondo; fissalo con una goccia di colla a caldo.
4. **Fili:** saldali direttamente sullo sniffer e sul DAC (oppure usa connettori a 90°). Lo spazio dietro il PCB è di 12 mm.
5. Chiudi con le 4 viti M3 x 16. La presa USB-C resta accessibile sul lato sinistro.
6. Avvita la piastra al retro, monta lo snodo tra le alette col bullone M6 e il pomello, poi avvita lo snodo sull'asta.

## Inclinazione
Verificata sul modello: lo schermo si inclina all'indietro (verso l'alto) fino a **90°** e in avanti fino a **10°**, senza urti. Si blocca stringendo il pomello.

## Modello SketchUp
`Case_Metronomo_CrowPanel7.skp`: modello nativo con livelli e 4 scene (fronte, retro e snodo, interno, solo pezzi da stampare). Il filetto 5/8" è semplificato come foro liscio; i file da stampare restano gli STL.

## Controlli fatti
- Nessuna interferenza fra case e pannello, LCD, connettori, altoparlante, DAC, sniffer, spina USB-C e spina jack (verifica volumetrica nel modello).
- Filetto 5/8"-27 **destro**, come le aste microfoniche (verificato sul modello).
- Tutti gli STL sono chiusi (watertight).
