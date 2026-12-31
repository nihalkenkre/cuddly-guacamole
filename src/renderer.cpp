#include "renderer.hpp"

#include <dxgi1_6.h>
#include <wrl.h>
#include <cstdio>
#include <ctime>
#include <rpcdce.h>

#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx12.h>

#include "gui.hpp"

using Microsoft::WRL::ComPtr;

#ifdef _DEBUG
ComPtr<ID3D12Debug6> debug_controller;
ComPtr<ID3D12InfoQueue1> info_queue;
#endif
ComPtr<IDXGIAdapter4> dxgi_adapter;
ComPtr<IDXGIFactory7> dxgi_factory;
ComPtr<ID3D12CommandQueue1> direct_command_queue1;
ComPtr<IDXGISwapChain4> swapchain;
ComPtr<ID3D12Device17> device;
ComPtr<ID3D12DescriptorHeap> rtv_desc_heap;
std::vector<ComPtr<ID3D12Resource3>> back_buffers;
ComPtr<ID3D12CommandAllocator> direct_command_allocator;
ComPtr<ID3D12GraphicsCommandList13> direct_command_list;
ComPtr<ID3D12Fence1> direct_queue_fence;
HANDLE direct_fence_event;
UINT64 direct_fence_value;

FLOAT _width = 1280;
FLOAT _height = 720;

extern "C" { __declspec(dllexport) extern const UINT D3D12SDKVersion = 621; }
extern "C" { __declspec(dllexport) extern const char* D3D12SDKPath = ".\\D3D12\\"; }

struct Pixel {
	char r, g, b, a;
};

void DX_CHECK(const char* action, HRESULT result)
{
	if (FAILED(result))
	{
		printf("%s: %x\n", action, result);
	}
}

void Renderer_Create(HWND h_wnd)
{
	UUID creator_id;
	UuidCreate(&creator_id);

	UINT debug_flags = 0;
#ifdef _DEBUG
	if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debug_controller))))
	{
		debug_flags |= DXGI_CREATE_FACTORY_DEBUG;
		debug_controller->EnableDebugLayer();
	}
#endif

	DX_CHECK("create dxgi factory", CreateDXGIFactory2(debug_flags, IID_PPV_ARGS(&dxgi_factory)));
	DX_CHECK("get fastest adapter", dxgi_factory->EnumAdapterByGpuPreference(0, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&dxgi_adapter)));

	if (SUCCEEDED(D3D12CreateDevice(dxgi_adapter.Get(), D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device14), nullptr)))
	{
		DX_CHECK("create device", D3D12CreateDevice(dxgi_adapter.Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device)));
	}

#ifdef _DEBUG
	if (SUCCEEDED(device->QueryInterface(IID_PPV_ARGS(&info_queue))))
	{
		info_queue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_WARNING, true);
		info_queue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, true);
		info_queue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_CORRUPTION, true);
	}
