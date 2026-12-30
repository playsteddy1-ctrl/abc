#include "core/ConfigManager.hpp"
#include "core/ModuleManager.hpp"

#include <cstdlib>
#include <fstream>

namespace aetherium {

ConfigManager::ConfigManager() {
    char* appData = nullptr;
    size_t len = 0;
    if (_dupenv_s(&appData, &len, "APPDATA") == 0 && appData != nullptr) {
        configPath_ = std::filesystem::path(appData) / "Aetherium" / "aetherium_config.json";
        std::free(appData);
    } else {
        configPath_ = std::filesystem::current_path() / "aetherium_config.json";
    }
}

bool ConfigManager::Load(ModuleManager& modules, ThemeSettings& theme, std::string& menuKey, int& snapGrid) {
    if (!std::filesystem::exists(configPath_)) return false;

    std::ifstream in(configPath_);
    if (!in.is_open()) return false;

    nlohmann::json root;
    in >> root;

    if (root.contains("menuKey") && root["menuKey"].is_string()) {
        menuKey = root["menuKey"].get<std::string>();
    }
    if (root.contains("snapGrid") && root["snapGrid"].is_number_integer()) {
        snapGrid = root["snapGrid"].get<int>();
    }
    if (root.contains("theme") && root["theme"].is_object()) {
        const auto& t = root["theme"];
        theme.accentPrimary = t.value("accentPrimary", theme.accentPrimary);
        theme.accentSecondary = t.value("accentSecondary", theme.accentSecondary);
        theme.glassOpacity = t.value("glassOpacity", theme.glassOpacity);
        theme.cornerRadius = t.value("cornerRadius", theme.cornerRadius);
        theme.borderOpacity = t.value("borderOpacity", theme.borderOpacity);
        theme.animationSpeed = t.value("animationSpeed", theme.animationSpeed);
    }

    if (root.contains("modules") && root["modules"].is_object()) {
        for (const auto& [id, modJson] : root["modules"].items()) {
            if (auto* mod = modules.FindById(id)) {
                mod->Deserialize(modJson);
            }
        }
    }
    return true;
}

bool ConfigManager::Save(const ModuleManager& modules, const ThemeSettings& theme, const std::string& menuKey, int snapGrid) const {
    std::error_code ec;
    std::filesystem::create_directories(configPath_.parent_path(), ec);

    nlohmann::json root;
    root["version"] = "1.0.0";
    root["menuKey"] = menuKey;
    root["snapGrid"] = snapGrid;
    root["theme"] = {
        { "accentPrimary", theme.accentPrimary },
        { "accentSecondary", theme.accentSecondary },
        { "glassOpacity", theme.glassOpacity },
        { "cornerRadius", theme.cornerRadius },
        { "borderOpacity", theme.borderOpacity },
        { "animationSpeed", theme.animationSpeed }
    };

    nlohmann::json mods = nlohmann::json::object();
    for (const auto& mod : modules.GetAll()) {
        mods[mod->GetId()] = mod->Serialize();
    }
    root["modules"] = std::move(mods);

    // Atomic write via temp file to protect config against abrupt exits.
    const auto tempPath = configPath_.string() + ".tmp";
    std::ofstream out(tempPath);
    if (!out.is_open()) return false;
    out << root.dump(2);
    out.close();

    std::filesystem::rename(tempPath, configPath_, ec);
    return !ec;
}

bool ConfigManager::ImportFromFile(const std::filesystem::path& path, ModuleManager& modules, ThemeSettings& theme) {
    const auto backup = configPath_;
    configPath_ = path;
    std::string key = "Insert";
    int grid = 16;
    const bool ok = Load(modules, theme, key, grid);
    configPath_ = backup;
    return ok;
}

bool ConfigManager::ExportToFile(const std::filesystem::path& path, const ModuleManager& modules, const ThemeSettings& theme) const {
    ConfigManager temp;
    temp.configPath_ = path;
    return temp.Save(modules, theme, "Insert", 16);
}

} // namespace aetherium
