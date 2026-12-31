#include "gui.hpp"
#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx12.h>
#include <imnodes.h>

#include <cstdio>

constexpr UINT NUM_DESCRIPTORS = 1000;

struct SRVHeap
{
	D3D12_CPU_DESCRIPTOR_HANDLE cpu_start_handle;
	D3D12_GPU_DESCRIPTOR_HANDLE gpu_start_handle;

	std::vector<UINT> used_indices;
	ID3D12DescriptorHeap* heap; // avoiding ComPtr since it is only one variable and having to include wrl.h would be overkill ??
	UINT handle_size = 0;
};

SRVHeap srv_heap_data;

void SRVDesc_Alloc(ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE* out_cpu_desc_handle, D3D12_GPU_DESCRIPTOR_HANDLE* out_gpu_desc_handle)
{
	for (UINT i = 0; i < NUM_DESCRIPTORS; ++i)
	{
		if (std::find(srv_heap_data.used_indices.begin(), srv_heap_data.used_indices.end(), i) == srv_heap_data.used_indices.end())
		{
			out_cpu_desc_handle->ptr = srv_heap_data.cpu_start_handle.ptr + static_cast<SIZE_T>(srv_heap_data.handle_size * i);
			out_gpu_desc_handle->ptr = srv_heap_data.gpu_start_handle.ptr + static_cast<SIZE_T>(srv_heap_data.handle_size * i);

			srv_heap_data.used_indices.push_back(i);
			break;
		}
	}
}

void SRVDecv_Free(ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE cpu_desc_handle, D3D12_GPU_DESCRIPTOR_HANDLE gpu_desc_handle)
{
	SIZE_T used_index = (cpu_desc_handle.ptr - static_cast<SIZE_T>(srv_heap_data.cpu_start_handle.ptr)) / srv_heap_data.handle_size;

	std::erase(srv_heap_data.used_indices, used_index);
}

void GUI_Create(HWND h_wnd, ID3D12Device17* device, ID3D12CommandQueue1* command_queue, UINT num_frames_in_flight)
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImNodes::CreateContext();
	ImGui_ImplWin32_Init(h_wnd);

	const D3D12_DESCRIPTOR_HEAP_DESC desc_heap_desc = {
		.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,
		.NumDescriptors = NUM_DESCRIPTORS,
		.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE,
	};

	device->CreateDescriptorHeap(&desc_heap_desc, IID_PPV_ARGS(&srv_heap_data.heap));
	srv_heap_data.handle_size = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
	srv_heap_data.cpu_start_handle = srv_heap_data.heap->GetCPUDescriptorHandleForHeapStart();
	srv_heap_data.gpu_start_handle = srv_heap_data.heap->GetGPUDescriptorHandleForHeapStart();

	ImGui_ImplDX12_InitInfo dx12_init_info = {};
	dx12_init_info.Device = device;
	dx12_init_info.CommandQueue = command_queue;
	dx12_init_info.NumFramesInFlight = num_frames_in_flight;
	dx12_init_info.RTVFormat = DXGI_FORMAT_R8G8B8A8_UNORM;
	dx12_init_info.SrvDescriptorHeap = srv_heap_data.heap;
	dx12_init_info.SrvDescriptorAllocFn = SRVDesc_Alloc;
	dx12_init_info.SrvDescriptorFreeFn = SRVDecv_Free;
	ImGui_ImplDX12_Init(&dx12_init_info);

	ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable | ImGuiConfigFlags_ViewportsEnable;
}

void GUI_Render(ID3D12GraphicsCommandList* command_list)
{
	ImGui_ImplDX12_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	if (ImGui::BeginMainMenuBar())
	{
		ImGui::Text("frame time: %.03f ms\n", 1000 / ImGui::GetIO().Framerate);
	}
	ImGui::EndMainMenuBar();

	if (ImGui::Begin("Awesome Panel"))
	{
	}
	ImGui::End();

	if (ImGui::Begin("Node Editor"))
	{
		ImNodes::BeginNodeEditor();

		//SceneGraph_Display();

		if (ImNodes::IsEditorHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Right))
		{
			ImGui::OpenPopup("NodesTypes");
		}

		if (ImGui::BeginPopup("NodesTypes"))
		{
			if (ImGui::Selectable("Basic Shapes"))
			{
				//SceneGraph_AddBasicShapeNode(ImGui::GetMousePos());
			}
			if (ImGui::Selectable("GLTF"))
			{
				//SceneGraph_AddGLTFNode(ImGui::GetMousePos());
			}

			ImGui::EndPopup();
		}
		ImNodes::EndNodeEditor();
	}
	ImGui::End();

	ImGui::EndFrame();
	ImGui::Render();

	command_list->SetDescriptorHeaps(1, &srv_heap_data.heap);
	ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), command_list);
}

void GUI_RenderMultipleViewports()
{
	if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
	{
		ImGui::UpdatePlatformWindows();
		ImGui::RenderPlatformWindowsDefault();
	}
}


void GUI_Destroy()
{
	srv_heap_data.heap->Release();

	ImGui_ImplDX12_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImNodes::DestroyContext();
	ImGui::DestroyContext();
}
