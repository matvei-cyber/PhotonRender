#include <BSDF/diffuse.hpp>


Diffuse::Diffuse (const my_math::vec3& albedo_color) noexcept
{
	albedo = albedo_color;
}




bool Diffuse::scatter (Photon& current_photon) const noexcept
{
	const my_math::vec3 dir = current_photon.direction;
	my_math::vec3 normal = current_photon.info.normal;
	const double rand = my_math::random::rand_num_normalized ();
	double reflectance;

	if (current_photon.spectrum.x > 0.9)
	{
		reflectance = albedo.x;
	}

	if (current_photon.spectrum.y > 0.9)
	{
		reflectance = albedo.y;
	}

	if (current_photon.spectrum.z > 0.9)
	{
		reflectance = albedo.z;
	}

	if (my_math::random::probability_test (reflectance))
	{
		if (dir.dot (normal) < my_math::div_epsilon)
		{
			normal = -normal;
		}

		current_photon.origin.add (normal.mul (my_math::photon_epsilon));
		my_math::vec3 rand_vec = my_math::random::rand_sphere_vec_unit_norm (1e-6);
		double cos_theta = rand_vec.dot (normal);

		if (cos_theta < my_math::div_epsilon)
		{
			rand_vec = -rand_vec;
			cos_theta = -cos_theta;
		}

		current_photon.direction = rand_vec;
		current_photon.info.emitter = nullptr;
		current_photon.info.material = nullptr;
		current_photon.info.distance = my_math::double_max;
		current_photon.bounces ++;
	}

	return false;
}
