# Gli eventi e la tastiera

## SLUI: eventi

```c
int slui_poll_event(slui_event_t *out);   // 1: one event in *out, 0: none left
// SLUI SDK 1.0.18: asleep until an event, one of extra's descriptors (their
// revents set), or timeout_ms (SLUI_WAIT_FOREVER: none). 1 when something came.
int slui_wait(uint32_t timeout_ms, peos_wait_item_t *extra, size_t extra_count);
int slui_wait_event(slui_event_t *out, uint32_t timeout_ms);   // one event, waiting at most timeout_ms
```

Un'app non controlla mai a vuoto in un giro con `peos_sleep`: disegna, prende
tutti gli eventi, poi aspetta con `slui_wait` (un timeout solo per quello che
deve fare a un'ora precisa: un orologio, un'animazione). I suoi descrittori
(un timer, un watch, la pipe di un figlio) vanno in `extra`.

Lavoro non salvato: `slui_close_guard(1)` finché ce n'è, `0` quando non ce
n'è. Chiudere la finestra allora manda `SLUI_EVENT_CLOSE_REQUEST` invece di
terminare l'app: chiedi con `slui_dialog_draw_discard` ("Non salvare /
Annulla / Salva") e chiudi con `peos_exit(0)`.

Un suggerimento su un controllo (un pulsante con la sola icona):
`slui_tooltip(id, text)` nel frame, dopo il controllo. Starlight lo mostra
quando il mouse si ferma lì.

Un'area di testo come editor (SDK 1.0.19), nel frame dopo l'area:
`slui_text_area_options(id, SLUI_TA_LINE_NUMBERS | SLUI_TA_CURRENT_LINE |
SLUI_TA_CARET_EVENTS)` (i numeri, la riga del cursore segnata, e
`SLUI_EVENT_TEXT_CARET` con il byte del cursore in `value` e l'altro capo
della selezione in `value2`); `slui_text_area_marks(id, pairs, n,
current)` per quello che ha trovato una ricerca; `slui_text_area_select(id,
start, end)` per selezionare e mostrare una parte (vai alla riga). Da SDK
1.0.20 seleziona anche in un campo di una riga (`slui_text_input`): Ctrl+L in
un browser seleziona tutto l'indirizzo.

