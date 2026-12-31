#include "renderer.hpp"

#include <d3dx12.h>
//#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include <cstdio>
#include <ctime>
#include <vector>
#include <rpcdce.h>

#include "gui.hpp"

using Microsoft::WRL::ComPtr;

#ifdef _DEBUG
ComPtr<ID3D12Debug6> debug_controller6;
ComPtr<ID3D12InfoQueue1> info_queue1;
#endif
ComPtr<IDXGIAdapter4> dxgi_adapter4;
ComPtr<IDXGIFactory7> dxgi_factory7;
ComPtr<ID3D12CommandQueue> direct_command_queue1;
ComPtr<IDXGISwapChain4> swapchain4;
ComPtr<ID3D12Device17> device17;
ComPtr<ID3D12DescriptorHeap> rtv_desc_heap;
std::vector<ComPtr<ID3D12Resource3>> back_buffers3;
ComPtr<ID3D12CommandAllocator> direct_command_allocator;
ComPtr<ID3D12GraphicsCommandList13> direct_command_list;
ComPtr<ID3D12Fence1> direct_queue_fence1;
HANDLE direct_fence_event;
UINT64 direct_fence_value = 1;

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

	//	const DXGI_SWAP_CHAIN_DESC sd = {
	//		.BufferDesc = {
	//			.Width = 1280,
	//			.Height = 720,
	//			.RefreshRate = {
	//				.Numerator = 60,
	//				.Denominator = 1,
	//			},
	//			.Format = DXGI_FORMAT_R8G8B8A8_UNORM,
	//		},
	//		.SampleDesc = {
	//			.Count = 1,
	//			.Quality = 0,
	//		},
	//		.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT,
	//		.BufferCount = 2,
	//		.OutputWindow = h_wnd,
	//		.Windowed = true,
	//		.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD,
	//		.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH,
	//	};
	//
	//	const D3D_FEATURE_LEVEL feature_levels[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
	//
	//	D3D_FEATURE_LEVEL feature_level;
	//	UINT flags = 0;
	//
	//#ifdef _DEBUG
	//	if (SUCCEEDED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_NULL, nullptr, D3D11_CREATE_DEVICE_DEBUG, nullptr, 0, D3D11_SDK_VERSION, nullptr, nullptr, nullptr)))
	//	{
	//		flags |= D3D11_CREATE_DEVICE_DEBUG;
	//	}
	//#endif
	//
	//	DX_CHECK("create device and swapchain", D3D11CreateDeviceAndSwapChain(
	//		nullptr,
	//		D3D_DRIVER_TYPE_HARDWARE, nullptr,
	//		flags,
	//		feature_levels, _countof(feature_levels),
	//		D3D11_SDK_VERSION, &sd, &swapchain, &device, &feature_level, &device_context));
	//
	//	DX_CHECK("get back buffer", swapchain->GetBuffer(0, IID_PPV_ARGS(&back_buffer)));
	//	DX_CHECK("create render target view", device->CreateRenderTargetView(back_buffer.Get(), nullptr, &render_target_view));
	//

	UINT debug_flags = 0;
#ifdef _DEBUG
	if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debug_controller6))))
	{
		debug_flags |= DXGI_CREATE_FACTORY_DEBUG;
		debug_controller6->EnableDebugLayer();
	}
#endif

	DX_CHECK("create dxgi factory", CreateDXGIFactory2(debug_flags, IID_PPV_ARGS(&dxgi_factory7)));
	DX_CHECK("get fastest adapter", dxgi_factory7->EnumAdapterByGpuPreference(0, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&dxgi_adapter4)));

	if (SUCCEEDED(D3D12CreateDevice(dxgi_adapter4.Get(), D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device14), nullptr)))
	{
		DX_CHECK("create device", D3D12CreateDevice(dxgi_adapter4.Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device17)));
	}

#ifdef _DEBUG
	if (SUCCEEDED(device17->QueryInterface(IID_PPV_ARGS(&info_queue1))))
	{
		info_queue1->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_WARNING, true);
		info_queue1->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, true);
		info_queue1->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_CORRUPTION, true);
	}
