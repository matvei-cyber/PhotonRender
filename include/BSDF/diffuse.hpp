#pragma once
#include <photon.hpp>


struct Diffuse : BSDF
{
	my_math::vec3 albedo;

	Diffuse (const my_math::vec3& albedo_color) noexcept;

	[[nodiscard]] bool scatter (Photon& current_photon) const noexcept override;
};
