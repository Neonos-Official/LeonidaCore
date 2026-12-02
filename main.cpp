#include <cstdio>
#include <cstring>
#include <iostream>
#include "config.h"
#include "display_math.h"
#include "gfx_backend.h"

namespace leonida {
// Stub: i backend reali (Vulkan / D3D12) vanno implementati.
std::unique_ptr<IGfxBackend> createBackend(GfxApi) { return nullptr; }
}

int main(int argc, char** argv) {
    using namespace leonida;
    Config cfg;
    bool loaded = loadConfig("leonida.toml", cfg);

    if (argc > 1 && std::strcmp(argv[1], "--info") == 0) {
        std::cout << "LeonidaCore 0.1.0 (pre-alpha)\n"
                  << "Config: " << (loaded ? "leonida.toml caricato" : "default") << "\n"
                  << "API: " << (cfg.api == GfxApi::Vulkan ? "Vulkan" : "D3D12") << "\n"
                  << "Risoluzione: " << cfg.display.width << "x" << cfg.display.height << "\n"
                  << "FPS cap: " << (cfg.display.fpsCap ? std::to_string(cfg.display.fpsCap) : "sbloccato") << "\n";
        return 0;
    }

    if (argc > 1 && std::strcmp(argv[1], "--fov") == 0) {
        const float aspects[] = {16.f / 9.f, 21.f / 9.f, 32.f / 9.f};
        const char* names[] = {"16:9", "21:9", "32:9"};
        for (int i = 0; i < 3; ++i)
            std::printf("%s -> FOV orizzontale %.1f\n", names[i], horPlusFov(cfg.baseFovDegrees, aspects[i]));
        return 0;
    }

    auto backend = createBackend(cfg.api);
    if (!backend) {
        std::cout << "Nessun backend grafico ancora implementato.\n"
                     "Usa --info o --fov.\n";
        return 1;
    }
    return 0;
}
