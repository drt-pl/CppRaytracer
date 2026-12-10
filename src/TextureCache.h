#pragma once


#include <map>
#include <string>

#include "Texture.h"


class TextureCache
{
public:
	Texture* get_texture(const std::string& path);
private:
	std::map<std::string, Texture*> m_textures;
};


TextureCache& get_texture_cache();

