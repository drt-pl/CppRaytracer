#pragma once


#include "Color.h"
#include "Vector3D.h"


class Texture;


class Sphere
{
public:
	Sphere(const Vector3D& position, float radius, const Color& color, const Texture* texture = nullptr)
	:
	m_position(position),
	m_color(color),
	m_texture(texture)
	{
		set_radius(radius);
	}
	void set_position(const Vector3D& position)
	{
		m_position = position;
	}
	const Vector3D& get_position() const
	{
		return m_position;
	}
	float get_radius() const
	{
		return m_radius;
	}
	void set_radius(float radius)
	{
		m_radius = radius;
		m_one_over_radius = static_cast<float>(1.0 / radius);
	}
	float get_radius_squared() const
	{
		return m_radius * m_radius;
	}
	float get_one_over_radius() const
	{
		return m_one_over_radius;
	}
	const Color& get_color() const
	{
		return m_color;
	}
	const Texture* get_texture() const
	{
		return m_texture;
	}
private:
	Vector3D m_position;
	float m_radius;
	float m_one_over_radius;
	Color m_color;
	const Texture* m_texture;
};

