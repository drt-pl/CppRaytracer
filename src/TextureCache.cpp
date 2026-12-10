#include "TextureCache.h"

#include "ImageReader.h"


TextureCache& get_texture_cache()
{
	static TextureCache texture_cache;

	return texture_cache;
}


Texture* TextureCache::get_texture(const std::string &path)
{
	auto iterator = m_textures.find(path);

	if (iterator != m_textures.end()) {
		return iterator->second;
	}

	const Image* image = ImageReader::read_image(path);
	Texture* texture = new Texture(*image);
	m_textures[path] = texture;
	return texture;
}

