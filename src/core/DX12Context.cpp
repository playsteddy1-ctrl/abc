#include "core/DX12Context.hpp"
#include "ui/Theme.hpp"

#include <imgui.h>
#include <imgui_impl_dx12.h>
#include <imgui_impl_win32.h>

namespace aetherium {

DX12Context::~DX12Context() {
    Shutdown();
}

void DX12Context::TryCaptureCommandQueue(ID3D12CommandQueue* queue) noexcept {
    if (!queue || commandQueue_) return;

    // Crucial D3D12 & D3DMetal safeguard: ignore COMPUTE and COPY queues.
    const D3D12_COMMAND_QUEUE_DESC desc = queue->GetDesc();
    if (desc.Type == D3D12_COMMAND_LIST_TYPE_DIRECT) {
        commandQueue_ = queue;
    }
}

bool DX12Context::Initialize(IDXGISwapChain3* swapChain, HWND hwnd) {
    if (initialized_) return true;
    if (!swapChain || !commandQueue_) return false;

    hwnd_ = hwnd;
    if (FAILED(swapChain->GetDevice(IID_PPV_ARGS(&device_)))) {
        return false;
    }

    DXGI_SWAP_CHAIN_DESC desc{};
    if (FAILED(swapChain->GetDesc(&desc))) {
        return false;
    }
    bufferCount_ = desc.BufferCount;

    // Allocate shader-visible SRV heap for Dear ImGui font atlas.
    D3D12_DESCRIPTOR_HEAP_DESC srvDesc{};
    srvDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
    srvDesc.NumDescriptors = 16;
    srvDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
    if (FAILED(device_->CreateDescriptorHeap(&srvDesc, IID_PPV_ARGS(&srvHeap_)))) {
        return false;
    }

    // Allocate per-frame command allocators.
    frames_.resize(bufferCount_);
    for (UINT i = 0; i < bufferCount_; ++i) {
        if (FAILED(device_->CreateCommandAllocator(
                D3D12_COMMAND_LIST_TYPE_DIRECT,
                IID_PPV_ARGS(&frames_[i].allocator)))) {
            return false;
        }
    }

    if (FAILED(device_->CreateCommandList(
            0, D3D12_COMMAND_LIST_TYPE_DIRECT,
            frames_[0].allocator.Get(), nullptr,
            IID_PPV_ARGS(&commandList_)))) {
        return false;
    }
    commandList_->Close();

    if (FAILED(device_->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence_)))) {
        return false;
    }
    fenceEvent_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!fenceEvent_) return false;

    if (!CreateRenderTargets(swapChain)) {
        return false;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr; // Managed by Aetherium JSON ConfigManager.
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ui::LoadFonts(io);
    ui::ApplyDefaultTheme();

    ImGui_ImplWin32_Init(hwnd_);
    if (!ImGui_ImplDX12_Init(
            device_.Get(),
            static_cast<int>(bufferCount_),
            desc.BufferDesc.Format,
            srvHeap_.Get(),
            srvHeap_->GetCPUDescriptorHandleForHeapStart(),
            srvHeap_->GetGPUDescriptorHandleForHeapStart())) {
        return false;
    }
    initInfo.RTVFormat = desc.BufferDesc.Format;
    initInfo.DSVFormat = DXGI_FORMAT_UNKNOWN;
    initInfo.SrvDescriptorHeap = srvHeap_.Get();
    initInfo.LegacySingleSrvCpuDescriptor = srvHeap_->GetCPUDescriptorHandleForHeapStart();
    initInfo.LegacySingleSrvGpuDescriptor = srvHeap_->GetGPUDescriptorHandleForHeapStart();

    if (!ImGui_ImplDX12_Init(&initInfo)) {
        return false;
    }

    initialized_ = true;
    return true;
}

