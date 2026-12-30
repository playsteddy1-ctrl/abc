#pragma once

#include "core/RingBuffer.hpp"
#include "modules/Module.hpp"
#include "ui/Theme.hpp"
#include <algorithm>

namespace aetherium {

class MouseStrokesModule final : public Module {
public:
    MouseStrokesModule() : Module("mouse_strokes", "Mouse Strokes", "Combat & Input", ImVec2(28.0f, 430.0f)) {}

    void OnTick(const FrameTelemetry& data, float /*dt*/) override {
        cursorOffset_.x = std::clamp(cursorOffset_.x + data.input.mouseDeltaX * 0.45f, -56.0f, 56.0f);
        cursorOffset_.y = std::clamp(cursorOffset_.y + data.input.mouseDeltaY * 0.45f, -34.0f, 34.0f);
        cursorOffset_ = anim::ExpLerp(cursorOffset_, ImVec2(0.0f, 0.0f), 4.5f, ImGui::GetIO().DeltaTime);
        trail_.Push({ cursorOffset_, ImGui::GetTime() });
    }

    void OnImGuiRender(const FrameTelemetry& /*data*/, const ThemeSettings& theme, bool editMode, int snapGrid, float /*dt*/) override {
        const ImVec2 size(144.0f * scale_, 92.0f * scale_);
        const ImVec2 center(pos_.x + size.x * 0.5f, pos_.y + size.y * 0.5f);
        ImDrawList* draw = ImGui::GetBackgroundDrawList();

        if (showBackground_) {
            ui::DrawObsidianCard(draw, pos_, ImVec2(pos_.x + size.x, pos_.y + size.y), theme, opacity_);
        }

        const double now = ImGui::GetTime();
        const ImVec4 violet = anim::HexToImVec4(theme.accentSecondary.c_str(), 1.0f);
        for (std::size_t i = 1; i < trail_.Size(); ++i) {
            const float age = static_cast<float>(now - trail_[i].time);
            const float alpha = std::clamp(1.0f - age * 2.2f, 0.0f, 1.0f);
            if (alpha <= 0.02f) continue;

            const ImVec2 p0(center.x + trail_[i - 1].offset.x * scale_, center.y + trail_[i - 1].offset.y * scale_);
            const ImVec2 p1(center.x + trail_[i].offset.x * scale_, center.y + trail_[i].offset.y * scale_);
            draw->AddLine(p0, p1, ImGui::ColorConvertFloat4ToU32(ImVec4(violet.x, violet.y, violet.z, alpha)), 2.5f * scale_);
        }

        HandleHudDrag(size, editMode, snapGrid);
    }

private:
    struct TrailPoint {
        ImVec2 offset{};
        double time = 0.0;
    };

    ImVec2 cursorOffset_{};
    RingBuffer<TrailPoint, 32> trail_;
};

} // namespace aetherium
