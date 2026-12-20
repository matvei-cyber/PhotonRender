#pragma once
#include <math.hpp>


struct Photon
{
	my_math::vec3 origin;
	my_math::vec3 direction;
	my_math::vec3 spectrum;
	int bounces = 0;


	Photon (const my_math::vec3& origin_vec, const my_math::vec3& direction_vec) noexcept;
};
