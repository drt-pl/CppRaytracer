#include "SDLManager.h"

#include "Logger.h"


bool SDLManager::init_sdl(size_t window_width, size_t window_height, Image& image)
{
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
		LOG_ERROR("Unable to initialize SDL");
		LOG_ERROR("{}", SDL_GetError());
		return false;
	}

	const char* window_title = "Simple C++ Ray-tracer";
	const int window_x = 100;
	const int window_y = 100;
	const int sdl_window_width = static_cast<int>(window_width);
	const int sdl_window_height = static_cast<int>(window_height);
	const Uint32 window_flags = 0; // SDL_WINDOW_SHOWN
	m_window = SDL_CreateWindow(window_title, window_x, window_y, sdl_window_width, sdl_window_height, window_flags);

	if (m_window == nullptr) {
		LOG_ERROR("Unable to create SDL window");
		return false;
	}

	SDL_MaximizeWindow(m_window);

	const int create_renderer_index = -1;
    const unsigned int create_renderer_flags = 0; /* SDL_RENDERER_PRESENTVSYNC; */
	m_renderer = SDL_CreateRenderer(m_window, create_renderer_index, create_renderer_flags);

	if (m_renderer == nullptr) {
		LOG_ERROR("Unable to create SDL renderer");
		return false;
	}

	const int texture_width = static_cast<int>(image.width());
	const int texture_height = static_cast<int>(image.height());
	m_image_texture = SDL_CreateTexture(m_renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, texture_width, texture_height);

	if (m_image_texture == nullptr) {
		LOG_ERROR("Unable to create SDL texture");
		return false;
	}

	LOG_INFO("SDL initialized");

	return true;
}


bool SDLManager::get_pending_event(SDL_Event* event)
{
	return SDL_PollEvent(event) == 1;
}


void SDLManager::clear()
{
	SDL_SetRenderDrawColor(m_renderer, 30, 30, 30, 255);

	SDL_RenderClear(m_renderer);
}


void SDLManager::draw_image(const Point2D& at, Image& image)
{
	SDL_Rect src_rect;
	src_rect.x = 0;
	src_rect.y = 0;
	src_rect.w = static_cast<int>(image.width());
	src_rect.h = static_cast<int>(image.height());

	const int image_pitch = static_cast<int>(image.width() * 4);
	SDL_UpdateTexture(m_image_texture, &src_rect, image.data(), image_pitch);

	SDL_Rect dest_rect;
	dest_rect.x = at.x;
	dest_rect.y = at.y;
	dest_rect.w = static_cast<int>(image.width());
	dest_rect.h = static_cast<int>(image.height());

	SDL_RenderCopy(m_renderer, m_image_texture, &src_rect, &dest_rect);
}


void SDLManager::update_window()
{
	SDL_RenderPresent(m_renderer);
}


size_t SDLManager::get_window_width() const
{
	int width = 0;
	int height = 0;
	SDL_GetWindowSize(m_window, &width, &height);

	return static_cast<size_t>(width);
}


size_t SDLManager::get_window_height() const
{
	int width = 0;
	int height = 0;
	SDL_GetWindowSize(m_window, &width, &height);

	return static_cast<size_t>(height);
}

