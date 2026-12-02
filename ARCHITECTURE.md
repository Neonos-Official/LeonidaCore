# Architettura di LeonidaCore

```
 [ Applicazione target ]
          |
   [ Livello di traduzione ]   <- ricerca / futuro
          |
   [ Render Abstraction (IGfxBackend) ]
        /            \
 [ Vulkan ]        [ D3D12 ]
        \            /
   [ Presentazione: frame pacing, ultrawide, HUD scaling ]
```

## Moduli

| Modulo | Responsabilità | Stato |
|---|---|---|
| `IGfxBackend` | Interfaccia comune per i backend grafici | scheletro |
| `Config` | Caricamento impostazioni (res, FPS cap, FOV) | da fare |
| `Present` | Frame pacing, VRR, ultrawide | da fare |
| `Translate` | Traduzione istruzioni → host | ricerca |

## Note realistiche

- Una ricompilazione "senza emulazione" non è gratuita: richiede ISA, formati binari e API di sistema ben documentati, e un lavoro enorme per titolo.
- Le prestazioni "native" vanno dimostrate con benchmark, non dichiarate: evita claim di marketing finché non hai numeri.
- Evita di nominare titoli specifici nella descrizione pubblica del repo: aumenta il rischio di segnalazioni DMCA.
