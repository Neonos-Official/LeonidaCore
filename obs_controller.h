#pragma once

#include <string>

namespace leonida::obs {

// Connects only to OBS WebSocket on localhost. Password is read from
// LEONIDA_OBS_PASSWORD and is never stored in the config file.
bool runRequest(const std::string& requestType, std::string& message);

} // namespace leonida::obs
