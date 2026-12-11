#pragma once
#include "math.hpp"


struct HitInfo
{
    float distance = 1e6f;
    my_math::vec3 normal;
    my_math::vec3 albedo;
};

struct Photon
{
    my_math::vec3 origin;
    my_math::vec3 direction;
    my_math::vec3 spectrum;
    HitInfo info;


    Photon (const my_math::vec3& origin_vec, const my_math::vec3& direction_vec) noexcept;
};
