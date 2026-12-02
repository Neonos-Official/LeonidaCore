#pragma once
#include <chrono>
#include <cmath>
#include <thread>

namespace leonida {

constexpr float kPi = 3.14159265358979f;

// Converte un FOV orizzontale tarato su 16:9 nel FOV orizzontale
// corretto per un'altra proporzione (Hor+), mantenendo costante il FOV verticale.
inline float horPlusFov(float baseHorizontalDeg, float aspect) {
    const float baseAspect = 16.0f / 9.0f;
    float h = baseHorizontalDeg * kPi / 180.0f;
    float v = 2.0f * std::atan(std::tan(h / 2.0f) / baseAspect);
    float newH = 2.0f * std::atan(std::tan(v / 2.0f) * aspect);
    return newH * 180.0f / kPi;
}

// Limitatore di frame semplice (0 = illimitato).
class FrameLimiter {
public:
    explicit FrameLimiter(unsigned fps) { setCap(fps); }
    void setCap(unsigned fps) {
        interval_ = fps ? std::chrono::nanoseconds(1'000'000'000ull / fps)
                        : std::chrono::nanoseconds(0);
    }
    void wait() {
        using clock = std::chrono::steady_clock;
        if (interval_.count() == 0) { last_ = clock::now(); return; }
        auto target = last_ + interval_;
        auto now = clock::now();
        if (now < target) {
            std::this_thread::sleep_until(target - std::chrono::microseconds(500));
            while (clock::now() < target) { /* spin breve per precisione */ }
        }
        last_ = clock::now();
    }
private:
    std::chrono::nanoseconds interval_{0};
    std::chrono::steady_clock::time_point last_ = std::chrono::steady_clock::now();
};

} // namespace leonida
