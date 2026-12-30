#pragma once

#include "data/IGameDataProvider.hpp"
#include <imgui.h>
#include <cmath>

namespace aetherium {

class DemoDataProvider final : public IGameDataProvider {
public:
    FrameTelemetry Sample() override {
        const ImGuiIO& io = ImGui::GetIO();
        elapsed_ += io.DeltaTime;

        FrameTelemetry data{};
        data.fps = io.Framerate;
        data.frameTimeMs = io.DeltaTime * 1000.0f;
        data.velocityX = std::cos(elapsed_ * 0.8f) * 0.16f;
        data.velocityZ = std::sin(elapsed_ * 0.8f) * 0.16f;
        data.pingMs = 28;
        data.foodLevel = 16;
        data.saturation = 11.4f;
        data.exhaustion = 1.6f;
        data.previewFood = 4;
        data.entitiesRendered = 34;
        data.entitiesTotal = 89;

        data.input.keyW = ImGui::IsKeyDown(ImGuiKey_W);
        data.input.keyA = ImGui::IsKeyDown(ImGuiKey_A);
        data.input.keyS = ImGui::IsKeyDown(ImGuiKey_S);
        data.input.keyD = ImGui::IsKeyDown(ImGuiKey_D);
        data.input.keySpace = ImGui::IsKeyDown(ImGuiKey_Space);
        data.input.mouseLeft = ImGui::IsMouseDown(ImGuiMouseButton_Left);
        data.input.mouseRight = ImGui::IsMouseDown(ImGuiMouseButton_Right);
        data.input.mouseDeltaX = io.MouseDelta.x;
        data.input.mouseDeltaY = io.MouseDelta.y;

        data.armor = {{
            { "Helmet", "Netherite Helmet", 368, 407 },
            { "Chestplate", "Netherite Chestplate", 512, 592 },
            { "Leggings", "Netherite Leggings", 421, 555 },
            { "Boots", "Netherite Boots", 204, 481 },
            { "Held", "Diamond Sword", 1180, 1561 }
        }};

        data.players = {
            { "KaelenV", 22, "Host" },
            { "SoraDrift", 28, "Member" },
            { "NyxRender", 41, "Member" },
            { "Valen_MC", 64, "Guest" }
        };

        data.chat = {
            { "KaelenV", "Loaded Obsidian Default config.", "03:29" },
            { "SoraDrift", "DX12 frame pacing looks smooth.", "03:30" },
            { "NyxRender", "Press Insert to reposition HUD panels.", "03:31" }
        };
        return data;
    }

private:
    float elapsed_ = 0.0f;
};

} // namespace aetherium
