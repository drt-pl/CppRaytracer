#pragma once


#include <algorithm>
#include <cmath>

#include "Color.h"
#include "Image.h"


class Texture
{
public:
	explicit Texture(const Image& image)
	:
	m_image(image),
	m_image_width(static_cast<float>(image.width() - 1.0f)),
	m_image_height(static_cast<float>(image.height() - 1.0f)),
	m_uint8_to_float_factor(1.0f / 255.0f)
	{
	}
	Color fetch_texel_with_point_filtering(float u, float v) const
	{
		u = std::clamp(u, 0.0f, 1.0f);
		v = std::clamp(v, 0.0f, 1.0f);

		const size_t x = static_cast<size_t>(u * m_image_width);
		const size_t y = static_cast<size_t>((1.0f - v) * m_image_height);

		const Pixel& pixel = m_image.get_pixel(x, y);

		return pixel_to_color(pixel);
	}
private:
	Color pixel_to_color(const Pixel& pixel) const
	{
		return Color(pixel.r * m_uint8_to_float_factor, pixel.g * m_uint8_to_float_factor, pixel.b * m_uint8_to_float_factor);
	}
	const Image& m_image;
	const float m_image_width;
	const float m_image_height;
	const float m_uint8_to_float_factor;
};

