# Lingue

## Lingue

L'utente sceglie la lingua di PeOS in Impostazioni (Generale > Lingua).
Un'app porta le sue parole, una cartella per lingua nel suo bundle:

```
myapp.app/
  app.ini
  app.bin
  resources/
    en/String.lang      English: the fallback for every other language
    it/String.lang
    it/welcome.png      a picture with Italian text in it
    icon.png            the same in every language
```

`String.lang` è testo UTF-8, una frase per riga, `key=text` come in
`app.ini`. Gli spazi attorno al testo si tolgono; mettilo tra virgolette per
tenerli (`chars="Chars: "`). `#` inizia un commento, `\n` è un a capo, `\t`
una tabulazione, `\\` una barra rovesciata. I valori entrano come `%s` e
`%u`, nell'ordine in cui il codice li passa. Per singolare e plurale dai due
chiavi, `key.one` e `key.other`.

```ini
# resources/en/String.lang
title=Notes
greeting=Hello, %s!
notes.one=%u note
notes.other=%u notes
```

```ini
# resources/it/String.lang
title=Note
greeting=Ciao, %s!
notes.one=%u nota
notes.other=%u note
```

| Chiamata | |
|---|---|
| `slui_text("key")` | La frase nella lingua scelta, altrimenti in inglese, altrimenti la chiave stessa. |
| `slui_text_n("key", n)` | `key.one` quando `n` è 1, altrimenti `key.other`. |
| `slui_resource("name")` | Il percorso di `resources/<language>/name`, altrimenti `resources/en/name`, altrimenti `resources/name`. |
| `slui_language()` | Il codice della lingua scelta (`"it"`, `"en"`). |

`title=` nello `String.lang` di un'app è il suo nome nel dock, nell'app
manager e nella barra del titolo, al posto del `title` di `app.ini`. Quando
l'utente sceglie un'altra lingua, l'app riceve `SLUI_EVENT_LANGUAGE`:
`slui_text` risponde già nella nuova, quindi basta disegnare di nuovo. Le
stringhe tenute da prima (una riga di stato) restano com'erano: se conta,
tieni le chiavi, non i testi.

```c
char line[64];
snprintf(line, sizeof line, slui_text_n("notes", count), (unsigned)count);
slui_label_theme(20, 20, SLUI_COLOR_TEXT_PRIMARY, slui_text("title"));
slui_label_theme(20, 50, SLUI_COLOR_TEXT_SECONDARY, line);
slui_image_file(20, 80, 200, 120, slui_resource("welcome.png"));
```

Un'app legge sempre il suo bundle, qualunque cosa dicano i suoi `paths`: le
sue lingue non chiedono permessi.

**Aggiungere una lingua** a un'app: copia `resources/en/` in
`resources/<code>/` (`fr`, `de`, `pt-BR`...), traduci i testi (non le
chiavi), e lancia `make check-strings APP_ID=myapp`: dice quali chiavi
mancano a una lingua o sono in più, quali testi hanno valori `%` diversi
dall'inglese, e quali chiavi chiede il codice che all'inglese mancano. Le
lingue del sistema sono cartelle di `/system/lang/` in PeOS (con
`language.name`, il nome che mostra la lista delle Impostazioni); un'app può
avere più o meno lingue del sistema.
