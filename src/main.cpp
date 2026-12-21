#include <funcs.hpp>
#include <iostream>
#include <iomanip>


int main ()
{
	Camera3D camera = {my_math::vec3 {0.0, 0.0, 0.0}, my_math::vec3 {1.0, 0.0, 0.0}, 90.0, 1920, 1080};
	std::vector <std::vector <my_math::vec3>> cords = calculate_screen_vector_pixel_cords_3D (camera);
	return 0;
}
