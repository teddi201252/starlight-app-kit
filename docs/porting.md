# Porting a program to PeOS

PeOS is not POSIX: its own interface is objects, channels, capabilities and
waits on event descriptors (`sdk/include/peos/*.h`). Programs written for
other systems run on PeOS through **libpeos-compat** (the C library they
expect, files, threads, sockets) and the libraries ported to PeOS: OpenGL
(Mesa), SDL3, SDL2, OpenAL, FreeType, OpenSSL, zlib, bzip2. They come in the
**PeOS ports SDK**, built on another computer with a cross compiler.

Everything is static: an app carries its libraries in its `app.bin`. There
is no dynamic linker and no shared library.

## The ports SDK

```bash
python3 scripts/fetch_ports_sdk.py      # once: ~/.cache/peos-ports-sdk/<version>/...
```

It downloads `peos-ports-sdk-<version>-<host>.tar.xz` from peoverse.com
(next to the PeOS release it matches), checks it against the SHA-256 in
`ports-sdk.json`, and prints its folder. Hosts: Linux x86_64 and macOS arm64
(on Windows, WSL). Inside:

- `bin/`: `x86_64-peos-gcc`, `x86_64-peos-g++` (GCC 16, C++ with
  exceptions and the standard library), binutils, `x86_64-peos-pkg-config`;
  they use the SDK's sysroot wherever the folder is;
- `sysroot/usr`: headers and libraries;
- `bin/x86_64-peos-atlas`: Atlas, PeOS's package manager, the same as
  inside PeOS: `x86_64-peos-atlas install zlib` puts a library from
  packages.peoverse.com in `sysroot/packages`, where
  `x86_64-peos-pkg-config` and the CMake file look too;
- `cmake/peos-toolchain.cmake`, `meson/x86_64-peos.ini`;
- `examples/`: SDL3 with OpenAL, OpenGL, C++ with OpenSSL;
- `SOURCE` (versions and checksums), `THIRD_PARTY.md` and `licenses/`.

## A new app with SDL3 or OpenGL

```bash
python3 scripts/new_app.py --name "My Game" --id mygame --template sdl3
make APP_ID=mygame build                 # dist/mygame.app
make APP_ID=mygame serve                 # in PeOS: appget <url>
```

`--template gl` makes an OpenGL app instead (a context with `peos_gl.h`,
drawn into the window's pixels). The project has a `CMakeLists.txt`: the
kit builds it with the ports SDK. `bundle/app.ini` already has the
capabilities the template uses and `min_peos`.

## An existing program

With CMake:

```bash
cmake -S . -B build-peos -DCMAKE_TOOLCHAIN_FILE=<sdk>/cmake/peos-toolchain.cmake
cmake --build build-peos
```

`find_package` works for SDL3, SDL2, SDL2_mixer, FreeType, OpenSSL;
`find_package(OpenAL CONFIG)` gives `OpenAL::OpenAL`;
`find_package(PeOSGL CONFIG)` gives `PeOS::GL` (link with the C++ driver:
Mesa has C++ inside). With meson: `--cross-file <sdk>/meson/x86_64-peos.ini`.
With a plain Makefile: `CC=<sdk>/bin/x86_64-peos-gcc`.

What to expect:

- **Processes**: no `fork` and no `exec` (they fail with `ENOSYS`); a
  program starts another with `posix_spawn`. No signals between processes
  (a few exist inside one).
- **Files**: paths as on Unix (`/apps`, `/media1`, `/starlight/config`);
  an app sees only its own folder and the ones its `app.ini` grants
  (`paths=`). Settings and saves go in `/starlight/config/<name>`
  (`SDL_GetPrefPath` gives it): ask for `/starlight/config/<name>:rw` and
  `fs.write`, not for the whole `/starlight/config`; data on a stick for
  `/media1:r` and so on; never `/:r`.
- **Threads**: pthreads (mutexes, condition variables, semaphores, TLS).
- **Sockets**: TCP and UDP through libpeos-compat (the `network` capability).
- **Text**: `iconv` (UTF-8, UTF-16, UCS-2, UCS-4, ASCII, Latin-1),
  regular expressions (`regex.h`) and `fnmatch`, musl's; the "C" locale only.
- **SDL3**: video in a Starlight window (the software renderer draws;
  OpenGL through `peos_gl.h`), audio, keyboard, mouse, game controllers with
  rumble. Off: GPU API, camera, HIDAPI, sensors, tray, dialogs, Vulkan,
  OpenGL ES, SDL's OpenGL renderer. `SDL_GetPrefPath` is
  `/starlight/config/<app>/`.
- **OpenAL**: OpenAL 1.1 without the Doppler shift, effects (EFX) and
  capture.
- **OpenGL**: the Intel UHD 630 (Gen9) and virgl in a VM (OpenGL 4.1 with
  `gl=core`). Other GPUs: the context does not open, `peos_gl_error()` says
  why. The app needs the `gpu` capability.

## The app.ini

Every right is asked for: `shm` (a window's pixels), `audio`, `gpu`,
`input` (game controllers), `network`, `fs.write`... (see
`templates/app.ini.tpl`). `min_peos=` is the oldest PeOS the app runs on:
Starlight does not start it on an older one and says so. Use the ports
SDK's version (`ports-sdk.json`).

When PeOS changes an interface the libraries use (the GPU's, the sound's),
an app built before tells the user it must be rebuilt instead of failing:
rebuild it with the new SDK.

## On PeStore

```bash
make APP_ID=mygame publish STORE=store   # the bundle into a store folder, the catalog signed
```

`make publish-bundle APP_ID=id BUNDLE=dir` publishes a bundle built
elsewhere (a port with its own build). The licences of the libraries the
app carries (`THIRD_PARTY.md` in the SDK) go with it: for example the
notices of Mesa and OpenSSL in the bundle's `resources/`.
