# Layout e controlli

## SLUI: frame e layout

```c
void slui_begin_frame(void);
void slui_end_frame(void);
void slui_viewport(uint32_t *w, uint32_t *h);
void slui_screen_size(uint32_t *w, uint32_t *h);
void slui_clip_push(uint32_t x, uint32_t y, uint32_t w, uint32_t h);
void slui_clip_pop(void);
void slui_focus(uint32_t id);
```

- Tutto si disegna tra `slui_begin_frame` e `slui_end_frame`, in ordine:
  le cose disegnate dopo stanno sopra.
- `slui_viewport` è la grandezza del corpo dall'ultimo `SLUI_EVENT_RESIZE`
  (0 x 0 prima del primo: fai il layout per `width` x `height` di `app.ini`).
  Le finestre ridimensionabili lo mandano a ogni ridimensionamento; fai il
  layout partendo da lì a ogni frame.
- `slui_screen_size` è la grandezza dello schermo, nei pixel delle finestre
  (dopo la scala dell'interfaccia), dall'ultimo `SLUI_EVENT_SCREEN`:
  Starlight lo manda quando la finestra si apre e quando lo schermo cambia
  (SLUI SDK 1.0.39; 0 x 0 prima, e con uno Starlight più vecchio). Solo la
  grandezza: niente di quello che lo schermo mostra.
- `slui_clip_push` limita il disegno a un rettangolo (i ritagli annidati si
  intersecano); `slui_clip_pop` annulla l'ultimo.
- `slui_focus(id)` dà la tastiera a un controllo (un campo di testo quando si
  apre un dialogo).

Due aiuti per il layout mettono a posto i rettangoli senza fare conti:

```c
slui_stack_t st;
slui_stack_begin(&st, 20, 20, 300, 400, SLUI_STACK_VERTICAL, 12);   // spacing 12
uint32_t x, y, w, h;
if (slui_stack_next(&st, 44, &x, &y, &w, &h)) slui_button(1, x, y, w, h, "First");
if (slui_stack_next(&st, 44, &x, &y, &w, &h)) slui_button(2, x, y, w, h, "Second");

slui_grid_t g;
slui_grid_begin(&g, 20, 20, 300, 300, 3, 3, 8, 8);   // 3 x 3, gaps 8
for (uint32_t i = 0; i < 9; i++) {
    if (slui_grid_next(&g, &x, &y, &w, &h)) slui_button(10 + i, x, y, w, h, "·");
}
```

`slui_grid_cell(&g, col, row, ...)` dà direttamente una cella.

## SLUI: controlli

Ogni controllo ha un `id`; le varianti `_state` aggiungono `enabled` (0 lo fa
grigio e ignora i clic). Il testo è in UTF-8.

| Funzione | Cosa | Evento |
|---|---|---|
| `slui_button(id, x, y, w, h, text)` | Un pulsante in rilievo. | `BUTTON` |
| `slui_button_primary(id, x, y, w, h, enabled, text)` | Il pulsante principale del gruppo (Salva, OK): notte, scritta neon. | `BUTTON` |
| `slui_link(id, x, y, w, h, "Studio Lumen\| · Tools")` | Un link: il testo prima di `\|` nel blu dei link, sottolineato sotto il mouse, nel carattere di `slui_face`, centrato in `h`; quello dopo `\|` continua accanto nel testo secondario (SLUI SDK 1.0.38). | `BUTTON` |
| `slui_swatch(id, x, y, size, r, g, b, chosen, enabled)` | Una scelta di colore rotonda. | `BUTTON` |
| `slui_segment(id, x, y, w, h, count, selected, enabled, "A\|B\|C")` | Un controllo a segmenti. | `SELECT` (indice) |
| `slui_toggle(id, x, y, w, h, value, text)` | Un interruttore. | `TOGGLE` (0/1) |
| `slui_slider_u32(id, x, y, w, min, max, value)` | Uno slider. | `SLIDER` (valore) |
| `slui_select(id, x, y, w, h, count, selected, "A\|B\|C")` | Un elenco a discesa. | `SELECT` (indice) |
| `slui_text_input(id, x, y, w, h, max_chars, text)` | Un campo di una riga. | `TEXT_INPUT` (testo) |
| `slui_text_hint(id, "Search")` | Prima del campo, a ogni frame: cosa mostra quando è vuoto e non ha la tastiera, nel colore secondario (SDK 1.0.14). | |
| `slui_text_secret(id)` | Prima del campo, a ogni frame: un campo password, il testo disegnato come asterischi e mai copiato negli appunti; l'app riceve comunque il testo vero (SDK 1.0.16). | |
| `slui_text_menu(id, "Paste and go\|~Other")` | Prima del campo, a ogni frame: le opzioni dell'app dopo quelle di Starlight nel menu del tasto destro del campo (SDK 1.0.14). | `TEXT_MENU` (indice) |
| `slui_text_area(id, x, y, w, h, max_chars, text)` | Un campo di più righe. | `TEXT_AREA` (testo) |
| `slui_scroll_v(id, x, y, w, h, content_h, offset)` | Una barra di scorrimento verticale. | `SCROLL_V` (scostamento) |
| `slui_list_item(id, x, y, w, h, enabled, title, subtitle)` | Una riga di una lista. | `BUTTON`, `DOUBLE_CLICK` |
| `slui_disclosure(id, x, y, w, open, enabled, label, detail)` | Una riga, alta 34, che apre e chiude una sezione: l'app inverte `open` al clic e disegna dopo di essa le righe della sezione solo mentre è aperta; `detail` dice cosa c'è dentro quando è chiusa (SDK 1.0.16). | `BUTTON` |
| `slui_context_menu(id, x, y, w, h, count, "Copy\|Paste")` | Un menu del tasto destro su un'area; un'opzione che inizia con `~` è grigia e non si può scegliere (`"Copy\|~Paste"`, SDK 1.0.13). | `CONTEXT_MENU` (indice) |
| `slui_panel_input(id, x, y, w, h, enabled)` | Un'area invisibile che dice dove viene premuta. | `PANEL_INPUT` |

I controlli mostrano il valore che passi tu: quando l'utente sposta uno
slider, ricevi l'evento, salvi il valore nuovo e disegni lo slider con quello
nel frame dopo.

```c
static uint32_t volume = 40;
static uint32_t view = 0;
// in the frame:
slui_segment(ID_VIEW, 20, 20, 240, 44, 2, view, 1, "Day|Week");
slui_slider_u32(ID_VOLUME, 20, 90, 240, 0, 100, volume);
// in the event loop:
if (ev.type == SLUI_EVENT_SLIDER && ev.id == ID_VOLUME) volume = ev.value;
if (ev.type == SLUI_EVENT_SELECT && ev.id == ID_VIEW) view = ev.value;
```
