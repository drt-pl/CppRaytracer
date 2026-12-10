#pragma once


#include "SDLManager.h"


class ImGuiManager
{
public:
	bool init_imgui(const SDLManager& sdl_manager);
	void process_sdl_event(const SDL_Event* event);
	void begin_frame();
	void end_frame();
private:
	SDL_Renderer* m_sdl_renderer = nullptr;
};

