#include "photon.hpp"


Photon::Photon (const my_math::vec3& origin_vec, const my_math::vec3& direction_vec) noexcept
{
    origin = origin_vec;
    direction = direction_vec.normalized ();
    float prob = 1.0f / 3.0f;
    float rand_res = my_math::random_number_normalized ();

    if (rand_res <= prob)
    {
        spectrum = my_math::vec3 {1.0f, 0.0f, 0.0f};
        return;
    }

    if (rand_res <= (2.0f * prob))
    {
        spectrum = my_math::vec3 {0.0f, 1.0f, 0.0f};
        return;
    }

    spectrum = my_math::vec3 {0.0f, 0.0f, 1.0f};
}
