#pragma once
#include "math.hpp"


struct Emitter
{
	my_math::vec3 color;
	float power;


	Emitter (const my_math::vec3& color_vec, const float power_value) noexcept;
};
