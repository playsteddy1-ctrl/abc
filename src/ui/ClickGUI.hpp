#pragma once

#include "core/ConfigManager.hpp"
#include "core/ModuleManager.hpp"

namespace aetherium::ui {

class ClickGUI {
public:
    void Toggle() noexcept { open_ = !open_; }
    [[nodiscard]] bool IsOpen() const noexcept { return open_; }

    void Render(ModuleManager& modules, ThemeSettings& theme, ConfigManager& config, int& snapGrid, float dt);

private:
    bool open_ = false;
    float alpha_ = 0.0f;
    char search_[64] = {};
};

} // namespace aetherium::ui
