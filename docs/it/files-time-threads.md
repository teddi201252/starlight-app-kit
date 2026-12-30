# File, tempo e thread

## libpeos: file e cartelle

`peos/peos.h`. I percorsi sono assoluti o relativi alla cartella di lavoro;
le dimensioni sono in byte. In caso di errore le chiamate restituiscono
`(uint64_t)-1` (o un `int64_t` negativo).

| Chiamata | |
|---|---|
| `peos_fopen(path, len, flags)` | Apre; `flags`: `PEOS_O_READ`, oppure `PEOS_O_WRITE \| PEOS_O_CREAT \| PEOS_O_TRUNC`. → descrittore |
| `peos_fread(fd, buf, len)`, `peos_fwrite(fd, buf, len)` | → byte |
| `peos_fseek(fd, pos)`, `peos_fsize(fd)`, `peos_fclose(fd)` | |
| `peos_read_file(path, len, out, cap, &size)` | Un file intero con una sola chiamata. |
| `peos_write_file(path, len, data, size, flags)` | Lo stesso, per scrivere. |
| `peos_stat(path, len, &st, sizeof st)` | Dimensione, date, se è una cartella. |
| `peos_exists`, `peos_is_file`, `peos_is_dir` | 1 o 0. |
| `peos_mkdir`, `peos_mkdir_p` | Una cartella; `_p` anche con le cartelle che la contengono. |
| `peos_unlink`, `peos_rmdir(path, len, PEOS_RMDIR_RECURSIVE)`, `peos_rename` | |
| `peos_readdir(path, len, out, cap)` | Le voci, una per riga; le cartelle finiscono con `/`. |
| `peos_path_join`, `peos_path_parent`, `peos_path_basename` | |

C'è anche la libreria C, quella di PeOS (in `libpeos.a`, nessun'altra
libreria da collegare):

- `stdio.h`: `fopen`, `fgets`, `fread`, `fwrite`, `fprintf`, `printf`,
  `snprintf`... I formati: `%d %i %u %x %X %c %s %p %%`, con `l`, `ll`,
  `z`, una larghezza, `-`, `0` e una precisione, e quelli in virgola mobile
  `%f %e %g` (e `%F %E %G`): `snprintf(s, n, "%g", 12.5)` scrive `12.5`.
- `stdlib.h`: `malloc`, `free`, `realloc`, `strtol`, `strtod`, `atoi`...
- `string.h`, `ctype.h`: `strcmp`, `strlen`, `memcpy`, `isdigit`...
- `math.h`: `double` funziona ovunque, con `sqrt`, `pow`, `sin`, `cos`,
  `floor`, `fabs`, `fmod`...

```c
// keep a note in the app's own folder (capabilities=fs.read, fs.write; paths=/starlight/config/notes:rw)
const char *dir = "/starlight/config/notes", *path = "/starlight/config/notes/today.txt";
peos_mkdir(dir, strlen(dir));   // there already: no matter
peos_write_file(path, strlen(path), text, strlen(text), PEOS_O_WRITE | PEOS_O_CREAT | PEOS_O_TRUNC);

char buf[1024];
size_t n = 0;
if (peos_read_file(path, strlen(path), buf, sizeof buf - 1, &n) >= 0) buf[n] = '\0';
```

Nella ISO live il file system è in RAM: quello che un'app scrive resta
finché la VM non viene spenta.

## Una cartella scelta dall'utente

(SLUI SDK 1.0.48, PeOS 1.0.0.) La tua app legge solo le cartelle dei suoi
`paths`. Per un'altra non chiedere tutto il disco: chiedila all'utente, quando
preme il pulsante che la vuole.

```c
case SLUI_EVENT_BUTTON:
    if (ev.id == ID_ADD) slui_ask_folder(SLUI_GRANT_READ, "/home");   // SLUI_GRANT_READ_WRITE per scriverci anche
    break;
case SLUI_EVENT_GRANTED:                         // ev.text il percorso, "" se non ha dato niente
    if (ev.value) add_folder(ev.text);
    break;
```

La finestra e' di Starlight: la tua app non vede cosa c'e' dentro, e riceve
quella cartella e nient'altro. La ritrova anche le volte dopo, finche' l'utente
non la toglie dalle informazioni dell'app: tieni il percorso nelle tue
impostazioni e non chiedere di nuovo. La risposta arriva sempre; e' "niente"
anche se la tua finestra non e' davanti o se l'utente non ha appena premuto
qualcosa li'. `slui_ask_file(diritti, ".iso .chd", inizio)` chiede un solo file.
Tutto il disco, le cartelle del sistema e quelle private non si danno mai. Un
file trascinato sulla tua finestra, o aperto con la tua app, si legge senza
chiedere, finche' l'app e' aperta.

## libpeos: tempo

| Chiamata | |
|---|---|
| `peos_time_ns()` | Nanosecondi dal 1970 (l'ora reale). |
| `peos_time()` | Secondi dal 1970. |
| `peos_sleep(ticks)` | Dorme; un tick è un millisecondo. |
| `peos_timer_create()`, `peos_timer_set(fd, first_ns, every_ns)` | Un descrittore di timer, per `peos_wait`. |

```c
uint64_t t0 = peos_time_ns();
work();
printf("took %u us\n", (unsigned)((peos_time_ns() - t0) / 1000));
```

## libpeos: thread

`peos/thread.h` (SDK 1.13.0): thread della tua app, che ne condividono la
memoria, i file e le capability (per crearne uno non serve una capability).

| Chiamata | |
|---|---|
| `peos_thread_spawn(entry, arg, stack_top)` | Un thread (`peos/peos.h`): `entry(arg)` sullo stack che gli dai. |
| `peos_thread_exit(code)` | Chiude solo questo thread (`peos_exit` chiude tutta l'app). |
| `peos_mutex_lock`, `_trylock`, `_unlock` | Un mutex (`PEOS_MUTEX_INIT`): un'istruzione atomica quando è libero. |
| `peos_wait_word(addr, expect, timeout_ns)`, `peos_wake(addr, n)` | Aspetta finché una parola di 32 bit vale `expect`; sveglia fino a n thread in attesa su di essa. |
| `peos_tls_set(base)` | La base `%fs` di questo thread (la sua memoria locale del thread). |
| `peos_cpu_count()` | Le CPU su cui gira PeOS. |

```c
static peos_mutex_t lock = PEOS_MUTEX_INIT;
static void worker(void *arg) {
    peos_mutex_lock(&lock);
    /* ... */
    peos_mutex_unlock(&lock);
    peos_thread_exit(0);   // a thread never returns from its entry
}
```

Un thread si aspetta con `peos_waitpid(tid, &code)` (ogni thread dell'app
può aspettare qualunque altro; nessuna capability). `peos_memalign(align, size)` (`peos/alloc.h`) dà memoria
allineata, da liberare con `free`. Ogni `peos/*.h` si può includere dal C++.
