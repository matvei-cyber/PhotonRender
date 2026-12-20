#pragma once
#include <geometry/object.hpp>


class Sphere : public Object
{
	private:

		my_math::vec3 origin;
		double radius;
		const BSDF* material = nullptr;
		const Emitter* emitter = nullptr;

	public:

		Sphere (const my_math::vec3& origin_vec, const double radius_value, const BSDF* material_ptr) noexcept;
		Sphere (const my_math::vec3& origin_vec, const double radius_value, const Emitter* emitter_ptr) noexcept;

		[[nodiscard]] my_math::vec3 get_origin () const noexcept;
		[[nodiscard]] double get_radius () const noexcept;

		void set_origin (const my_math::vec3& new_origin) noexcept;
		void set_radius (const double new_radius) noexcept;
		void set_BSDF (const BSDF* new_BSDF_ptr) noexcept;
		void set_emitter (const Emitter* new_emitter_ptr) noexcept;

		[[nodiscard]] bool intersect (Photon& current_photon) const noexcept override;
		[[nodiscard]] my_math::vec3 get_normal (const my_math::vec3& point) const noexcept;
};
