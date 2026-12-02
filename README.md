# LeonidaCore

> **Stato: concept / pre-alpha. Non esegue ancora nessun gioco.**

LeonidaCore è un progetto sperimentale di **layer di ricompilazione** pensato per portare su PC titoli nati per console, con rendering tramite **Vulkan** e **DirectX 12**, frame rate sbloccato e supporto ultrawide.

Questo repository contiene solo l'infrastruttura del progetto (astrazione grafica, configurazione, build system). Per scelta:

- **non** include codice, asset, eseguibili o chiavi di nessun gioco;
- **non** include strumenti per aggirare DRM o crittografia delle console;
- richiede che l'utente possieda legalmente il software che vuole usare.

Il progetto non è affiliato, approvato o sponsorizzato da Rockstar Games o Take-Two Interactive. I nomi di terzi appartengono ai rispettivi proprietari.

## Obiettivi

- [ ] Backend grafico Vulkan (`gfx_backend.h` → implementazione)
- [ ] Backend grafico DirectX 12
- [ ] Sblocco frame rate e frame pacing
- [ ] Supporto ultrawide (21:9, 32:9) con correzione FOV/HUD
- [ ] Sistema di configurazione (`leonida.toml`)
- [ ] Livello di ricompilazione/traduzione delle istruzioni (ricerca)

## Build

```bash
cmake -B build -S .
cmake --build build
./build/leonida --info
```

Requisiti: CMake ≥ 3.20, compilatore C++20.

## Contribuire

Le pull request sono benvenute per l'infrastruttura (grafica, config, tooling). Non verranno accettati contributi contenenti materiale protetto da copyright o strumenti di elusione delle protezioni.

## Licenza

MIT (vedi `LICENSE`, da aggiungere).
