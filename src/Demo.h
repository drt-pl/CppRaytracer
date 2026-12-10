#pragma once


#include "Camera.h"


class Scene;


class Demo
{
public:
	virtual ~Demo() = default;

	virtual void update(double delta_time)
	{
	}

	virtual const Scene& get_scene() const = 0;

	const Camera& get_camera() const
	{
		return m_camera;
	}

protected:
	Camera m_camera;
};

