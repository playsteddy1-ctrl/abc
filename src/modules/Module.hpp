#pragma once

#include "core/Animation.hpp"
#include "core/ConfigManager.hpp"
#include "data/IGameDataProvider.hpp"
#include <imgui.h>
#include <nlohmann/json.hpp>
#include <string>

namespace aetherium {

class Module {
public:
    Module(std::string id, std::string name, std::string category, ImVec2 defaultPos, bool enabled = true)
        : id_(std::move(id)), name_(std::move(name)), category_(std::move(category)), pos_(defaultPos), enabled_(enabled) {}

    virtual ~Module() = default;

    virtual void OnEnable() {}
    virtual void OnDisable() {}
    virtual void OnTick(const FrameTelemetry& /*data*/, float /*dt*/) {}
    virtual void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float dt) = 0;
    virtual void RenderSettingsUI() {}

    [[nodiscard]] const std::string& GetId() const noexcept { return id_; }
    [[nodiscard]] const std::string& GetName() const noexcept { return name_; }
    [[nodiscard]] const std::string& GetCategory() const noexcept { return category_; }
    [[nodiscard]] bool IsEnabled() const noexcept { return enabled_; }
    [[nodiscard]] float GetScale() const noexcept { return scale_; }
    [[nodiscard]] ImVec2 GetPosition() const noexcept { return pos_; }

    void SetEnabled(bool value) {
        if (enabled_ == value) return;
        enabled_ = value;
        if (enabled_) OnEnable();
        else OnDisable();
    }

    void SetScale(float scale) noexcept { scale_ = scale; }
    void SetPosition(const ImVec2& pos) noexcept { pos_ = pos; }

    virtual nlohmann::json Serialize() const {
        return {
            { "enabled", enabled_ },
            { "posX", pos_.x },
            { "posY", pos_.y },
            { "scale", scale_ },
            { "opacity", opacity_ },
            { "showBackground", showBackground_ }
        };
    }

    virtual void Deserialize(const nlohmann::json& j) {
        SetEnabled(j.value("enabled", enabled_));
        pos_.x = j.value("posX", pos_.x);
        pos_.y = j.value("posY", pos_.y);
        scale_ = j.value("scale", scale_);
        opacity_ = j.value("opacity", opacity_);
        showBackground_ = j.value("showBackground", showBackground_);
    }

protected:
    void HandleHudDrag(const ImVec2& size, bool editMode, int snapGrid) {
        if (!editMode) return;
        ImGui::SetCursorScreenPos(pos_);
        ImGui::InvisibleButton((id_ + "_drag").c_str(), size);
        if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
            pos_.x += ImGui::GetIO().MouseDelta.x;
            pos_.y += ImGui::GetIO().MouseDelta.y;
        } else if (ImGui::IsItemDeactivated()) {
            pos_.x = anim::SnapValue(pos_.x, static_cast<float>(snapGrid));
            pos_.y = anim::SnapValue(pos_.y, static_cast<float>(snapGrid));
        }
    }

    std::string id_;
    std::string name_;
    std::string category_;
    ImVec2 pos_{ 24.0f, 24.0f };
    bool enabled_ = true;
    float scale_ = 1.0f;
    float opacity_ = 1.0f;
    bool showBackground_ = true;
};

} // namespace aetherium
