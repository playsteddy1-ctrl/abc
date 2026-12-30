#include "ui/ClickGUI.hpp"
#include "core/Animation.hpp"
#include "ui/Theme.hpp"

#include <imgui.h>
#include <cstring>

namespace aetherium::ui {

void ClickGUI::Render(ModuleManager& modules, ThemeSettings& theme, ConfigManager& config, int& snapGrid, float dt) {
    alpha_ = anim::ExpLerp(alpha_, open_ ? 1.0f : 0.0f, theme.animationSpeed, dt);
    if (alpha_ < 0.01f) return;

    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, alpha_);
    ImGui::SetNextWindowSize(ImVec2(640.0f, 440.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_FirstUseEver, ImVec2(0.5f, 0.5f));

    if (ImGui::Begin("Aetherium HUD Studio", &open_, ImGuiWindowFlags_NoCollapse)) {
        ImGui::InputTextWithHint("##search", "Filter 13 HUD modules...", search_, sizeof(search_));
        ImGui::SameLine();
        if (ImGui::Button("Save JSON")) {
            config.Save(modules, theme, "Insert", snapGrid);
        }
        ImGui::SameLine();
        if (ImGui::Button("Reload")) {
            std::string menuKey = "Insert";
            config.Load(modules, theme, menuKey, snapGrid);
            ApplyTheme(theme);
        }

        ImGui::Separator();

        // Module list with toggles and inline settings
        ImGui::BeginChild("ModulesScroll", ImVec2(0.0f, -34.0f), false);
        for (const auto& mod : modules.GetAll()) {
            if (search_[0] != '\0' && !strstr(mod->GetName().c_str(), search_)) {
                continue;
            }
            ImGui::PushID(mod->GetId().c_str());
            bool enabled = mod->IsEnabled();
            if (ImGui::Checkbox(mod->GetName().c_str(), &enabled)) {
                mod->SetEnabled(enabled);
            }
            ImGui::SameLine(220.0f);
            ImGui::TextDisabled("%s", mod->GetCategory().c_str());
            ImGui::SameLine(340.0f);
            ImGui::SetNextItemWidth(130.0f);
            float scale = mod->GetScale();
            if (ImGui::SliderFloat("Scale", &scale, 0.7f, 1.6f, "%.2fx")) {
                mod->SetScale(scale);
            }
            mod->RenderSettingsUI();
            ImGui::Separator();
            ImGui::PopID();
        }
        ImGui::EndChild();

        ImGui::TextDisabled("Drag any HUD element on screen to reposition. Grid snap: %d px", snapGrid);
    }
    ImGui::End();
    ImGui::PopStyleVar();
}

} // namespace aetherium::ui
