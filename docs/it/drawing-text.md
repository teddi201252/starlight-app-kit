# Disegno, testo e colori

## SLUI: disegno

```c
void slui_surface(slui_surface_kind_t kind, uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t radius);
void slui_rect(x, y, w, h, r, g, b);
void slui_rect_a(x, y, w, h, r, g, b, a);
void slui_rect_theme(x, y, w, h, token);
void slui_rect_a_theme(x, y, w, h, token, a);
void slui_gradient_fill_2d(x, y, w, h, /* four corners, RGBA each */ ...);
void slui_separator(x, y, w);
void slui_ring(x, y, size, thick, permille, track_r, track_g, track_b, fill_r, fill_g, fill_b);
void slui_graph(x, y, w, h, const uint16_t *values, count, line_r, line_g, line_b, fill_r, fill_g, fill_b, fill_a);
void slui_veil(uint8_t alpha);
void slui_image_file(x, y, w, h, const char *path);
```

- `slui_surface` disegna le superfici morbide di Starlight, con le loro ombre:
  `SLUI_SURF_RAISED` (schede, controlli a riposo), `RAISED_HI` (sotto il
  mouse, scelti), `INSET` (incavi, campi), `FLAT`, `NIGHT` (le schede scure),
  `NIGHT_GLOW`, `NIGHT_FLAT`, `NEON` (un punto o una barra accesi). `radius`
  arrotonda gli angoli. Le ombre vanno oltre la superficie (circa 13 px a
  riposo, 20 sotto il mouse); la finestra le disegna fino a 12 px fuori dal
  corpo dell'app, quindi lascia 8 px o più tra una superficie in rilievo e il
  bordo del corpo, e la sua ombra resta intera.
- `slui_ring`: un anello di diametro esterno `size`, riempito in senso orario
  dall'alto fino a `permille` (0..1000).
- `slui_graph`: fino a 256 valori da 0 a 1000 distribuiti su `w`, un'area
  sotto una linea.
- `slui_veil`: lo sfondo di un dialogo modale, su tutta la finestra compresa
  la barra del titolo; disegna il dialogo dopo.
- `slui_image_file`: un PNG dal file system, scalato dentro il rettangolo.

```c
// a night card with a ring at 72% and a graph of the last values
slui_surface(SLUI_SURF_NIGHT, 0, 0, 300, 180, 26);
slui_ring(20, 30, 110, 11, 720, 0x1C, 0x2A, 0x4A, 0x59, 0xD0, 0xFF);
slui_graph(150, 30, 130, 120, history, 24, 0x59, 0xD0, 0xFF, 0x1C, 0x2A, 0x4A, 255);
```

### Pixel tuoi

Da SLUI SDK 1.0.7 (PeOS 0.11) un'app può disegnare i suoi pixel in una parte
della finestra, accanto ai controlli SLUI: una pagina, un'immagine che si sta
facendo, il tabellone di un gioco. Le serve la capability `shm`.

```c
void slui_pixels_open(uint32_t w, uint32_t h);
uint32_t *slui_pixels_buffer(uint32_t *w, uint32_t *h, uint32_t *pitch);
void slui_pixels(x, y, w, h, uint32_t sx, uint32_t sy);
void slui_pixels_damage(x, y, w, h);
```

