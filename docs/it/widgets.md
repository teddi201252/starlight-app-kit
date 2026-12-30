# I widget del desktop

Un'app può avere dei widget: piccole schede sul desktop che mostrano sempre
qualcosa di suo (cosa suona, una nota, i prossimi impegni). L'utente li
aggiunge dal menu del desktop, li mette dove vuole e ne sceglie la
grandezza. Ci sono da PeOS 1.0.0 (SLUI SDK 1.0.46, `peos/slui_widget.h`).

Un widget non è un altro programma e non ha un linguaggio suo. È la tua app,
avviata una seconda volta con gli argomenti `--widget NOME --number N`, e
disegna con le stesse chiamate SLUI di una finestra. Se si chiude, lo dice
solo la sua scheda: il desktop e la finestra dell'app vanno avanti.

`python3 scripts/new_app.py --name "La mia app" --widget` crea un progetto
che ne ha uno. `examples/world_clock` è un esempio completo.

## Dichiararlo in app.ini

Una sezione per ogni widget, dopo le chiavi dell'app:

```ini
[widget note]
title=Note
sizes=medium:224x224, large:340x224
surface=raised
capabilities=fs.read
```

| Chiave | Significato | Senza |
|---|---|---|
| `[widget NOME]` | Il suo nome per il tuo programma: `a-z`, `0-9`, `_`, `-`. Al massimo 8 widget per app. | |
| `title` | Il suo nome nel pannello. Prima si usa la chiave `widget.NOME` di `String.lang`, così è tradotto. | il nome |
| `sizes` | Le grandezze che ha, per prima quella con cui parte: `small` (112x112), `medium` (340x112), `large` (340x224), o con una misura tua da 80 a 480 pixel: `medium:224x224`. Con due o più, l'utente sceglie dal menu del widget. | `medium` |
| `surface` | `raised`, la scheda perla del tema, o `night`, quella scura. | `raised` |
| `capabilities` | I permessi che gli servono. Mai più di quelli dell'app: chiedine meno, se ne servono meno. | quelli dell'app |

I `paths` dell'app valgono anche per il widget.

## Disegnarlo

```c
#include "peos/slui_widget.h"

static int note_widget(const slui_widget_t *w) {
    for (;;) {
        slui_event_t ev;
        while (slui_poll_event(&ev)) {
        }
        uint32_t W, H;
        slui_viewport(&W, &H);
        slui_begin_frame();
        slui_label_in_theme(0, 0, W, H, SLUI_ALIGN_CENTER, SLUI_COLOR_TEXT_PRIMARY, w->name);
        slui_end_frame();
        slui_wait(SLUI_WAIT_FOREVER, NULL, 0);
    }
}

int main(int argc, char **argv) {
    slui_widget_t w;
    if (slui_widget_args(argc, argv, &w)) return note_widget(&w);
    /* the app's window, as always */
    return 0;
}
```

- **Disegna da 0,0.** `slui_viewport` dà la misura che c'è dentro la scheda
  (`SLUI_EVENT_RESIZE` quando cambia). La scheda, la sua ombra e il suo
  margine sono del tema: non disegnare un fondo tuo.
- **Colori.** Su una scheda `raised` usa quelli del tema
  (`slui_label_theme`, `slui_label_in_theme`): seguono il giorno, la notte e
  il tema dell'utente. Su una scheda `night` usa `SLUI_WIDGET_NIGHT_INK` e
  `SLUI_WIDGET_NIGHT_DIM`.
- **I testi** vanno nel loro riquadro con `slui_label_in_theme`: uno troppo
  lungo viene tagliato con "...".

## Il mouse

Pulsanti, interruttori, cursori e liste funzionano come in una finestra. La
tastiera non c'è, quindi niente campi di testo.

- Un clic dove non c'è un controllo apre la tua app. `slui_widget_opens(file)`
  dice cosa darle da aprire: le arriva come `SLUI_EVENT_OPEN_FILE`.
- Il tasto destro apre il menu del widget, che è di Starlight: la grandezza,
  Apri, Modifica il desktop, Togli. Le voci di uno `slui_context_menu` sopra
  il widget finiscono lì, e tornano come `SLUI_EVENT_CONTEXT_MENU`: è il
  posto dove l'utente sceglie cosa mostra il widget.

## Dormire

Un widget resta lì tutto il giorno, quindi non deve costare niente quando
non cambia niente:

- aspetta con `slui_wait`, mai con un ciclo che chiede di continuo;
- `SLUI_EVENT_ACTIVE` con `value2` 1 dice che una finestra lo copre (o
  Artemis, o un'app a schermo intero): fermati, e aspetta con
  `SLUI_WAIT_FOREVER` quello con `value2` 0;
- quando si vede, riguarda le cose più di rado che puoi. Starlight mostra al
  massimo 30 fotogrammi al secondo di un widget.

```c
for (;;) {
    slui_event_t ev;
    while (slui_poll_event(&ev)) {
        if (ev.type == SLUI_EVENT_ACTIVE) hidden = ev.value2 != 0u;
        else dirty = 1u;   /* its size, the language, the theme */
    }
    if (!hidden && peos_time_ns() >= next) { read_again(); next = in_a_minute(); }
    if (dirty) { draw(); dirty = 0u; }
    slui_wait(hidden ? SLUI_WAIT_FOREVER : until(next), NULL, 0);
}
```

## Due uguali

L'utente può aggiungere due volte lo stesso widget. `w.number` li distingue
ed è lo stesso a ogni avvio: tieni quello che è stato scelto per ognuno con
il suo numero. `0` è l'immagine del widget nel pannello, che è il widget
stesso acceso per un momento: per quello non tenere niente.

## Provarlo

Costruisci e copia l'app come sempre, poi: tasto destro sul desktop,
**Aggiungi un widget**, **Dalle app**. Quello che il widget scrive va nel log
con il nome della tua app. Quando copi una versione nuova dell'app, i suoi
widget ripartono da soli.
