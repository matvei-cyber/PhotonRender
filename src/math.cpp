#include "math.hpp"


namespace my_math
{
    vec2::vec2 () noexcept
    {
        x = 0.0f;
        y = 0.0f;
    }

    vec2::vec2 (const float x_value, const float y_value) noexcept
    {
        x = x_value;
        y = y_value;
    }


    [[nodiscard]] vec2 vec2::add (const vec2& other) const noexcept
    {
        return vec2
        {
            x + other.x,
            y + other.y
        };
    }

    void vec2::add_rw (const vec2& other) noexcept
    {
        x += other.x;
        y += other.y;
    }

    [[nodiscard]] vec2 vec2::sub (const vec2& other) const noexcept
    {
        return vec2
        {
            x - other.x,
            y - other.y
        };
    }

    void vec2::sub_rw (const vec2& other) noexcept
    {
        x -= other.x;
        y -= other.y;
    }

    [[nodiscard]] vec2 vec2::operator- () const noexcept
    {
        return vec2
        {
            -x,
            -y
        };
    }

    [[nodiscard]] vec2 vec2::mul (const float num) const noexcept
    {
        return vec2
        {
            x * num,
            y * num
        };
    }

    void vec2::mul_rw (const float num) noexcept
    {
        x *= num;
        y *= num;
    }

    [[nodiscard]] vec2 vec2::div (const float num) const noexcept
    {
        if (std::fabsf (num) >= div_epsilon)
        {
            float inv_num = 1.0f / num;

            return vec2
            {
                x * inv_num,
                y * inv_num
            };
        }

        return *this;
    }

    void vec2::div_rw (const float num) noexcept
    {
        if (std::fabsf (num) >= div_epsilon)
        {
            float inv_num = 1.0f / num;

            x *= inv_num;
            y *= inv_num;
        }
    }

    [[nodiscard]] vec2 vec2::operator* (const vec2& other) const noexcept
    {
        return vec2
        {
            x * other.x,
            y * other.y
        };
    }

    void vec2::operator*= (const vec2& other) noexcept
    {
        x *= other.x;
        y *= other.y;
    }

    [[nodiscard]] float vec2::dot (const vec2& other) const noexcept
    {
        return (x * other.x) + (y * other.y);
    }

    [[nodiscard]] float vec2::length_sq () const noexcept
    {
        return this -> dot (*this);
    }

    [[nodiscard]] float vec2::length () const noexcept
    {
        float len_sq = this -> length_sq ();

        if (len_sq >= len_sq_epsilon)
        {
            return std::sqrtf (len_sq);
        }

        return 0.0f;
    }

    [[nodiscard]] vec2 vec2::normalized () const noexcept
    {
        float len = this -> length ();

        if (len >= div_epsilon)
        {
            float inv_len = 1.0f / len;

            return vec2
            {
                x * inv_len,
                y * inv_len
            };
        }

        return *this;
    }

    void vec2::normalize () noexcept
    {
        *this = this -> normalized ();
    }

    [[nodiscard]] bool vec2::operator== (const vec2& other) const noexcept
    {
        if (other.sub (*this).length_sq () >= cmp_sq_epsilon)
        {
            return false;
        }

        return true;
    }

    [[nodiscard]] bool vec2::operator!= (const vec2& other) const noexcept
    {
        return !(*this == other);
    }

    [[nodiscard]] vec2 vec2::right_normal () const noexcept
    {
        return vec2
        {
            y,
            -x
        };
    }

    [[nodiscard]] vec2 vec2::left_normal () const noexcept
    {
        return vec2
        {
            -y,
            x
        };
    }




