#include "gui.hpp"
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_dx11.h>
#include <imnodes.h>

#include <cstdio>
//
//void GUI_Create(SDL_Window* window, ID3D11Device* device, ID3D11DeviceContext* device_context)
//{
//	IMGUI_CHECKVERSION();
//	ImGui::CreateContext();
//	ImNodes::CreateContext();
//	ImGui_ImplSDL3_InitForD3D(window);
//	ImGui_ImplDX11_Init(device, device_context);
//}
//
//void GUI_Event(SDL_Event* event)
//{
//	ImGui_ImplSDL3_ProcessEvent(event);
//}
//
//void GUI_Render()
//{
//	ImGui_ImplDX11_NewFrame();
//	ImGui_ImplSDL3_NewFrame();
//	ImGui::NewFrame();
//
//	if (ImGui::BeginMainMenuBar())
//	{
//		ImGui::Text("frame time: %.03f ms\n", 1000 / ImGui::GetIO().Framerate);
//		ImGui::EndMainMenuBar();
//	}
//
//	if (ImGui::Begin("Awesome Panel"))
//	{
//		ImGui::End();
//	}
//
//	//if (ImGui::Begin("Node Editor"))
//	//{
//	//	ImNodes::BeginNodeEditor();
//
//	//	//SceneGraph_Display();
//
//	//	if (ImNodes::IsEditorHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Right))
//	//	{
//	//		ImGui::OpenPopup("NodesTypes");
//	//	}
//
//	//	if (ImGui::BeginPopup("NodesTypes"))
//	//	{
//	//		if (ImGui::Selectable("Basic Shapes"))
//	//		{
//	//			//SceneGraph_AddBasicShapeNode(ImGui::GetMousePos());
//	//		}
//	//		if (ImGui::Selectable("GLTF"))
//	//		{
//	//			//SceneGraph_AddGLTFNode(ImGui::GetMousePos());
//	//		}
//
//	//		ImGui::EndPopup();
//	//	}
//	//	ImNodes::EndNodeEditor();
//
//	//	ImGui::End();
//	//}
//
//	ImGui::EndFrame();
//	ImGui::Render();
//
//	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
//}
//
//void GUI_Destroy()
//{
//	ImGui_ImplDX11_Shutdown();
//	ImGui_ImplSDL3_Shutdown();
//	ImNodes::DestroyContext();
//	ImGui::DestroyContext();
//}
