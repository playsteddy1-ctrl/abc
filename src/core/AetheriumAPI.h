#pragma once

#include <stdint.h>

#ifdef AETHERIUM_EXPORTS
#define AETHERIUM_API __declspec(dllexport)
#else
#define AETHERIUM_API __declspec(dllimport)
#endif

struct ID3D12CommandQueue;
struct IDXGISwapChain3;
typedef struct HWND__* HWND;

#ifdef __cplusplus
extern "C" {
#endif

typedef struct AetheriumArmorEntry {
    char slotName[24];
    char itemName[48];
    int32_t durability;
    int32_t maxDurability;
} AetheriumArmorEntry;

typedef struct AetheriumTelemetryPacket {
    float fps;
    float frameTimeMs;
    float velocityX;
    float velocityZ;
    int32_t pingMs;
    float saturation;
    float exhaustion;
    int32_t entitiesRendered;
    int32_t entitiesTotal;

    uint8_t keyW;
    uint8_t keyA;
    uint8_t keyS;
    uint8_t keyD;
    uint8_t keySpace;
    uint8_t mouseLeft;
    uint8_t mouseRight;
    uint8_t reserved;
    float mouseDeltaX;
    float mouseDeltaY;

    AetheriumArmorEntry armor[5];
} AetheriumTelemetryPacket;

typedef struct AetheriumPlayerEntry {
    char name[48];
    int32_t pingMs;
    char role[24];
} AetheriumPlayerEntry;

// Pure DirectX 12 render lifecycle entry points.
AETHERIUM_API void Aetherium_OnExecuteCommandLists(ID3D12CommandQueue* queue);
AETHERIUM_API void Aetherium_OnBeforeResize(void);
AETHERIUM_API void Aetherium_OnPresent(IDXGISwapChain3* swapChain, HWND hwnd);
AETHERIUM_API void Aetherium_Shutdown(void);

// Live telemetry bridge entry points (decoupled from binary offsets/hooks).
AETHERIUM_API void Aetherium_SetBridgeMode(uint8_t useLiveBridge);
AETHERIUM_API void Aetherium_PushTelemetry(const AetheriumTelemetryPacket* packet);
AETHERIUM_API void Aetherium_SetPlayers(const AetheriumPlayerEntry* players, int32_t count);
AETHERIUM_API void Aetherium_PushChat(const char* sender, const char* text, const char* timestamp);

#ifdef __cplusplus
} // extern "C"
#endif
