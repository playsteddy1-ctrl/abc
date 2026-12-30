#pragma once

#include "modules/Module.hpp"

namespace aetherium {

struct PerformanceProfile {
    bool entityCulling = true;
    float cullDistance = 64.0f;
    int particleBudget = 1; // 0: All, 1: Reduced, 2: Minimal, 3: Off
    bool vsyncOverride = false;
    int uiTickThrottle = 1;
};

class FpsBoostModule final : public Module {
public:
    FpsBoostModule() : Module("fps_boost", "FPS Boost", "Performance", ImVec2(0.0f, 0.0f)) {
        showBackground_ = false;
    }

    [[nodiscard]] const PerformanceProfile& GetProfile() const noexcept { return profile_; }

    void OnImGuiRender(const FrameTelemetry& /*data*/, const ThemeSettings& /*theme*/, bool /*editMode*/, int /*snapGrid*/, float /*dt*/) override {
        // Non-visual module: exposes culling & throttling parameters cleanly
        // without DX12 swapchain frame-duplication that breaks D3DMetal.
    }

    void RenderSettingsUI() override {
        ImGui::Checkbox("Entity & Block Entity Culling", &profile_.entityCulling);
        ImGui::SliderFloat("Cull Distance (m)", &profile_.cullDistance, 16.0f, 128.0f, "%.0f m");
        const char* modes[] = { "All", "Reduced", "Minimal", "Off" };
        ImGui::Combo("Particle Limit", &profile_.particleBudget, modes, 4);
        ImGui::Checkbox("VSync Override", &profile_.vsyncOverride);
        ImGui::SliderInt("UI Tick Throttle", &profile_.uiTickThrottle, 1, 4, "%dx");
    }

    nlohmann::json Serialize() const override {
        auto j = Module::Serialize();
        j["entityCulling"] = profile_.entityCulling;
        j["cullDistance"] = profile_.cullDistance;
        j["particleBudget"] = profile_.particleBudget;
        j["vsyncOverride"] = profile_.vsyncOverride;
        j["uiTickThrottle"] = profile_.uiTickThrottle;
        return j;
    }

    void Deserialize(const nlohmann::json& j) override {
        Module::Deserialize(j);
        profile_.entityCulling = j.value("entityCulling", profile_.entityCulling);
        profile_.cullDistance = j.value("cullDistance", profile_.cullDistance);
        profile_.particleBudget = j.value("particleBudget", profile_.particleBudget);
        profile_.vsyncOverride = j.value("vsyncOverride", profile_.vsyncOverride);
        profile_.uiTickThrottle = j.value("uiTickThrottle", profile_.uiTickThrottle);
    }

private:
    PerformanceProfile profile_{};
};

} // namespace aetherium
