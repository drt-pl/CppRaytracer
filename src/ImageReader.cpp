#include "ImageReader.h"

#include "Logger.h"

// #define STBI_NO_JPEG
// #define STBI_NO_PNG
#define STBI_NO_BMP
#define STBI_NO_PSD
#define STBI_NO_TGA
#define STBI_NO_GIF
#define STBI_NO_HDR
#define STBI_NO_PIC
#define STBI_NO_PNM
#define STB_IMAGE_IMPLEMENTATION
#include <3rd/stb/stb_image.h>


Image* ImageReader::read_image(const std::string& path)
{
	int width = 0;
	int height = 0;
	int components = 0;

	// NOTE: we want RGBA (32 bits)
	const int required_components = 4;

	LOG_INFO("Loading image: {}", path);

	stbi_uc* data = stbi_load(path.c_str(), &width, &height, &components, required_components);

	if (data == nullptr) {
		LOG_ERROR("Unable to read image");
		return nullptr;
	}

	if (width < 1 || height < 1) {
		LOG_ERROR("Invalid image dimensions");
		stbi_image_free(data);
		return nullptr;
	}

	const size_t unsigned_width = static_cast<size_t>(width);
	const size_t unsigned_height = static_cast<size_t>(height);

	return new Image(data, unsigned_width, unsigned_height);
}

