#pragma once


#include <cstddef>
#include <stdexcept>
#include <vector>

#include "Light.h"
#include "Sphere.h"


class Scene
{
public:
	static const std::size_t MAX_SPHERE_COUNT = 8;
	Scene();
	std::size_t add_sphere(const Sphere& sphere)
	{
		std::size_t index = m_spheres.size();

		if (m_spheres.size() == MAX_SPHERE_COUNT) {
			throw std::runtime_error("Max sphere count exceeded");
		}
		m_spheres.push_back(sphere);

		return index;
	}
	const Sphere& get_sphere(std::size_t index) const
	{
		return m_spheres[index];
	}
	Sphere& get_sphere(std::size_t index)
	{
		return m_spheres[index];
	}
	const std::vector<Sphere>& get_spheres() const
	{
		return m_spheres;
	}
	void set_light(const Light& light)
	{
		m_light = light;
	}
	const Light& get_light() const
	{
		return m_light;
	}
	Light& get_light()
	{
		return m_light;
	}
private:
	std::vector<Sphere> m_spheres;
	Light m_light;
};

