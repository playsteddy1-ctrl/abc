#pragma once

#include <filesystem>
#include <string>
#include <nlohmann/json.hpp>

namespace aetherium {

struct ThemeSettings {
    std::string accentPrimary = "#4F7CFF";
    std::string accentSecondary = "#8B5CF6";
    float glassOpacity = 0.72f;
    float cornerRadius = 10.0f;
    float borderOpacity = 0.16f;
    float animationSpeed = 14.0f;
};

class ModuleManager;

class ConfigManager {
public:
    ConfigManager();

    [[nodiscard]] const std::filesystem::path& GetPath() const noexcept { return configPath_; }

    bool Load(ModuleManager& modules, ThemeSettings& theme, std::string& menuKey, int& snapGrid);
    bool Save(const ModuleManager& modules, const ThemeSettings& theme, const std::string& menuKey, int snapGrid) const;

    bool ImportFromFile(const std::filesystem::path& path, ModuleManager& modules, ThemeSettings& theme);
    bool ExportToFile(const std::filesystem::path& path, const ModuleManager& modules, const ThemeSettings& theme) const;

private:
    std::filesystem::path configPath_;
};

} // namespace aetherium