#endif // _DEBUG

	const D3D12_COMMAND_QUEUE_DESC command_queue_desc = {
		.Type = D3D12_COMMAND_LIST_TYPE_DIRECT,
	};

	DX_CHECK("create direct command queue", device17->CreateCommandQueue1(&command_queue_desc, creator_id, IID_PPV_ARGS(&direct_command_queue1)));

	UINT swapchain_flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

	BOOL is_tearing_supported = FALSE;
	DX_CHECK("check tearing support", dxgi_factory7->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING, &is_tearing_supported, sizeof(is_tearing_supported)));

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
	DX_CHECK("create swapchain", dxgi_factory7->CreateSwapChainForHwnd(direct_command_queue1.Get(), h_wnd, &swapchain_desc1, &swapchain_fullscreen_desc, nullptr, &swapchain1));
	DX_CHECK("no alt enter", dxgi_factory7->MakeWindowAssociation(h_wnd, DXGI_MWA_NO_ALT_ENTER));
	DX_CHECK("swapchain1 to swapchain4", swapchain1->QueryInterface(IID_PPV_ARGS(&swapchain4)));

	const D3D12_DESCRIPTOR_HEAP_DESC desc_heap_desc = {
		.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV,
		.NumDescriptors = swapchain_desc1.BufferCount,
	};
	DX_CHECK("create rtv desc heap", device17->CreateDescriptorHeap(&desc_heap_desc, IID_PPV_ARGS(&rtv_desc_heap)));

	UINT rtv_desc_size = device17->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
	D3D12_CPU_DESCRIPTOR_HANDLE rtv_desc_hnd = rtv_desc_heap->GetCPUDescriptorHandleForHeapStart();

	for (UINT i = 0; i < swapchain_desc1.BufferCount; ++i)
	{
		ComPtr<ID3D12Resource3> back_buffer;
		DX_CHECK("get back buffer", swapchain4->GetBuffer(i, IID_PPV_ARGS(&back_buffer)));

		device17->CreateRenderTargetView(back_buffer.Get(), nullptr, rtv_desc_hnd);

		rtv_desc_hnd.ptr += rtv_desc_size;
		back_buffers3.push_back(back_buffer);
	}

	DX_CHECK("create direct command allocator", device17->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&direct_command_allocator)));
	DX_CHECK("create command list", device17->CreateCommandList1(0, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_LIST_FLAG_NONE, IID_PPV_ARGS(&direct_command_list)));
	DX_CHECK("create direct queue fence", device17->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&direct_queue_fence1)));
	direct_fence_event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
}

//void Renderer_Event(SDL_Event* event)
//{
//	//GUI_Event(event);
//}

void Renderer_OnWindowResized(int width, int height)
{
	if (width == 0 || height == 0)
		return;

	//device_context->OMSetRenderTargets(0, nullptr, nullptr);
	//device_context->Flush();
	//back_buffer.Reset();
	//render_target_view.Reset();

	//DX_CHECK("resize swapchain", swapchain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0));
	//DX_CHECK("get back buffer", swapchain->GetBuffer(0, IID_PPV_ARGS(&back_buffer)));
	//DX_CHECK("create render target view", device->CreateRenderTargetView(back_buffer.Get(), nullptr, &render_target_view));

	_width = static_cast<FLOAT>(width);
	_height = static_cast<FLOAT>(height);
}

void Renderer_Render()
{
	//ID3D11RenderTargetView* render_target_views[1] = {
	//	render_target_view.Get(),
	//};
	//device_context->OMSetRenderTargets(_countof(render_target_views), render_target_views, nullptr);

	//const float clear_color[4] = { rand() / static_cast<float>(RAND_MAX), rand() / static_cast<float>(RAND_MAX), rand() / static_cast<float>(RAND_MAX), 1 };
	//device_context->ClearRenderTargetView(render_target_view.Get(), clear_color);

	//const D3D11_VIEWPORT viewports[1] = {
	//	{
	//		.Width = static_cast<FLOAT>(_width),
	//		.Height = static_cast<FLOAT>(_height),
	//		.MaxDepth = 1.f,
	//	}
	//};

	//device_context->RSSetViewports(_countof(viewports), viewports);

	//GUI_Render();

	//DX_CHECK("swapchain present", swapchain->Present(1, 0));

	DX_CHECK("reset direct command allocator", direct_command_allocator->Reset());
	DX_CHECK("reset direct command list", direct_command_list->Reset(direct_command_allocator.Get(), nullptr));

	UINT frame_index = swapchain4->GetCurrentBackBufferIndex();

	CD3DX12_RESOURCE_BARRIER present_to_rtv = CD3DX12_RESOURCE_BARRIER::Transition(back_buffers3.at(frame_index).Get(), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
	direct_command_list->ResourceBarrier(1, &present_to_rtv);

	const FLOAT clear_color[4] = { static_cast<FLOAT>(rand()) / static_cast<FLOAT>(RAND_MAX), static_cast<FLOAT>(rand()) / static_cast<FLOAT>(RAND_MAX), static_cast<FLOAT>(rand()) / static_cast<FLOAT>(RAND_MAX), 1 };
	const D3D12_RECT rect = {
		.right = static_cast<LONG>(_width),
		.bottom = static_cast<LONG>(_height),
	};

	direct_command_list->ClearRenderTargetView(CD3DX12_CPU_DESCRIPTOR_HANDLE(rtv_desc_heap->GetCPUDescriptorHandleForHeapStart(), device17->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV) * frame_index), clear_color, 1, &rect);
	CD3DX12_RESOURCE_BARRIER rtv_to_present = CD3DX12_RESOURCE_BARRIER::Transition(back_buffers3.at(frame_index).Get(), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
	direct_command_list->ResourceBarrier(1, &rtv_to_present);
	DX_CHECK("direct command list close", direct_command_list->Close());

	ID3D12CommandList* command_lists[] = { direct_command_list.Get() };
	direct_command_queue1->ExecuteCommandLists(_countof(command_lists), command_lists);

	DX_CHECK("present", swapchain4->Present(1, 0));

	DX_CHECK("direct queue signal", direct_command_queue1->Signal(direct_queue_fence1.Get(), direct_fence_value));

	direct_queue_fence1->SetEventOnCompletion(direct_fence_value, direct_fence_event);
	++direct_fence_value;

	WaitForSingleObject(direct_fence_event, UINT32_MAX);
}

void Renderer_Destroy()
{
	//GUI_Destroy();
}