#pragma once

#include "modules/Module.hpp"
#include "ui/Theme.hpp"
#include <cstdio>

namespace aetherium {

class ListPlayersModule final : public Module {
public:
    ListPlayersModule() : Module("list_players", "List Players", "World & UI", ImVec2(1016.0f, 32.0f)) {}

    void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float /*dt*/) override {
        const float w = 232.0f * scale_;
        const float rowH = 24.0f * scale_;
        const ImVec2 size(w, 28.0f * scale_ + data.players.size() * rowH);
        ImDrawList* draw = ImGui::GetBackgroundDrawList();

        if (showBackground_) {
            ui::DrawObsidianCard(draw, pos_, ImVec2(pos_.x + size.x, pos_.y + size.y), theme, opacity_);
        }

        draw->AddText(ImVec2(pos_.x + 12.0f * scale_, pos_.y + 8.0f * scale_), IM_COL32(148, 163, 184, 255), "Players");
        for (std::size_t i = 0; i < data.players.size(); ++i) {
            const auto& p = data.players[i];
            const float y = pos_.y + 28.0f * scale_ + i * rowH;
            draw->AddText(ImVec2(pos_.x + 12.0f * scale_, y), IM_COL32(241, 245, 249, 255), p.name.c_str());

            char pingBuf[16];
            std::snprintf(pingBuf, sizeof(pingBuf), "%dms", p.pingMs);
            const ImVec2 ps = ImGui::CalcTextSize(pingBuf);
            draw->AddText(ImVec2(pos_.x + w - ps.x - 12.0f * scale_, y), IM_COL32(148, 163, 184, 255), pingBuf);
        }

        HandleHudDrag(size, editMode, snapGrid);
    }
};

} // namespace aetherium
