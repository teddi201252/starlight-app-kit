# Risoluzione dei problemi

## Dentro PeOS

### starbuild: the project has no src/ folder (o bundle/app.ini)
- Dai a `starbuild` la cartella del progetto, quella che contiene `src/`,
  `bundle/` e `resources/`: `starbuild /projects/hello -o /apps/hello.app`,
  non `/projects/hello/src`.

### starbuild: the compiler stopped
- Le righe sopra dicono il file e la riga, e cosa c'è che non va. Correggi
  in Voyager (`open /projects/hello/src/main.c`), salva e rilancia
  `starbuild`. L'app in `/apps` resta com'era finché una build non riesce.

### L'app non compare nel dock
- `dock=yes` in `bundle/app.ini` la mette nel dock; senza, è solo
  nell'app manager (Caps+Spazio, poi il suo nome, la apre comunque).
- Arriva dopo qualche secondo: Starlight guarda `/apps` ogni tanto.
- Un'app con il nome di un'app di sistema viene ignorata: `ls /system/apps`
  elenca i nomi già presi. Scegli un altro nome di cartella
  (`/apps/mycalc.app`).

### Un file o una cartella non si apre
- Un'app legge solo la sua cartella e quelle di `paths=` nel suo `app.ini`
  (PeOS 1.0.0; prima, senza `paths` leggeva tutto il disco): nomina la
  cartella, per esempio `paths=/documents:r`.
- Sotto un permesso più largo alcune cartelle restano chiuse
  (`/starlight/config/pegasus`, le chiavi del Wi-Fi...): vedi Capability e
  percorsi.

### Il progetto e l'app spariscono dopo un riavvio
- Nella sessione live tutto è in memoria: copia il progetto su una
  chiavetta USB (`cp -r /projects/hello /media1/`) prima di spegnere. In un
  PeOS installato, `/projects` e `/apps` restano sul disco.

## Nell'app

### La finestra si apre ma resta trasparente, o l'app sembra bloccata
- Starlight aspetta il primo frame dell'app. Se il layout sottrae
  qualcosa dalla misura del corpo, guarda cosa dà `slui_viewport()` prima
  del primo `SLUI_EVENT_RESIZE`: 0 x 0. `W - 240` diventa un numero
  enorme, e così tutto quello che ne viene. Fai il layout almeno per la
  misura minima di app.ini:

  ```c
  uint32_t W = 0, H = 0;
  slui_viewport(&W, &H);
  if (W < MIN_W) W = MIN_W;
  if (H < MIN_H) H = MIN_H;
  ```

### I controlli si sovrappongono o vengono tagliati con la finestra piccola
- Metti in `bundle/app.ini` `min_width`/`min_height` alla misura più
  piccola in cui il layout funziona (o `resizable=0` per un layout fisso).

### Un'etichetta in un carattere non si vede
- `slui_face()` accetta i nomi dei caratteri della skin di Starlight
  (`ui-13`, `ui-14`, `ui-15`, `ui-15-mid`, `ui-16`, `ui-16-mid`, `ui-17`,
  `ui-20`, `ui-22-mid`, `ui-24`, `ui-28-light`, `ui-30-light`, `ui-34-light`,
  `mono-12`, `mono-13`, `mono-14`, `mono-16`, `mono-16-bold`, `mono-20`,
  `mono-24`, `mono-30-light`, `mono-32`, `mono-64`). `mono-64` ha solo le
  cifre. Un nome sconosciuto torna al carattere normale.

## Con lo SDK sul tuo computer

### La build non riesce: manca lo SDK
- Controlla che questi file ci siano in `sdk/` del kit:
  - `sdk/include/peos/peos.h`
  - `sdk/include/peos/starlight_ui.h`
  - `sdk/crt0.S`
  - `sdk/linker.ld`
  - `sdk/lib/libpeos.a`

### La build non riesce: manca `x86_64-elf-gcc`
- Il kit costruisce con un compilatore incrociato `x86_64-elf-*` nel `PATH`.
  Controlla con `x86_64-elf-gcc --version`. Se non ce l'hai, costruisci
  dentro PeOS (vedi La tua prima app): non serve installare niente.

### Manca un header o una funzione (`peos/notify.h`, `slui_surface`)
- Il kit è più vecchio del PeOS per cui costruisci: aggiornalo (`git pull`
  nella cartella del kit) e ricostruisci.
