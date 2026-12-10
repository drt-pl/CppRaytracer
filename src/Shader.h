#pragma once


#include "Color.h"
#include "Intersection.h"
#include "Light.h"
#include "Ray.h"
#include "Scene.h"
#include "Shading.h"
#include "Sphere.h"


typedef Color (*SphereShaderFunction)(const Ray& ray, const Sphere& sphere, float distance, const Light& light, const Scene& scene);


inline Color execute_lambert_textured_point_filter_sphere_shader(const Ray& ray, const Sphere& sphere, float distance, const Light& light, const Scene& scene)
{
	IntersectionResult intersection_result;
	calculate_intersection_details_from_distance(ray, sphere, distance, intersection_result);
	SpherePointFilteredTexelColorProvider color_provider(sphere, intersection_result.normal);
	return calculate_lambert_shading(light, intersection_result, color_provider, scene);
}


inline SphereShaderFunction get_sphere_shader(const Sphere& sphere)
{
	return execute_lambert_textured_point_filter_sphere_shader;
}

