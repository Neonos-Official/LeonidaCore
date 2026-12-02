# Architettura LeonidaCore

```text
[OBS Studio + sorgente capture-card / finestra]
                   |
        [OBS WebSocket v5 locale]
                   |
 [LeonidaCore OBS companion / CLI Windows]
                   |
     [config display + calcoli ultrawide]
                   |
 [backend Vulkan / D3D12: pianificato, non implementato]
```

## Moduli

| Modulo | Responsabilità | Stato |
|---|---|---|
| `IGfxBackend` | Interfaccia comune per backend grafici | scheletro |
| `Config` | Configurazione risoluzione, FPS cap e FOV | parser minimale esistente |
| `display_math.h` | Calcolo Hor+ e utility frame limiter | implementato, non collegato a un rendering loop |
| `obs_controller.*` | Client WebSocket OBS v5 locale: identificazione e richieste di base | implementazione Windows |
| Preview/capture device | Acquisizione/preview diretta nel programma | non implementata; delegata a OBS |
| `Translate` | Traduzione binari/istruzioni | ricerca, fuori dallo scopo dell'app |

## Sicurezza e ambito

Il client si connette solo a `127.0.0.1:4455`. La password non è salvata nel file di configurazione; impostarla nella variabile d'ambiente `LEONIDA_OBS_PASSWORD`. Usare OBS e capture card per visualizzare/catturare il segnale video autorizzato; non accedere ai file o ai binari dei giochi su console.
