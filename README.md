# LeonidaCore

> **Stato: pre-alpha. Non avvia né ricostruisce giochi.** LeonidaCore è una companion app Windows per impostazioni display e controllo locale di OBS; la cattura video della console/PC resta gestita da OBS e da una scheda di acquisizione compatibile.

LeonidaCore unisce alcune funzioni pratiche ispirate a workflow di capture e miglioramento video: calcolo FOV ultrawide, cap FPS configurabile (utility), e controllo di base di OBS WebSocket. Non include codice o asset di terzi e non legge né trasferisce dati di giochi da console.

## Funzioni

- **OBS locale:** interroga la versione, avvia e ferma la registrazione usando OBS WebSocket v5 su `127.0.0.1:4455`.
- **Autenticazione:** password facoltativa/necessaria se configurata in OBS, letta dalla variabile d'ambiente `LEONIDA_OBS_PASSWORD`; non viene salvata in `leonida.toml`.
- **Ultrawide:** stampa i calcoli Hor+ già disponibili nel progetto.
- **Capture card:** usa la scheda come sorgente in OBS (Video Capture Device); LeonidaCore non accede direttamente al dispositivo. La preview e gli effetti restano nella pipeline OBS.

Il controllo OBS è intenzionalmente limitato a loopback: non apre una porta di rete in ingresso e non accetta host remoti. Le funzioni grafiche Vulkan/D3D12 e l'app GUI non sono ancora implementate.

## Build su Windows

Requisiti: CMake ≥ 3.20, Visual Studio 2022 Build Tools (MSVC) o altro compilatore C++20, OBS Studio con WebSocket Server abilitato.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
.\build\Release\leonida.exe --help
```

## Configurare OBS

In OBS apri **Tools → WebSocket Server Settings**, abilita il server e verifica la porta `4455`. Se hai abilitato l'autenticazione, inserisci la password solo nella sessione corrente del terminale:

```powershell
$env:LEONIDA_OBS_PASSWORD = "la-tua-password-OBS"
.\build\Release\leonida.exe --obs-status
.\build\Release\leonida.exe --obs-start-record
.\build\Release\leonida.exe --obs-stop-record
```

Se l'autenticazione OBS è disabilitata, non impostare la variabile. Per la PS5, collega l'uscita HDMI a una scheda di acquisizione compatibile e aggiungi in OBS la sorgente **Video Capture Device**; poi seleziona la scena desiderata. LeonidaCore controlla OBS, ma non copia giochi dalla console né crea una versione Windows del gioco.

## Altri comandi

```powershell
.\build\Release\leonida.exe --info
.\build\Release\leonida.exe --fov
```

## Limiti attuali

- Il client OBS WebSocket è Windows-only; altre piattaforme restituiscono un messaggio esplicativo.
- Le chiamate di controllo richiedono OBS WebSocket v5. OBS deve essere già avviato.
- Nessuna preview GUI, enumerazione diretta capture-card, frame generation o backend di rendering è incluso in questa prima integrazione.
- Nessun supporto per estrazione, trasferimento, decrittazione o esecuzione di giochi PS5 su PC.

## Licenza

MIT (vedi `LICENSE`).
