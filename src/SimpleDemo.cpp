#include "Demo.h"

#include <numbers>

#include "Scene.h"
#include "TextureCache.h"

#include <SDL_keycode.h>

#include <3rd/imgui/imgui.h>


static float radians(float degrees)
{
	static float multiplier = std::numbers::pi / 180.0f;
	return degrees * multiplier;
}


class SimpleDemo : public Demo
{
public:
	SimpleDemo()
	{
		create_scene();
	}

	const Scene& get_scene() const override
	{
		return m_scene;
	}

	void create_scene()
	{
		const Texture* texture = get_texture_cache().get_texture("../data/earth.jpg");
		const Sphere sphere(Vector3D(0,0,-150), 50.0f, Color(0,0,1), texture);
		m_sphere_index = m_scene.add_sphere(sphere);
	}

	void update(double delta_time) override
	{
		light_angle += 25.0 * delta_time;
		if (light_angle > 360.0f) {
			light_angle -= 360.0f;
		}

		const Vector3D sphere_position = m_scene.get_sphere(m_sphere_index).get_position();

		const float light_x_position = std::sin(radians(light_angle));
		const float light_y_position = std::cos(radians(light_angle));

		m_scene.get_light().set_position(Vector3D(light_x_position * 200.0f + sphere_position.x, 0, light_y_position * 200.0f + sphere_position.z));
	}

private:
	Scene		m_scene;
	std::size_t	m_sphere_index = 0;
	float		light_angle = 0.0;
};


Demo* create_simple_demo()
{
	return new SimpleDemo();
}

