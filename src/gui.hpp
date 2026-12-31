#pragma once

#include <Windows.h>
#include <d3d12.h>

void GUI_Create(HWND h_wnd, ID3D12Device17* device17, ID3D12CommandQueue1* command_queue, INT num_frames_in_flight);
void GUI_Render(ID3D12GraphicsCommandList* command_list);
void GUI_Destroy();