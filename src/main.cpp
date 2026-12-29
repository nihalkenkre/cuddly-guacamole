#include <d3d11.h>
#include <wrl.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_video.h>

#include "renderer.hpp"


static SDL_Window* window = nullptr;


SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv)
{
	SDL_Init(SDL_INIT_VIDEO);
	window = SDL_CreateWindow("Cuddly-Guacamole", 1280, 720, SDL_WINDOW_RESIZABLE);

	SDL_PropertiesID props = SDL_GetWindowProperties(window);
	HWND h_wnd = (HWND)SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);

	Renderer_Create(h_wnd);

	SDL_ShowWindow(window);

	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
	if (event->type == SDL_EVENT_QUIT)
	{
		return SDL_APP_SUCCESS;
	}

	if (SDL_GetWindowFlags(window) & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN | SDL_WINDOW_OCCLUDED))
	{
		return SDL_APP_CONTINUE;
	}

	if (event->type == SDL_EVENT_WINDOW_RESIZED)
	{
		int w, h;
		SDL_GetWindowSize(window, &w, &h);
		Renderer_OnWindowResized(w, h);
	}
	else
	{
		Renderer_Event(event);
	}

	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate)
{
	Renderer_Render();
	return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result)
{
	Renderer_Destroy();
	SDL_DestroyWindow(window);
	SDL_Quit();
}
