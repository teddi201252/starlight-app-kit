# Pubblicare e installare

## Pubblicare su PeStore

Le app arrivano su PeStore da PeOS Developer, https://developer.peoverse.com:
un account (un'email, o GitHub), poi ogni versione si carica, viene
controllata subito e provata da una persona prima di andare su PeStore. Le
app sono gratuite.

1. Nella pagina Account del portale, crea un token.
2. Nel kit:

   ```sh
   PORTAL_TOKEN=peos_... make publish APP_ID=myapp
   ```

   Impacchetta l'app, la carica con le schermate
   (`examples/<id>/store/*.png`, fino a sei, 1280x800) e scrive i controlli:
   il pacchetto, `app.ini`, il programma (un ELF di PeOS), le capability che
   le tue chiamate vogliono contro quelle che `app.ini` chiede, i testi in
   italiano e in inglese, l'icona e le schermate. Con i controlli verdi la
   versione va in revisione.
3. Il portale mostra a che punto è (in revisione, approvata, rifiutata con
   una nota, pubblicata) e manda un'email quando la revisione è fatta. Lo
   stesso si fa dalle pagine del portale, caricando il `.app.tar` di
   `make pack`.

Ogni versione vuole un `version=` più alto di quella pubblicata.

### Uno store tuo

PeStore (PeOS 0.14.0) installa le app da un catalogo di file statici,
firmato: `catalog.json`, `catalog.json.sig` e per ogni app il tar, l'icona e
le schermate.

```sh
make store-keys                      # once: ~/.peos/keys/store.key and .pub
make store-init                      # an empty store/ with its catalog signed
make publish APP_ID=myapp            # the app into store/, the catalog signed again
```

`make publish` legge `version`, `author`, `store_category` e `min_peos`
da app.ini, cosa può fare l'app (`capabilities`, `paths`) dall'app.ini dentro
il tar, `store.summary` e `store.description` da ogni `String.lang`, le
schermate da `examples/<id>/store/*.png`. Carica tutta la cartella `store/`
così com'è. La chiave privata non lascia mai il tuo computer; PeOS controlla
il catalogo con quella pubblica in `/system/config/store.pub`, quindi uno
store tuo vuole un PeOS con la tua chiave lì.

## Installare un'app in una VM

Non serve ricostruire PeOS: servi il bundle dal tuo computer e installalo
dal terminale di PeOS.

```bash
make serve APP_ID=myapp          # builds, packs dist/myapp.app.tar, serves it on port 8000
```

Scrive il comando da dare in **Orbit**, il Terminale di PeOS (l'icona `>_`
nel dock), per esempio:

```
appget http://10.0.2.2:8000/myapp.app.tar
```

`10.0.2.2` è il tuo computer come lo vedono QEMU e VirtualBox (NAT); per la
rete condivisa di UTM o una VM in bridge, usa l'altro indirizzo che scrive.
L'app va in `/apps/myapp.app` e compare dopo qualche secondo, nell'app
manager e, con `dock=yes` (il modello ce l'ha), nel dock; lanciare di nuovo
`appget` la sostituisce con la nuova build. Nella ISO live `/apps` è in
RAM: installala di nuovo dopo un riavvio.

`make pack APP_ID=myapp` scrive solo il tar (`dist/myapp.app.tar`), per
servirlo in un altro modo. Un'app in `/apps` con il nome di un'app di
sistema viene ignorata: `ls /system/apps` in Orbit elenca i nomi già presi.
