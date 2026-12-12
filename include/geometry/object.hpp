#pragma once
#include "../photon.hpp"


class Object
{
	public:

		virtual ~Object () noexcept = default;
		[[nodiscard]] virtual bool intersect (Photon& photon) const noexcept = 0;
};
