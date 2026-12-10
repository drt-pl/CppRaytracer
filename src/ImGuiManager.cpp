#include "ImGuiManager.h"

#include "Logger.h"

#include <3rd/imgui/imgui.h>
#include <3rd/imgui/imgui_impl_sdl2.h>
#include <3rd/imgui/imgui_impl_sdlrenderer2.h>


bool ImGuiManager::init_imgui(const SDLManager& sdl_manager)
{
	IMGUI_CHECKVERSION();

	ImGui::CreateContext();
	ImGui::StyleColorsLight();

	SDL_Window* sdl_window = sdl_manager.get_window();
	m_sdl_renderer = sdl_manager.get_renderer();

	if (!ImGui_ImplSDL2_InitForSDLRenderer(sdl_window, m_sdl_renderer)) {
		LOG_ERROR("ImGui_ImplSDL2_InitForSDLRenderer() failed");
		return false;
	}

	if (!ImGui_ImplSDLRenderer2_Init(m_sdl_renderer)) {
		LOG_ERROR("ImGui_ImplSDLRenderer2_Init() failed");
		return false;
	}

	LOG_INFO("ImGui initialized");

	return true;
}


void ImGuiManager::process_sdl_event(const SDL_Event* event)
{
	ImGui_ImplSDL2_ProcessEvent(event);
}


void ImGuiManager::begin_frame()
{
	ImGui_ImplSDLRenderer2_NewFrame();
	ImGui_ImplSDL2_NewFrame();

	ImGui::NewFrame();
}


void ImGuiManager::end_frame()
{
	ImGui::Render();

	ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), m_sdl_renderer);
}

