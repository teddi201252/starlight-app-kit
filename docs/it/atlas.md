# Atlas, i pacchetti

Atlas installa programmi e librerie per programmare in PeOS: GCC, make,
Python, NASM, Lua e LuaJIT, git, curl, pkg-config, e librerie come zlib,
SQLite, OpenSSL, SDL3, OpenAL, FreeType, Mesa (OpenGL) e GLFW. È il comando
`atlas`, in Orbit.

```sh
atlas update              # the list of packages, from PeOS's server
atlas search compress     # by name or description
atlas info gcc            # what it is, its licence, its size, what it needs
atlas install gcc make    # with what they need, first
atlas list                # what is installed
atlas upgrade             # everything to the newest version
atlas remove lua
```

## Dove vanno i pacchetti

Ogni pacchetto ha la sua cartella, `/packages/<name>/<version>`, e i suoi
file sono collegati in un'unica vista:

| Cartella | Cosa c'è | Chi la trova |
|---|---|---|
| `/packages/bin` | i programmi | Orbit (`PATH`) |
| `/packages/include` | gli header | GCC (`C_INCLUDE_PATH`) |
| `/packages/lib` | le librerie | GCC (`LIBRARY_PATH`) |
| `/packages/lib/pkgconfig` | i loro file `.pc` | `pkg-config` (`PKG_CONFIG_PATH`) |

Così, dopo `atlas install zlib`, a `gcc z.c -lz` non serve altro.

## Sicuro per come è fatto

- L'elenco dei pacchetti è firmato: Atlas controlla la firma prima di
  credere a qualunque cosa ci sia dentro, e ogni archivio è controllato con
  il suo SHA-256 mentre arriva.
- Un pacchetto che serve a un altro non si toglie: `atlas remove zlib` dice
  a chi serve.
- Un'installazione interrotta (la rete persa, il computer spento) non lascia
  mezzo pacchetto nella vista: `atlas repair` pulisce quello che resta.

## git

`atlas install git` porta git con curl e OpenSSL. Funziona sulle cartelle
di PeOS e in HTTPS: `git clone https://...`, `pull`, e `push` con un token
come password. Gli indirizzi SSH (`git@...`) non ci sono ancora. Il
Terminale non nasconde ancora quello che scrivi: un token scritto alla
richiesta si vede, quindi tienilo nell'archivio di git (`git config --global
credential.helper store`) e scrivilo una volta sola.

## Un pacchetto tuo

I pacchetti si costruiscono dalle ricette: una ricetta dice dove sono i
sorgenti e come si costruiscono. Le ricette sono pubbliche nel
repository [peos-packages](https://github.com/teddi201252/peos-packages),
con le istruzioni per scriverne una; la tua la proponi lì con una pull
request.
