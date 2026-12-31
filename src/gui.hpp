#pragma once

void GUI_Create(HWND h_wnd, ID3D12Device17* device, ID3D12CommandQueue1* command_queue, UINT num_frames_in_flight);
void GUI_Render(ID3D12GraphicsCommandList* command_list);
void GUI_RenderMultipleViewports();
void GUI_Destroy();