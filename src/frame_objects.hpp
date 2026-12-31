#pragma once

struct ID3D12CommandQueue;

void FrameObjects_Create(ID3D12CommandQueue* command_queue, UINT max_frames_in_flight);
void FrameObjects_Destroy();