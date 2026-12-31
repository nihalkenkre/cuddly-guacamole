
//#include <SDL3/SDL.h>
//#include <SDL3/SDL_main.h>
//#include <SDL3/SDL_video.h>

#include <Windows.h>
#include <Windowsx.h>
#include <cstdio>

#include "renderer.hpp"


//static SDL_Window* window = nullptr;
//
//
//SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv)
//{
//	SDL_Init(SDL_INIT_VIDEO);
//	window = SDL_CreateWindow("Cuddly-Guacamole", 1280, 720, SDL_WINDOW_RESIZABLE);
//
//	Renderer_Create(window);
//
//	SDL_ShowWindow(window);
//
//	return SDL_APP_CONTINUE;
//}
//
//SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
//{
//	if (event->type == SDL_EVENT_QUIT)
//	{
//		return SDL_APP_SUCCESS;
//	}
//
//	if (SDL_GetWindowFlags(window) & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN | SDL_WINDOW_OCCLUDED))
//	{
//		return SDL_APP_CONTINUE;
//	}
//
//	if (event->type == SDL_EVENT_WINDOW_RESIZED)
//	{
//		int w, h;
//		SDL_GetWindowSize(window, &w, &h);
//		Renderer_OnWindowResized(w, h);
//	}
//	else
//	{
//		Renderer_Event(event);
//	}
//
//	return SDL_APP_CONTINUE;
//}
//
//SDL_AppResult SDL_AppIterate(void* appstate)
//{
//	Renderer_Render();
//	return SDL_APP_CONTINUE;
//}
//
//void SDL_AppQuit(void* appstate, SDL_AppResult result)
//{
//	Renderer_Destroy();
//	SDL_DestroyWindow(window);
//	SDL_Quit();
//}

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
		printf("%d %d %d %d %d\n", GET_X_LPARAM(l_param), GET_Y_LPARAM(l_param), w_param & MK_LBUTTON, w_param & MK_MBUTTON, w_param & MK_RBUTTON);
		break;

	case WM_PAINT:
		printf("WM_PAINT\n");
		Renderer_Render();
		break;

	case WM_SIZE:
		printf("%d %d\n", LOWORD(l_param), HIWORD(l_param));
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

	DestroyWindow(h_wnd);
	UnregisterClassA(wc.lpszClassName, h_instance);

	return 0;
}
