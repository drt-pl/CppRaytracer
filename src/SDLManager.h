#pragma once


#include "Image.h"
#include "Point2D.h"

// NOTE: This is required, otherwise there will be undefined reference to WinMain
#define SDL_MAIN_HANDLED

#include <SDL.h>
#include <SDL_surface.h>


class SDLManager
{
public:
	bool init_sdl(size_t window_width, size_t window_height, Image& image);
	bool get_pending_event(SDL_Event* event);
	void clear();
	void draw_image(const Point2D& at, Image& image);
	void update_window();
	size_t get_window_width() const;
	size_t get_window_height() const;
	SDL_Window* get_window() const
	{
		return m_window;
	}
	SDL_Renderer* get_renderer() const
	{
		return m_renderer;
	}
private:
	SDL_Window*		m_window = nullptr;
	SDL_Renderer*	m_renderer = nullptr;
	SDL_Texture*	m_image_texture = nullptr;
};

