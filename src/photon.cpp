#include <photon.hpp>


Photon::Photon (const my_math::vec3& origin_vec, const my_math::vec3& direction_vec) noexcept
{
	origin = origin_vec;
	direction = direction_vec;
	const double rand = my_math::random::rand_num_normalized ();

	if (rand <= (1.0 / 3.0))
	{
		spectrum = my_math::vec3 {1.0, 0.0, 0.0};
		return;
	}

	if (rand <= (2.0 / 3.0))
	{
		spectrum = my_math::vec3 {0.0, 1.0, 0.0};
		return;
	}

	spectrum = my_math::vec3 {0.0, 0.0, 1.0};
}
