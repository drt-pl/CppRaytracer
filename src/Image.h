#pragma once


#include <cstdint>


struct Pixel
{
	void set_rgb(uint8_t r_, uint8_t g_, uint8_t b_)
	{
		r = r_;
		g = g_;
		b = b_;
		a = 255;
	}

	uint8_t r = 0;
	uint8_t g = 0;
	uint8_t b = 0;
	uint8_t a = 255;
};


static_assert(sizeof(Pixel) == 4, "Pixel struct size MUST be 4 bytes");


class Image
{
public:
	Image(uint8_t* data, size_t width, size_t height, size_t x = 0, size_t y = 0, size_t total_width = 0)
	:
	m_data(data), m_width(width), m_height(height), m_x(x), m_y(y), m_total_width(total_width)
	{
		if (m_total_width == 0) {
			m_total_width = width;
		}
	}

	const Pixel* get_row(size_t row_index) const
	{
		const Pixel* pixels = reinterpret_cast<const Pixel*>(m_data);
		return &pixels[m_total_width * (row_index + m_y) + m_x];
	}

	Pixel* get_row(size_t row_index)
	{
		Pixel* pixels = reinterpret_cast<Pixel*>(m_data);
		return &pixels[m_total_width * (row_index + m_y) + m_x];
	}

	const Pixel& get_pixel(size_t x, size_t y) const
	{
		const Pixel* pixels = reinterpret_cast<const Pixel*>(m_data);
		return pixels[(m_total_width * (y + m_y)) + x + m_x];
	}

	void set_pixel(size_t x, size_t y, const Pixel& pixel)
	{
		Pixel* pixels = reinterpret_cast<Pixel*>(m_data);
		pixels[(m_total_width * (y + m_y)) + x + m_x] = pixel;
	}

	uint8_t* data()
	{
		return m_data;
	}

	const uint8_t* data() const
	{
		return m_data;
	}

	size_t width() const
	{
		return m_width;
	}

	size_t height() const
	{
		return m_height;
	}

private:
	uint8_t* m_data;
	size_t m_width;
	size_t m_height;
	size_t m_x;
	size_t m_y;
	size_t m_total_width;
};

