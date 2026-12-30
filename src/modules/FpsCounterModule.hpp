#pragma once

#include "modules/Module.hpp"
#include "ui/Theme.hpp"
#include <cstdio>

namespace aetherium {

class FpsCounterModule final : public Module {
public:
    FpsCounterModule() : Module("fps_counter", "FPS Counter", "Metrics", ImVec2(28.0f, 32.0f)) {}

    void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float dt) override {
        smoothedFps_ = anim::ExpLerp(smoothedFps_, data.fps, smoothing_, dt);

        char buf[64];
        if (showFrameTime_) {
            std::snprintf(buf, sizeof(buf), "%s%.0f%s  %.1f ms", prefix_.c_str(), smoothedFps_, suffix_.c_str(), data.frameTimeMs);
        } else {
            std::snprintf(buf, sizeof(buf), "%s%.0f%s", prefix_.c_str(), smoothedFps_, suffix_.c_str());
        }

        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        const ImVec2 textSize = ImGui::CalcTextSize(buf);
        const ImVec2 pad(12.0f * scale_, 8.0f * scale_);
        const ImVec2 boxSize(textSize.x + pad.x * 2.0f, textSize.y + pad.y * 2.0f);

        if (showBackground_) {
            ui::DrawObsidianCard(draw, pos_, ImVec2(pos_.x + boxSize.x, pos_.y + boxSize.y), theme, opacity_);
        }
        draw->AddText(ImVec2(pos_.x + pad.x, pos_.y + pad.y), IM_COL32(241, 245, 249, 255), buf);
        HandleHudDrag(boxSize, editMode, snapGrid);
    }

private:
    float smoothedFps_ = 60.0f;
    float smoothing_ = 10.0f;
    bool showFrameTime_ = true;
    std::string prefix_;
    std::string suffix_ = " FPS";
};

} // namespace aetherium
