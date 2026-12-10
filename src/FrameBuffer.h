#pragma once


#include <stdexcept>

#include "Image.h"


class FrameBuffer
{
public:
	FrameBuffer(size_t width, size_t height)
	:
	m_max_width(width),
	m_max_height(height),
	m_width(width),
	m_height(height),
	m_data(new uint8_t[width * height * 4]),
	m_image(m_data, width, height)
	{
	}
	void set_size(size_t width, size_t height)
	{
		if (width > m_max_width || height > m_max_height) {
			throw std::runtime_error("New size larger than max size");
		}
		m_width = width;
		m_height = height;
		m_image = Image(m_data, width, height);
	}
	Image& get_image()
	{
		return m_image;
	}
private:
	size_t m_max_width;
	size_t m_max_height;
	size_t m_width;
	size_t m_height;
	uint8_t* m_data = nullptr;
	Image m_image;
};

