#include "core/ModuleManager.hpp"

#include "modules/ArmorHudModule.hpp"
#include "modules/CpsModule.hpp"
#include "modules/CustomCrosshairModule.hpp"
#include "modules/EntityCounterModule.hpp"
#include "modules/FpsBoostModule.hpp"
#include "modules/FpsCounterModule.hpp"
#include "modules/KeystrokesModule.hpp"
#include "modules/ListPlayersModule.hpp"
#include "modules/MouseStrokesModule.hpp"
#include "modules/MovableChatModule.hpp"
#include "modules/PingModule.hpp"
#include "modules/SaturationModule.hpp"
#include "modules/SpeedDisplayModule.hpp"

namespace aetherium {

ModuleManager::ModuleManager() {
    RegisterAllHudModules();
}

void ModuleManager::RegisterAllHudModules() {
    modules_.clear();
    modules_.reserve(13);

    modules_.push_back(std::make_unique<FpsCounterModule>());
    modules_.push_back(std::make_unique<CpsModule>());
    modules_.push_back(std::make_unique<PingModule>());
    modules_.push_back(std::make_unique<SpeedDisplayModule>());
    modules_.push_back(std::make_unique<EntityCounterModule>());
    modules_.push_back(std::make_unique<KeystrokesModule>());
    modules_.push_back(std::make_unique<MouseStrokesModule>());
    modules_.push_back(std::make_unique<ArmorHudModule>());
    modules_.push_back(std::make_unique<SaturationModule>());
    modules_.push_back(std::make_unique<CustomCrosshairModule>());
    modules_.push_back(std::make_unique<ListPlayersModule>());
    modules_.push_back(std::make_unique<MovableChatModule>());
    modules_.push_back(std::make_unique<FpsBoostModule>());
}

void ModuleManager::OnTick(const FrameTelemetry& data, float dt) {
    for (auto& mod : modules_) {
        if (mod->IsEnabled()) {
            mod->OnTick(data, dt);
        }
    }
}

void ModuleManager::OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float dt) {
    for (auto& mod : modules_) {
        if (mod->IsEnabled()) {
            mod->OnImGuiRender(data, theme, editMode, snapGrid, dt);
        }
    }
}

Module* ModuleManager::FindById(const std::string& id) noexcept {
    for (auto& mod : modules_) {
        if (mod->GetId() == id) {
            return mod.get();
        }
    }
    return nullptr;
}

} // namespace aetherium
