#pragma once
#include <cstdint>
#include <memory>
#include <string>

namespace leonida {

enum class GfxApi { Vulkan, D3D12 };

struct DisplayConfig {
    uint32_t width = 1920;
    uint32_t height = 1080;
    bool     unlockFramerate = true;
    uint32_t fpsCap = 0;          // 0 = nessun limite
    bool     ultrawideFix = true; // correzione FOV/HUD
};

class IGfxBackend {
public:
    virtual ~IGfxBackend() = default;
    virtual bool init(const DisplayConfig& cfg) = 0;
    virtual void beginFrame() = 0;
    virtual void endFrame() = 0;
    virtual void shutdown() = 0;
    virtual std::string name() const = 0;
};

std::unique_ptr<IGfxBackend> createBackend(GfxApi api);

} // namespace leonida
