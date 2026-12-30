#pragma once

#include "modules/Module.hpp"
#include "ui/Theme.hpp"
#include <cstdio>

namespace aetherium {

class EntityCounterModule final : public Module {
public:
    EntityCounterModule() : Module("entity_counter", "Entity Counter", "Metrics", ImVec2(196.0f, 84.0f)) {}

    void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float /*dt*/) override {
        char buf[64];
        std::snprintf(buf, sizeof(buf), "Entities %d / %d", data.entitiesRendered, data.entitiesTotal);

        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        const ImVec2 ts = ImGui::CalcTextSize(buf);
        const ImVec2 size(ts.x + 24.0f * scale_, ts.y + 16.0f * scale_);

        if (showBackground_) {
            ui::DrawObsidianCard(draw, pos_, ImVec2(pos_.x + size.x, pos_.y + size.y), theme, opacity_);
        }
        draw->AddText(ImVec2(pos_.x + 12.0f * scale_, pos_.y + 8.0f * scale_), IM_COL32(241, 245, 249, 255), buf);
        HandleHudDrag(size, editMode, snapGrid);
    }
};

} // namespace aetherium
