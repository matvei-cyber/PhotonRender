#pragma once
#include <math.hpp>
#include <emitter.hpp>


struct BSDF;

struct Hit_info
{
	my_math::vec3 point;
	my_math::vec3 normal;
	double distance = my_math::double_max;
	const BSDF* material = nullptr;
	const Emitter* emitter = nullptr;
};

struct Photon
{
	my_math::vec3 origin;
	my_math::vec3 direction;
	my_math::vec3 spectrum;
	Hit_info info;
	int bounces = 0;


	Photon (const my_math::vec3& origin_vec, const my_math::vec3& direction_vec) noexcept;
};

struct BSDF
{
	virtual ~BSDF () = default;
	[[nodiscard]] virtual bool scatter (Photon& current_photon) const noexcept = 0;
};
