#include <Windows.h>
#include <Windowsx.h>
#include <cstdio>

#include "renderer.hpp"

LRESULT WndProc(HWND h_wnd, UINT msg, WPARAM w_param, LPARAM l_param)
{
	switch (msg)
	{
	case WM_QUIT:
	case WM_CLOSE:
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_MOUSEMOVE:
		break;

	case WM_PAINT:
		Renderer_Render();
		break;

	case WM_SIZE:
		break;

	default:
		return DefWindowProcA(h_wnd, msg, w_param, l_param);
	}

	return TRUE;
}

int main(int argc, char** argv)
{
	HINSTANCE h_instance = GetModuleHandleA(nullptr);

	const WNDCLASS wc = {
		.style = CS_CLASSDC,
		.lpfnWndProc = WndProc,
		.hInstance = h_instance,
		.hIcon = nullptr,
		.hCursor = nullptr,
		.lpszClassName = "Cuddly-Guacamole"
	};

	if (!RegisterClassA(&wc))
	{
		printf("RegisterClassA failed with %d\n", GetLastError());
		return 1;
	}

	HWND h_wnd = CreateWindowA(wc.lpszClassName, "Cuddly-Guacamole", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1280, 720, nullptr, nullptr, h_instance, nullptr);

	if (!h_wnd)
	{
		printf("CreateWindowA failed with %x\n", GetLastError());
		return 1;
	}

	Renderer_Create(h_wnd);

	ShowWindow(h_wnd, SW_SHOWDEFAULT);
	UpdateWindow(h_wnd);

	MSG msg = {};
	while (GetMessageA(&msg, 0, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessageA(&msg);
	}

	Renderer_Destroy();

	DestroyWindow(h_wnd);
	UnregisterClassA(wc.lpszClassName, h_instance);

	return 0;
}
