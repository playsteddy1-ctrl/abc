#pragma once

#include "modules/Module.hpp"
#include "ui/Theme.hpp"
#include <array>

namespace aetherium {

class KeystrokesModule final : public Module {
public:
    KeystrokesModule() : Module("keystrokes", "Keystrokes", "Combat & Input", ImVec2(28.0f, 220.0f)) {}

    void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float dt) override {
        const std::array<bool, 7> states = {
            data.input.keyW, data.input.keyA, data.input.keyS,
            data.input.keyD, data.input.keySpace, data.input.mouseLeft, data.input.mouseRight
        };
        for (std::size_t i = 0; i < states.size(); ++i) {
            pressBlend_[i] = anim::ExpLerp(pressBlend_[i], states[i] ? 1.0f : 0.0f, 16.0f, dt);
        }

        const float key = 42.0f * scale_;
        const float gap = 6.0f * scale_;
        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        const ImVec4 accent = anim::HexToImVec4(theme.accentPrimary.c_str(), 1.0f);

        auto drawKey = [&](const char* label, ImVec2 min, ImVec2 max, float blend) {
            const ImVec4 idle(0.05f, 0.07f, 0.13f, theme.glassOpacity);
            const ImVec4 active(accent.x, accent.y, accent.z, 0.88f);
            const ImVec4 bg(
                idle.x + (active.x - idle.x) * blend,
                idle.y + (active.y - idle.y) * blend,
                idle.z + (active.z - idle.z) * blend,
                idle.w + (active.w - idle.w) * blend
            );
            draw->AddRectFilled(min, max, ImGui::ColorConvertFloat4ToU32(bg), 8.0f * scale_);
            draw->AddRect(min, max, IM_COL32(148, 163, 184, 38), 8.0f * scale_);
            const ImVec2 ts = ImGui::CalcTextSize(label);
            draw->AddText(
                ImVec2((min.x + max.x - ts.x) * 0.5f, (min.y + max.y - ts.y) * 0.5f),
                IM_COL32(241, 245, 249, 255),
                label
            );
        };

        drawKey("W", ImVec2(pos_.x + key + gap, pos_.y), ImVec2(pos_.x + key * 2 + gap, pos_.y + key), pressBlend_[0]);
        drawKey("A", ImVec2(pos_.x, pos_.y + key + gap), ImVec2(pos_.x + key, pos_.y + key * 2 + gap), pressBlend_[1]);
        drawKey("S", ImVec2(pos_.x + key + gap, pos_.y + key + gap), ImVec2(pos_.x + key * 2 + gap, pos_.y + key * 2 + gap), pressBlend_[2]);
        drawKey("D", ImVec2(pos_.x + (key + gap) * 2, pos_.y + key + gap), ImVec2(pos_.x + key * 3 + gap * 2, pos_.y + key * 2 + gap), pressBlend_[3]);

        const float fullW = key * 3 + gap * 2;
        drawKey("SPACE", ImVec2(pos_.x, pos_.y + (key + gap) * 2), ImVec2(pos_.x + fullW, pos_.y + (key + gap) * 2 + 28.0f * scale_), pressBlend_[4]);

        const float mbW = (fullW - gap) * 0.5f;
        const float mbY = pos_.y + (key + gap) * 2 + 34.0f * scale_;
        drawKey("LMB", ImVec2(pos_.x, mbY), ImVec2(pos_.x + mbW, mbY + 34.0f * scale_), pressBlend_[5]);
        drawKey("RMB", ImVec2(pos_.x + mbW + gap, mbY), ImVec2(pos_.x + fullW, mbY + 34.0f * scale_), pressBlend_[6]);

        HandleHudDrag(ImVec2(fullW, mbY - pos_.y + 34.0f * scale_), editMode, snapGrid);
    }

private:
    std::array<float, 7> pressBlend_{};
};

} // namespace aetherium
