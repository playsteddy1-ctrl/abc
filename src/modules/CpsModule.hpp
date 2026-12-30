#pragma once

#include "core/RingBuffer.hpp"
#include "modules/Module.hpp"
#include "ui/Theme.hpp"
#include <cstdio>

namespace aetherium {

class CpsModule final : public Module {
public:
    CpsModule() : Module("cps", "CPS", "Combat & Input", ImVec2(28.0f, 84.0f)) {}

    void OnTick(const FrameTelemetry& data, float /*dt*/) override {
        const double now = ImGui::GetTime();
        if (data.input.mouseLeft && !prevLeft_) leftClicks_.Push(now);
        if (data.input.mouseRight && !prevRight_) rightClicks_.Push(now);
        prevLeft_ = data.input.mouseLeft;
        prevRight_ = data.input.mouseRight;
    }

    void OnImGuiRender(const FrameTelemetry& /*data*/, const ThemeSettings& theme, bool editMode, int snapGrid, float /*dt*/) override {
        const double now = ImGui::GetTime();
        const int lmb = CountRecent(leftClicks_, now);
        const int rmb = CountRecent(rightClicks_, now);

        char buf[64];
        std::snprintf(buf, sizeof(buf), "%d | %d CPS", lmb, rmb);

        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        const ImVec2 ts = ImGui::CalcTextSize(buf);
        const ImVec2 pad(12.0f * scale_, 8.0f * scale_);
        const ImVec2 size(ts.x + pad.x * 2.0f, ts.y + pad.y * 2.0f);

        if (showBackground_) {
            ui::DrawObsidianCard(draw, pos_, ImVec2(pos_.x + size.x, pos_.y + size.y), theme, opacity_);
        }
        draw->AddText(ImVec2(pos_.x + pad.x, pos_.y + pad.y), IM_COL32(241, 245, 249, 255), buf);
        HandleHudDrag(size, editMode, snapGrid);
    }

private:
    static int CountRecent(const RingBuffer<double, 64>& queue, double now) noexcept {
        int count = 0;
        for (std::size_t i = 0; i < queue.Size(); ++i) {
            if (now - queue[i] <= 1.0) ++count;
        }
        return count;
    }

    RingBuffer<double, 64> leftClicks_;
    RingBuffer<double, 64> rightClicks_;
    bool prevLeft_ = false;
    bool prevRight_ = false;
};

} // namespace aetherium
