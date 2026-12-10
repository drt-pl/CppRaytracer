#include "Application.h"

#include <format>

#include "Demo.h"
#include "RayTracer.h"
#include "ResolutionProvider.h"
#include "Timer.h"

#include <3rd/imgui/imgui.h>


const size_t IMGUI_WINDOW_WIDTH = 350;


extern Demo* create_simple_demo();


Application::Application()
:
m_frame_buffer(1000, 1000)
{
}


bool Application::init()
{
	const size_t window_width = m_frame_buffer.get_image().width() + IMGUI_WINDOW_WIDTH;
	const size_t window_height = m_frame_buffer.get_image().height();

	m_sdl_manager.init_sdl(window_width, window_height, m_frame_buffer.get_image());
	m_imgui_manager.init_imgui(m_sdl_manager);

	m_demo = create_simple_demo();

	return true;
}


void Application::run()
{
	Image& image = m_frame_buffer.get_image();

	SDL_Event event;

	ResolutionProvider resolutions;
	int resolution_index = resolutions.get_default_resolution_index();

	Timer fps_timer;
	size_t fps_frame_counter = 0;
	float FPS = 1.0;

	Timer update_timer;

	while (true) {
		const double previous_frame_time_seconds = update_timer.get_elapsed_milliseconds() / 1000.0;
		update_timer.reset();

		Timer timer;
		fps_frame_counter++;
		while (m_sdl_manager.get_pending_event(&event))
		{
			// NOTE: X button on window title bar
			if (event.type == SDL_QUIT) {
				return;
			}
			if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
				return;
			}
			m_imgui_manager.process_sdl_event(&event);
		}

		m_demo->update(previous_frame_time_seconds);

		Timer raytrace_timer;

		RayTracer().generate_image(m_demo->get_scene(), m_demo->get_camera(), image);

		m_sdl_manager.clear();

		const int image_x_position = IMGUI_WINDOW_WIDTH + (m_sdl_manager.get_window_width() - IMGUI_WINDOW_WIDTH - image.width()) / 2;
		const int image_y_position = (m_sdl_manager.get_window_height() - image.height()) / 2;
		m_sdl_manager.draw_image(Point2D(image_x_position, image_y_position), image);

		const double frame_time_ms = timer.get_elapsed_milliseconds();
		const std::string frame_time_text = std::format("Frame time: {} ms", frame_time_ms);
		m_imgui_manager.begin_frame();

		if (fps_timer.get_elapsed_milliseconds() > 1000) {
			FPS = fps_frame_counter;
			fps_frame_counter = 0;
			fps_timer.reset();
		}

		ImGui::Begin("MainPanel", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);
		ImGui::SetWindowSize(ImVec2(IMGUI_WINDOW_WIDTH, m_sdl_manager.get_window_height()));
		ImGui::SetWindowPos(ImVec2(0, 0));
		ImGui::Text("FPS: %g", FPS);
		ImGui::Text("%s", frame_time_text.c_str());
		ImGui::PushItemWidth(200);
		ImGui::Combo("Image resolution", &resolution_index, resolutions.get_imgui_list_string(), 10);
		ImGui::End();

		m_imgui_manager.end_frame();
		m_sdl_manager.update_window();

		const Resolution current_resolution = resolutions.get_resolution(resolution_index);
		m_frame_buffer.set_size(current_resolution.width, current_resolution.height);
	}
}

