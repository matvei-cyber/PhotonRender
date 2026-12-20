#pragma once
#include <photon.hpp>


class Object
{
	public:

		virtual ~Object () = default;
		virtual bool intersect (Photon& current_photon) const = 0;
};
