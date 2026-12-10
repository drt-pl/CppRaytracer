#pragma once


#include "FrameBuffer.h"
#include "ImGuiManager.h"
#include "SDLManager.h"


class Demo;


class Application
{
public:
	Application();
	bool init();
	void run();
private:
	FrameBuffer			m_frame_buffer;
	SDLManager			m_sdl_manager;
	ImGuiManager		m_imgui_manager;
	Demo*				m_demo = nullptr;
};

