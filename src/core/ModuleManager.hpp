#pragma once

#include "modules/Module.hpp"
#include "data/IGameDataProvider.hpp"

#include <memory>
#include <string>
#include <vector>

namespace aetherium {

class ModuleManager {
public:
    ModuleManager();

    void RegisterAllHudModules();
    void OnTick(const FrameTelemetry& data, float dt);
    void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float dt);

    [[nodiscard]] Module* FindById(const std::string& id) noexcept;
    [[nodiscard]] const std::vector<std::unique_ptr<Module>>& GetAll() const noexcept { return modules_; }

private:
    std::vector<std::unique_ptr<Module>> modules_;
};

} // namespace aetherium
