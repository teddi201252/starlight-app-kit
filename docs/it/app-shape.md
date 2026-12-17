# La forma di un'app

## La forma di un'app

Un'app è un programma (`app.bin`) che Starlight avvia in una finestra. Non
disegna pixel: a ogni frame manda a Starlight una lista di cose da disegnare
(etichette, pulsanti, superfici...), e riceve in cambio eventi (un clic, uno
slider spostato, la finestra ridimensionata). Starlight le disegna nel suo
stile, così ogni app ha l'aspetto del sistema.

Il giro è sempre lo stesso: disegna quando qualcosa è cambiato, poi leggi gli
eventi.

```c
#include "peos/peos.h"
#include "peos/starlight_ui.h"

#define ID_HELLO 1u

int main(void) {
    uint32_t clicks = 0;
    uint8_t dirty = 1;
    for (;;) {
        if (dirty) {
            uint32_t w = 0, h = 0;
            slui_viewport(&w, &h);          // 0 x 0 until the first SLUI_EVENT_RESIZE
            if (w < 300) w = 300;
            slui_begin_frame();
            slui_label_theme(20, 20, SLUI_COLOR_TEXT_PRIMARY, clicks ? "Clicked!" : "Hello");
            slui_button_primary(ID_HELLO, 20, 60, w - 40, 44, 1, "Click me");
            slui_end_frame();
            dirty = 0;
        }
        slui_event_t ev;
        while (slui_poll_event(&ev)) {
            dirty = 1;                       // a resize or a click: draw again
            if (ev.type == SLUI_EVENT_BUTTON && ev.id == ID_HELLO) clicks++;
        }
        if (!dirty) slui_wait(SLUI_WAIT_FOREVER, NULL, 0);   // nothing to do: asleep until an event
    }
}
```

Regole da sapere:

- **Disegna solo quando lo stato è cambiato.** Un frame è un messaggio a
  Starlight; mandarne uno a ogni giro spreca la CPU di tutti e due.
- **Ogni frame è completo.** Quello che non è nell'ultimo frame non è sullo
  schermo.
- **Gli id** (l'`id` dei controlli) sono tuoi: un numero qualunque diverso da
  zero, unico dentro un frame. Gli eventi li riportano indietro.
- **Le coordinate** sono pixel dall'angolo in alto a sinistra del corpo della
  finestra (sotto la barra del titolo).
- `main` può tornare o chiamare `peos_exit(code)`; chiudere la finestra
  termina il processo.
