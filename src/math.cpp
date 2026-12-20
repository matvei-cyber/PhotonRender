#include "math.hpp"


namespace my_math
{
	vec2::vec2 () noexcept : x (0.0), y (0.0) {}
	vec2::vec2 (const double x_value, const double y_value) noexcept : x (x_value), y (y_value) {}


	[[nodiscard]] vec2 vec2::operator- () const noexcept
	{
		return vec2
		{
			-(this -> x),
			-(this -> y)
		};
	}


	[[nodiscard]] vec2 vec2::add (const vec2& other) const noexcept
	{
		return vec2
		{
			this -> x + other.x,
			this -> y + other.y
		};
	}

	void vec2::add_rw (const vec2& other) noexcept
	{
		*this = this -> add (other);
	}


	[[nodiscard]] vec2 vec2::sub (const vec2& other) const noexcept
	{
		return vec2
		{
			this -> x - other.x,
			this -> y - other.y
		};
	}

	void vec2::sub_rw (const vec2& other) noexcept
	{
		*this = this -> sub (other);
	}


	[[nodiscard]] vec2 vec2::mul (const double num) const noexcept
	{
		return vec2
		{
			this -> x * num,
			this -> y * num
		};
	}

	void vec2::mul_rw (const double num) noexcept
	{
		*this = this -> mul (num);
	}


	[[nodiscard]] vec2 vec2::operator* (const vec2& other) const noexcept
	{
		return vec2
		{
			this -> x * other.x,
			this -> y * other.y
		};
	}

	void vec2::operator*= (const vec2& other) noexcept
	{
		*this = *this * other;
	}


	[[nodiscard]] vec2 vec2::div (const double num) const noexcept
	{
		if (std::fabs (num) > div_epsilon)
		{
			const double inv_num = 1.0 / num;

			return vec2
			{
				this -> x * inv_num,
				this -> y * inv_num
			};
		}

		return vec2
		{
			NAN,
			NAN
		};
	}

	void vec2::div_rw (const double num) noexcept
	{
		*this = this -> div (num);
	}


	[[nodiscard]] vec2 vec2::inv_vec () const noexcept
	{
		if
		(
			(std::fabs (this -> x) > div_epsilon) &&
			(std::fabs (this -> y) > div_epsilon)
		)
		{
			return vec2
			{
				1.0 / this -> x,
				1.0 / this -> y
			};
		}

		return vec2
		{
			NAN,
			NAN
		};
	}

	[[nodiscard]] vec2 vec2::operator/ (const vec2& other) const noexcept
	{
		if
		(
			(std::fabs (other.x) > div_epsilon) &&
			(std::fabs (other.y) > div_epsilon)
		)
		{
			const vec2 inv_other = other.inv_vec ();
			return *this * inv_other;
		}

		return vec2
		{
			NAN,
			NAN
		};
	}

	void vec2::operator/= (const vec2& other) noexcept
	{
		*this = *this / other;
	}


	[[nodiscard]] double vec2::dot (const vec2& other) const noexcept
	{
		return (this -> x * other.x) + (this -> y * other.y);
	}

	[[nodiscard]] double vec2::cross (const vec2& other) const noexcept
	{
		return (this -> x * other.y) - (this -> y * other.x);
	}

	[[nodiscard]] double vec2::length_sq () const noexcept
	{
		return this -> dot (*this);
	}

	[[nodiscard]] double vec2::length () const noexcept
	{
		const double len_sq = this -> length_sq ();

		if (len_sq > len_sq_epsilon)
		{
			return std::sqrt (len_sq);
		}

		return 0.0;
	}


	[[nodiscard]] vec2 vec2::normalized () const noexcept
	{
		const double len = this -> length_sq ();

		if (len > len_sq_epsilon)
		{
			return this -> div (std::sqrt (len));
		}

		return vec2
		{
			NAN,
			NAN
		};
	}

	void vec2::normalize () noexcept
	{
		*this = this -> normalized ();
	}


	[[nodiscard]] vec2 vec2::right_normal () const noexcept
	{
		return vec2
		{
			this -> y,
			-(this -> x)
		};
	}

	[[nodiscard]] vec2 vec2::left_normal () const noexcept
	{
		return vec2
		{
			-(this -> y),
			this -> x
		};
	}


	[[nodiscard]] bool vec2::operator== (const vec2& other) const noexcept
	{
		return other.sub (*this).length_sq () <= len_sq_epsilon;
	}

