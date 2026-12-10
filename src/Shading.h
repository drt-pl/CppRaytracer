#pragma once

#include <algorithm>
#include <numbers>

#include "Color.h"
#include "Intersection.h"
#include "Light.h"
#include "Scene.h"
#include "Texture.h"
#include "Vector3D.h"


inline Vector3D get_distance_to_light_for_shading(const Light& light, const Vector3D& position)
{
	return light.get_position() - position;
}


template <class ColorProvider>
inline Color calculate_lambert_shading(const Light& light, const IntersectionResult& intersection_result, const ColorProvider& object_color_provider, const Scene& scene)
{
	// smaller -> darker, larger -> brighter
	const float lambert_coefficient = 1.0f;

	const Vector3D distance_to_light = get_distance_to_light_for_shading(light, intersection_result.position);

	// NOTE: point is back-facing to light
	if (dot_product(intersection_result.normal, distance_to_light) <= 0.0) {
		return Color(0, 0, 0);
	}

	const Vector3D normalized_distance_to_light = normalized(distance_to_light);
	const float lambert = dot_product(normalized_distance_to_light, intersection_result.normal);
	const Color object_color = object_color_provider.get_color();
	return object_color * light.get_color() * (lambert * lambert_coefficient);
}


struct UV
{
	float u;
	float v;
};


// NOTE: based on https://raytracing.github.io/books/RayTracingTheNextWeek.html
inline UV calculate_sphere_uv_from_point(const Vector3D& point)
{
	static const float pi = std::numbers::pi;
	static const float one_over_pi = std::numbers::inv_pi;
	static const float one_over_2_pi = one_over_pi * 0.5f;

	const float phi = atan2(-static_cast<float>(point.z), static_cast<float>(point.x)) + pi;
	const float theta = acos(std::clamp(-static_cast<float>(point.y), -1.0f, 1.0f));

	UV uv;
	uv.u = (phi) * one_over_2_pi;
	uv.v = (theta) * one_over_pi;

	return uv;
}


struct SphereTexelColorProvider
{
	SphereTexelColorProvider(const Sphere& sphere_, const Vector3D& intersection_normal_)
	:
	sphere(sphere_),
	intersection_normal(intersection_normal_)
	{
	}
	const UV calculate_uv() const
	{
		const Vector3D final_point = intersection_normal;
		const UV texture_coords = calculate_sphere_uv_from_point(final_point);
		return texture_coords;
	}
	const Sphere& sphere;
	const Vector3D& intersection_normal;
};


struct SpherePointFilteredTexelColorProvider : public SphereTexelColorProvider
{
	using SphereTexelColorProvider::SphereTexelColorProvider;
	Color get_color() const
	{
		const UV texture_coords = calculate_uv();
		return sphere.get_texture()->fetch_texel_with_point_filtering(texture_coords.u, texture_coords.v);
	}
};

