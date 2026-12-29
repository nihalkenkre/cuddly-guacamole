#include "renderer.hpp"

#include <d3d11.h>
#include <wrl.h>
#include <cstdio>
#include <ctime>
#include <vector>

#include "gui.hpp"

using Microsoft::WRL::ComPtr;

ComPtr<IDXGIFactory1> factory;
ComPtr<IDXGISwapChain> swapchain;
ComPtr<ID3D11Device> device;
ComPtr<ID3D11DeviceContext> device_context;
ComPtr<ID3D11Texture2D> back_buffer;
ComPtr<ID3D11RenderTargetView> render_target_view;

FLOAT _width = 1280;
FLOAT _height = 720;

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

void Renderer_Create(SDL_Window* window)
{
	SDL_PropertiesID props = SDL_GetWindowProperties(window);
	HWND h_wnd = (HWND)SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);

	const DXGI_SWAP_CHAIN_DESC sd = {
		.BufferDesc = {
			.Width = 1280,
			.Height = 720,
			.RefreshRate = {
				.Numerator = 60,
				.Denominator = 1,
			},
			.Format = DXGI_FORMAT_R8G8B8A8_UNORM,
		},
		.SampleDesc = {
			.Count = 1,
			.Quality = 0,
		},
		.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT,
		.BufferCount = 2,
		.OutputWindow = h_wnd,
		.Windowed = true,
		.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD,
		.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH,
	};

	const D3D_FEATURE_LEVEL feature_levels[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };

	D3D_FEATURE_LEVEL feature_level;
	UINT flags = 0;

#ifdef _DEBUG
	if (SUCCEEDED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_NULL, nullptr, D3D11_CREATE_DEVICE_DEBUG, nullptr, 0, D3D11_SDK_VERSION, nullptr, nullptr, nullptr)))
	{
		flags |= D3D11_CREATE_DEVICE_DEBUG;
	}
#endif

	DX_CHECK("create device and swapchain", D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE, nullptr,
		flags,
		feature_levels, _countof(feature_levels),
		D3D11_SDK_VERSION, &sd, &swapchain, &device, &feature_level, &device_context));

	DX_CHECK("get back buffer", swapchain->GetBuffer(0, IID_PPV_ARGS(&back_buffer)));
	DX_CHECK("create render target view", device->CreateRenderTargetView(back_buffer.Get(), nullptr, &render_target_view));

	GUI_Create(window, device.Get(), device_context.Get());
}

void Renderer_Event(SDL_Event* event)
{
	GUI_Event(event);
}

void Renderer_OnWindowResized(int width, int height)
{
	if (width == 0 || height == 0)
		return;

	device_context->OMSetRenderTargets(0, nullptr, nullptr);
	device_context->Flush();
	back_buffer.Reset();
	render_target_view.Reset();

	DX_CHECK("resize swapchain", swapchain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0));
	DX_CHECK("get back buffer", swapchain->GetBuffer(0, IID_PPV_ARGS(&back_buffer)));
	DX_CHECK("create render target view", device->CreateRenderTargetView(back_buffer.Get(), nullptr, &render_target_view));

	_width = static_cast<FLOAT>(width);
	_height = static_cast<FLOAT>(height);
}

void Renderer_Render()
{
	ID3D11RenderTargetView* render_target_views[1] = {
		render_target_view.Get(),
	};
	device_context->OMSetRenderTargets(_countof(render_target_views), render_target_views, nullptr);

	const float clear_color[4] = { rand() / static_cast<float>(RAND_MAX), rand() / static_cast<float>(RAND_MAX), rand() / static_cast<float>(RAND_MAX), 1 };
	device_context->ClearRenderTargetView(render_target_view.Get(), clear_color);

	const D3D11_VIEWPORT viewports[1] = {
		{
			.Width = static_cast<FLOAT>(_width),
			.Height = static_cast<FLOAT>(_height),
			.MaxDepth = 1.f,
		}
	};

	device_context->RSSetViewports(_countof(viewports), viewports);

	GUI_Render();

	DX_CHECK("swapchain present", swapchain->Present(1, 0));
}

void Renderer_Destroy()
{
	GUI_Destroy();
}