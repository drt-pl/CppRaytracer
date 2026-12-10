#pragma once


#include <string>

#include "Image.h"


class ImageReader
{
public:
	static Image* read_image(const std::string& path);
};

