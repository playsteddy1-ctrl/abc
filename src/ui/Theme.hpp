#pragma once

#include "core/ConfigManager.hpp"
#include <imgui.h>

namespace aetherium::ui {

void LoadFonts(ImGuiIO& io);
void ApplyDefaultTheme();
void ApplyTheme(const ThemeSettings& settings);
void DrawObsidianCard(ImDrawList* draw, const ImVec2& min, const ImVec2& max, const ThemeSettings& theme, float alphaScale = 1.0f);

} // namespace aetherium::ui
