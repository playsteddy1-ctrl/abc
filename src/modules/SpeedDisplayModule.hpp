#pragma once

#include "modules/Module.hpp"
#include "ui/Theme.hpp"
#include <cmath>
#include <cstdio>

namespace aetherium {

class SpeedDisplayModule final : public Module {
public:
    SpeedDisplayModule() : Module("speed_display", "Speed Display", "Metrics", ImVec2(28.0f, 136.0f)) {}

    void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float dt) override {
        const float bps = std::hypot(data.velocityX, data.velocityZ) * 20.0f;
        smoothedBps_ = anim::ExpLerp(smoothedBps_, bps, 12.0f, dt);

        char buf[48];
        std::snprintf(buf, sizeof(buf), "%.2f BPS", smoothedBps_);

        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        const ImVec2 ts = ImGui::CalcTextSize(buf);
        const ImVec2 size(ts.x + 24.0f * scale_, ts.y + 16.0f * scale_);

        if (showBackground_) {
            ui::DrawObsidianCard(draw, pos_, ImVec2(pos_.x + size.x, pos_.y + size.y), theme, opacity_);
        }
        draw->AddText(ImVec2(pos_.x + 12.0f * scale_, pos_.y + 8.0f * scale_), IM_COL32(241, 245, 249, 255), buf);
        HandleHudDrag(size, editMode, snapGrid);
    }

private:
    float smoothedBps_ = 0.0f;
};

} // namespace aetherium
