#pragma once
#include <cmath>
#include <cstdint>
#include <intrin.h>
#include <limits>


namespace my_math
{
	inline constexpr double div_epsilon = 1e-12;
	inline constexpr double len_epsilon = 1e-5;
	inline constexpr double len_sq_epsilon = len_epsilon * len_epsilon;
	inline constexpr double cmp_epsilon = 1e-6;
	inline constexpr double photon_epsilon = cmp_epsilon;

	inline constexpr double uint64_t_max = static_cast <double> (std::numeric_limits <std::uint64_t>::max ());
	inline constexpr double int64_t_max = static_cast <double> (std::numeric_limits <std::int64_t>::max ());
	inline constexpr double double_max = std::numeric_limits <double>::max ();

	inline constexpr double inv_uint64_t_max = 1.0 / uint64_t_max;
	inline constexpr double inv_int64_t_max = 1.0 / int64_t_max;
	inline constexpr double inv_double_max = 1.0 / double_max;
	
	inline constexpr double pi = 3.14159265358979;
	inline constexpr double e = 2.71828182845904;
	inline constexpr double phi = 1.61803398874989;

	struct vec2
	{
		double x, y;


		vec2 () noexcept;
		vec2 (const double x_value, const double y_value) noexcept;


		[[nodiscard]] vec2 operator- () const noexcept;

		[[nodiscard]] vec2 add (const vec2& other) const noexcept;
		void add_rw (const vec2& other) noexcept;

		[[nodiscard]] vec2 sub (const vec2& other) const noexcept;
		void sub_rw (const vec2& other) noexcept;

		[[nodiscard]] vec2 mul (const double num) const noexcept;
		void mul_rw (const double num) noexcept;

		[[nodiscard]] vec2 operator* (const vec2& other) const noexcept;
		void operator*= (const vec2& other) noexcept;

		[[nodiscard]] vec2 div (const double num) const noexcept;
		void div_rw (const double num) noexcept;

		[[nodiscard]] vec2 inv_vec () const noexcept;
		[[nodiscard]] vec2 operator/ (const vec2& other) const noexcept;
		void operator/= (const vec2& other) noexcept;

		[[nodiscard]] double dot (const vec2& other) const noexcept;
		[[nodiscard]] double cross (const vec2& other) const noexcept;
		[[nodiscard]] double length_sq () const noexcept;
		[[nodiscard]] double length () const noexcept;

		[[nodiscard]] vec2 normalized () const noexcept;
		void normalize () noexcept;

		[[nodiscard]] vec2 right_normal () const noexcept;
		[[nodiscard]] vec2 left_normal () const noexcept;

		[[nodiscard]] bool operator== (const vec2& other) const noexcept;
		[[nodiscard]] bool operator!= (const vec2& other) const noexcept;
	};

	struct vec3
	{
		double x, y, z;


		vec3 () noexcept;
		vec3 (const double x_value, const double y_value, const double z_value) noexcept;


		[[nodiscard]] vec3 operator- () const noexcept;

		[[nodiscard]] vec3 add (const vec3& other) const noexcept;
		void add_rw (const vec3& other) noexcept;

		[[nodiscard]] vec3 sub (const vec3& other) const noexcept;
		void sub_rw (const vec3& other) noexcept;

		[[nodiscard]] vec3 mul (const double num) const noexcept;
		void mul_rw (const double num) noexcept;

		[[nodiscard]] vec3 operator* (const vec3& other) const noexcept;
		void operator*= (const vec3& other) noexcept;

		[[nodiscard]] vec3 div (const double num) const noexcept;
		void div_rw (const double num) noexcept;

		[[nodiscard]] vec3 inv_vec () const noexcept;
		[[nodiscard]] vec3 operator/ (const vec3& other) const noexcept;
		void operator/= (const vec3& other) noexcept;

		[[nodiscard]] double dot (const vec3& other) const noexcept;
		[[nodiscard]] vec3 cross (const vec3& other) const noexcept;
		[[nodiscard]] double length_sq () const noexcept;
		[[nodiscard]] double length () const noexcept;

		[[nodiscard]] vec3 normalized () const noexcept;
		void normalize () noexcept;

		[[nodiscard]] bool operator== (const vec3& other) const noexcept;
		[[nodiscard]] bool operator!= (const vec3& other) const noexcept;
	};

	[[nodiscard]] double frac_part (const double num) noexcept;

	[[nodiscard]] double floored (const double num) noexcept;
	[[nodiscard]] double ceiled (const double num) noexcept;
	[[nodiscard]] double rounded (const double num) noexcept;

	void floor (double& num) noexcept;
	void ceil (double& num) noexcept;
	void round (double& num) noexcept;

	[[nodiscard]] double clamped_value (const double value, const double min, const double max) noexcept;
	[[nodiscard]] vec2 clamped_vec2 (const vec2& vec, const double min, const double max) noexcept;
	[[nodiscard]] vec3 clamped_vec3 (const vec3& vec, const double min, const double max) noexcept;

	void clamp_value (double& value, const double min, const double max) noexcept;
	void clamp_vec2 (vec2& vec, const double min, const double max) noexcept;
	void clamp_vec3 (vec3& vec, const double min, const double max) noexcept;

	[[nodiscard]] double mod (const double num, const double mod_num) noexcept;
	[[nodiscard]] double fac (const std::uint64_t num) noexcept;
	[[nodiscard]] double pow (const double num, const std::int64_t pow) noexcept;
	[[nodiscard]] double sqrt (const double num, const double accuracy) noexcept;
	[[nodiscard]] double sin (const double angle, const double accuracy) noexcept;
	[[nodiscard]] double cos (const double angle, const double accuracy) noexcept;
	[[nodiscard]] double tan (const double angle, const double accuracy) noexcept;
	[[nodiscard]] double calc_pi (const double accuracy) noexcept;
	[[nodiscard]] double calc_e (const double accuracy) noexcept;

	[[nodiscard]] double deg_to_rad (const double deg_value) noexcept;
	[[nodiscard]] double rad_to_deg (const double rad_value) noexcept;

	namespace random
	{
		[[nodiscard]] double rand_num_normalized () noexcept;
		[[nodiscard]] double rand_num_in_interval (const double min, const double max) noexcept;
		[[nodiscard]] bool probability_test (const double prob) noexcept;
		[[nodiscard]] vec2 rand_uniform_circle_vec (const double accuracy) noexcept;
		[[nodiscard]] vec3 rand_sphere_vec_unit_norm (const double accuracy) noexcept;
		[[nodiscard]] double MC_sqrt (const double num, const double accuracy) noexcept;
	}
}
