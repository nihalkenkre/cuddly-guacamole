#pragma once

#include <Windows.h>
#include <d3dx12.h>

void GUI_Create(HWND h_wnd, ID3D12Device17* device17, ID3D12CommandQueue1* command_queue, INT num_frames_in_flight);
//void GUI_Event(SDL_Event* event);
void GUI_Render(ID3D12GraphicsCommandList* command_list);
void GUI_Destroy();