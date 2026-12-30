#pragma once

#include "modules/Module.hpp"
#include "ui/Theme.hpp"
#include <cstdio>

namespace aetherium {

class SaturationModule final : public Module {
public:
    SaturationModule() : Module("saturation", "Saturation", "Status", ImVec2(640.0f, 640.0f)) {}

    void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float dt) override {
        smoothSat_ = anim::ExpLerp(smoothSat_, data.saturation, 10.0f, dt);

        char buf[64];
        std::snprintf(buf, sizeof(buf), "Sat %.1f  Exh %.1f", smoothSat_, data.exhaustion);

        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        const ImVec2 size(184.0f * scale_, 36.0f * scale_);
        if (showBackground_) {
            ui::DrawObsidianCard(draw, pos_, ImVec2(pos_.x + size.x, pos_.y + size.y), theme, opacity_);
        }
        draw->AddText(ImVec2(pos_.x + 12.0f * scale_, pos_.y + 9.0f * scale_), IM_COL32(196, 181, 253, 255), buf);
        HandleHudDrag(size, editMode, snapGrid);
    }

private:
    float smoothSat_ = 5.0f;
};

} // namespace aetherium
