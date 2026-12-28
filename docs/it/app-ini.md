# app.ini e capability

## app.ini

Il manifest del bundle, `<id>.app/app.ini`. `#` e `;` iniziano un commento.

| Chiave | Significato | Esempio |
|---|---|---|
| `title` | Il nome nel dock, nella barra del titolo e nell'app manager. | `title=Calculator` |
| `category` | `sistema`, `strumenti` o `svago`: le schede dell'app manager. | `category=strumenti` |
| `exec` | Il programma, relativo al bundle. | `exec=./app.bin` |
| `args` | I suoi argomenti, una stringa sola. | `args=--compact` |
| `capabilities` | Cosa può fare (sotto). Senza la chiave: solo `fs.read`. | `capabilities=fs.read, network` |
| `paths` | Quali parti del file system, in lettura o in lettura e scrittura (sotto). Senza la chiave: tutto, in sola lettura. | `paths=/:r, /home:rw` |
| `icon` | L'icona nel dock: un PNG, o `res:<key>` per una voce di `[resources]`. Senza, la prima lettera del titolo. | `icon=res:icon` |
| `cover` | La sua copertina in Artemis (PeOS 1.0.0): un PNG 3:4 (464 x 618 è la grandezza massima a cui viene disegnato), o `res:<key>`. Senza, l'icona in grande su una tessera scura. | `cover=res:cover` |
| `width`, `height` | La grandezza del corpo quando la finestra si apre. | `width=560` |
| `min_width`, `min_height` | Quanto piccola la può fare l'utente. | `min_width=400` |
| `max_width`, `max_height` | Quanto grande. | `max_width=1200` |
| `resizable` | `0` o `no`: una grandezza fissa. | `resizable=0` |
| `dock` | `1` o `yes`: nel dock fin dall'inizio. Senza, l'app sta solo nell'app manager, finché l'utente non la fissa nel dock. | `dock=yes` |
| `version` | La versione dell'app, per PeStore: un'app installata si aggiorna quando il catalogo ne ha una più nuova. | `version=1.0.0` |
| `author` | Chi l'ha fatta, mostrato in PeStore. | `author=Ada` |
| `store_category` | Il suo scaffale in PeStore: `strumenti`, `giochi`, `media`, `sviluppo` o `internet`. | `store_category=strumenti` |
| `min_peos` | Il PeOS più vecchio su cui gira (PeStore; di base `0.14.0`). | `min_peos=0.14.0` |

La sezione `[resources]` dà un nome ai file del bundle, `key=./path`:

```ini
title=Calculator
category=strumenti
exec=./app.bin
capabilities=fs.read
paths=/:r
icon=res:icon
width=360
height=480
min_width=320
min_height=420

[resources]
icon=./resources/icon.png
```

Una sezione `[widget NOME]` dà all'app un widget per il desktop (PeOS 1.0.0):
vedi [la guida](guides/widgets.md).

Un manifest con una capability sconosciuta o un `paths` scritto male viene
rifiutato: l'app non compare (vedi [risoluzione dei problemi](troubleshooting.md)).

## Capability e percorsi

Un'app riceve le capability che il suo manifest chiede, e niente di più. Una
chiamata che ne vuole una che manca fallisce (e il kernel scrive nel log
`[CAP] denied`).

| Capability | Permette |
|---|---|
| `fs.read` | Leggere file e cartelle (dentro `paths`). |
| `fs.write` | Crearli, scriverli, rinominarli e toglierli (dentro i `paths` segnati `rw`). |
| `network` | La rete: TCP, UDP, DNS, ping (`peos/net.h`). |
| `audio` | Suonare (`peos/audio.h`). |
| `process` | Avviare altri programmi (i thread di un'app non chiedono niente: SDK 1.13.0). |
| `shm` | La memoria condivisa. |
| `display` | Il framebuffer direttamente (affare di Starlight: le app disegnano con SLUI). |
| `input` | Tastiera e mouse grezzi (lo stesso: le app ricevono i tasti come eventi SLUI). |
| `mount` | Montare e smontare file system; la lista dei dischi e i suoi cambi (`peos/disks.h`, SDK 1.15.0). |
| `power` | Spegnere e riavviare. |
| `install` | Installare PeOS su un disco. |
| `manage` | Terminare altri processi. |
| `debug` | I contatori del kernel e gli agganci per le prove. |
| `service` | Registrare un nome nel registro dei servizi. |
| `nic` | Frame Ethernet grezzi (solo netd). |
| `net.listen` | Accettare connessioni TCP (un server; la controlla netd). |
| `gpu` | La GPU: i suoi buffer e il suo lavoro (`peos/gpu.h`, OpenGL con Mesa). |
| `jit` | Scrivere codice ed eseguirlo: pagine scritte, poi rese eseguibili, mai le due cose insieme. |
| `microphone` | Registrare da un microfono (`peos/mic.h`). |
| `camera` | I fotogrammi delle telecamere (`peos/camera.h`). |
| `gamepad` | I controller: tasti e vibrazione (`peos/gamepad.h`). |
| `screen.capture` | Leggere lo schermo e le altre finestre (la controlla Starlight). |
| `fileop` | Chiedere al servizio dei file di PeOS di copiare, spostare ed eliminare (`peos/fileop.h`). |
| `time` | Impostare l'orologio del sistema. |
| `disks.admin` | Cambiare i dischi: tabelle, partizioni, formattazione (`peos/disks.h`). |
| `audio.capture` | Registrare il suono che esce dal computer, di ogni programma (`peos_audio_capture_open`, letto come un microfono). |
| `bluetooth.devices` | I dispositivi Bluetooth: cercare, associare, dimenticare, la radio. |
| `bluetooth` | I pacchetti grezzi degli adattatori Bluetooth (solo bluetoothd). |

`paths` elenca prefissi assoluti con `r`, `w` o `rw`, separati da virgole:

```ini
capabilities=fs.read, fs.write
paths=/:r, /home/notes:rw
```

Chiedi il minimo che basta: chi legge il manifest deve poter capire cosa
l'app può toccare.
