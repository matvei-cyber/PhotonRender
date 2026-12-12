#include "material/diffuse.hpp"


Diffuse::Diffuse (const my_math::vec3& albedo_vec) noexcept
{
	albedo = albedo_vec;
}


bool Diffuse::scatter (Photon& photon) const noexcept
{
	float reflectance;

	if (photon.spectrum.x > 0.9f)
	{
		reflectance = albedo.x;
	}

	if (photon.spectrum.y > 0.9f)
	{
		reflectance = albedo.y;
	}

	if (photon.spectrum.z > 0.9f)
	{
		reflectance = albedo.z;
	}

	if (my_math::random_number_normalized () <= reflectance)
	{
		my_math::vec3 normal = photon.info.normal;

		if (photon.direction.dot (normal) > 0.0f)
		{
			normal = -normal;
		}

		my_math::vec3 rand_vec = my_math::random_sphere_vector_uniform_normalized ();

		if (rand_vec.dot (normal) < 0.0f)
		{
			rand_vec = -rand_vec;
		}

		if (my_math::random_number_normalized () <= rand_vec.dot (normal))
		{
			photon.origin = photon.info.point.add (normal.mul (my_math::ray_epsilon));
			photon.direction = rand_vec;
			photon.bounces += 1;
			photon.info.distance = 1e6f;
			photon.info.material = nullptr;
			photon.info.emitter = nullptr;
			return true;
		}
	}

	return false;
}
