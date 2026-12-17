# Dal tuo computer

## 1) Controlla l'ambiente

```bash
python3 scripts/check_env.py --sdk-dir sdk
```

## 2) Crea l'app

```bash
python3 scripts/new_app.py --name "My App" --id myapp
```

Opzioni: `--category sistema|strumenti|svago`, `--width`/`--height` (la
grandezza del corpo quando la finestra si apre, di base 560 x 400),
`--min-width`/`--min-height` (quanto piccola la può fare l'utente),
`--fixed-size` (non ridimensionabile).

## 3) Costruisci il bundle a sé

```bash
make APP_ID=myapp build
```

Il bundle è pronto in `dist/myapp.app/`.

Se il tuo progetto ha `examples/myapp/resources/`, i file vengono copiati in
`dist/myapp.app/resources/`.

## 4) Provala in PeOS

Avvia PeOS in una VM: scarica la ISO da https://peoverse.com/en/download.html
e segui i suoi passi per QEMU, VirtualBox, VMware o UTM (basta la sessione
live). Poi servi l'app dalla tua macchina:

```bash
make APP_ID=myapp serve
```

In PeOS apri Orbit, il Terminale (l'icona `>_` nel dock), e scrivi il comando
che stampa, per esempio

```
appget http://10.0.2.2:8000/myapp.app.tar
```

Per metterla invece dentro un'immagine di PeOS:

```bash
make APP_ID=myapp peos-add PEOS=../peos-starlight
make -C ../peos-starlight run-hdd
```

L'app compare nell'app manager, e nel dock (`dock=yes` nel suo `app.ini`,
come lo scrive il modello). Trascina un angolo della finestra per
controllare che il tuo layout segua la grandezza.

## 5) Guarda gli esempi

```bash
make APP_ID=soft_ui build
```

`examples/soft_ui` usa ogni primitiva di Soft UI; `examples/demo_kit` i
controlli classici.

Fatto: ora puoi distribuire direttamente `dist/myapp.app/` (o
`dist/myapp.app.tar`, da `make pack`, per `appget`).

Poi: [l'API reference](api-reference.md), ogni chiamata con un esempio.