#endif // _DEBUG

	const D3D12_COMMAND_QUEUE_DESC command_queue_desc = {
		.Type = D3D12_COMMAND_LIST_TYPE_DIRECT,
	};

	DX_CHECK("create direct command queue", device->CreateCommandQueue1(&command_queue_desc, creator_id, IID_PPV_ARGS(&direct_command_queue1)));

	UINT swapchain_flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

	BOOL is_tearing_supported = FALSE;
	DX_CHECK("check tearing support", dxgi_factory->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING, &is_tearing_supported, sizeof(is_tearing_supported)));

	if (is_tearing_supported)
	{
		swapchain_flags |= DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
	}

	const DXGI_SWAP_CHAIN_DESC1 swapchain_desc1 = {
		.Width = 1280,
		.Height = 720,
		.Format = DXGI_FORMAT_R8G8B8A8_UNORM,
		.Stereo = FALSE,
		.SampleDesc = {
			.Count = 1,
			.Quality = 0,
		},
		.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT,
		.BufferCount = 2,
		.Scaling = DXGI_SCALING_NONE,
		.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD,
		.Flags = swapchain_flags,
	};

	const DXGI_SWAP_CHAIN_FULLSCREEN_DESC swapchain_fullscreen_desc = {
		.RefreshRate = {
			.Numerator = 60,
			.Denominator = 1,
		},
		.Scaling = DXGI_MODE_SCALING_CENTERED,
		.Windowed = TRUE,
	};

	ComPtr<IDXGISwapChain1> swapchain1;
	DX_CHECK("create swapchain", dxgi_factory->CreateSwapChainForHwnd(direct_command_queue1.Get(), h_wnd, &swapchain_desc1, &swapchain_fullscreen_desc, nullptr, &swapchain1));
	DX_CHECK("no alt enter", dxgi_factory->MakeWindowAssociation(h_wnd, DXGI_MWA_NO_ALT_ENTER));
	DX_CHECK("swapchain1 to swapchain4", swapchain1->QueryInterface(IID_PPV_ARGS(&swapchain)));

	const D3D12_DESCRIPTOR_HEAP_DESC desc_heap_desc = {
		.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV,
		.NumDescriptors = swapchain_desc1.BufferCount,
	};
	DX_CHECK("create rtv desc heap", device->CreateDescriptorHeap(&desc_heap_desc, IID_PPV_ARGS(&rtv_desc_heap)));

	UINT rtv_desc_size = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
	D3D12_CPU_DESCRIPTOR_HANDLE rtv_desc_hnd = rtv_desc_heap->GetCPUDescriptorHandleForHeapStart();

	for (UINT i = 0; i < swapchain_desc1.BufferCount; ++i)
	{
		ComPtr<ID3D12Resource3> back_buffer;
		DX_CHECK("get back buffer", swapchain->GetBuffer(i, IID_PPV_ARGS(&back_buffer)));

		device->CreateRenderTargetView(back_buffer.Get(), nullptr, rtv_desc_hnd);

		rtv_desc_hnd.ptr += rtv_desc_size;
		back_buffers.push_back(back_buffer);
	}

	DX_CHECK("create direct command allocator", device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&direct_command_allocator)));
	DX_CHECK("create command list", device->CreateCommandList1(0, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_LIST_FLAG_NONE, IID_PPV_ARGS(&direct_command_list)));
	DX_CHECK("create direct queue fence", device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&direct_queue_fence)));
	direct_fence_event = CreateEventA(nullptr, FALSE, FALSE, nullptr);

	GUI_Create(h_wnd, device.Get(), direct_command_queue1.Get(), swapchain_desc1.BufferCount);
}

void Renderer_OnWindowResized(int width, int height)
{
	if (width == 0 || height == 0)
		return;
	_width = static_cast<FLOAT>(width);
	_height = static_cast<FLOAT>(height);
}

void Renderer_Render()
{
	DX_CHECK("reset direct command allocator", direct_command_allocator->Reset());
	DX_CHECK("reset direct command list", direct_command_list->Reset(direct_command_allocator.Get(), nullptr));

	UINT frame_index = swapchain->GetCurrentBackBufferIndex();

	CD3DX12_RESOURCE_BARRIER present_to_rtv = CD3DX12_RESOURCE_BARRIER::Transition(back_buffers.at(frame_index).Get(), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
	direct_command_list->ResourceBarrier(1, &present_to_rtv);

	const FLOAT clear_color[4] = { 0.45f, 0.55f, 0.6f, 1.f };
	const D3D12_RECT rect = {
		.right = static_cast<LONG>(_width),
		.bottom = static_cast<LONG>(_height),
	};

	D3D12_CPU_DESCRIPTOR_HANDLE rtv_handle = CD3DX12_CPU_DESCRIPTOR_HANDLE(rtv_desc_heap->GetCPUDescriptorHandleForHeapStart(), device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV) * frame_index);
	direct_command_list->ClearRenderTargetView(rtv_handle, clear_color, 1, &rect);
	direct_command_list->OMSetRenderTargets(1, &rtv_handle, FALSE, nullptr);

	GUI_Render(direct_command_list.Get());

	CD3DX12_RESOURCE_BARRIER rtv_to_present = CD3DX12_RESOURCE_BARRIER::Transition(back_buffers.at(frame_index).Get(), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
	direct_command_list->ResourceBarrier(1, &rtv_to_present);
	DX_CHECK("direct command list close", direct_command_list->Close());

	ID3D12CommandList* command_lists[] = { direct_command_list.Get() };
	direct_command_queue1->ExecuteCommandLists(_countof(command_lists), command_lists);

	GUI_RenderMultipleViewports();

	DX_CHECK("present", swapchain->Present(1, 0));

	DX_CHECK("direct queue signal", direct_command_queue1->Signal(direct_queue_fence.Get(), ++direct_fence_value));

	if (direct_queue_fence->GetCompletedValue() < direct_fence_value)
	{
		direct_queue_fence->SetEventOnCompletion(direct_fence_value, direct_fence_event);
		WaitForSingleObject(direct_fence_event, UINT32_MAX);
	}
}

void Renderer_Destroy()
{
	GUI_Destroy();
}