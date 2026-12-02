#include "obs_controller.h"

#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winhttp.h>
#include <bcrypt.h>

namespace leonida::obs {
namespace {

class WinHandle {
public:
    explicit WinHandle(HANDLE value = nullptr) : value_(value) {}
    ~WinHandle() { if (value_ && value_ != INVALID_HANDLE_VALUE) CloseHandle(value_); }
    WinHandle(const WinHandle&) = delete;
    WinHandle& operator=(const WinHandle&) = delete;
    HANDLE get() const { return value_; }
private:
    HANDLE value_;
};

class InternetHandle {
public:
    explicit InternetHandle(HINTERNET value = nullptr) : value_(value) {}
    ~InternetHandle() { if (value_) WinHttpCloseHandle(value_); }
    InternetHandle(const InternetHandle&) = delete;
    InternetHandle& operator=(const InternetHandle&) = delete;
    HINTERNET get() const { return value_; }
private:
    HINTERNET value_;
};

std::string jsonString(const std::string& json, const std::string& key) {
    const std::string needle = "\"" + key + "\"";
    auto at = json.find(needle);
    if (at == std::string::npos) return {};
    at = json.find(':', at + needle.size());
    if (at == std::string::npos) return {};
    at = json.find('"', at + 1);
    if (at == std::string::npos) return {};
    std::string result;
    for (++at; at < json.size(); ++at) {
        if (json[at] == '"') return result;
        if (json[at] == '\\' && at + 1 < json.size()) ++at;
        result.push_back(json[at]);
    }
    return {};
}

std::string base64(const std::vector<unsigned char>& bytes) {
    static constexpr char alphabet[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    for (size_t i = 0; i < bytes.size(); i += 3) {
        const unsigned int a = bytes[i];
        const unsigned int b = i + 1 < bytes.size() ? bytes[i + 1] : 0;
        const unsigned int c = i + 2 < bytes.size() ? bytes[i + 2] : 0;
        const unsigned int n = (a << 16) | (b << 8) | c;
        out.push_back(alphabet[(n >> 18) & 63]);
        out.push_back(alphabet[(n >> 12) & 63]);
        out.push_back(i + 1 < bytes.size() ? alphabet[(n >> 6) & 63] : '=');
        out.push_back(i + 2 < bytes.size() ? alphabet[n & 63] : '=');
    }
    return out;
}

bool sha256Base64(const std::string& input, std::string& output) {
    BCRYPT_ALG_HANDLE algorithm = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    DWORD objectSize = 0, bytes = 0;
    std::vector<unsigned char> object, digest(32);
    bool ok = false;
    if (BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0) < 0)
        return false;
    if (BCryptGetProperty(algorithm, BCRYPT_OBJECT_LENGTH,
            reinterpret_cast<PUCHAR>(&objectSize), sizeof(objectSize), &bytes, 0) >= 0) {
        object.resize(objectSize);
        if (BCryptCreateHash(algorithm, &hash, object.data(), objectSize, nullptr, 0, 0) >= 0 &&
            BCryptHashData(hash, reinterpret_cast<PUCHAR>(const_cast<char*>(input.data())),
                           static_cast<ULONG>(input.size()), 0) >= 0 &&
            BCryptFinishHash(hash, digest.data(), static_cast<ULONG>(digest.size()), 0) >= 0) {
            output = base64(digest);
            ok = true;
        }
    }
    if (hash) BCryptDestroyHash(hash);
    BCryptCloseAlgorithmProvider(algorithm, 0);
    return ok;
}

bool sendText(HINTERNET socket, const std::string& text) {
    return WinHttpWebSocketSend(socket, WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE,
        const_cast<char*>(text.data()), static_cast<DWORD>(text.size())) == NO_ERROR;
}

bool receiveText(HINTERNET socket, std::string& text) {
    text.clear();
    char buffer[4096];
    for (;;) {
        DWORD received = 0;
        WINHTTP_WEB_SOCKET_BUFFER_TYPE type{};
        if (WinHttpWebSocketReceive(socket, buffer, sizeof(buffer), &received, &type) != NO_ERROR)
            return false;
        if (type == WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE) return false;
        text.append(buffer, received);
        if (type == WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE) return true;
    }
}

bool receiveOp(HINTERNET socket, int wantedOp, std::string& result) {
    for (int attempts = 0; attempts < 12; ++attempts) {
        std::string message;
        if (!receiveText(socket, message)) return false;
        const auto op = message.find("\"op\"");
        if (op == std::string::npos) continue;
        const auto colon = message.find(':', op);
        if (colon == std::string::npos) continue;
        try {
            if (std::stoi(message.substr(colon + 1)) == wantedOp) {
                result = std::move(message);
                return true;
            }
        } catch (...) { }
    }
    return false;
}

bool request(HINTERNET socket, const std::string& requestType,
             const std::string& requestId, std::string& response) {
    const std::string payload = "{\"op\":6,\"d\":{\"requestType\":\"" + requestType +
        "\",\"requestId\":\"" + requestId + "\"}}";
    if (!sendText(socket, payload)) return false;
    for (int attempts = 0; attempts < 12; ++attempts) {
        std::string message;
        if (!receiveText(socket, message)) return false;
        if (message.find("\"op\":7") == std::string::npos &&
            message.find("\"op\" : 7") == std::string::npos) continue;
        if (message.find(requestId) == std::string::npos) continue;
        response = std::move(message);
        return response.find("\"result\":true") != std::string::npos ||
               response.find("\"result\": true") != std::string::npos;
    }
    return false;
}

} // namespace

bool runRequest(const std::string& requestType, std::string& message) {
    const char* password = std::getenv("LEONIDA_OBS_PASSWORD");
    InternetHandle session(WinHttpOpen(L"LeonidaCore/0.2", WINHTTP_ACCESS_TYPE_NO_PROXY,
        WINHTTP_NO ಪ್ರoxy_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session.get()) { message = "WinHTTP session could not be opened."; return false; }
    WinHttpSetTimeouts(session.get(), 3000, 3000, 3000, 5000);

    InternetHandle connection(WinHttpConnect(session.get(), L"127.0.0.1", 4455, 0));
    if (!connection.get()) { message = "Cannot connect to OBS at 127.0.0.1:4455."; return false; }
    InternetHandle requestHandle(WinHttpOpenRequest(connection.get(), L"GET", L"/", nullptr,
        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0));
    if (!requestHandle.get()) { message = "Could not create OBS WebSocket request."; return false; }
    DWORD upgrade = WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET;
    if (!WinHttpSetOption(requestHandle.get(), WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET,
                          &upgrade, sizeof(upgrade)) ||
        !WinHttpSendRequest(requestHandle.get(), WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                            WINHTTP_NO_REQUEST_DATA, 0, 0, 0) ||
        !WinHttpReceiveResponse(requestHandle.get(), nullptr)) {
        message = "OBS WebSocket handshake failed. Enable the OBS WebSocket server (port 4455).";
        return false;
    }
    InternetHandle socket(WinHttpWebSocketCompleteUpgrade(requestHandle.get(), 0));
    if (!socket.get()) { message = "OBS WebSocket upgrade failed."; return false; }

    std::string hello;
    if (!receiveOp(socket.get(), 0, hello)) { message = "No OBS WebSocket hello received."; return false; }
    std::string identify = "{\"op\":1,\"d\":{\"rpcVersion\":1}}";
    if (hello.find("\"authentication\"") != std::string::npos) {
        if (!password || !*password) {
            message = "OBS requires a password. Set LEONIDA_OBS_PASSWORD in this terminal.";
            return false;
        }
        const std::string salt = jsonString(hello, "salt");
        const std::string challenge = jsonString(hello, "challenge");
        std::string secret, authentication;
        if (salt.empty() || challenge.empty() ||
            !sha256Base64(std::string(password) + salt, secret) ||
            !sha256Base64(secret + challenge, authentication)) {
            message = "Could not create OBS WebSocket authentication response.";
            return false;
        }
        identify = "{\"op\":1,\"d\":{\"rpcVersion\":1,\"authentication\":\"" +
            authentication + "\"}}";
    }
    if (!sendText(socket.get(), identify)) { message = "Could not identify to OBS."; return false; }
    std::string identified;
    if (!receiveOp(socket.get(), 2, identified)) {
        message = "OBS did not accept the WebSocket session. Check the password and OBS version.";
        return false;
    }
    const bool ok = request(socket.get(), requestType, "leonida-1", message);
    WinHttpWebSocketClose(socket.get(), WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS, nullptr, 0);
    if (!ok) {
        if (message.empty()) message = "OBS request failed: " + requestType;
        else message = "OBS rejected " + requestType + ": " + message;
        return false;
    }
    message = "OBS request succeeded: " + requestType;
    return true;
}

} // namespace leonida::obs
#else
namespace leonida::obs {
bool runRequest(const std::string&, std::string& message) {
    message = "OBS WebSocket control is currently implemented for Windows only.";
    return false;
}
} // namespace leonida::obs
#endif
