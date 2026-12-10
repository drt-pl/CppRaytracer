#pragma once


#include "Camera.h"
#include "Image.h"
#include "Scene.h"


class RayTracer
{
public:
	void generate_image(const Scene& scene, const Camera& camera, Image& image);
};

