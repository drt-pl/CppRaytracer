#pragma once


#include "Color.h"
#include "Vector3D.h"


class Light
{
public:
	explicit Light(const Vector3D& position)
	:
	m_position(position),
	m_color(1, 1, 1)
	{
	}
	const Vector3D& get_position() const
	{
		return m_position;
	}
	void set_position(const Vector3D& position)
	{
		m_position = position;
	}
	const Color& get_color() const
	{
		return m_color;
	}
private:
	Vector3D m_position;
	Color m_color;
};

