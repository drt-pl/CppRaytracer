#pragma once


#include "Ray.h"
#include "Sphere.h"
#include "Vector3D.h"


struct IntersectionResult
{
	float		distance = 0.0;
	Vector3D	position;
	Vector3D	normal;
};


inline bool intersect_ray_sphere(const Ray& ray, const Sphere& sphere, float& distance)
{
	const float epsilon = 0.000001f;

	const Vector3D position_difference = sphere.get_position() - ray.get_origin();
	const float a = dot_product(position_difference, ray.get_normalized_direction());
	if (a < epsilon) {
		return false;
	}

	const float squared_distance = dot_product(position_difference, position_difference) - (a * a);
	if (squared_distance > sphere.get_radius_squared()) {
		return false;
	}

	const float b = std::sqrt(sphere.get_radius_squared() - squared_distance);
	const float temp_distance = a - b;
	if (temp_distance > epsilon) {
		distance = temp_distance;
		return true;
	}

	return false;
}


inline void calculate_intersection_details_from_distance(const Ray& ray, const Sphere& sphere, float distance, IntersectionResult& result)
{
	result.position = ray.calculate_point(distance);
	result.normal = (result.position - sphere.get_position()) * sphere.get_one_over_radius();
}

