#pragma once

#include <Windows.h>
#include <SDL3/SDL.h>

void Renderer_Create(SDL_Window* window);
void Renderer_Event(SDL_Event* event);
void Renderer_OnWindowResized(int width, int height);
void Renderer_Render();
void Renderer_Destroy();