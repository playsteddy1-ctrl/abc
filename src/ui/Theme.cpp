#include "ui/Theme.hpp"
#include "core/Animation.hpp"

namespace aetherium::ui {

void LoadFonts(ImGuiIO& io) {
    ImFontConfig cfg{};
    cfg.OversampleH = 3;
    cfg.OversampleV = 2;
    cfg.PixelSnapH = true;

    // Falls back gracefully to ImGui default font if custom TTF files are absent.
    ImFont* primary = io.Fonts->AddFontFromFileTTF("assets/fonts/PlusJakartaSans-Medium.ttf", 16.0f, &cfg);
    if (!primary) {
        io.Fonts->AddFontDefault(&cfg);
    }
    io.Fonts->Build();
}

void ApplyDefaultTheme() {
    ThemeSettings defaults{};
    ApplyTheme(defaults);
}

void ApplyTheme(const ThemeSettings& settings) {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = settings.cornerRadius;
    style.ChildRounding = settings.cornerRadius;
    style.FrameRounding = 8.0f;
    style.GrabRounding = 8.0f;
    style.PopupRounding = settings.cornerRadius;
    style.ScrollbarRounding = 8.0f;
    style.WindowBorderSize = 1.0f;
    style.FrameBorderSize = 1.0f;
    style.WindowPadding = ImVec2(14.0f, 12.0f);
    style.FramePadding = ImVec2(10.0f, 6.0f);
    style.ItemSpacing = ImVec2(10.0f, 8.0f);

    const ImVec4 blue = anim::HexToImVec4(settings.accentPrimary.c_str(), 1.0f);
    const ImVec4 violet = anim::HexToImVec4(settings.accentSecondary.c_str(), 1.0f);

    auto& c = style.Colors;
    c[ImGuiCol_WindowBg] = ImVec4(0.05f, 0.07f, 0.13f, settings.glassOpacity);
    c[ImGuiCol_ChildBg] = ImVec4(0.06f, 0.09f, 0.16f, 0.55f);
    c[ImGuiCol_PopupBg] = ImVec4(0.05f, 0.07f, 0.13f, 0.92f);
    c[ImGuiCol_Border] = ImVec4(0.58f, 0.64f, 0.72f, settings.borderOpacity);
    c[ImGuiCol_FrameBg] = ImVec4(0.11f, 0.15f, 0.25f, 0.68f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(blue.x, blue.y, blue.z, 0.22f);
    c[ImGuiCol_FrameBgActive] = ImVec4(violet.x, violet.y, violet.z, 0.34f);
    c[ImGuiCol_CheckMark] = ImVec4(0.96f, 0.97f, 0.99f, 1.0f);
    c[ImGuiCol_SliderGrab] = blue;
    c[ImGuiCol_SliderGrabActive] = violet;
    c[ImGuiCol_Button] = ImVec4(blue.x, blue.y, blue.z, 0.85f);
    c[ImGuiCol_ButtonHovered] = ImVec4(blue.x, blue.y, blue.z, 1.0f);
    c[ImGuiCol_ButtonActive] = violet;
    c[ImGuiCol_Text] = ImVec4(0.95f, 0.96f, 0.98f, 1.0f);
    c[ImGuiCol_TextDisabled] = ImVec4(0.58f, 0.64f, 0.72f, 0.85f);
}

void DrawObsidianCard(ImDrawList* draw, const ImVec2& min, const ImVec2& max, const ThemeSettings& theme, float alphaScale) {
    const ImU32 fill = ImGui::ColorConvertFloat4ToU32(
        ImVec4(0.051f, 0.071f, 0.125f, theme.glassOpacity * alphaScale)
    );
    const ImU32 border = ImGui::ColorConvertFloat4ToU32(
        ImVec4(0.58f, 0.64f, 0.72f, theme.borderOpacity * alphaScale)
    );
    draw->AddRectFilled(min, max, fill, theme.cornerRadius);
    draw->AddRect(min, max, border, theme.cornerRadius, 0, 1.0f);
}

} // namespace aetherium::ui
