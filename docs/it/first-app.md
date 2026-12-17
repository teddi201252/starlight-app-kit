# La tua prima app

Un'app di Starlight costruita dentro PeOS, con quello che PeOS ha già: Orbit
(il Terminale), Voyager (l'editor di testo) e `starbuild`. Niente da
installare, niente da preparare su un altro computer. Dieci minuti.

Ti serve PeOS acceso: installato, o la ISO live in una macchina virtuale (la
[pagina di download](https://peoverse.com/en/download.html) ha i passi per
QEMU, VirtualBox, VMware e UTM).

## 1. Copia l'esempio

Apri Orbit, il Terminale: l'icona `>_` nel dock. Crea una cartella per i tuoi
progetti e copiaci dentro l'app di esempio:

```sh
mkdir /projects
cp -r /system/sdk/examples/hello_starlight /projects/hello
```

In `/system` non si può scrivere: lavori sulla tua copia. Il progetto ha tre
parti:

- `src/main.c`: il programma;
- `bundle/app.ini`: il nome dell'app, la sua grandezza, il suo posto nel dock
  e cosa può fare (le sue capability);
- `resources/en/String.lang`, `resources/it/String.lang`: le sue parole, in
  inglese e in italiano.

## 2. Costruiscila

```sh
starbuild /projects/hello -o /apps/hello.app
```

`starbuild` compila `src/` con il compilatore C di PeOS (`pecc`), copia
`bundle/` e `resources/`, e scrive l'app in `/apps/hello.app`:

```
starbuild: compiling...
starbuild: /apps/hello.app is ready
```

Dopo qualche secondo nel dock compare una **H** (un'app senza un'icona sua
prende la prima lettera del nome). Cliccala: una finestra con un numero,
**Count** e **Reset**.

## 3. Cambiala

Apri le parole dell'app in Voyager:

```sh
open /projects/hello/resources/en/String.lang
```

Cambia la riga `title=Hello` in `title=My first app` e salva (Ctrl+S): è il
titolo dentro la finestra. Il nome nel dock è `title=` in
`bundle/app.ini`.

Poi il programma: `open /projects/hello/src/main.c`. Leggilo tutto: è corto e
commentato, e ha la forma che ogni app ha (disegna, prende gli eventi,
aspetta). In `main()` trova

```c
if (ev.type == SLUI_EVENT_BUTTON && ev.id == ID_COUNT) state.clicks++;
```

e fai contare dieci a ogni clic:

```c
if (ev.type == SLUI_EVENT_BUTTON && ev.id == ID_COUNT) state.clicks += 10;
```

Salva, chiudi la finestra dell'app, costruiscila di nuovo e aprila dal dock:

```sh
starbuild /projects/hello -o /apps/hello.app
```

Lo stesso comando sostituisce l'app che c'è. Se il compilatore trova un
errore, dice il file e la riga, e `/apps/hello.app` resta com'era.

`pecc` è un compilatore C99 con la libreria C di PeOS: `stdio.h` (con
`printf` e `snprintf`, anche `%f` e `%g`), `stdlib.h`, `string.h`, `math.h`
e `double` funzionano, come dice la
[libreria C](../api-reference.md#libpeos-files-and-folders).

## 4. Dove restano le cose

Su un PeOS installato, `/projects` e `/apps` restano sul disco. Nella sessione
live tutto sta in memoria e se ne va quando spegni il computer: prima copia il
tuo progetto da qualche parte (una chiavetta USB compare come `/media1`).

Il codice scritto su un altro computer entra allo stesso modo: una chiavetta
USB (in una macchina virtuale, un'immagine di disco data come disco USB)
compare come `/media1`, e

```sh
cp -r /media1/calc /projects/calc
starbuild /projects/calc -o /apps/calc.app
```

Copia anche Curiosity (l'app dei file): trascina la cartella dalla chiavetta
a `/projects`.

## Poi

- [La forma di un'app](../api-reference.md#the-shape-of-an-app): il giro che ogni app ha, e perché
  disegna solo quando qualcosa è cambiato.
- [Layout e controlli](../api-reference.md#slui-frames-and-layout): pulsanti, campi, liste,
  e un layout che segue la grandezza della finestra.
- [Gli eventi e la tastiera](../api-reference.md#slui-events): cosa riceve l'app quando
  l'utente clicca o scrive.
- [GCC, make e Python](inside-peos.md): programmi più grandi, costruiti dentro
  PeOS.