- `slui_pixels_open` chiede a Starlight una superficie di `w` x `h` pixel; è
  pronta quando arriva `SLUI_EVENT_PIXELS` (`value` x `value2`, 0 x 0 se non
  c'era posto). Chiedila di nuovo, più grande, quando la finestra cresce.
- `slui_pixels_buffer`: le sue righe, a `pitch` byte l'una dall'altra, ogni
  pixel `0x00RRGGBB`; `NULL` finché l'evento non è arrivato.
- `slui_pixels`, in un frame: la parte da `sx`,`sy` mostrata a `x`,`y` del
  corpo, `w` x `h`; quello che si disegna dopo va sopra.
- `slui_pixels_damage`: lì i pixel sono cambiati; Starlight li mostra senza un
  frame nuovo (una pagina che arriva, un'animazione).

```c
slui_pixels_open(400, 300);                        // once
// ... SLUI_EVENT_PIXELS came:
uint32_t w, h, pitch;
uint32_t *px = slui_pixels_buffer(&w, &h, &pitch);
for (uint32_t y = 0; y < h; y++)
    for (uint32_t x = 0; x < w; x++)
        ((uint32_t *)((uint8_t *)px + y * pitch))[x] = (x ^ y) & 0xFF;
slui_pixels_damage(0, 0, w, h);
// in every frame:
slui_pixels(20, 60, 400, 300, 0, 0);
```

**Il mouse e i tasti sui tuoi pixel** (SDK 1.0.8). Mentre il puntatore è
sopra di loro arriva `SLUI_EVENT_POINTER`: `id` è cosa è successo
(`SLUI_POINTER_MOVE`, `_DOWN`, `_UP`, `_WHEEL`), `value`, `value2` dove,
dall'angolo in alto a sinistra dei pixel mostrati; `keycode` i pulsanti
tenuti giù (bit 0 sinistro, 1 destro), `mods` i modificatori, `wheel` gli
scatti (verso l'alto positivi). Un clic su di loro gli dà la tastiera: i
caratteri scritti arrivano allora come `SLUI_EVENT_CHAR` (`text` in UTF-8,
`value` il code point), i tasti come `SLUI_EVENT_KEY_DOWN` come sempre.
Anche un'app senza pixel riceve i caratteri, mentre nessuno dei suoi
controlli ha la tastiera (SDK 1.0.11).

**Più di una finestra** (SDK 1.0.49, PeOS 1.0.0). Chiama
`slui_many_windows(1)` all'inizio e il dock offre "Nuova finestra" per la tua
app: ogni finestra è il tuo programma avviato un'altra volta, con gli stessi
permessi e la sua memoria. Dillo solo se due insieme non rovinano niente: un
file che scrivono tutte e due si rilegge subito prima di scriverlo. Un'app che
non lo dice resta una finestra sola.

**Una cartella scelta dall'utente** (SDK 1.0.48, PeOS 1.0.0). La tua app
legge solo le cartelle dei suoi `paths`. Per un'altra non chiedere tutto il
disco: chiedila all'utente, quando preme il pulsante che la vuole.

```c
case SLUI_EVENT_BUTTON:
    if (ev.id == ID_ADD) slui_ask_folder(SLUI_GRANT_READ, "/home");   // SLUI_GRANT_READ_WRITE to write there too
    break;
case SLUI_EVENT_GRANTED:                         // ev.text the path, "" when nothing was given
    if (ev.value) add_folder(ev.text);
    break;
```

La finestra è di Starlight: la tua app non vede cosa c'è dentro, e riceve
quella cartella e nient'altro. La ritrova anche le volte dopo, finché l'utente
non la toglie dalle informazioni dell'app: tieni il percorso nelle tue
impostazioni e non chiedere di nuovo. La risposta arriva sempre; è "niente"
anche se la tua finestra non è davanti o se l'utente non ha appena premuto
qualcosa lì. `slui_ask_file(diritti, ".iso .chd", inizio)` chiede un solo file.
Tutto il disco, le cartelle del sistema e quelle private non si danno mai. Un
file trascinato sulla tua finestra, o aperto con la tua app, si legge senza
chiedere, finché l'app è aperta.

**La forma del puntatore e gli appunti** (SDK 1.0.9, 1.0.10):

```c
void slui_pixels_cursor(slui_cursor_t c);      // SLUI_CURSOR_ARROW, _HAND, _TEXT, _NONE (1.0.15), over your pixels
void slui_clipboard_copy(const char *text, size_t len);   // up to 64 KB, with PeOS's copy feedback
void slui_clipboard_request(void);             // the text comes as SLUI_EVENT_CLIPBOARD
```

In PeOS si copia con **Caps+A** e si incolla con **Caps+S** (Caps tenuto giù
come un modificatore in più), oppure con **Ctrl+C** e **Ctrl+V** se l'utente
ha scelto le scorciatoie classiche (SDK 1.0.47): la tua app riceve gli stessi
eventi nei due casi. I campi di testo di SLUI lo fanno da soli; sui
tuoi pixel i tasti arrivano come `SLUI_EVENT_CLIPCMD`, `value`
`SLUI_CLIP_COPY` o `SLUI_CLIP_PASTE`, e così anche in un'app senza pixel
mentre nessun campo ha la tastiera (SDK 1.0.13: Curiosity ci copia e incolla
i file): copia quello che è selezionato con `slui_clipboard_copy`, oppure
chiedi con `slui_clipboard_request` e incolla quello che porta
`SLUI_EVENT_CLIPBOARD`, o qualcosa di tuo. Il testo arriva solo dopo il gesto
dell'utente per incollare (i tasti, o Incolla in un menu) nella tua finestra,
mentre è quella davanti (PeOS 1.0.0): chiederlo in un altro momento non porta
niente, quindi chiedilo quando arriva `SLUI_CLIP_PASTE`. Non gestire da solo Ctrl+C, X, V,
Z e Y: con le scorciatoie classiche arriva anche il tasto, e la cosa si
farebbe due volte.

```c
const char *slui_shortcut(peos_shortcut_t which);  // "Caps+A" or "Ctrl+C": PEOS_SHORTCUT_COPY, _CUT, _PASTE, _UNDO, _REDO
uint8_t slui_shortcuts_classic(void);              // 1: the regular ones
```

I tasti di un menu si scrivono con `slui_shortcut`. Una frase che nomina un
tasto ha una seconda forma in `String.lang`, `chiave@classic=testo`:
`slui_text` prende quella con le scorciatoie classiche. `SLUI_EVENT_LANGUAGE`
con `value` 1 dice che sono cambiate: ridisegna.

**Caps+Z** annulla e **Caps+Y** ripete (SDK 1.0.14). I campi di testo di SLUI
tengono la loro storia e hanno un menu del tasto destro (annulla, ripeti,
taglia, copia, incolla, incolla dal gestore degli appunti, elimina, seleziona
tutto), a cui `slui_text_menu` aggiunge le opzioni dell'app. Sui tuoi pixel i
tasti arrivano come `SLUI_EVENT_CLIPCMD` con `SLUI_CLIP_UNDO` o
`SLUI_CLIP_REDO`; `peos/text_undo.h` tiene per te la storia di un campo, come
fanno i campi di Starlight. `slui_clipboard_manager()` apre il gestore degli
appunti: la copia scelta lì torna come `SLUI_CLIP_PASTE`.

## SLUI: testo e caratteri

```c
void slui_label(x, y, const char *text, r, g, b);
void slui_label_theme(x, y, token, const char *text);
void slui_label_align(x, y, slui_align_t align, const char *text, r, g, b);
void slui_label_align_theme(x, y, align, token, const char *text);
void slui_face(const char *name);
void slui_set_font_px(uint32_t font_px);
```

- `slui_label_align`: `SLUI_ALIGN_LEFT` (inizia a x), `CENTER` (centrato su
  x), `RIGHT` (finisce a x).
- `slui_pixels_alpha(x, y, w, h, sx, sy)` mostra i pixel dell'app come
  0xAARRGGBB premoltiplicati, fusi sopra quello che è disegnato prima: le
  superfici della skin (`slui_surface`) prima, le icone e i grafici
  dell'app sopra (SLUI SDK 1.0.41; `slui_host_pixels_alpha()` dice se
  Starlight lo sa fare). Il mouse arriva sulla zona del primo
  `slui_pixels` del fotogramma: altri pezzi dello stesso buffer, con la
  stessa origine, non la spostano.
- `SLUI_SURF_DARK` è una scheda scura (quella di un grafico, la barra di un
  lettore), scura di giorno e di notte, a parte l'accento
  (`SLUI_SURF_NIGHT`), che un tema può colorare di notte (SLUI SDK 1.0.41).
- `slui_label_in(x, y, w, h, align, ...)` mette un testo nel suo riquadro; se
  è più lungo di `w` Starlight lo taglia lì con "…", misurandolo nel
  carattere in uso, anche quello più largo di un tema (SLUI SDK 1.0.40; uno
  Starlight più vecchio non lo taglia). `slui_host_cuts_labels()` dice se lo
  fa: un'app non deve indovinare la larghezza dei suoi testi.
- `slui_face` sceglie uno dei caratteri della skin per le etichette dopo di
  essa (le chiamate `slui_label*`, non i controlli); `NULL` o `""` torna a
  quello di base. Ogni frame inizia con quello di base. Il numero nel nome
  di un carattere è la sua misura in pixel: `ui-14` è 14 px, `mono-64` 64 px.
- `slui_set_font_px` fissa la grandezza del testo disegnato dopo, anche
  quello dei controlli: la scritta di un pulsante, il testo di un campo. `0`
  torna alla grandezza della finestra.

| Caratteri | |
|---|---|
| Outfit (l'interfaccia) | `ui-13`, `ui-14`, `ui-15`, `ui-15-mid`, `ui-16`, `ui-16-mid`, `ui-17`, `ui-20`, `ui-22-mid`, `ui-24`, `ui-28-light`, `ui-30-light`, `ui-34-light` |
| JetBrains Mono | `mono-12`, `mono-13`, `mono-14`, `mono-16`, `mono-16-bold`, `mono-20`, `mono-24`, `mono-30-light`, `mono-32`, `mono-64` (solo cifre) |

```c
slui_face("ui-28-light");
slui_label_theme(0, 10, SLUI_COLOR_TEXT_PRIMARY, "Settings");
slui_face("mono-16");
slui_label_align_theme(w - 20, 14, SLUI_ALIGN_RIGHT, SLUI_COLOR_TEXT_SECONDARY, "v1.2");
```

## SLUI: i colori del tema

I colori del tema seguono le scelte dell'utente (giorno e notte, il colore
accent). Preferiscili agli RGB fissi.

| Token | Per |
|---|---|
| `SLUI_COLOR_BG_CANVAS`, `BG_PANEL` | Gli sfondi. |
| `BG_CONTROL`, `BG_CONTROL_HOVER`, `BG_CONTROL_ACTIVE` | I controlli. |
| `BORDER`, `BORDER_FOCUS` | Le linee. |
| `TEXT_PRIMARY`, `TEXT_SECONDARY`, `TEXT_DISABLED` | Il testo. |
| `ACCENT`, `ACCENT_HOVER`, `ACCENT_ACTIVE` | Il colore accent. |
| `DANGER`, `SUCCESS`, `WARNING` | Gli stati. |
| `SHADOW_DARK`, `SHADOW_LIGHT`, `NEON` | Le ombre e il neon di Soft UI. |

`slui_theme_query(token, &r, &g, &b)` ne legge uno (per il tuo disegno);
`slui_set_accent(r, g, b)` cambia il colore accent solo per questa app,
`slui_theme_reset_override()` toglie il cambio.
