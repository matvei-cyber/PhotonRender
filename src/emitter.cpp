#include "emitter.hpp"


Emitter::Emitter (const my_math::vec3& color_vec, const float power_value) noexcept
{
	color = my_math::clamped_vec3 (color_vec);
	power = power_value;
}
