#pragma once


#include "Vector3D.h"


class Camera
{
public:
	Camera()
	:
	m_position(0, 0, 0),
	m_right(1, 0, 0),
	m_up(0, 1, 0)
	{
	}
	Camera& set_position(const Vector3D& position)
	{
		m_position = position;
		return *this;
	}
	const Vector3D& get_position() const
	{
		return m_position;
	}
	const Vector3D& get_right() const
	{
		return m_right;
	}
	const Vector3D& get_up() const
	{
		return m_up;
	}
	Vector3D calculate_front() const
	{
		const Vector3D front = cross_product(m_up, m_right);
		return normalized(front);
	}
private:
	Vector3D m_position;
	Vector3D m_right;
	Vector3D m_up;
};

