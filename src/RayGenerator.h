#pragma once


#include "Camera.h"
#include "Ray.h"
#include "Vector3D.h"


struct RayGeneratorInput
{
	static RayGeneratorInput from_camera_and_viewport(const Camera& camera, size_t viewport_width, size_t viewport_height)
	{
		RayGeneratorInput input;
		input.viewport_width = viewport_width;
		input.viewport_height = viewport_height;
		input.origin = camera.get_position();
		input.front = camera.calculate_front();
		input.right = camera.get_right();
		input.up = camera.get_up();
		return input;
	}

	float calculate_aspect_ratio() const
	{
		return static_cast<float>(viewport_width) / static_cast<float>(viewport_height);
	}

	Vector3D calculate_up_with_aspect_ratio() const
	{
		return up / calculate_aspect_ratio();
	}

	Vector3D calculate_left_top_corner() const
	{
		const Vector3D corner = -(right * float(0.5)) + (calculate_up_with_aspect_ratio() * float(0.5)) + front;

		return corner;
	}

	size_t viewport_width = 0;
	size_t viewport_height = 0;
	Vector3D origin;
	Vector3D front;
	Vector3D right;
	Vector3D up;
};


class RayGenerator
{
public:
	explicit RayGenerator(const RayGeneratorInput& input)
	:
	m_viewport_width(input.viewport_width),
	m_viewport_height(input.viewport_height),
	m_origin(input.origin),
	m_left_top_corner(input.calculate_left_top_corner()),
	m_right(input.right),
	m_up(input.calculate_up_with_aspect_ratio())
	{
	}
	const Vector3D& get_left_top_corner() const
	{
		return m_left_top_corner;
	}
	const Vector3D& get_right() const
	{
		return m_right;
	}
	const Vector3D& get_up() const
	{
		return m_up;
	}
	const Vector3D& get_origin() const
	{
		return m_origin;
	}
protected:
	const size_t m_viewport_width;
	const size_t m_viewport_height;
	const Vector3D m_origin;
	const Vector3D m_left_top_corner;
	const Vector3D m_right;
	const Vector3D m_up;
};


class FastRayGenerator : public RayGenerator
{
public:
	explicit FastRayGenerator(const RayGeneratorInput& input)
	:
	RayGenerator(input),
	// NOTE: map image pixel coordinates to [0.0 - 1.0] range
	m_u_multiplier(1.0f / static_cast<float>(m_viewport_width - 1)),
	m_v_multiplier(1.0f / static_cast<float>(m_viewport_height - 1))
	{
	}
	Vector3D generate_unnormalized_ray_direction(size_t viewport_x, size_t viewport_y) const
	{
		const float u = static_cast<float>(viewport_x) * m_u_multiplier;
		const float v = static_cast<float>(viewport_y) * m_v_multiplier;
		return m_left_top_corner + (m_right * u) - (m_up * v);
	}
	Ray generate_ray(size_t viewport_x, size_t viewport_y) const
	{
		Ray ray(m_origin);
		ray.set_direction_unnormalized(generate_unnormalized_ray_direction(viewport_x, viewport_y));
		return ray;
	}
private:
	const float m_u_multiplier;
	const float m_v_multiplier;
};

