#pragma once
#include "../photon.hpp"


struct Diffuse : BSDF
{
	Diffuse (const my_math::vec3& albedo_vec) noexcept;


	bool scatter (Photon& photon) const noexcept override;
};
