#include "frame_objects.hpp"

using Microsoft::WRL::ComPtr;

std::vector<ComPtr<ID3D12CommandAllocator>> command_allocators;
std::vector<ComPtr<ID3D12CommandList>> command_lists;
std::vector<ComPtr<ID3D12Fence1>> command_list_fences;
std::vector<UINT64> command_list_fence_values;
std::vector<HANDLE> command_list_fence_events;

void FrameObjects_Create(ID3D12Device17* device, ID3D12CommandQueue* command_queue, UINT max_frames_in_flight)
{
	for (UINT i = 0; i < max_frames_in_flight; ++i)
	{
	}
}

void FrameObjects_Destroy()
{
}