	[[nodiscard]] bool vec2::operator!= (const vec2& other) const noexcept
	{
		return !(*this == other);
	}




	vec3::vec3 () noexcept : x (0.0), y (0.0), z (0.0) {}
	vec3::vec3 (const double x_value, const double y_value, const double z_value) noexcept : x (x_value), y (y_value), z (z_value) {}


	[[nodiscard]] vec3 vec3::operator- () const noexcept
	{
		return vec3
		{
			-(this -> x),
			-(this -> y),
			-(this -> z)
		};
	}


	[[nodiscard]] vec3 vec3::add (const vec3& other) const noexcept
	{
		return vec3
		{
			this -> x + other.x,
			this -> y + other.y,
			this -> z + other.z
		};
	}

	void vec3::add_rw (const vec3& other) noexcept
	{
		*this = this -> add (other);
	}


	[[nodiscard]] vec3 vec3::sub (const vec3& other) const noexcept
	{
		return vec3
		{
			this -> x - other.x,
			this -> y - other.y,
			this -> z - other.z
		};
	}

	void vec3::sub_rw (const vec3& other) noexcept
	{
		*this = this -> sub (other);
	}


	[[nodiscard]] vec3 vec3::mul (const double num) const noexcept
	{
		return vec3
		{
			this -> x * num,
			this -> y * num,
			this -> z * num
		};
	}

	void vec3::mul_rw (const double num) noexcept
	{
		*this = this -> mul (num);
	}


	[[nodiscard]] vec3 vec3::operator* (const vec3& other) const noexcept
	{
		return vec3
		{
			this -> x * other.x,
			this -> y * other.y,
			this -> z * other.z
		};
	}

	void vec3::operator*= (const vec3& other) noexcept
	{
		*this = *this * other;
	}


	[[nodiscard]] vec3 vec3::div (const double num) const noexcept
	{
		if (std::fabs (num) > div_epsilon)
		{
			const double inv_num = 1.0 / num;

			return vec3
			{
				this -> x * inv_num,
				this -> y * inv_num,
				this -> z * inv_num
			};
		}

		return vec3
		{
			NAN,
			NAN,
			NAN
		};
	}

	void vec3::div_rw (const double num) noexcept
	{
		*this = this -> div (num);
	}


	[[nodiscard]] vec3 vec3::inv_vec () const noexcept
	{
		if
			(
			(std::fabs (this -> x) > div_epsilon) &&
			(std::fabs (this -> y) > div_epsilon) &&
			(std::fabs (this -> z) > div_epsilon)
			)
		{
			return vec3
			{
				1.0 / this -> x,
				1.0 / this -> y,
				1.0 / this -> z
			};
		}

		return vec3
		{
			NAN,
			NAN,
			NAN
		};
	}

	[[nodiscard]] vec3 vec3::operator/ (const vec3& other) const noexcept
	{
		if
		(
			(std::fabs (other.x) > div_epsilon) &&
			(std::fabs (other.y) > div_epsilon) &&
			(std::fabs (other.z) > div_epsilon)
		)
		{
			const vec3 inv_other =
			{
				1.0 / other.x,
				1.0 / other.y,
				1.0 / other.z
			};

			return *this * inv_other;
		}

		return vec3
		{
			NAN,
			NAN,
			NAN
		};
	}

	void vec3::operator/= (const vec3& other) noexcept
	{
		*this = *this / other;
	}


	[[nodiscard]] double vec3::dot (const vec3& other) const noexcept
	{
		return (this -> x * other.x) + (this -> y * other.y) + (this -> z * other.z);
	}

	[[nodiscard]] vec3 vec3::cross (const vec3& other) const noexcept
	{
		return vec3
		{
			(this -> y * other.z) - (this -> z * other.y),
			(this -> z * other.x) - (this -> x * other.z),
			(this -> x * other.y) - (this -> y * other.x)
		};
	}

	[[nodiscard]] double vec3::length_sq () const noexcept
	{
		return this -> dot (*this);
	}

	[[nodiscard]] double vec3::length () const noexcept
	{
		const double len_sq = this -> length_sq ();

		if (len_sq > len_sq_epsilon)
		{
			return std::sqrt (len_sq);
		}

		return 0.0;
	}


	[[nodiscard]] vec3 vec3::normalized () const noexcept
	{
		const double len = this -> length_sq ();

		if (len > len_sq_epsilon)
		{
			return this -> div (std::sqrt (len));
		}

		return vec3
		{
			NAN,
			NAN,
			NAN
		};
	}

