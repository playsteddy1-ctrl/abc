#pragma once

#include "core/AetheriumAPI.h"
#include "data/DemoDataProvider.hpp"
#include "data/IGameDataProvider.hpp"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <mutex>

namespace aetherium {

// Receives live snapshots pushed by an authorized Windows x64 / GDK host or adapter.
// Falls back cleanly to DemoDataProvider if no live packet has arrived yet.
class GdkBridgeProvider final : public IGameDataProvider {
public:
    void SetEnabled(bool enabled) noexcept {
        std::lock_guard<std::mutex> lock(mutex_);
        enabled_ = enabled;
    }

    void PushTelemetry(const AetheriumTelemetryPacket& pkt) {
        std::lock_guard<std::mutex> lock(mutex_);
        latest_.fps = pkt.fps;
        latest_.frameTimeMs = pkt.frameTimeMs;
        latest_.velocityX = pkt.velocityX;
        latest_.velocityZ = pkt.velocityZ;
        latest_.pingMs = pkt.pingMs;
        latest_.saturation = pkt.saturation;
        latest_.exhaustion = pkt.exhaustion;
        latest_.entitiesRendered = pkt.entitiesRendered;
        latest_.entitiesTotal = pkt.entitiesTotal;

        latest_.input.keyW = pkt.keyW != 0;
        latest_.input.keyA = pkt.keyA != 0;
        latest_.input.keyS = pkt.keyS != 0;
        latest_.input.keyD = pkt.keyD != 0;
        latest_.input.keySpace = pkt.keySpace != 0;
        latest_.input.mouseLeft = pkt.mouseLeft != 0;
        latest_.input.mouseRight = pkt.mouseRight != 0;
        latest_.input.mouseDeltaX = pkt.mouseDeltaX;
        latest_.input.mouseDeltaY = pkt.mouseDeltaY;

        for (std::size_t i = 0; i < latest_.armor.size(); ++i) {
            latest_.armor[i].slotName = std::string(pkt.armor[i].slotName, strnlen(pkt.armor[i].slotName, sizeof(pkt.armor[i].slotName)));
            latest_.armor[i].itemName = std::string(pkt.armor[i].itemName, strnlen(pkt.armor[i].itemName, sizeof(pkt.armor[i].itemName)));
            latest_.armor[i].durability = pkt.armor[i].durability;
            latest_.armor[i].maxDurability = std::max(1, pkt.armor[i].maxDurability);
        }

        hasPacket_ = true;
        lastUpdate_ = std::chrono::steady_clock::now();
    }

    void SetPlayers(const AetheriumPlayerEntry* entries, int32_t count) {
        if (!entries || count < 0) return;
        const int32_t safeCount = std::min<int32_t>(count, 64);
        std::lock_guard<std::mutex> lock(mutex_);
        latest_.players.clear();
        latest_.players.reserve(static_cast<std::size_t>(safeCount));
        for (int32_t i = 0; i < safeCount; ++i) {
            PlayerRosterEntry entry{};
            entry.name = std::string(entries[i].name, strnlen(entries[i].name, sizeof(entries[i].name)));
            entry.pingMs = entries[i].pingMs;
            entry.role = std::string(entries[i].role, strnlen(entries[i].role, sizeof(entries[i].role)));
            latest_.players.push_back(std::move(entry));
        }
    }

    void PushChat(const char* sender, const char* text, const char* timestamp) {
        std::lock_guard<std::mutex> lock(mutex_);
        ChatMessage msg{};
        msg.sender = sender ? sender : "";
        msg.text = text ? text : "";
        msg.timestamp = timestamp ? timestamp : "";
        latest_.chat.push_back(std::move(msg));
        if (latest_.chat.size() > 32) {
            latest_.chat.erase(latest_.chat.begin());
        }
    }

    FrameTelemetry Sample() override {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (enabled_ && hasPacket_) {
                const auto age = std::chrono::steady_clock::now() - lastUpdate_;
                if (age < std::chrono::seconds(3)) {
                    FrameTelemetry copy = latest_;
                    if (copy.fps <= 0.0f) {
                        copy.fps = ImGui::GetIO().Framerate;
                        copy.frameTimeMs = ImGui::GetIO().DeltaTime * 1000.0f;
                    }
                    return copy;
                }
            }
        }
        return fallback_.Sample();
    }

private:
    std::mutex mutex_;
    bool enabled_ = true;
    bool hasPacket_ = false;
    std::chrono::steady_clock::time_point lastUpdate_{};
    FrameTelemetry latest_{};
    DemoDataProvider fallback_;
};

} // namespace aetherium
