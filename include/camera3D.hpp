#pragma once
#include <math.hpp>


class Camera3D
{
	private:

        my_math::vec3 origin;
        my_math::vec3 target;
        my_math::vec3 direction;
        my_math::vec3 right;
        my_math::vec3 up;
        double aspect_ratio;
        double horizontal_FOV_degrees;
        double horizontal_FOV;
        int width;
        int height;
        my_math::vec3 plane_position;
        my_math::vec2 plane_size;
        my_math::vec3 plane_left_up_corner_pos;

    public:

        Camera3D
        (
            const my_math::vec3& origin_vec,
            const my_math::vec3& target_vec,
            const double horizontal_FOV_degrees_value,
            const int width_px,
            const int height_px

        ) noexcept;

        [[nodiscard]] my_math::vec2 get_size () const noexcept;
        [[nodiscard]] my_math::vec2 get_plane_size () const noexcept;
        [[nodiscard]] my_math::vec3 get_right () const noexcept;
        [[nodiscard]] my_math::vec3 get_up () const noexcept;
        [[nodiscard]] my_math::vec3 get_origin () const noexcept;
        [[nodiscard]] my_math::vec3 get_plane_corner () const noexcept;

        void set_origin (const my_math::vec3& new_origin) noexcept;
        void set_target (const my_math::vec3& new_target) noexcept;
        void set_horizontal_FOV_degrees (const float new_horizontal_FOV_degrees) noexcept;
        void set_size (const int new_width_px, const int new_height_px) noexcept;
};
