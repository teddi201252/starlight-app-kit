# Portare un programma su PeOS

PeOS non è POSIX: la sua interfaccia sono oggetti, canali, capability e
attese su descrittori di eventi (`sdk/include/peos/*.h`). I programmi
scritti per altri sistemi girano su PeOS grazie a **libpeos-compat** (la
libreria C che si aspettano, file, thread, socket) e alle librerie portate
su PeOS: OpenGL (Mesa), SDL3, SDL2, OpenAL, FreeType, OpenSSL, zlib, bzip2.
Arrivano nello **SDK dei port di PeOS**, che si usa su un altro computer con
un compilatore incrociato.

Tutto è statico: un'app porta le sue librerie nel suo `app.bin`. Non c'è un
linker dinamico né librerie condivise.

## Lo SDK dei port

```bash
python3 scripts/fetch_ports_sdk.py      # once: ~/.cache/peos-ports-sdk/<version>/...
```

Scarica `peos-ports-sdk-<version>-<host>.tar.xz` da peoverse.com (accanto
alla release di PeOS a cui corrisponde), lo controlla con lo SHA-256 in
`ports-sdk.json` e scrive la sua cartella. Sistemi: Linux x86_64 e macOS
arm64 (su Windows, WSL). Dentro:

- `bin/`: `x86_64-peos-gcc`, `x86_64-peos-g++` (GCC 16, C++ con le
  eccezioni e la libreria standard), binutils, `x86_64-peos-pkg-config`;
  usano il sysroot dello SDK ovunque sia la cartella;
- `sysroot/usr`: header e librerie;
- `bin/x86_64-peos-atlas`: Atlas, il gestore dei pacchetti di PeOS, lo
  stesso che c'è dentro PeOS: `x86_64-peos-atlas install zlib` mette una
  libreria di packages.peoverse.com in `sysroot/packages`, dove guardano
  anche `x86_64-peos-pkg-config` e il file di CMake;
- `cmake/peos-toolchain.cmake`, `meson/x86_64-peos.ini`;
- `examples/`: SDL3 con OpenAL, OpenGL, C++ con OpenSSL;
- `SOURCE` (versioni e checksum), `THIRD_PARTY.md` e `licenses/`.

## Una nuova app con SDL3 o OpenGL

```bash
python3 scripts/new_app.py --name "My Game" --id mygame --template sdl3
make APP_ID=mygame build                 # dist/mygame.app
make APP_ID=mygame serve                 # in PeOS: appget <url>
```

`--template gl` fa invece un'app OpenGL (un contesto con `peos_gl.h`,
disegnato nei pixel della finestra). Il progetto ha un `CMakeLists.txt`: il
kit lo costruisce con lo SDK dei port. `bundle/app.ini` ha già le capability
che usa il modello e `min_peos`.

## Un programma che esiste già

Con CMake:

```bash
cmake -S . -B build-peos -DCMAKE_TOOLCHAIN_FILE=<sdk>/cmake/peos-toolchain.cmake
cmake --build build-peos
```

`find_package` funziona per SDL3, SDL2, SDL2_mixer, FreeType, OpenSSL;
`find_package(OpenAL CONFIG)` dà `OpenAL::OpenAL`;
`find_package(PeOSGL CONFIG)` dà `PeOS::GL` (collega con il driver C++:
Mesa ha del C++ dentro). Con meson: `--cross-file <sdk>/meson/x86_64-peos.ini`.
Con un semplice Makefile: `CC=<sdk>/bin/x86_64-peos-gcc`.

Cosa aspettarsi:

- **Processi**: niente `fork` e niente `exec` (falliscono con `ENOSYS`); un
  programma ne avvia un altro con `posix_spawn`. Niente segnali tra processi
  (dentro un processo ce ne sono alcuni).
- **File**: percorsi come su Unix (`/apps`, `/media1`, `/starlight/config`);
  un'app vede solo la sua cartella e quelle che le dà il suo `app.ini`
  (`paths=`). Impostazioni e salvataggi vanno in `/starlight/config/<nome>`
  (la dà `SDL_GetPrefPath`): chiedi `/starlight/config/<nome>:rw` e
  `fs.write`, non tutta `/starlight/config`; per i dati su una chiavetta
  `/media1:r` e così via; mai `/:r`.
- **Thread**: pthreads (mutex, variabili di condizione, semafori, TLS).
- **Socket**: TCP e UDP tramite libpeos-compat (la capability `network`).
- **Testo**: `iconv` (UTF-8, UTF-16, UCS-2, UCS-4, ASCII, Latin-1),
  espressioni regolari (`regex.h`) e `fnmatch`, quelli di musl; solo il
  locale "C".
- **SDL3**: video in una finestra di Starlight (disegna il renderer
  software; OpenGL tramite `peos_gl.h`), audio, tastiera, mouse, controller
  con vibrazione. Spenti: GPU API, fotocamera, HIDAPI, sensori, tray,
  finestre di dialogo, Vulkan, OpenGL ES, il renderer OpenGL di SDL.
  `SDL_GetPrefPath` è `/starlight/config/<app>/`.
- **OpenAL**: OpenAL 1.1 senza l'effetto Doppler, gli effetti (EFX) e la
  registrazione.
- **OpenGL**: la Intel UHD 630 (Gen9) e virgl in una VM (OpenGL 4.1 con
  `gl=core`). Altre GPU: il contesto non si apre, `peos_gl_error()` dice
  perché. L'app vuole la capability `gpu`.

## L'app.ini

Ogni diritto va chiesto: `shm` (i pixel di una finestra), `audio`, `gpu`,
`input` (i controller), `network`, `fs.write`... (vedi
`templates/app.ini.tpl`). `min_peos=` è il PeOS più vecchio su cui l'app
gira: Starlight non la avvia su uno più vecchio e lo dice. Usa la versione
dello SDK dei port (`ports-sdk.json`).

Quando PeOS cambia un'interfaccia che le librerie usano (quella della GPU,
quella del suono), un'app costruita prima dice all'utente che va ricostruita
invece di fallire: ricostruiscila con il nuovo SDK.

## Su PeStore

```bash
make APP_ID=mygame publish STORE=store   # the bundle into a store folder, the catalog signed
```

`make publish-bundle APP_ID=id BUNDLE=dir` pubblica un bundle costruito
altrove (un port con la sua build). Le licenze delle librerie che l'app
porta con sé (`THIRD_PARTY.md` nello SDK) vanno con lei: per esempio gli
avvisi di Mesa e di OpenSSL nelle `resources/` del bundle.
