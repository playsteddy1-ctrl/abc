#pragma once

#include "modules/Module.hpp"
#include <algorithm>

namespace aetherium {

class CustomCrosshairModule final : public Module {
public:
    CustomCrosshairModule() : Module("custom_crosshair", "Custom Crosshair", "World & UI", ImVec2(0.0f, 0.0f)) {
        showBackground_ = false;
    }

    void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& /*theme*/, bool /*editMode*/, int /*snapGrid*/, float dt) override {
        const float targetSpread = (data.input.mouseLeft || data.input.mouseRight) ? 5.0f : 0.0f;
        spread_ = anim::ExpLerp(spread_, targetSpread, 18.0f, dt);

        const ImVec2 center = ImGui::GetMainViewport()->GetCenter();
        const float g = (gap_ + spread_) * scale_;
        const float l = length_ * scale_;
        const float t = thickness_ * scale_;
        ImDrawList* draw = ImGui::GetBackgroundDrawList();

        const ImU32 outline = IM_COL32(7, 10, 18, 220);
        const ImU32 color = IM_COL32(226, 232, 240, 255);

        auto drawSeg = [&](ImVec2 a, ImVec2 b) {
            draw->AddLine(a, b, outline, t + 2.0f);
            draw->AddLine(a, b, color, t);
        };

        drawSeg(ImVec2(center.x - g - l, center.y), ImVec2(center.x - g, center.y));
        drawSeg(ImVec2(center.x + g, center.y), ImVec2(center.x + g + l, center.y));
        drawSeg(ImVec2(center.x, center.y - g - l), ImVec2(center.x, center.y - g));
        drawSeg(ImVec2(center.x, center.y + g), ImVec2(center.x, center.y + g + l));
        if (centerDot_) {
            draw->AddCircleFilled(center, std::max(1.2f, t * 0.65f), color);
        }
    }

private:
    float gap_ = 4.0f;
    float length_ = 8.0f;
    float thickness_ = 2.0f;
    float spread_ = 0.0f;
    bool centerDot_ = true;
};

} // namespace aetherium