| `type` | `id` | `value` / `value2` / `text` |
|---|---|---|
| `SLUI_EVENT_BUTTON` | il controllo | |
| `SLUI_EVENT_DOUBLE_CLICK` | il controllo | |
| `SLUI_EVENT_SLIDER` | lo slider | `value`: il valore nuovo |
| `SLUI_EVENT_TOGGLE` | l'interruttore | `value`: 0 o 1 |
| `SLUI_EVENT_SELECT` | select o segment | `value`: l'indice scelto |
| `SLUI_EVENT_CONTEXT_MENU` | il menu | `value`: l'indice scelto |
| `SLUI_EVENT_TEXT_MENU` | il campo | `value`: l'indice dell'opzione dell'app (`slui_text_menu`) |
| `SLUI_EVENT_CLIPCMD` | | `value`: `SLUI_CLIP_COPY`, `CUT` (Caps+D, SDK 1.0.18), `PASTE`, `UNDO` o `REDO` |
| `SLUI_EVENT_CLOSE_REQUEST` | | la finestra si sta chiudendo mentre c'è `slui_close_guard(1)` (SDK 1.0.18) |
| `SLUI_EVENT_TEXT_CARET` | l'area | `value`: il cursore (un byte), `value2`: l'altro capo della selezione (SDK 1.0.19) |
| `SLUI_EVENT_TEXT_INPUT` | il campo | `text`, `text_len`: tutto il testo di adesso |
| `SLUI_EVENT_TEXT_AREA` | il campo | `text`, `text_len` |
| `SLUI_EVENT_SCROLL_V` | la barra | `value`: lo scostamento nuovo |
| `SLUI_EVENT_PANEL_INPUT` | il pannello | `value`, `value2`: x e y scalati su 0..255 |
| `SLUI_EVENT_CHAR` | | `text`: il carattere scritto (UTF-8), `value`: il suo code point (vedi [Tastiera](#keyboard)) |
| `SLUI_EVENT_KEY_DOWN`, `KEY_UP`, `KEY_REPEAT` | | `keycode` (`PEOS_KEY_*`), `mods` (`SLUI_MOD_SHIFT`, `CTRL`, `ALT`, `SUPER`, `KEYPAD`) |
| `SLUI_EVENT_RESIZE` | | `value`, `value2`: la larghezza e l'altezza nuove del corpo |
| `SLUI_EVENT_HOST_ERROR` | | `text`: cosa Starlight non è riuscito a fare (anche `slui_last_host_error()`) |
| `SLUI_EVENT_LANGUAGE` | | `text`: il codice della lingua nuova |
| `SLUI_EVENT_PIXELS` | | `value`, `value2`: la superficie di `slui_pixels_open` (0 x 0: nessuna) |

`text` punta nel buffer di SLUI: copialo prima del prossimo `slui_poll_event`.
I tasti arrivano all'app quando la sua finestra ha il focus e nessun campo di
testo li prende.

```c
if (ev.type == SLUI_EVENT_TEXT_INPUT && ev.id == ID_NAME) snprintf(name, sizeof(name), "%s", ev.text);
if (ev.type == SLUI_EVENT_KEY_DOWN && ev.keycode == PEOS_KEY_ESC) dialog_open = 0;
if (ev.type == SLUI_EVENT_KEY_DOWN && ev.keycode == PEOS_KEY_S && (ev.mods & SLUI_MOD_CTRL)) save();
```

### Tastiera

Due tipi di evento, per due tipi di tasto:

- **Quello che il tasto scrive** (una cifra, una lettera, `+`, `/`, `é`):
  `SLUI_EVENT_CHAR`, con il carattere in `text` (UTF-8) e il suo code point
  in `value`. Segue il layout della tastiera e Shift, e le cifre del
  tastierino numerico arrivano allo stesso modo. Usalo per tutto quello che
  si scrive: il `7` e il `*` di una calcolatrice, le lettere di un gioco.
- **Quale tasto è** (Invio, Esc, Backspace, le frecce, F2, Ctrl+S):
  `SLUI_EVENT_KEY_DOWN` (e `KEY_REPEAT` mentre è tenuto giù, `KEY_UP` quando
  si lascia), con `keycode` e `mods`. I codici `PEOS_KEY_*` sono in
  `peos/peos.h`: indicano un posto sulla tastiera (gli scancode PS/2 set 1,
  `0xE0xx` per i tasti estesi), non un carattere, quindi non c'è
  `PEOS_KEY_PLUS`: `+` arriva come `SLUI_EVENT_CHAR`. `SLUI_MOD_KEYPAD` in
  `mods` dice che il tasto è sul tastierino numerico (`0x48` con esso è l'8
  del tastierino, senza è la freccia in su).

Chi li riceve: un campo di testo (`slui_text_input`, `slui_text_area`),
mentre ha la tastiera (cliccato, o `slui_focus(id)`), prende per sé i
caratteri e i tasti per modificare; altrimenti arrivano all'app. Un clic su un
pulsante non tiene la tastiera.

```c
if (ev.type == SLUI_EVENT_CHAR && ev.value >= '0' && ev.value <= '9') digit(ev.value - '0');
if (ev.type == SLUI_EVENT_CHAR && ev.value == '+') op('+');
if (ev.type == SLUI_EVENT_KEY_DOWN && ev.keycode == PEOS_KEY_ENTER) equals();
if (ev.type == SLUI_EVENT_KEY_DOWN && ev.keycode == PEOS_KEY_BACKSPACE) erase();
```

## SLUI: aiuti

Aiuti solo nell'header, in `starlight_ui.h`, fatti con le chiamate qui sopra:

- **Vista che scorre**: `slui_scroll_view_begin(&v, bar_id, x, y, w, h,
  content_h, &offset)`, poi `slui_scroll_view_next(&v, item_h, spacing, &x,
  &y, &w, &h)` per ogni riga (1 quando la riga si vede: disegnala), poi
  `slui_scroll_view_end`. Aggiorna `offset` a `SLUI_EVENT_SCROLL_V`.
- **Dialogo**: `slui_dialog_prepare` (grandezza, e un titolo e un messaggio
  mandati a capo), `slui_dialog_draw` (con Annulla / OK),
  `slui_dialog_map_event` (quale pulsante). Per un dialogo nello stile Soft
  UI, guarda `examples/soft_ui` (`slui_veil`, una superficie in rilievo, un
  pulsante principale).
- **Scelta del colore**: `slui_color_picker_prepare` / `_draw` /
  `_handle_event`, e `slui_color_picker_hsv_to_rgb` / `_rgb_to_hsv`.

Altri: `slui_open_app_bundle(path)` chiede a Starlight di aprire un'altra app:
una di `/system/apps` o `/apps`; per un bundle in un altro posto prima si
chiede all'utente (PeOS 1.0.0), che può dire di no;
`slui_open_file_with(path, file)` la apre e le passa un file, che arriva a
quell'app come `SLUI_EVENT_OPEN_FILE` (`text` il percorso; una volta che l'app
ha salutato, anche quando è stata avviata per quello: SDK 1.0.12, come
Curiosity apre un'immagine in Orion); `slui_host_capabilities()` dice quali
`SLUI_CAP_*` ha lo Starlight che gira.

Copiare e spostare file e cartelle (`peos/fileop.h`, come fanno Incolla di
Curiosity e `cp` e `mv` di Orbit): `peos_fileop_begin(PEOS_FILEOP_COPY or
PEOS_FILEOP_MOVE, src, dst_dir, "copy", &err)`, poi `peos_fileop_step(op,
budget_ns)` tra un frame e l'altro finché non è più `PEOS_FILEOP_RUNNING`,
`peos_fileop_progress` per una barra, `peos_fileop_result` (dove è andato: un
nome che c'è già non viene mai sovrascritto, la copia è "name (copy).ext") e
`peos_fileop_end`. Scrive con un nome provvisorio, quindi uno fermato a metà
non lascia niente.

Il servizio della musica (`peos/musicd.h`, con la capability "audio") suona
una coda in sottofondo, come fa Orfeus: `music_queue_write` i brani,
`music_call(MUSIC_OP_LOAD, ...)`, poi play, pausa, avanti, salto e volume;
`music_watch` dà una connessione su cui arriva ogni cambio. I decoder dietro
(WAV, FLAC, MP3, i loro tag) sono in `peos/music.h`.
