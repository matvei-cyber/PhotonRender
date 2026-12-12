#pragma once
#include "object.hpp"


class Sphere : public Object
{
	private:

		my_math::vec3 origin;
		float radius;
		const BSDF* material = nullptr;
		const Emitter* emitter = nullptr;

	public:

		Sphere
		(
			const my_math::vec3& origin_vec,
			const float radius_value,
			const BSDF* material_ptr

		) noexcept;

		Sphere
		(
			const my_math::vec3& origin_vec,
			const float radius_value,
			const Emitter* emitter_ptr

		) noexcept;


		[[nodiscard]] my_math::vec3 normal (const my_math::vec3& point) const noexcept;
		[[nodiscard]] bool intersect (Photon& photon) const noexcept override;
};
