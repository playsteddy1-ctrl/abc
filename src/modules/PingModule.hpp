#pragma once

#include "modules/Module.hpp"
#include "ui/Theme.hpp"
#include <cstdio>

namespace aetherium {

class PingModule final : public Module {
public:
    PingModule() : Module("ping", "Ping", "Metrics", ImVec2(196.0f, 32.0f)) {}

    void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float /*dt*/) override {
        char buf[48];
        std::snprintf(buf, sizeof(buf), "Ping %d ms", data.pingMs);

        ImU32 accent = IM_COL32(52, 211, 153, 255);
        if (data.pingMs > 110) accent = IM_COL32(251, 113, 133, 255);
        else if (data.pingMs > 60) accent = IM_COL32(251, 191, 36, 255);

        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        const ImVec2 ts = ImGui::CalcTextSize(buf);
        const ImVec2 size(ts.x + 28.0f * scale_, ts.y + 16.0f * scale_);

        if (showBackground_) {
            ui::DrawObsidianCard(draw, pos_, ImVec2(pos_.x + size.x, pos_.y + size.y), theme, opacity_);
        }
        draw->AddText(ImVec2(pos_.x + 12.0f * scale_, pos_.y + 8.0f * scale_), accent, buf);
        HandleHudDrag(size, editMode, snapGrid);
    }
};

} // namespace aetherium