bool DX12Context::CreateRenderTargets(IDXGISwapChain3* swapChain) {
    DXGI_SWAP_CHAIN_DESC desc{};
    if (FAILED(swapChain->GetDesc(&desc))) return false;
    bufferCount_ = desc.BufferCount;

    D3D12_DESCRIPTOR_HEAP_DESC rtvDesc{};
    rtvDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
    rtvDesc.NumDescriptors = bufferCount_;
    rtvDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
    if (FAILED(device_->CreateDescriptorHeap(&rtvDesc, IID_PPV_ARGS(&rtvHeap_)))) {
        return false;
    }

    rtvDescriptorSize_ = device_->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    backBuffers_.resize(bufferCount_);
    rtvHandles_.resize(bufferCount_);

    D3D12_CPU_DESCRIPTOR_HANDLE handle = rtvHeap_->GetCPUDescriptorHandleForHeapStart();
    for (UINT i = 0; i < bufferCount_; ++i) {
        if (FAILED(swapChain->GetBuffer(i, IID_PPV_ARGS(&backBuffers_[i])))) {
            ReleaseRenderTargets();
            return false;
        }
        device_->CreateRenderTargetView(backBuffers_[i].Get(), nullptr, handle);
        rtvHandles_[i] = handle;
        handle.ptr += rtvDescriptorSize_;
    }

    renderTargetsValid_ = true;
    return true;
}

void DX12Context::ReleaseRenderTargets() noexcept {
    renderTargetsValid_ = false;
    for (auto& buffer : backBuffers_) {
        buffer.Reset();
    }
    backBuffers_.clear();
    rtvHandles_.clear();
    rtvHeap_.Reset();
}

void DX12Context::OnBeforeResize() {
    if (!initialized_) return;
    FlushQueue();
    ReleaseRenderTargets();
    ImGui_ImplDX12_InvalidateDeviceObjects();
}

bool DX12Context::BeginFrame(IDXGISwapChain3* swapChain) {
    if (!initialized_ || !swapChain) return false;

    if (!renderTargetsValid_) {
        if (!CreateRenderTargets(swapChain)) return false;
        ImGui_ImplDX12_CreateDeviceObjects();
    }

    activeBufferIndex_ = swapChain->GetCurrentBackBufferIndex();
    WaitForFence(frames_[activeBufferIndex_].fenceValue);

    ImGui_ImplDX12_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    return true;
}

void DX12Context::EndFrameAndSubmit(IDXGISwapChain3* swapChain) {
    (void)swapChain;
    if (!initialized_ || !renderTargetsValid_) return;

    ImGui::Render();

    FrameContext& frame = frames_[activeBufferIndex_];
    frame.allocator->Reset();
    commandList_->Reset(frame.allocator.Get(), nullptr);

    D3D12_RESOURCE_BARRIER barrier{};
    barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barrier.Transition.pResource = backBuffers_[activeBufferIndex_].Get();
    barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
    barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
    commandList_->ResourceBarrier(1, &barrier);

    commandList_->OMSetRenderTargets(1, &rtvHandles_[activeBufferIndex_], FALSE, nullptr);

    ID3D12DescriptorHeap* heaps[] = { srvHeap_.Get() };
    commandList_->SetDescriptorHeaps(1, heaps);

    ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), commandList_.Get());

    std::swap(barrier.Transition.StateBefore, barrier.Transition.StateAfter);
    commandList_->ResourceBarrier(1, &barrier);
    commandList_->Close();

    ID3D12CommandList* lists[] = { commandList_.Get() };
    commandQueue_->ExecuteCommandLists(1, lists);

    const UINT64 signalValue = nextFenceValue_++;
    commandQueue_->Signal(fence_.Get(), signalValue);
    frame.fenceValue = signalValue;
}

void DX12Context::WaitForFence(UINT64 targetValue) noexcept {
    if (!fence_ || targetValue == 0) return;
    if (fence_->GetCompletedValue() < targetValue) {
        fence_->SetEventOnCompletion(targetValue, fenceEvent_);
        WaitForSingleObject(fenceEvent_, INFINITE);
    }
}

void DX12Context::FlushQueue() noexcept {
    if (!commandQueue_ || !fence_) return;
    const UINT64 val = nextFenceValue_++;
    commandQueue_->Signal(fence_.Get(), val);
    WaitForFence(val);
}

void DX12Context::Shutdown() {
    if (!initialized_) return;
    FlushQueue();

    ImGui_ImplDX12_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    ReleaseRenderTargets();
    frames_.clear();
    commandList_.Reset();
    srvHeap_.Reset();
    fence_.Reset();
    commandQueue_.Reset();
    device_.Reset();

    if (fenceEvent_) {
        CloseHandle(fenceEvent_);
        fenceEvent_ = nullptr;
    }

    initialized_ = false;
}

} // namespace aetherium
