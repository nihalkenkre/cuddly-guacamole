#include "frame_objects.hpp"

using Microsoft::WRL::ComPtr;

std::vector<ComPtr<ID3D12CommandAllocator>> command_allocators;
std::vector<ComPtr<ID3D12GraphicsCommandList13>> command_lists;
std::vector<ComPtr<ID3D12Fence1>> command_list_fences;
std::vector<UINT64> command_list_fence_values;
std::vector<HANDLE> command_list_fence_events;

UINT current_frame = 0;
UINT _max_frames_in_flight = 0;

void FrameObjects_Create(ID3D12Device17* device, UINT max_frames_in_flight)
{
	HRESULT result = 0;

	command_allocators.resize(max_frames_in_flight);
	command_lists.resize(max_frames_in_flight);
	command_list_fences.resize(max_frames_in_flight);
	command_list_fence_values.resize(max_frames_in_flight);
	command_list_fence_events.resize(max_frames_in_flight);

	for (UINT i = 0; i < max_frames_in_flight; ++i)
	{
		DX_CHECK(device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&command_allocators[i])));
		DX_CHECK(device->CreateCommandList1(0, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_LIST_FLAG_NONE, IID_PPV_ARGS(&command_lists[i])));
		DX_CHECK(device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&command_list_fences[i])));
		command_list_fence_values[i] = 0;
		command_list_fence_events.push_back(CreateEventA(nullptr, FALSE, FALSE, nullptr));
	}

	_max_frames_in_flight = max_frames_in_flight;
}

ID3D12CommandAllocator* FrameObjects_GetCommandAllocator()
{
	return command_allocators.at(current_frame).Get();
}

ID3D12GraphicsCommandList13* FrameObjects_GetCommandList()
{
	return command_lists.at(current_frame).Get();
}

ID3D12Fence1* FrameObjects_GetCommandListFence()
{
	return command_list_fences.at(current_frame).Get();
}

UINT64 FrameObjects_GetCommandListFenceValue()
{
	return command_list_fence_values.at(current_frame);
}

HANDLE FrameObjects_GetCommandListFenceEvent()
{
	return command_list_fence_events.at(current_frame);
}

void FrameObjects_NextFrame()
{
	++command_list_fence_values.at(current_frame);
	current_frame = (current_frame + 1) % _max_frames_in_flight;
}

void FrameObjects_Destroy()
{
	for (UINT i = 0; i < command_list_fence_events.size(); i++)
	{
		CloseHandle(command_list_fence_events.at(i));
	}
}
