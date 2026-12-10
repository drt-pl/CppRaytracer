#include "RayTracer.h"

#include "ImageUtils.h"
#include "Light.h"
#include "Ray.h"
#include "RayGenerator.h"
#include "RayTracerUtils.h"
#include "Shader.h"
#include "Sphere.h"


void RayTracer::generate_image(const Scene& scene, const Camera& camera, Image& image)
{
	const RayGeneratorInput ray_generator_input = RayGeneratorInput::from_camera_and_viewport(camera, image.width(), image.height());

	FastRayGenerator ray_generator(ray_generator_input);

	const Light& light = scene.get_light();

	const std::vector<Sphere>& spheres = scene.get_spheres();

	SphereShaderFunction sphere_shaders[Scene::MAX_SPHERE_COUNT] = {};
	for (std::size_t sphere_index = 0; sphere_index < spheres.size(); sphere_index++) {
		sphere_shaders[sphere_index] = get_sphere_shader(spheres[sphere_index]);
	}

	float closest_sphere_distance = 0.0;
	size_t closest_sphere_index = 0;

	for (size_t image_row = 0; image_row < image.height(); image_row++) {
		Pixel* pixel = image.get_row(image_row);
		for (size_t image_column = 0; image_column < image.width(); image_column++) {
			const Ray ray = ray_generator.generate_ray(image_column, image_row);

			const Sphere* closest_sphere = intersect_shapes(ray, spheres, closest_sphere_distance, closest_sphere_index);

			if (closest_sphere != nullptr) {
				pixel << sphere_shaders[closest_sphere_index](ray, *closest_sphere, closest_sphere_distance, light, scene);
			}
			else {
				pixel->set_rgb(128, 128, 128);
			}

			pixel->a = 255;

			++pixel;
		}
	}
}

