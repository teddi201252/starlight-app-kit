# Linee guida dell'interfaccia

Ogni app di PeOS si comporta allo stesso modo, così quello che una persona
impara in una funziona in tutte le altre. Queste sono le regole che seguono
le app di sistema; le segue anche un'app su PeStore.

## Scorciatoie

Un solo modo per ogni cosa. L'utente sceglie in Impostazioni le scorciatoie
di PeOS (Caps) o quelle classiche (Ctrl+C); la tabella ha quelle di PeOS:

| Tasti | Cosa fanno |
|---|---|
| **Ctrl** + una lettera | I comandi dell'app: Ctrl+S salva, Ctrl+F cerca. |
| **Caps** + A, D, S | Gli appunti: Caps+A copia, Caps+D taglia, Caps+S incolla. Caps+Z annulla, Caps+Y ripete. |
| **Caps** + altri tasti | Le finestre e il sistema: sono di Starlight, non dell'app. |
| Invio | Conferma: il pulsante predefinito, il valore del campo. |
| Esc | Annulla: chiude una finestra di dialogo, esce da una modalità. |
| Canc | Toglie quello che è scelto (nel cestino, quando c'è). |
| F2 | Rinomina quello che è scelto. |

Non aggiungere da solo Ctrl+C, Ctrl+V o Ctrl+X: chi li vuole li accende per
tutte le app, e la tua riceve gli stessi eventi. I tasti di un menu si
scrivono con `slui_shortcut`, così sono quelli scelti.
I campi di testo della SLUI SDK fanno già tutto questo; la tua app riceve i
tasti degli appunti come `SLUI_EVENT_CLIPCMD` per quello che disegna da
sola.

Un tasto tenuto giù si ripete: fai un'azione alla prima pressione
(`SLUI_EVENT_KEY_DOWN`), non a ogni `KEY_REPEAT`.

## Tasti del controller

Dove un'app dice quale tasto premere su un controller, usa gli stessi
simboli del resto di PeOS, uguali per ogni controller:

- i quattro tasti a destra: un rombo di quattro pallini, con pieno quello da
  premere; la croce a sinistra allo stesso modo;
- dorsali e grilletti per nome: **L1**, **R1**, **L2**, **R2**;
- Menu: tre righe; Vista: due finestre; il tasto Guida: il sole di PeOS;
- in un solo colore, l'accent; mai lettere come A o B, e mai i simboli di
  una marca.

## L'aspetto: Soft UI

Lo stile di Starlight è Soft UI: superfici grigio perla che sporgono o
rientrano, pannelli notte per quello che è del sistema, un solo accent
(azzurro neon). I controlli SLUI lo hanno già, di giorno e di notte; se
disegni i tuoi, usa `slui_surface` e i colori del tema (`SLUI_COLOR_*`),
mai grigi fissi, così il tema notte funziona da solo.

- Nessun margine intorno all'app: il corpo della finestra comincia dal
  bordo, e il margine lo dà la cornice di Starlight (quello del tema in
  uso, uguale per tutte le app). Disegna da 0,0 fino a `slui_viewport`;
  gli spazi tra le parti dell'app restano tuoi.
- I pannelli, i pulsanti, i campi li disegna la skin (`slui_surface`, i
  controlli SLUI): un pannello scuro è `SLUI_SURF_DARK`, l'accento
  (scelto, principale) `SLUI_SURF_NIGHT`. Se l'app ha pixel suoi (un
  grafico, un'immagine, icone), sopra le superfici con
  `slui_pixels_alpha`, trasparenti dove non disegna.
- Il testo sta al centro del suo riquadro (`slui_label_in`), misurato, mai
  spostato a occhio.
- Ogni cosa ha uno stato sotto il mouse, scelto, scelto e sotto il mouse, e
  spento: controllali tutti, di giorno e di notte.
- Un'app funziona alla dimensione più piccola che il suo `app.ini` permette
  (`min_width`, `min_height`), e segue la finestra quando si ingrandisce.

## Parole

- Le parole che un'app mostra stanno in `resources/<language>/String.lang`,
  almeno `it` ed `en` (vedi [Lingue](../api-reference.md#languages)).
- Generiche: di' cosa fa l'app, per qualunque dispositivo; niente consigli
  fatti per un solo prodotto o una sola marca.
