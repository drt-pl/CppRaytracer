#pragma once


#include <vector>

#include "Intersection.h"
#include "Ray.h"
#include "Sphere.h"


inline bool intersect_ray_shape(const Ray& ray, const Sphere& sphere, float& distance)
{
	return intersect_ray_sphere(ray, sphere, distance);
}


template <class ShapeType>
inline const ShapeType* intersect_shapes(const Ray& ray, const std::vector<ShapeType>& shapes, float& distance, size_t& index)
{
	const ShapeType* closest_shape = nullptr;

	distance = std::numeric_limits<float>::max();

	for (std::size_t current_index = 0; current_index < shapes.size(); current_index++) {
		const ShapeType& shape = shapes[current_index];
		float temp_distance = 0.0;
		if (intersect_ray_shape(ray, shape, temp_distance)) {
			if (temp_distance < distance) {
				distance = temp_distance;
				closest_shape = &shape;
				index = current_index;
			}
		}
	}

	return closest_shape;
}