    vec3::vec3 () noexcept
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }

    vec3::vec3 (const float x_value, const float y_value, const float z_value) noexcept
    {
        x = x_value;
        y = y_value;
        z = z_value;
    }


    [[nodiscard]] vec3 vec3::add (const vec3& other) const noexcept
    {
        return vec3
        {
            x + other.x,
            y + other.y,
            z + other.z
        };
    }

    void vec3::add_rw (const vec3& other) noexcept
    {
        x += other.x;
        y += other.y;
        z += other.z;
    }

    [[nodiscard]] vec3 vec3::sub (const vec3& other) const noexcept
    {
        return vec3
        {
            x - other.x,
            y - other.y,
            z - other.z
        };
    }

    void vec3::sub_rw (const vec3& other) noexcept
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
    }

    [[nodiscard]] vec3 vec3::operator- () const noexcept
    {
        return vec3
        {
            -x,
            -y,
            -z
        };
    }

    [[nodiscard]] vec3 vec3::mul (const float num) const noexcept
    {
        return vec3
        {
            x * num,
            y * num,
            z * num
        };
    }

    void vec3::mul_rw (const float num) noexcept
    {
        x *= num;
        y *= num;
        z *= num;
    }

    [[nodiscard]] vec3 vec3::div (const float num) const noexcept
    {
        if (std::fabsf (num) >= div_epsilon)
        {
            float inv_num = 1.0f / num;

            return vec3
            {
                x * inv_num,
                y * inv_num,
                z * inv_num
            };
        }

        return *this;
    }

    void vec3::div_rw (const float num) noexcept
    {
        if (std::fabsf (num) >= div_epsilon)
        {
            float inv_num = 1.0f / num;

            x *= inv_num;
            y *= inv_num;
            z *= inv_num;
        }
    }

    [[nodiscard]] vec3 vec3::operator* (const vec3& other) const noexcept
    {
        return vec3
        {
            x * other.x,
            y * other.y,
            z * other.z
        };
    }

    void vec3::operator*= (const vec3& other) noexcept
    {
        x *= other.x;
        y *= other.y;
        z *= other.z;
    }

    [[nodiscard]] float vec3::dot (const vec3& other) const noexcept
    {
        return (x * other.x) + (y * other.y) + (z * other.z);
    }

    [[nodiscard]] vec3 vec3::cross (const vec3& other) const noexcept
    {
        return vec3
        {
            (y * other.z) - (z * other.y),
            (z * other.x) - (x * other.z),
            (x * other.y) - (y * other.x)
        };
    }

    [[nodiscard]] float vec3::length_sq () const noexcept
    {
        return this -> dot (*this);
    }

    [[nodiscard]] float vec3::length () const noexcept
    {
        float len_sq = this -> length_sq ();

        if (len_sq >= len_sq_epsilon)
        {
            return std::sqrtf (len_sq);
        }

        return 0.0f;
    }

    [[nodiscard]] vec3 vec3::normalized () const noexcept
    {
        float len = this -> length ();

        if (len >= div_epsilon)
        {
            float inv_len = 1.0f / len;

            return vec3
            {
                x * inv_len,
                y * inv_len,
                z * inv_len
            };
        }

        return *this;
    }

    void vec3::normalize () noexcept
    {
        *this = this -> normalized ();
    }

    [[nodiscard]] bool vec3::operator== (const vec3& other) const noexcept
    {
        if (other.sub (*this).length_sq () >= cmp_sq_epsilon)
        {
            return false;
        }

        return true;
    }

    [[nodiscard]] bool vec3::operator!= (const vec3& other) const noexcept
    {
        return !(*this == other);
    }



    [[nodiscard]] float deg_to_rad (const float deg) noexcept
    {
        return (deg * pi) / 180.0f;
    }

    [[nodiscard]] float rad_to_deg (const float rad) noexcept
    {
        return (rad * 180.0f) / pi;
    }



    [[nodiscard]] float clamped_value (const float value, const float min_value, const float max_value) noexcept
    {
        if (value < min_value)
        {
            return min_value;
        }

        if (value > max_value)
        {
            return max_value;
        }

        return value;
    }

    [[nodiscard]] vec2 clamped_vec2 (const vec2& vector2, const float min_value, const float max_value) noexcept
    {
        return vec2
        {
            clamped_value (vector2.x, min_value, max_value),
            clamped_value (vector2.y, min_value, max_value)
        };
    }

    [[nodiscard]] vec3 clamped_vec3 (const vec3& vector3, const float min_value, const float max_value) noexcept
    {
        return vec3
        {
            clamped_value (vector3.x, min_value, max_value),
            clamped_value (vector3.y, min_value, max_value),
            clamped_value (vector3.z, min_value, max_value)
        };
    }




    void clamp_value (float& value, const float min_value, const float max_value) noexcept
    {
        value = clamped_value (value, min_value, max_value);
    }

    void clamp_vec2 (vec2& vector2, const float min_value, const float max_value) noexcept
    {
        vector2 = clamped_vec2 (vector2, min_value, max_value);
    }

    void clamp_vec3 (vec3& vector3, const float min_value, const float max_value) noexcept
    {
        vector3 = clamped_vec3 (vector3, min_value, max_value);
    }




    [[nodiscard]] float random_number_normalized () noexcept
    {
        std::uint32_t rand = 0;
        bool success = false;

        while (!success)
        {
            if (_rdseed32_step (&rand))
            {
                success = true;
            }

            _mm_pause ();
        }

        return static_cast <float> (rand) / static_cast <float> (std::numeric_limits <std::uint32_t> ::max ());
    }

    [[nodiscard]] vec3 random_sphere_vector_uniform_normalized () noexcept
    {
        vec3 rand_vec;
        float len_sq;

        while (true)
        {
            rand_vec =
            {
                (random_number_normalized () * 2.0f) - 1.0f,
                (random_number_normalized () * 2.0f) - 1.0f,
                (random_number_normalized () * 2.0f) - 1.0f
            };

            len_sq = rand_vec.length_sq ();

            if ((len_sq <= 1.0f) && (len_sq >= len_sq_epsilon))
            {
                return rand_vec.normalized ();
            }
        }
    }

    [[nodiscard]] vec3 random_sphere_vector_cosine_normalized (const my_math::vec3& normal) noexcept
    {
        vec3 rand_vec = random_sphere_vector_uniform_normalized ();
        vec3 cosine_vec = rand_vec.add (normal);

        if (cosine_vec.length_sq () >= len_sq_epsilon)
        {
            return cosine_vec.normalized ();
        }

        return normal;
    }




    [[nodiscard]] float linear_value_to_sRGB (const float value) noexcept
    {
        float r_value = clamped_value (value, 0.0f, 1.0f);

        if (r_value > 0.0031308f)
        {
            return (1.055f * std::powf (r_value, (1.0f / 2.4f))) - 0.055f;
        }

        return r_value * 12.92f;
    }

    [[nodiscard]] vec3 linear_RGB_to_sRGB (const vec3& color) noexcept
    {
        return vec3
        {
            linear_value_to_sRGB (color.x),
            linear_value_to_sRGB (color.y),
            linear_value_to_sRGB (color.z)
        };
    }

    void convert_linear_RGB_to_sRGB (vec3& color) noexcept
    {
        color = linear_RGB_to_sRGB (color);
    }
}
