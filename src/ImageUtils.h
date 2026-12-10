#pragma once


#include <algorithm>

#include "Color.h"
#include "Image.h"


inline void operator << (Pixel* pixel, const Color& color)
{
	pixel->r = static_cast<uint8_t>(std::min(color.r * 255.0f, 255.0f));
	pixel->g = static_cast<uint8_t>(std::min(color.g * 255.0f, 255.0f));
	pixel->b = static_cast<uint8_t>(std::min(color.b * 255.0f, 255.0f));
}

