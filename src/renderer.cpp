#include "renderer.hpp"

#include <d3d11.h>
#include <wrl.h>
#include <cstdio>
#include <ctime>
#include <vector>

using Microsoft::WRL::ComPtr;

ComPtr<IDXGIFactory1> factory;
ComPtr<IDXGISwapChain> swapchain;
ComPtr<ID3D11Device> device;
ComPtr<ID3D11DeviceContext> context;
ComPtr<ID3D11Texture2D> back_buffer;
ComPtr<ID3D11RenderTargetView> render_target_view;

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
	ComPtr<IDXGIFactory1> dxgi_factory;
	DX_CHECK("create dxgi factory", CreateDXGIFactory1(IID_PPV_ARGS(&dxgi_factory)));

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
		.SwapEffect = DXGI_SWAP_EFFECT_DISCARD,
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
		D3D11_SDK_VERSION, &sd, &swapchain, &device, &feature_level, &context));

	DX_CHECK("get back buffer", swapchain->GetBuffer(0, IID_PPV_ARGS(&back_buffer)));
	DX_CHECK("create render target view", device->CreateRenderTargetView(back_buffer.Get(), nullptr, &render_target_view));
}

void Renderer_Event(SDL_Event* event)
{
}

void Renderer_OnWindowResized(int width, int height)
{
	context->Flush();
	back_buffer.Reset();
	render_target_view.Reset();

	context->OMSetRenderTargets(0, nullptr, nullptr);

	DX_CHECK("resize swapchain", swapchain->ResizeBuffers(2, width, height, DXGI_FORMAT_R8G8B8A8_UNORM, 0));
	DX_CHECK("get back buffer", swapchain->GetBuffer(0, IID_PPV_ARGS(&back_buffer)));
	DX_CHECK("create render target view", device->CreateRenderTargetView(back_buffer.Get(), nullptr, &render_target_view));
}

void Renderer_Render()
{
	const float clear_color[4] = { rand() / static_cast<float>(RAND_MAX), rand() / static_cast<float>(RAND_MAX), rand() / static_cast<float>(RAND_MAX), 1 };
	context->ClearRenderTargetView(render_target_view.Get(), clear_color);
	//std::vector<Pixel> pixels(1280 * 720);

	//srand(static_cast<unsigned int>(time(nullptr)));
	//for (int x = 0; x < 1280; ++x)
	//{
	//	for (int y = 0; y < 720; ++y)
	//	{
	//		pixels[y * 1280 + x].r = static_cast<char>(rand() / static_cast<float>(RAND_MAX) * 255.99);
	//		pixels[y * 1280 + x].g = static_cast<char>(rand() / static_cast<float>(RAND_MAX) * 255.99);
	//		pixels[y * 1280 + x].b = static_cast<char>(rand() / static_cast<float>(RAND_MAX) * 255.99);
	//		pixels[y * 1280 + x].a = 1;
	//	}
	//}
	//context->UpdateSubresource(back_buffer.Get(), 0, nullptr, pixels.data(), 1280 * sizeof(Pixel), 0);

	context->OMSetRenderTargets(1, render_target_view.GetAddressOf(), nullptr);

	DX_CHECK("swapchain present", swapchain->Present(1, 0));
}

void Renderer_Destroy()
{
	context->Release();
}