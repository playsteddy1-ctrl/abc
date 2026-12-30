#pragma once

#include "modules/Module.hpp"
#include "ui/Theme.hpp"

namespace aetherium {

class MovableChatModule final : public Module {
public:
    MovableChatModule() : Module("movable_chat", "Movable Chat", "World & UI", ImVec2(28.0f, 548.0f)) {}

    void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float /*dt*/) override {
        const float w = 320.0f * scale_;
        const float rowH = 22.0f * scale_;
        const ImVec2 size(w, 20.0f * scale_ + data.chat.size() * rowH);
        ImDrawList* draw = ImGui::GetBackgroundDrawList();

        if (showBackground_) {
            ui::DrawObsidianCard(draw, pos_, ImVec2(pos_.x + size.x, pos_.y + size.y), theme, opacity_);
        }

        for (std::size_t i = 0; i < data.chat.size(); ++i) {
            const auto& msg = data.chat[i];
            const float y = pos_.y + 10.0f * scale_ + i * rowH;
            const std::string line = msg.timestamp + "  " + msg.sender + ": " + msg.text;
            draw->AddText(ImVec2(pos_.x + 12.0f * scale_, y), IM_COL32(226, 232, 240, 255), line.c_str());
        }

        HandleHudDrag(size, editMode, snapGrid);
    }
};

} // namespace aetherium
