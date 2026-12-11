#pragma once
#include <cmath>
#include <cstdint>
#include <limits>
#include <immintrin.h>


namespace my_math
{
    inline constexpr float pi = 3.1415926536f;
    inline constexpr float e = 2.7182818285f;
    inline constexpr float phi = 1.6180339887f;
    inline constexpr float div_epsilon = 1e-8f;
    inline constexpr float len_sq_epsilon = 1e-12f;
    inline constexpr float cmp_epsilon = 1e-5f;
    inline constexpr float cmp_sq_epsilon = cmp_epsilon * cmp_epsilon;
    inline constexpr float ray_epsilon = 1e-4f;


    struct vec2
    {
        float x, y;


        vec2 () noexcept;
        vec2 (const float x_value, const float y_value) noexcept;


        [[nodiscard]] vec2 add (const vec2& other) const noexcept;
        void add_rw (const vec2& other) noexcept;
        [[nodiscard]] vec2 sub (const vec2& other) const noexcept;
        void sub_rw (const vec2& other) noexcept;
        [[nodiscard]] vec2 operator- () const noexcept;
        [[nodiscard]] vec2 mul (const float num) const noexcept;
        void mul_rw (const float num) noexcept;
        [[nodiscard]] vec2 div (const float num) const noexcept;
        void div_rw (const float num) noexcept;
        [[nodiscard]] vec2 operator* (const vec2& other) const noexcept;
        void operator*= (const vec2& other) noexcept;
        [[nodiscard]] float dot (const vec2& other) const noexcept;
        [[nodiscard]] float length_sq () const noexcept;
        [[nodiscard]] float length () const noexcept;
        [[nodiscard]] vec2 normalized () const noexcept;
        void normalize () noexcept;
        [[nodiscard]] bool operator== (const vec2& other) const noexcept;
        [[nodiscard]] bool operator!= (const vec2& other) const noexcept;
        [[nodiscard]] vec2 right_normal () const noexcept;
        [[nodiscard]] vec2 left_normal () const noexcept;
    };

    struct vec3
    {
        float x, y, z;


        vec3 () noexcept;
        vec3 (const float x_value, const float y_value, const float z_value) noexcept;


        [[nodiscard]] vec3 add (const vec3& other) const noexcept;
        void add_rw (const vec3& other) noexcept;
        [[nodiscard]] vec3 sub (const vec3& other) const noexcept;
        void sub_rw (const vec3& other) noexcept;
        [[nodiscard]] vec3 operator- () const noexcept;
        [[nodiscard]] vec3 mul (const float num) const noexcept;
        void mul_rw (const float num) noexcept;
        [[nodiscard]] vec3 div (const float num) const noexcept;
        void div_rw (const float num) noexcept;
        [[nodiscard]] vec3 operator* (const vec3& other) const noexcept;
        void operator*= (const vec3& other) noexcept;
        [[nodiscard]] float dot (const vec3& other) const noexcept;
        [[nodiscard]] vec3 cross (const vec3& other) const noexcept;
        [[nodiscard]] float length_sq () const noexcept;
        [[nodiscard]] float length () const noexcept;
        [[nodiscard]] vec3 normalized () const noexcept;
        void normalize () noexcept;
        [[nodiscard]] bool operator== (const vec3& other) const noexcept;
        [[nodiscard]] bool operator!= (const vec3& other) const noexcept;
    };


    [[nodiscard]] float deg_to_rad (const float deg) noexcept;
    [[nodiscard]] float rad_to_deg (const float rad) noexcept;

    [[nodiscard]] float clamped_value (const float value, const float min_value, const float max_value) noexcept;
    [[nodiscard]] vec2 clamped_vec2 (const vec2& vector2, const float min_value, const float max_value) noexcept;
    [[nodiscard]] vec3 clamped_vec3 (const vec3& vector3, const float min_value, const float max_value) noexcept;

    void clamp_value (float& value, const float min_value, const float max_value) noexcept;
    void clamp_vec2 (vec2& vector2, const float min_value, const float max_value) noexcept;
    void clamp_vec3 (vec3& vector3, const float min_value, const float max_value) noexcept;

    [[nodiscard]] float random_number_normalized () noexcept;
    [[nodiscard]] vec3 random_sphere_vector_uniform_normalized () noexcept;
    [[nodiscard]] vec3 random_sphere_vector_cosine_normalized (const vec3& normal) noexcept;

    [[nodiscard]] float linear_value_to_sRGB (const float value) noexcept;
    [[nodiscard]] vec3 linear_RGB_to_sRGB (const vec3& color) noexcept;
    void convert_linear_RGB_to_sRGB (vec3& color) noexcept;
}
