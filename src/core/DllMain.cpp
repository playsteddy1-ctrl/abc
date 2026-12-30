#define AETHERIUM_EXPORTS
#include "core/AetheriumAPI.h"
#include "core/ConfigManager.hpp"
#include "core/DX12Context.hpp"
#include "core/ModuleManager.hpp"
#include "data/GdkBridgeProvider.hpp"
#include "ui/ClickGUI.hpp"

#include <windows.h>
#include <memory>

namespace {
struct RuntimeState {
    aetherium::DX12Context dx12;
    aetherium::ModuleManager modules;
    aetherium::ConfigManager config;
    aetherium::ThemeSettings theme;
    aetherium::ui::ClickGUI clickGui;
    aetherium::GdkBridgeProvider dataProvider;
    std::string menuKey = "Insert";
    int snapGrid = 16;
};

std::unique_ptr<RuntimeState> gState;
} // namespace

extern "C" {

AETHERIUM_API void Aetherium_OnExecuteCommandLists(ID3D12CommandQueue* queue) {
    if (gState) {
        gState->dx12.TryCaptureCommandQueue(queue);
    }
}

AETHERIUM_API void Aetherium_OnBeforeResize(void) {
    if (gState) {
        gState->dx12.OnBeforeResize();
    }
}

AETHERIUM_API void Aetherium_OnPresent(IDXGISwapChain3* swapChain, HWND hwnd) {
    if (!gState || !swapChain) return;
    if (!gState->dx12.IsReady()) {
        if (!gState->dx12.Initialize(swapChain, hwnd)) return;
        gState->config.Load(gState->modules, gState->theme, gState->menuKey, gState->snapGrid);
    }

    if (!gState->dx12.BeginFrame(swapChain)) return;

    if (ImGui::IsKeyPressed(ImGuiKey_Insert, false) || ImGui::IsKeyPressed(ImGuiKey_K, false)) {
        gState->clickGui.Toggle();
    }

    const float dt = ImGui::GetIO().DeltaTime;
    const auto snapshot = gState->dataProvider.Sample();
    gState->modules.OnTick(snapshot, dt);
    gState->modules.OnImGuiRender(snapshot, gState->theme, gState->clickGui.IsOpen(), gState->snapGrid, dt);
    gState->clickGui.Render(gState->modules, gState->theme, gState->config, gState->snapGrid, dt);

    gState->dx12.EndFrameAndSubmit(swapChain);
}

AETHERIUM_API void Aetherium_SetBridgeMode(uint8_t useLiveBridge) {
    if (gState) {
        gState->dataProvider.SetEnabled(useLiveBridge != 0);
    }
}

AETHERIUM_API void Aetherium_PushTelemetry(const AetheriumTelemetryPacket* packet) {
    if (gState && packet) {
        gState->dataProvider.PushTelemetry(*packet);
    }
}

AETHERIUM_API void Aetherium_SetPlayers(const AetheriumPlayerEntry* players, int32_t count) {
    if (gState) {
        gState->dataProvider.SetPlayers(players, count);
    }
}

AETHERIUM_API void Aetherium_PushChat(const char* sender, const char* text, const char* timestamp) {
    if (gState) {
        gState->dataProvider.PushChat(sender, text, timestamp);
    }
}

AETHERIUM_API void Aetherium_Shutdown(void) {
    if (gState) {
        gState->config.Save(gState->modules, gState->theme, gState->menuKey, gState->snapGrid);
        gState->dx12.Shutdown();
        gState.reset();
    }
}

} // extern "C"

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID reserved) {
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        gState = std::make_unique<RuntimeState>();
    } else if (reason == DLL_PROCESS_DETACH) {
        Aetherium_Shutdown();
    }
    return TRUE;
}
