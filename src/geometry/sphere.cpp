#include "geometry/sphere.hpp"


Sphere::Sphere
(
	const my_math::vec3& origin_vec,
	const float radius_value,
	const BSDF* material_ptr

) noexcept
{
	origin = origin_vec;
	radius = radius_value;
	material = material_ptr;
}

Sphere::Sphere
(
	const my_math::vec3& origin_vec,
	const float radius_value,
	const Emitter* emitter_ptr

) noexcept
{
	origin = origin_vec;
	radius = radius_value;
	emitter = emitter_ptr;
}


[[nodiscard]] my_math::vec3 Sphere::normal (const my_math::vec3& point) const noexcept
{
	return point.sub (origin).div (radius);
}

[[nodiscard]] bool Sphere::intersect (Photon& photon) const noexcept
{
	const my_math::vec3 O = photon.origin;
	const my_math::vec3 D = photon.direction;
	const my_math::vec3 C = origin;
	const my_math::vec3 L = O.sub (C);
	const float R = radius;

	const float disc = (D.dot (L) * D.dot (L)) - L.length_sq () + (R * R);

	if (disc < 0.0f)
	{
		return false;
	}

	const float disc_sq = std::sqrtf (disc);
	const float DL = D.dot (L);

	const float t1 = -DL + disc_sq;
	const float t2 = -DL - disc_sq;
	float t;

	if (t2 > 0.0f)
	{
		t = t2;

	} else if (t1 > 0.0f)
	{
		t = t1;

	} else
	{
		return false;
	}

	if (t >= photon.info.distance)
	{
		return false;
	}

	photon.info.distance = t;
	photon.info.point = O.add (D.mul (t));
	photon.info.normal = normal (photon.info.point);
	photon.info.material = material;
	photon.info.emitter = emitter;

	return true;
}
