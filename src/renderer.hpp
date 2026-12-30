#pragma once

#include <Windows.h>
#include <SDL3/SDL.h>

void Renderer_Create(HWND h_wnd);
void Renderer_Event(SDL_Event* event);
void Renderer_OnWindowResized(int width, int height);
void Renderer_Render();
void Renderer_Destroy();