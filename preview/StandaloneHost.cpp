#include <d3d12.h>
#include <dxgi1_4.h>
#include <windows.h>
#include <wrl/client.h>

extern "C" {
    void Aetherium_OnExecuteCommandLists(ID3D12CommandQueue* queue);
    void Aetherium_OnBeforeResize();
    void Aetherium_OnPresent(IDXGISwapChain3* swapChain, HWND hwnd);
    void Aetherium_Shutdown();
}

namespace {
Microsoft::WRL::ComPtr<ID3D12Device> gDevice;
Microsoft::WRL::ComPtr<ID3D12CommandQueue> gQueue;
Microsoft::WRL::ComPtr<IDXGISwapChain3> gSwapChain;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_SIZE && gSwapChain && wp != SIZE_MINIMIZED) {
        Aetherium_OnBeforeResize();
        gSwapChain->ResizeBuffers(0, LOWORD(lp), HIWORD(lp), DXGI_FORMAT_UNKNOWN, 0);
        return 0;
    }
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
} // namespace

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int showCmd) {
    WNDCLASSEXW wc{ sizeof(wc), CS_CLASSDC, WndProc, 0, 0, inst, nullptr, nullptr, nullptr, nullptr, L"AetheriumHost", nullptr };
    RegisterClassExW(&wc);
    HWND hwnd = CreateWindowW(wc.lpszClassName, L"Aetherium DX12 Preview", WS_OVERLAPPEDWINDOW, 100, 100, 1280, 720, nullptr, nullptr, inst, nullptr);

    D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&gDevice));
    D3D12_COMMAND_QUEUE_DESC qd{};
    qd.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    gDevice->CreateCommandQueue(&qd, IID_PPV_ARGS(&gQueue));
    Aetherium_OnExecuteCommandLists(gQueue.Get());

    Microsoft::WRL::ComPtr<IDXGIFactory4> factory;
    CreateDXGIFactory1(IID_PPV_ARGS(&factory));
    DXGI_SWAP_CHAIN_DESC1 sd{};
    sd.BufferCount = 2;
    sd.Width = 1280;
    sd.Height = 720;
    sd.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sd.SampleDesc.Count = 1;

    Microsoft::WRL::ComPtr<IDXGISwapChain1> sc1;
    factory->CreateSwapChainForHwnd(gQueue.Get(), hwnd, &sd, nullptr, nullptr, &sc1);
    sc1.As(&gSwapChain);

    ShowWindow(hwnd, showCmd);
    UpdateWindow(hwnd);

    MSG msg{};
    while (msg.message != WM_QUIT) {
        if (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            continue;
        }
        Aetherium_OnPresent(gSwapChain.Get(), hwnd);
        gSwapChain->Present(1, 0);
    }

    Aetherium_Shutdown();
    UnregisterClassW(wc.lpszClassName, inst);
    return 0;
}
