#pragma once


#include "Vector3D.h"


class Ray
{
public:
	explicit Ray(const Vector3D& origin)
	:
	m_origin(origin)
	{
	}
	void set_direction_unnormalized(const Vector3D& unnormalized_direction)
	{
		m_normalized_direction = normalized(unnormalized_direction);
	}
	const Vector3D& get_origin() const
	{
		return m_origin;
	}
	const Vector3D& get_normalized_direction() const
	{
		return m_normalized_direction;
	}
	Vector3D calculate_point(float distance) const
	{
		return m_origin + m_normalized_direction * distance;
	}
private:
	Vector3D m_origin;
	Vector3D m_normalized_direction;
};

