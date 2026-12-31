#pragma once

struct ID3D12CommandQueue;

void FrameObjects_Create(ID3D12Device17* device, UINT max_frames_in_flight);
ID3D12CommandAllocator* FrameObjects_GetCommandAllocator();
ID3D12GraphicsCommandList13* FrameObjects_GetCommandList();
ID3D12Fence1* FrameObjects_GetCommandListFence();
UINT64 FrameObjects_GetCommandListFenceValue();
HANDLE FrameObjects_GetCommandListFenceEvent();
void FrameObjects_NextFrame();
void FrameObjects_Destroy();