	void vec3::normalize () noexcept
	{
		*this = this -> normalized ();
	}


	[[nodiscard]] bool vec3::operator== (const vec3& other) const noexcept
	{
		return other.sub (*this).length_sq () <= len_sq_epsilon;
	}

	[[nodiscard]] bool vec3::operator!= (const vec3& other) const noexcept
	{
		return !(*this == other);
	}




	[[nodiscard]] double frac_part (const double num) noexcept
	{
		return num - static_cast <double> (static_cast <std::int64_t> (num));
	}

	[[nodiscard]] double floored (const double num) noexcept
	{
		if (num > div_epsilon)
		{
			if (frac_part (num) < div_epsilon)
			{
				return num;
			}

			return num - frac_part (num);
		}

		if (num < -div_epsilon)
		{
			if (frac_part (num) > -div_epsilon)
			{
				return num;
			}

			return num - frac_part (num) - 1.0;
		}

		return 0.0;
	}

	[[nodiscard]] double ceiled (const double num) noexcept
	{
		if (num > div_epsilon)
		{
			if (frac_part (num) < div_epsilon)
			{
				return num;
			}

			return num - frac_part (num) + 1.0;
		}

		if (num < -div_epsilon)
		{
			if (frac_part (num) < -div_epsilon)
			{
				return num;
			}

			return num - frac_part (num);
		}

		return 0.0;
	}

	[[nodiscard]] double rounded (const double num) noexcept
	{
		if (num > div_epsilon)
		{
			if (frac_part (num) < 0.5)
			{
				return floored (num);
			}

			return ceiled (num);
		}

		if (num < -div_epsilon)
		{
			if (std::fabs (frac_part (num)) < 0.5)
			{
				return ceiled (num);
			}

			return floored (num);
		}

		return 0.0;
	}




	void floor (double& num) noexcept
	{
		num = floored (num);
	}

	void ceil (double& num) noexcept
	{
		num = ceiled (num);
	}

	void round (double& num) noexcept
	{
		num = rounded (num);
	}




	[[nodiscard]] double clamped_value (const double value, const double min, const double max) noexcept
	{
		if (value > max)
		{
			return max;
		}

		if (value < min)
		{
			return min;
		}

		return value;
	}

	[[nodiscard]] vec2 clamped_vec2 (const vec2& vec, const double min, const double max) noexcept
	{
		return vec2
		{
			clamped_value (vec.x, min, max),
			clamped_value (vec.y, min, max)
		};
	}

	[[nodiscard]] vec3 clamped_vec3 (const vec3& vec, const double min, const double max) noexcept
	{
		return vec3
		{
			clamped_value (vec.x, min, max),
			clamped_value (vec.y, min, max),
			clamped_value (vec.z, min, max)
		};
	}




	void clamp_value (double& value, const double min, const double max) noexcept
	{
		value = clamped_value (value, min, max);
	}

	void clamp_vec2 (vec2& vec, const double min, const double max) noexcept
	{
		vec = clamped_vec2 (vec, min, max);
	}

	void clamp_vec3 (vec3& vec, const double min, const double max) noexcept
	{
		vec = clamped_vec3 (vec, min, max);
	}




	[[nodiscard]] double mod (const double num, const double mod_num) noexcept
	{
		double mid_num = num / mod_num;
		floor (mid_num);
		mid_num *= mod_num;
		return num - mid_num;
	}

	[[nodiscard]] double fac (const std::uint64_t num) noexcept
	{
		double prod = 1.0;

		for (std::uint64_t i = 1; i <= num; i ++)
		{
			prod *= static_cast <double> (i);
		}

		return prod;
	}

	[[nodiscard]] double pow (const double num, const std::int64_t pow) noexcept
	{
		if (pow == 0)
		{
			return 1.0;
		}

		double prod = 1;

		if (pow > 0)
		{
			for (std::uint64_t i = 0; i < static_cast <std::uint64_t> (std::abs (pow)); i ++)
			{
				prod *= num;
			}

			return prod;
		}

		for (std::uint64_t i = 0; i < static_cast <std::uint64_t> (std::abs (pow)); i++)
		{
			prod /= num;
		}

		return prod;
	}

	[[nodiscard]] double sqrt (const double num, const double accuracy) noexcept
	{
		if (num < div_epsilon)
		{
			return NAN;
		}

		std::uint64_t i = 0;
		double current_apprx = (0.075 * num) + 3.334;
		double new_apprx;

		while (true)
		{
			new_apprx = 0.5 * (current_apprx + (num / current_apprx));

			if (std::fabs (current_apprx - new_apprx) >= accuracy)
			{
				current_apprx = new_apprx;
				i ++;
				continue;
			}

			break;
		}

		return current_apprx;
	}

