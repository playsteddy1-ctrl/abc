#pragma once

#include <algorithm>
#include <cmath>
#include <imgui.h>

namespace aetherium::anim {

// Frame-rate independent exponential smoothing matching the studio preview.
inline float ExpLerp(float current, float target, float speed, float dt) noexcept {
    const float clampedDt = std::clamp(dt, 0.0f, 0.1f);
    const float factor = 1.0f - std::exp(-speed * clampedDt);
    return current + (target - current) * factor;
}

inline ImVec2 ExpLerp(const ImVec2& current, const ImVec2& target, float speed, float dt) noexcept {
    return ImVec2(
        ExpLerp(current.x, target.x, speed, dt),
        ExpLerp(current.y, target.y, speed, dt)
    );
}

inline ImVec4 ExpLerp(const ImVec4& current, const ImVec4& target, float speed, float dt) noexcept {
    return ImVec4(
        ExpLerp(current.x, target.x, speed, dt),
        ExpLerp(current.y, target.y, speed, dt),
        ExpLerp(current.z, target.z, speed, dt),
        ExpLerp(current.w, target.w, speed, dt)
    );
}

inline float SnapValue(float value, float gridSize) noexcept {
    if (gridSize <= 0.0f) return value;
    return std::round(value / gridSize) * gridSize;
}

inline ImVec4 HexToImVec4(const char* hex, float alpha = 1.0f) noexcept {
    if (!hex || hex[0] != '#') return ImVec4(0.31f, 0.49f, 1.0f, alpha);
    unsigned int rgb = 0;
    for (int i = 1; i <= 6 && hex[i] != '\0'; ++i) {
        const char c = hex[i];
        unsigned int d = 0;
        if (c >= '0' && c <= '9') d = static_cast<unsigned int>(c - '0');
        else if (c >= 'a' && c <= 'f') d = static_cast<unsigned int>(10 + c - 'a');
        else if (c >= 'A' && c <= 'F') d = static_cast<unsigned int>(10 + c - 'A');
        rgb = (rgb << 4) | d;
    }
    return ImVec4(
        static_cast<float>((rgb >> 16) & 0xFF) / 255.0f,
        static_cast<float>((rgb >> 8) & 0xFF) / 255.0f,
        static_cast<float>(rgb & 0xFF) / 255.0f,
        alpha
    );
}

} // namespace aetherium::anim
