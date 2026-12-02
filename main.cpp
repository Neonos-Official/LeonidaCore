#include <cstdio>
#include <cstring>
#include <iostream>
#include "config.h"
#include "display_math.h"
#include "gfx_backend.h"
#include "obs_controller.h"

namespace leonida {
// Stub: i backend reali (Vulkan / D3D12) vanno implementati.
std::unique_ptr<IGfxBackend> createBackend(GfxApi) { return nullptr; }
}

int main(int argc, char** argv) {
    using namespace leonida;
    Config cfg;
    bool loaded = loadConfig("leonida.toml", cfg);

    if (argc > 1 && std::strcmp(argv[1], "--info") == 0) {
        std::cout << "LeonidaCore 0.2.0 (capture companion)\n"
                  << "Config: " << (loaded ? "leonida.toml caricato" : "default") << "\n"
                  << "API: " << (cfg.api == GfxApi::Vulkan ? "Vulkan" : "D3D12") << "\n"
                  << "Risoluzione: " << cfg.display.width << "x" << cfg.display.height << "\n"
                  << "FPS cap: " << (cfg.display.fpsCap ? std::to_string(cfg.display.fpsCap) : "sbloccato") << "\n"
                  << "OBS: controllo WebSocket locale disponibile su Windows\n";
        return 0;
    }
    if (argc > 1 && std::strcmp(argv[1], "--fov") == 0) {
        const float aspects[] = {16.f / 9.f, 21.f / 9.f, 32.f / 9.f};
        const char* names[] = {"16:9", "21:9", "32:9"};
        for (int i = 0; i < 3; ++i)
            std::printf("%s -> FOV orizzontale %.1f\n", names[i], horPlusFov(cfg.baseFovDegrees, aspects[i]));
        return 0;
    }
    if (argc > 1 && (std::strcmp(argv[1], "--obs-status") == 0 ||
                     std::strcmp(argv[1], "--obs-start-record") == 0 ||
                     std::strcmp(argv[1], "--obs-stop-record") == 0)) {
        const std::string action = argv[1];
        const std::string request = action == "--obs-status" ? "GetVersion" :
            action == "--obs-start-record" ? "StartRecord" : "StopRecord";
        std::string message;
        const bool ok = obs::runRequest(request, message);
        std::cout << message << "\n";
        return ok ? 0 : 1;
    }
    if (argc > 1 && std::strcmp(argv[1], "--help") == 0) {
        std::cout << "LeonidaCore 0.2.0\n"
                  << "  --info               Show configuration and capabilities\n"
                  << "  --fov                Show ultrawide FOV calculations\n"
                  << "  --obs-status         Query OBS WebSocket on localhost:4455\n"
                  << "  --obs-start-record   Start OBS recording\n"
                  << "  --obs-stop-record    Stop OBS recording\n";
        return 0;
    }

    auto backend = createBackend(cfg.api);
    if (!backend) {
        std::cout << "Nessun backend grafico ancora implementato.\n"
                     "Usa --help per i comandi disponibili.\n";
        return 1;
    }
    return 0;
}
