#pragma once
#include "math.hpp"


class camera3D
{
    private:

        my_math::vec3 origin;
        my_math::vec3 target;
        my_math::vec3 direction;
        int width;
        int height;
        float aspect_ratio;
        float FOV_degrees;
        float FOV;
        my_math::vec3 plane_position;
        my_math::vec2 plane_size;
        my_math::vec3 world_up;
        my_math::vec3 right;
        my_math::vec3 up;

    public:
        
        camera3D
        (
            const my_math::vec3& origin_vec,
            const my_math::vec3& target_vec,
            const int width_px,
            const int height_px,
            const float FOV_degrees_value,
            const my_math::vec3& world_up_vec

        ) noexcept;


        [[nodiscard]] my_math::vec3 get_origin () const noexcept;
        [[nodiscard]] my_math::vec2 get_size () const noexcept;
        [[nodiscard]] my_math::vec2 get_plane_size () const noexcept;
        [[nodiscard]] my_math::vec3 get_right () const noexcept;
        [[nodiscard]] my_math::vec3 get_up () const noexcept;
        [[nodiscard]] my_math::vec3 get_plane_left_up_corner () const noexcept;
};
