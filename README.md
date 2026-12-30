# Aetherium — Pure DirectX 12 HUD Library (C++20)

Performance-focused, translucent obsidian-glass HUD DLL built exclusively with **DirectX 12** and **Dear ImGui** (`imgui_impl_dx12` + `imgui_impl_win32`).

## Key Architectural Guarantees

- **Pure DirectX 12 Only**: Zero `D3D11On12`, Direct2D, DirectWrite, or DirectX 11 interop. Designed for clean rendering under Windows and translation layers such as Apple GPTK 4 / D3DMetal.
- **DIRECT Queue Isolation**: Command queue registration strictly accepts queues where `GetDesc().Type == D3D12_COMMAND_LIST_TYPE_DIRECT` to prevent compute/copy queue deadlocks.
- **Safe ResizeBuffers Lifecycle**: Releases all `ID3D12Resource` backbuffers and RTV descriptors prior to swapchain resize and recreates them lazily on the next frame.
- **Zero Per-Frame Heap Allocations**: CPS queues, FPS history, and Mouse Strokes trails use fixed-capacity ring buffers (`std::array`).
- **Decoupled Data Provider**: All 13 HUD modules read immutable snapshots through `IGameDataProvider`, making the DLL easy to connect to authorized telemetry, local SDK plugins, or the bundled `DemoDataProvider`.

## Building on Windows x64

```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Output binaries:
- `build/Release/Aetherium.dll`
- `build/Release/AetheriumPreview.exe`

## Configuration Persistence

Place any JSON exported from the Aetherium Web Studio at:

```
%APPDATA%\Aetherium\aetherium_config.json
```

Press `Insert` or `K` to toggle the ClickGUI and drag HUD modules with optional `8px` / `16px` magnetic grid snapping.

## Live Telemetry C ABI Bridge

Include `src/core/AetheriumAPI.h` in your authorized Windows x64 / GDK host to drive the pure DX12 lifecycle and push live snapshots without embedding binary offsets:

- `Aetherium_OnExecuteCommandLists(queue)`
- `Aetherium_OnBeforeResize()`
- `Aetherium_OnPresent(swapChain, hwnd)`
- `Aetherium_PushTelemetry(&packet)`
- `Aetherium_SetPlayers(entries, count)`
- `Aetherium_PushChat(sender, text, timestamp)`
- `Aetherium_SetBridgeMode(1)`
- `Aetherium_Shutdown()`

If no live packet arrives within 3 seconds, `GdkBridgeProvider` falls back gracefully to `DemoDataProvider`.

## Building on macOS (No Windows VM Required)

This archive includes `.github/workflows/build-windows-dll.yml`:

1. Create a new GitHub repository and push the extracted folder contents.
2. Open the **Actions** tab and run **Build Windows x64 DLL** (or push to `main`).
3. Download the `Aetherium-windows-x64` artifact ZIP containing `Aetherium.dll` and `AetheriumPreview.exe`.
