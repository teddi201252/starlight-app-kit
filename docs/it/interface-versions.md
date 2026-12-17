# Versioni delle interfacce

Alcune interfacce di PeOS sono usate da codice che sta dentro ogni app: la
SLUI SDK e le librerie dei port (Mesa per OpenGL, OpenAL e SDL per il
suono). Un'app costruita oggi porta quel codice con sé. Ognuna di queste
interfacce ha un numero, e il numero sale solo quando un cambio
romperebbe le app già costruite.

| Numero | Dove | Cosa copre |
|---|---|---|
| `SLUI_PROTOCOL_VERSION` | `peos/starlight_ui.h` | Come un'app e Starlight si parlano: la finestra, i suoi controlli, i suoi eventi. |
| `PEOS_GPU_ABI` | `peos/abi_versions.h` | La GPU: i suoi buffer, contesti e invii di comandi (OpenGL tramite Mesa). |
| `PEOS_AUDIO_ABI` | `peos/abi_versions.h` | Il suono: i flussi di riproduzione e di registrazione (OpenAL, SDL). |

In PeOS 1.0 valgono tutti e tre 1.

## Quando un numero cambia

- Le note di versione lo dicono, con cosa ricostruire ("le app OpenGL vanno
  ricostruite").
- Un'app costruita con il numero vecchio non si blocca: aprire il
  dispositivo risponde `PEOS_E_ABI_MISMATCH`, e l'app dice che va
  ricostruita.
- Basta ricostruirla con il nuovo SDK: stesso sorgente, numero nuovo dentro.

Quello che non è in questo elenco (le chiamate di libpeos, i file di
`/system`) cambia senza rompere le app: una chiamata aggiunta è nuova, una
chiamata che c'è continua a funzionare.
