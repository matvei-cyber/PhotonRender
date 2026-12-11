#include "camera3D.hpp"


camera3D::camera3D
(
    const my_math::vec3& origin_vec,
    const my_math::vec3& target_vec,
    const int width_px,
    const int height_px,
    const float FOV_degrees_value,
    const my_math::vec3& world_up_vec

) noexcept
{
    origin = origin_vec;
    target = target_vec;
    direction = target.sub (origin).normalized ();
    width = width_px;
    height = height_px;
    aspect_ratio = static_cast <float> (width) / static_cast <float> (height);
    FOV_degrees = FOV_degrees_value;
    FOV = my_math::deg_to_rad (FOV_degrees);
    plane_position = origin.add (direction);
    float L = 2.0f * std::tanf (FOV / 2.0f);
    plane_size = my_math::vec2
    {
        L,
        L / aspect_ratio
    };
    world_up = world_up_vec;
    right = direction.cross (world_up).normalized ();
    up = right.cross (direction).normalized ();
}
