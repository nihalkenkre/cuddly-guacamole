cmake_minimum_required(VERSION 3.10)
set (CMAKE_POSITION_INDEPENDENT_CODE ON)

project(cuddly-guacamole LANGUAGES C CXX)

file(GLOB PROJECT_SRCS src/*)
list(FILTER PROJECT_SRCS EXCLUDE REGEX "imgui.ini")
file(GLOB IMGUI_SRCS ../imgui/*.cpp ../imgui/*.h ../imgui/backends/imgui_impl_sdl3.* ../imgui/backends/imgui_impl_dx11.* ../imgui/backends/imgui_impl_dx12.*)
file(GLOB IMGUI_FILE_DLG_SRCS ../ImGuiFileDialog/ImGuiFileDialog*.h ../ImGuiFileDialog/ImGuiFileDialog*.cpp)
file(GLOB IMNODES_SRCS ../imnodes/imnodes.h ../imnodes/imnodes_internal.h ../imnodes/imnodes.cpp)
file(GLOB GLSL_SRCS shaders/*)
file(GLOB COMMON_SRCS common/*)

source_group("ImGui" FILES ${IMGUI_SRCS})
source_group("ImGuiFileDialog" FILES ${IMGUI_FILE_DLG_SRCS})
source_group("ImNodes" FILES ${IMNODES_SRCS})
source_group("Shaders" FILES ${GLSL_SRCS})
source_group("Common" FILES ${COMMON_SRCS})

add_executable(${PROJECT_NAME} ${PROJECT_SRCS} ${IMGUI_SRCS} ${IMGUI_FILE_DLG_SRCS} ${IMNODES_SRCS} ${COMMON_SRCS})

add_compile_definitions(SDL_MAIN_USE_CALLBACKS _HAS_EXCEPTION=0 _CRT_SECURE_NO_WARNINGS WIN32_LEAN_AND_MEAN NOMINMAX)

if (CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
   target_compile_options(${PROJECT_NAME} PRIVATE "/EHs-" "/EHc-" "/GR-")
   add_compile_definitions(VK_USE_PLATFORM_WIN32_KHR)
elseif (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
   target_compile_options(${PROJECT_NAME} PRIVATE "-fno-exceptions" "-fno-rtti")
endif()

set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 23)
set_property(TARGET ${PROJECT_NAME} PROPERTY C_STANDARD 17)

target_include_directories(${PROJECT_NAME} PRIVATE ../SDL/include ../imgui ../imgui/backends ../imnodes ../ImGuiFileDialog ../cglm/include ../cgltf ../stb src/ ../Vulkan-Headers/build/install/include ../volk ../vma/include .)

target_link_directories(${PROJECT_NAME} PRIVATE $<IF:$<CONFIG:Debug>,${CMAKE_SOURCE_DIR}/../SDL/build/Debug,> $<IF:$<CONFIG:MinSizeRel>,${CMAKE_SOURCE_DIR}/../SDL/build/MinSizeRel,>)
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3-static winmm imm32 setupapi version d3d11 d3d12 dxgi dxguid dxcompiler rpcrt4)