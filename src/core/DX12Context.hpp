#pragma once

#include <d3d12.h>
#include <dxgi1_4.h>
#include <wrl/client.h>
#include <cstdint>
#include <vector>

namespace aetherium {

struct FrameContext {
    Microsoft::WRL::ComPtr<ID3D12CommandAllocator> allocator;
    UINT64 fenceValue = 0;
};

// Pure DirectX 12 ImGui presentation manager.
// Avoids D3D11On12 / Direct2D / DirectWrite for GPTK 4 & D3DMetal compatibility.
class DX12Context {
public:
    DX12Context() = default;
    ~DX12Context();

    DX12Context(const DX12Context&) = delete;
    DX12Context& operator=(const DX12Context&) = delete;

    // Strictly captures only D3D12_COMMAND_LIST_TYPE_DIRECT command queues.
    void TryCaptureCommandQueue(ID3D12CommandQueue* queue) noexcept;

    bool Initialize(IDXGISwapChain3* swapChain, HWND hwnd);
    void OnBeforeResize();
    bool BeginFrame(IDXGISwapChain3* swapChain);
    void EndFrameAndSubmit(IDXGISwapChain3* swapChain);
    void Shutdown();

    [[nodiscard]] bool IsReady() const noexcept { return initialized_ && commandQueue_ != nullptr; }
    [[nodiscard]] ID3D12CommandQueue* GetDirectQueue() const noexcept { return commandQueue_.Get(); }

private:
    bool CreateRenderTargets(IDXGISwapChain3* swapChain);
    void ReleaseRenderTargets() noexcept;
    void WaitForFence(UINT64 targetValue) noexcept;
    void FlushQueue() noexcept;

    HWND hwnd_ = nullptr;
    bool initialized_ = false;
    bool renderTargetsValid_ = false;

    Microsoft::WRL::ComPtr<ID3D12Device> device_;
    Microsoft::WRL::ComPtr<ID3D12CommandQueue> commandQueue_;
    Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> commandList_;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvHeap_;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> srvHeap_;
    Microsoft::WRL::ComPtr<ID3D12Fence> fence_;

    HANDLE fenceEvent_ = nullptr;
    UINT64 nextFenceValue_ = 1;
    UINT rtvDescriptorSize_ = 0;
    UINT bufferCount_ = 0;
    UINT activeBufferIndex_ = 0;

    std::vector<FrameContext> frames_;
    std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> backBuffers_;
    std::vector<D3D12_CPU_DESCRIPTOR_HANDLE> rtvHandles_;
};

} // namespace aetherium
