# Rete, notifiche e sistema

## libpeos: notifiche

`peos/notify.h`:

```c
int peos_notify(const char *source, const char *text);   // 0: shown, -1: no desktop
```

Starlight la mostra in una pillola in alto a destra e la conta sul riquadro
nel dock dell'app il cui titolo è `source`: passa il `title` della tua app.

```c
peos_notify("Calculator", "Result copied");
```

## libpeos: rete

`peos/net.h`, vuole `network`. Lo stack di rete (netd) fa il DHCP da solo;
queste chiamate parlano con lui. I tempi limite sono in nanosecondi.

| Chiamata | |
|---|---|
| `net_resolve(name, ip, timeout)` | DNS: 0 e l'indirizzo in `ip`. |
| `net_tcp_connect(ip, port, timeout)` | → una connessione, o un `NET_ERR_*` (negativo). |
| `net_tcp_send(conn, buf, len)` | → `len`, o -1. |
| `net_tcp_reader_init(&r, conn)`, `net_tcp_read(&r, buf, cap, timeout)` | → byte, 0 alla fine, `NET_ERR_TIMEOUT`, o -1. |
| `net_udp_open(port)`, `net_udp_send`, `net_udp_recv` | Datagrammi. |
| `net_ping(ip, timeout)` | → andata e ritorno in ns. |
| `net_config_get(&cfg)` | Indirizzo, maschera di rete, gateway, DNS, MAC. |
| `peos_fclose(conn)` | Chiude una connessione. |

```c
#include "peos/net.h"

uint8_t ip[4];
if (net_resolve("example.com", ip, 3000000000ull) != 0) return;
int64_t c = net_tcp_connect(ip, 80, 5000000000ull);
if (c < 0) return;
const char *req = "GET / HTTP/1.0\r\nHost: example.com\r\n\r\n";
net_tcp_send(c, req, strlen(req));
static net_tcp_reader_t r;           // large: keep it off the stack
net_tcp_reader_init(&r, c);
char buf[512];
int64_t n;
while ((n = net_tcp_read(&r, buf, sizeof buf, 5000000000ull)) > 0) handle(buf, (size_t)n);
peos_fclose((uint64_t)c);
```

Per il web, usa l'HTTP qui sotto invece del TCP a mano.

## libpeos: HTTP e HTTPS

`peos/http.h`, vuole `network` (PeOS 0.11). HTTP/1.1 su `http://` e
`https://` (TLS 1.3 e 1.2, il certificato del server controllato con i
certificati radice in `/system/certs`), redirect seguiti, corpi gzip e
chunked decodificati, la connessione tenuta per la richiesta dopo allo
stesso server, i cookie in un contenitore se ne dai uno. Il corpo arriva a
pezzi, man mano che arriva.

```c
#include "peos/http.h"

static int got(void *user, const uint8_t *data, size_t len) {
    (void)user;
    peos_write(data, len);
    return 0;                         // not 0: stop
}

static http_result_t res;             // large: keep it off the stack
http_request_t req = { .url = "https://example.org/" };
if (http_fetch(&req, &res, got, NULL) != 0) printf("%s\n", res.error);
else printf("%d, %s\n", res.resp.status, res.tls);
```

| `http_request_t` | |
|---|---|
| `url` | L'indirizzo. |
| `method`, `body`, `body_len`, `content_type` | `method` a `NULL`: GET; POST con un corpo. |
| `headers` | Altre intestazioni della richiesta, `"Name: value\r\n"` ciascuna. |
| `cookies` | Un contenitore `http_cookies_t` tenuto tra una richiesta e l'altra, o `NULL`. |
| `timeout_ns` | Ogni attesa (0: 15 s). |
| `no_redirects`, `max_redirects` | Un 3xx così com'è; quanti seguirne (0: 10). |

`res.resp` ha lo stato, `content_type`, `location` e le intestazioni
(`http_header(&res.resp, "Name", buf, cap)`); `res.url` da dove è arrivato
dopo i redirect. `http_url_parse` e `http_url_resolve` leggono e uniscono
indirizzi come fa un browser.

`peos/tls.h` è il TLS su una connessione TCP tua (`tls_open`,
`tls_read`, `tls_write`, `tls_close`), e `peos_random(buf, len)`
(`peos/peos.h`, nessuna capability) dà byte casuali per chiavi e token.

## libpeos: dischi

`peos/disks.h`, vuole `mount` (SDK 1.15.0). Le chiavette le monta PeOS da
solo su `/media1`, `/media2`...; a un'app che le legge soltanto servono
quelle cartelle nei suoi `paths`, non `mount`.

| Chiamata | |
|---|---|
| `peos_disks(out, max)` | Ogni disco e partizione (`peos_disk_info_t`: nome, genitore, filesystem, nome del volume, dove è montato, dimensione, segni come `PEOS_DISK_REMOVABLE`, `PEOS_DISK_SYSTEM`): quanti sono, o -1. |
| `peos_disks_ex(out, max, PEOS_DISKS_SPACE)` | Lo stesso, con i byte totali e liberi di quelli montati (più lento). |
| `peos_disks_watch()` | Un descrittore leggibile (`PEOS_WAIT_READ`) quando i dischi cambiano; leggerne 8 byte lo calma fino al cambio successivo. |
| `peos_mount(dev, len, path, len, fs, len)`, `peos_umount(path, len)` | Montare (un `fs` vuoto: trovato da solo) e smontare; smontare non riesce finché un file del disco è aperto. |

## libpeos: Wi-Fi

`peos/wifi.h`, vuole `network` (SDK 1.15.0). `peos_wifi_status(&st)` (stato,
collegamento, rete, segnale, ultimo errore), `peos_wifi_scan(&req)`, e
`peos_wifi_watch()`, un descrittore leggibile quando il Wi-Fi cambia
(collegato, collegamento su o giù, un errore). Il collegamento alle reti e
le reti salvate sono di `wifid`: `peos/wifid.h` (collegarsi, scollegarsi,
l'elenco salvato, dimenticare, Wi-Fi acceso o spento), come fa
Impostazioni.

## libpeos: temi

`peos/petheme.h` (SDK 1.15.0): legge e scrive un `.petheme`, i file dei temi
che esporta Impostazioni (un tar non compresso con `theme.ini` e le immagini
che nomina). `petheme_read` controlla quello che arriva da fuori (nomi
semplici, dimensioni, valori); non fa chiamate di sistema.

## libpeos: informazioni sul sistema

`peos_sysinfo(&info)` riempie `peos_sysinfo_t` (`peos/sysinfo_abi.h`): tempo
dall'avvio, tempo di CPU, memoria, disco, volume. `peos_proc_list(out, max)`
elenca i processi in esecuzione (`peos/proc_abi.h`). Nessuna delle due vuole
una capability.

```c
peos_sysinfo_t si;
if (peos_sysinfo(&si) == 0) printf("up %u s\n", (unsigned)(si.uptime_ns / 1000000000ull));
```
