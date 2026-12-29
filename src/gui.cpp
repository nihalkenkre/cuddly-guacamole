#include "gui.hpp"
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_dx11.h>
#include <d3d11.h>

#include <cstdio>

void GUI_Create(SDL_Window* window, ID3D11Device* device, ID3D11DeviceContext* device_context)
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui_ImplSDL3_InitForD3D(window);
	ImGui_ImplDX11_Init(device, device_context);
}

void GUI_Event(SDL_Event* event)
{
	ImGui_ImplSDL3_ProcessEvent(event);
}

void GUI_Render()
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplSDL3_NewFrame();
	ImGui::NewFrame();

	ImGui::ShowDemoWindow();
	ImGui::Render();

	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

void GUI_Destroy()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplSDL3_Shutdown();
	ImGui::DestroyContext();
}
