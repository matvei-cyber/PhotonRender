#include <geometry/object.hpp>
#include <geometry/sphere.hpp>
#include <material/diffuse.hpp>
#include <SFML/Graphics.hpp>
#include <camera3D.hpp>
#include <emitter.hpp>
#include <funcs.hpp>
#include <math.hpp>
#include <photon.hpp>


int main ()
{
	BSDF* mat1 = new Diffuse {my_math::vec3 {0.85f, 0.85f, 0.85f}};
	Object* obj1 = new Sphere {my_math::vec3 {}, 1.0f, mat1};

	Emitter* lamp = new Emitter {my_math::vec3 {1.0f, 1.0f, 1.0f}, 10.0f};
	Object* obj2 = new Sphere {my_math::vec3 {4.0f, 4.0f, 4.0f}, 2.5f, lamp};

	std::vector <Object*> scene = {obj1, obj2};
	camera3D camera = {my_math::vec3 {5.0f, -5.0f, 5.0f}, my_math::vec3 {}, 640, 360, 90.0f, my_math::vec3 {0.0f, 0.0f, 1.0f}};
    my_math::vec2 camera_size = camera.get_size ();
	const unsigned int width = static_cast <const unsigned int> (camera_size.x);
	const unsigned int height = static_cast <const unsigned int> (camera_size.y);
    int pixel_count = width * height;

	int max_bounces = 2;
	int max_samples = 512;

	std::vector <my_math::vec3> render_buffer (static_cast <std::vector <my_math::vec3>::size_type> (pixel_count), my_math::vec3 {});
	std::vector <uint8_t> pixels (width * height * 4);

    sf::Texture texture;
    if (!texture.resize (sf::Vector2u {width, height}))
    {
        std::cerr << "ERROR: unable to resize texture to screen size.\n";
        return 1;
    }
    sf::Sprite sprite (texture);

    std::cout << "Starting render: " << max_samples << " samples, " << max_bounces << " ray bounces, " << camera_size.x << " x " << camera_size.y << " px." << std::endl;
    render_frame (max_samples, camera, scene, max_bounces, render_buffer);

    for (size_t i = 0; i < render_buffer.size (); i++)
    {
        my_math::clamp_vec3 (render_buffer [i], 0.0f, 1.0f);
        my_math::convert_linear_RGB_to_sRGB (render_buffer [i]);

        pixels [i * 4] = static_cast<uint8_t> (my_math::clamped_value (render_buffer [i].x, 0.0f, 1.0f) * 255.0f);
        pixels [i * 4 + 1] = static_cast<uint8_t> (my_math::clamped_value (render_buffer [i].y, 0.0f, 1.0f) * 255.0f);
        pixels [i * 4 + 2] = static_cast<uint8_t> (my_math::clamped_value (render_buffer [i].z, 0.0f, 1.0f) * 255.0f);
        pixels [i * 4 + 3] = 255;
    }

    sf::RenderWindow window = SFML_window_init (camera);
    texture.update (pixels.data ());

    while (window.isOpen ())
    {
        while (const std::optional event = window.pollEvent ())
        {
            was_window_closed (window, event);
            close_window_esc (window, event);
        }

        window.clear ();
        window.draw (sprite);
        window.display ();
    }

    return 0;
}
