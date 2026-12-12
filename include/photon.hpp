#pragma once
#include "math.hpp"
#include "emitter.hpp"


struct BSDF;

struct HitInfo
{
    float distance = 1e6f;
    my_math::vec3 point;
    my_math::vec3 normal;
    const BSDF* material = nullptr;
    const Emitter* emitter = nullptr;
};

struct Photon
{
    my_math::vec3 origin;
    my_math::vec3 direction;
    my_math::vec3 spectrum;
    int bounces = 0;
    HitInfo info;


    Photon (const my_math::vec3& origin_vec, const my_math::vec3& direction_vec) noexcept;
};

struct BSDF
{
    my_math::vec3 albedo;


    virtual ~BSDF () noexcept = default;
    virtual bool scatter (Photon& photon) const noexcept = 0;
};
