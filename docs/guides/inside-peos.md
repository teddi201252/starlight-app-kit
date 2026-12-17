# GCC, make and Python

PeOS builds programs inside PeOS. Two compilers:

- `pecc`, always there: PeOS's own C compiler, small and quick. It builds
  Starlight apps (`starbuild` uses it, see [Your first app](first-app.md))
  and console programs against libpeos.
- GCC (C and C++), with `make`, and Python 3: packages of
  [Atlas](atlas.md), installed in a minute.

Everything below is typed in Orbit, the Terminal (`>_` in the dock).

## A program with pecc

```sh
mkdir /projects
pecc /system/sdk/examples/hello.c -o /projects/hello
/projects/hello
```

`/system/sdk` has the headers (`include/`), `libpeos.a` and the examples.

## GCC and make

```sh
atlas install gcc make
```

They go to `/packages`, and Orbit finds them (`/packages/bin` is on `PATH`).
A program in C:

```sh
echo 'int main(void) { return 42; }' > /tmp/t.c
gcc /tmp/t.c -o /tmp/t
/tmp/t; echo $?
```

C++ too: `g++ main.cpp -o main`. A project with a `Makefile` builds as
anywhere else:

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

GCC builds programs for the console, with the C library ports use
(`stdio.h`, `pthread.h`, `<iostream>`). A Starlight app is built with
`starbuild`.

### Libraries

A library from Atlas is found with no flags: its headers go to
`/packages/include`, its files to `/packages/lib`.

```sh
atlas install zlib
gcc z.c -o z -lz
```

## Python

```sh
atlas install python
python3 notes.py
```

`python3` alone opens its prompt (`>>>`); Ctrl+D on an empty line leaves it.

## Files to work on

`/tmp` is there in every session and emptied at every start: for what you
try. Keep a project in a folder of yours (`/projects`). In the live session
everything is in memory until the computer is turned off.
