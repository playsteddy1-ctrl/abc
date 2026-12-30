#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace aetherium {

struct ArmorSlotData {
    std::string slotName;
    std::string itemName;
    int durability = 0;
    int maxDurability = 1;
};

struct PlayerRosterEntry {
    std::string name;
    int pingMs = 0;
    std::string role;
};

struct ChatMessage {
    std::string sender;
    std::string text;
    std::string timestamp;
};

struct InputSnapshot {
    bool keyW = false;
    bool keyA = false;
    bool keyS = false;
    bool keyD = false;
    bool keySpace = false;
    bool mouseLeft = false;
    bool mouseRight = false;
    float mouseDeltaX = 0.0f;
    float mouseDeltaY = 0.0f;
};

struct FrameTelemetry {
    float fps = 0.0f;
    float frameTimeMs = 0.0f;
    float velocityX = 0.0f;
    float velocityZ = 0.0f;
    int pingMs = 0;
    int foodLevel = 20;
    float saturation = 5.0f;
    float exhaustion = 0.0f;
    int previewFood = 0;
    int entitiesRendered = 0;
    int entitiesTotal = 0;
    InputSnapshot input{};
    std::array<ArmorSlotData, 5> armor{};
    std::vector<PlayerRosterEntry> players{};
    std::vector<ChatMessage> chat{};
};

// Implement this interface in your host plugin or telemetry bridge.
class IGameDataProvider {
public:
    virtual ~IGameDataProvider() = default;
    virtual FrameTelemetry Sample() = 0;
};

} // namespace aetherium
