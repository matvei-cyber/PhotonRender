#pragma once
#include <math.hpp>


struct Emitter
{
	my_math::vec3 color;
	double power;


	Emitter (const my_math::vec3& color_vec, const double power_value) noexcept;
};
