#include <camera3D.hpp>


Camera3D::Camera3D
(
    const my_math::vec3& origin_vec,
    const my_math::vec3& target_vec,
    const double horizontal_FOV_degrees_value,
    const int width_px,
    const int height_px

) noexcept : origin (origin_vec), target (target_vec), horizontal_FOV_degrees (horizontal_FOV_degrees_value), width (width_px), height (height_px)
{
    horizontal_FOV = my_math::deg_to_rad (horizontal_FOV_degrees);
    aspect_ratio = static_cast <double> (width) / static_cast <double> (height);
    plane_size.x = 2.0 * my_math::tan (horizontal_FOV / 2.0, 1e-6);
    plane_size.y = plane_size.x / aspect_ratio;
    direction = target.sub (origin).normalized ();
    plane_position = origin.add (direction);
    right = direction.cross (my_math::vec3 {0.0, 0.0, 1.0}).normalized ();
    up = right.cross (direction).normalized ();
    plane_left_up_corner_pos = plane_position.add (-right.mul (plane_size.x / 2.0)).add (up.mul (plane_size.y / 2.0));
}




my_math::vec2 Camera3D::get_size () const noexcept
{
    return my_math::vec2
    {
        static_cast <double> (width),
        static_cast <double> (height)
    };
}

my_math::vec2 Camera3D::get_plane_size () const noexcept
{
    return plane_size;
}

my_math::vec3 Camera3D::get_right () const noexcept
{
    return right;
}

my_math::vec3 Camera3D::get_up () const noexcept
{
    return up;
}

my_math::vec3 Camera3D::get_origin () const noexcept
{
    return origin;
}

[[nodiscard]] my_math::vec3 Camera3D::get_plane_corner () const noexcept
{
    return plane_left_up_corner_pos;
}




void Camera3D::set_origin (const my_math::vec3& new_origin) noexcept
{
    origin = new_origin;
    direction = target.sub (origin).normalized ();
    plane_position = origin.add (direction);
    right = direction.cross (my_math::vec3 {0.0, 0.0, 1.0}).normalized ();
    up = right.cross (direction).normalized ();
    plane_left_up_corner_pos = plane_position.add (-right.mul (plane_size.x / 2.0)).add (up.mul (plane_size.y / 2.0));
}

void Camera3D::set_target (const my_math::vec3& new_target) noexcept
{
    target = new_target;
    direction = target.sub (origin).normalized ();
    plane_position = origin.add (direction);
    right = direction.cross (my_math::vec3 {0.0, 0.0, 1.0}).normalized ();
    up = right.cross (direction).normalized ();
    plane_left_up_corner_pos = plane_position.add (-right.mul (plane_size.x / 2.0)).add (up.mul (plane_size.y / 2.0));
}

void Camera3D::set_horizontal_FOV_degrees (const float new_horizontal_FOV_degrees) noexcept
{
    horizontal_FOV_degrees = new_horizontal_FOV_degrees;
    horizontal_FOV = my_math::deg_to_rad (horizontal_FOV_degrees);
    plane_size.x = 2.0 * my_math::tan (horizontal_FOV / 2.0, 1e-6);
    plane_size.y = plane_size.x / aspect_ratio;
    plane_left_up_corner_pos = plane_position.add (-right.mul (plane_size.x / 2.0)).add (up.mul (plane_size.y / 2.0));
}

void Camera3D::set_size (const int new_width_px, const int new_height_px) noexcept
{
    width = new_width_px;
    height = new_height_px;
    aspect_ratio = static_cast <double> (width) / static_cast <double> (height);
    plane_size.y = plane_size.x / aspect_ratio;
    plane_left_up_corner_pos = plane_position.add (-right.mul (plane_size.x / 2.0)).add (up.mul (plane_size.y / 2.0));
}
