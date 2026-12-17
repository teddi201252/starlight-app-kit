# GCC, make e Python

PeOS costruisce i programmi dentro PeOS. Due compilatori:

- `pecc`, sempre presente: il compilatore C di PeOS, piccolo e veloce.
  Costruisce le app di Starlight (lo usa `starbuild`, vedi
  [La tua prima app](first-app.md)) e i programmi da console con libpeos.
- GCC (C e C++), con `make`, e Python 3: pacchetti di
  [Atlas](atlas.md), installati in un minuto.

Tutto quello che segue si scrive in Orbit, il Terminale (`>_` nel dock).

## Un programma con pecc

```sh
mkdir /projects
pecc /system/sdk/examples/hello.c -o /projects/hello
/projects/hello
```

`/system/sdk` contiene gli header (`include/`), `libpeos.a` e gli esempi.

## GCC e make

```sh
atlas install gcc make
```

Vanno in `/packages`, e Orbit li trova (`/packages/bin` è nel `PATH`).
Un programma in C:

```sh
echo 'int main(void) { return 42; }' > /tmp/t.c
gcc /tmp/t.c -o /tmp/t
/tmp/t; echo $?
```

Anche il C++: `g++ main.cpp -o main`. Un progetto con un `Makefile` si
costruisce come altrove:

```make
CFLAGS = -O2 -Wall

primes: main.o primes.o
	$(CC) $(CFLAGS) -o $@ main.o primes.o

clean:
	rm -f primes *.o
```

```sh
make
./primes 20
```

GCC costruisce programmi per la console, con la libreria C che usano i port
(`stdio.h`, `pthread.h`, `<iostream>`). Un'app di Starlight si costruisce
con `starbuild`.

### Librerie

Una libreria di Atlas si trova senza opzioni: i suoi header vanno in
`/packages/include`, i suoi file in `/packages/lib`.

```sh
atlas install zlib
gcc z.c -o z -lz
```

## Python

```sh
atlas install python
python3 notes.py
```

`python3` da solo apre il suo prompt (`>>>`); Ctrl+D su una riga vuota lo
chiude.

## File su cui lavorare

`/tmp` c'è in ogni sessione e si svuota a ogni avvio: è per le prove. Tieni
un progetto in una cartella tua (`/projects`). Nella sessione live tutto
sta in memoria finché il computer non viene spento.
