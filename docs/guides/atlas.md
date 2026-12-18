# Atlas, the packages

Atlas installs programs and libraries for programming in PeOS: GCC, make,
Python, NASM, Lua and LuaJIT, git, curl, pkg-config, and libraries such as
zlib, SQLite, OpenSSL, SDL3, OpenAL, FreeType, Mesa (OpenGL) and GLFW. It is
the `atlas` command, in Orbit.

```sh
atlas update              # the list of packages, from PeOS's server
atlas search compress     # by name or description
atlas info gcc            # what it is, its licence, its size, what it needs
atlas install gcc make    # with what they need, first
atlas list                # what is installed
atlas upgrade             # everything to the newest version
atlas remove lua
```

## Where packages go

Each package has its own folder, `/packages/<name>/<version>`, and its files
are linked into one view:

| Folder | What is there | Who finds it |
|---|---|---|
| `/packages/bin` | the programs | Orbit (`PATH`) |
| `/packages/include` | the headers | GCC (`C_INCLUDE_PATH`) |
| `/packages/lib` | the libraries | GCC (`LIBRARY_PATH`) |
| `/packages/lib/pkgconfig` | their `.pc` files | `pkg-config` (`PKG_CONFIG_PATH`) |

So after `atlas install zlib`, `gcc z.c -lz` needs nothing else.

## Safe by design

- The list of packages is signed: Atlas checks the signature before it
  believes anything in it, and each archive is checked against its SHA-256
  while it arrives.
- A package that another one needs is not removed: `atlas remove zlib` says
  who needs it.
- An install cut off (the network gone, the computer turned off) leaves no
  half package in the view: `atlas repair` cleans what is left.

## git

`atlas install git` brings git with curl and OpenSSL. It works on folders of
PeOS and over HTTPS: `git clone https://...`, `pull`, and `push` with a
token as the password. SSH addresses (`git@...`) are not there yet. The
Terminal does not hide what you type yet: a token typed at the prompt is
seen, so keep it in git's store (`git config --global credential.helper
store`) and type it once.

## A package of your own

Packages are built from recipes: a recipe says where the source is and how
it builds. The recipes are public in the
[peos-packages](https://github.com/teddi201252/peos-packages) repository,
with how to write one; propose yours there with a pull request.
