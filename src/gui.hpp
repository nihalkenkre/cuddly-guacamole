#pragma once

#include<SDL3/SDL.h>

#include <d3d11.h>

void GUI_Create(SDL_Window* window, ID3D11Device* device, ID3D11DeviceContext* device_context);
void GUI_Event(SDL_Event* event);
void GUI_Render();
void GUI_Destroy();