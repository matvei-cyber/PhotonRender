#include <emitter.hpp>


Emitter::Emitter (const my_math::vec3& color_vec, const double power_value) noexcept
{
	color = color_vec;
	power = power_value;
}