	[[nodiscard]] double sin (const double angle, const double accuracy) noexcept
	{
		std::int64_t i = 0;
		double apprx = 0;
		const double clamped_angle = my_math::mod (angle, 2.0 * pi);

		while (true)
		{
			const double new_part =
				(my_math::pow (-1.0, i) *
				my_math::pow (clamped_angle, (2 * i) + 1)) /
				fac (static_cast <std::uint64_t> ((2 * i) + 1));

			if (std::fabs (new_part) >= accuracy)
			{
				apprx += new_part;
				i ++;
				continue;
			}

			break;
		}

		return apprx;
	}

	[[nodiscard]] double cos (const double angle, const double accuracy) noexcept
	{
		std::int64_t i = 0;
		double apprx = 0;
		const double clamped_angle = my_math::mod (angle, 2.0 * pi);

		while (true)
		{
			const double new_part =
				(my_math::pow (-1.0, i) *
				my_math::pow (clamped_angle, 2 * i)) /
				fac (static_cast <std::uint64_t> (2 * i));

			if (std::fabs (new_part) >= accuracy)
			{
				apprx += new_part;
				i ++;
				continue;
			}

			break;
		}

		return apprx;
	}

	[[nodiscard]] double tan (const double angle, const double accuracy) noexcept
	{
		return sin (angle, accuracy) / cos (angle, accuracy);
	}

	[[nodiscard]] double calc_pi (const double accuracy) noexcept
	{
		double apprx = 3.0;
		std::uint64_t i = 1;

		while (true)
		{
			const double new_part =
				(4.0 * my_math::pow (-1.0, static_cast <std::int64_t> (i - 1))) /
				static_cast <double> ((2 * i) * ((2 * i) + 1) * ((2 * i) + 2));

			if (std::fabs (new_part) >= accuracy)
			{
				apprx += new_part;
				i ++;
				continue;
			}

			break;
		}

		return apprx;
	}

	[[nodiscard]] double calc_e (const double accuracy) noexcept
	{
		double apprx = 0;
		std::uint64_t i = 0;

		while (true)
		{
			 const double new_part = 1.0 / fac (i);

			 if (new_part >= accuracy)
			 {
				 apprx += new_part;
				 i ++;
				 continue;
			 }

			 break;
		}

		return apprx;
	}




	namespace random
	{
		[[nodiscard]] double rand_num_normalized () noexcept
		{
			std::uint64_t rand = 0;

			while (true)
			{
				if (_rdseed64_step (&rand))
				{
					return rand * inv_uint64_t_max;
				}

				_mm_pause ();
			}
		}

		[[nodiscard]] double rand_num_in_interval (const double min, const double max) noexcept
		{
			const double rand = rand_num_normalized ();
			const double interval = max - min;
			const double shift = rand * interval;
			return min + shift;
		}

		[[nodiscard]] bool probability_test (const double prob) noexcept
		{
			const double rand = rand_num_normalized ();
			return rand <= prob;
		}

		[[nodiscard]] vec2 rand_uniform_circle_vec (const double accuracy) noexcept
		{
			const double theta = rand_num_in_interval (0.0, 2.0 * pi);

			return vec2
			{
				my_math::cos (theta, accuracy),
				my_math::sin (theta, accuracy)
			};
		}

		[[nodiscard]] vec3 rand_sphere_vec_unit_norm (const double accuracy) noexcept
		{
			vec2 circle_vec = rand_uniform_circle_vec (accuracy);
			const double z = rand_num_in_interval (-1.0, 1.0);
			const double r = my_math::sqrt (1.0 - (z * z), accuracy);

			return vec3
			{
				r * circle_vec.x,
				r * circle_vec.y,
				z
			};
		}

		[[nodiscard]] double MC_sqrt (const double num, const double accuracy) noexcept
		{
			double min = 0.0;
			double max = (0.075 * num) + 3.334;
			double guess;

			while (true)
			{
				if ((max - min) >= accuracy)
				{
					guess = rand_num_in_interval (min, max);

					if (my_math::pow (guess, 2) > num)
					{
						max = guess;
					}

					if (my_math::pow (guess, 2) < num)
					{
						min = guess;
					}

					continue;
				}

				return (min + max) / 2.0;
			}
		}
	}
}
