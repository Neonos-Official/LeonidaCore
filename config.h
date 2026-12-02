#pragma once
#include <string>
#include "gfx_backend.h"

namespace leonida {

struct Config {
    GfxApi api = GfxApi::Vulkan;
    DisplayConfig display;
    float baseFovDegrees = 60.0f; // FOV verticale di riferimento a 16:9
};

// Carica un file semplice "chiave = valore" (stile TOML minimale).
// Ritorna false se il file non esiste; i valori mancanti restano di default.
bool loadConfig(const std::string& path, Config& out);

} // namespace leonida
