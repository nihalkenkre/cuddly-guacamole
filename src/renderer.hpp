#pragma once

#include <Windows.h>

void Renderer_Create(HWND h_wnd);
void Renderer_OnWindowResized(int width, int height);
void Renderer_Render();
void Renderer_Destroy();