#include "config.h"
#include <algorithm>
#include <fstream>
#include <sstream>

namespace leonida {

static std::string trim(const std::string& s) {
    auto b = s.find_first_not_of(" \t\r\n\"");
    auto e = s.find_last_not_of(" \t\r\n\"");
    return b == std::string::npos ? "" : s.substr(b, e - b + 1);
}

bool loadConfig(const std::string& path, Config& out) {
    std::ifstream f(path);
    if (!f) return false;
    std::string line;
    while (std::getline(f, line)) {
        auto hash = line.find('#');
        if (hash != std::string::npos) line = line.substr(0, hash);
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string k = trim(line.substr(0, eq));
        std::string v = trim(line.substr(eq + 1));
        try {
            if (k == "api") out.api = (v == "d3d12") ? GfxApi::D3D12 : GfxApi::Vulkan;
            else if (k == "width") out.display.width = std::stoul(v);
            else if (k == "height") out.display.height = std::stoul(v);
            else if (k == "unlock_framerate") out.display.unlockFramerate = (v == "true");
            else if (k == "fps_cap") out.display.fpsCap = std::stoul(v);
            else if (k == "ultrawide_fix") out.display.ultrawideFix = (v == "true");
            else if (k == "base_fov") out.baseFovDegrees = std::stof(v);
        } catch (...) { /* valore non valido: ignora, tieni il default */ }
    }
    return true;
}

} // namespace leonida
