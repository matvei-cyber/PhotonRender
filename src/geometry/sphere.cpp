#include <geometry/sphere.hpp>


Sphere::Sphere (const my_math::vec3& origin_vec, const double radius_value, const BSDF* BSDF_ptr) noexcept
{
	origin = origin_vec;
	radius = radius_value;
	material = BSDF_ptr;
}

Sphere::Sphere (const my_math::vec3& origin_vec, const double radius_value, const Emitter* emitter_ptr) noexcept
{
	origin = origin_vec;
	radius = radius_value;
	emitter = emitter_ptr;
}




[[nodiscard]] my_math::vec3 Sphere::get_origin () const noexcept
{
	return origin;
}

[[nodiscard]] double Sphere::get_radius () const noexcept
{
	return radius;
}




void Sphere::set_origin (const my_math::vec3& new_origin) noexcept
{
	origin = new_origin;
}

void Sphere::set_radius (const double new_radius) noexcept
{
	radius = new_radius;
}

void Sphere::set_BSDF (const BSDF* new_BSDF_ptr) noexcept
{
	material = new_BSDF_ptr;
}

void Sphere::set_emitter (const Emitter* new_emitter_ptr) noexcept
{
	emitter = new_emitter_ptr;
}




[[nodiscard]] bool Sphere::intersect (Photon& current_photon) const noexcept
{
	const my_math::vec3 O = current_photon.origin;
	const my_math::vec3 C = origin;
	const my_math::vec3 L = O.sub (C);
	const my_math::vec3 D = current_photon.direction;
	const double DL = D.dot (L);
	const double R = radius;

	const double disc = my_math::pow (DL, 2) - L.length_sq () + my_math::pow (R, 2);

	if (disc < my_math::div_epsilon)
	{
		current_photon.info.material = nullptr;
		current_photon.info.emitter = nullptr;
		return false;
	}

	const double disc_sq = std::sqrt (disc);
	double t = -DL - disc_sq;

	if (t < -my_math::div_epsilon)
	{
		t = -DL + disc_sq;
	}

	if ((t < -my_math::div_epsilon) || (t >= current_photon.info.distance))
	{
		current_photon.info.material = nullptr;
		current_photon.info.emitter = nullptr;
		return false;
	}

	current_photon.info.point = O.add (D.mul (t));
	current_photon.info.normal = get_normal (current_photon.info.point);
	current_photon.info.distance = t;
	current_photon.info.material = material;
	current_photon.info.emitter = emitter;
	return true;
}

[[nodiscard]] my_math::vec3 Sphere::get_normal (const my_math::vec3& point) const noexcept
{
	return point.sub (origin).normalized ();
}
