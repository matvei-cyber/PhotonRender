#include <funcs.hpp>


my_math::vec3 calculate_pixel_cords_3D (const Camera3D& camera, const int x, const int y) noexcept
{
    const my_math::vec2 camera_size = camera.get_size ();
    const my_math::vec2 camera_plane_size = camera.get_plane_size ();
    const my_math::vec3 camera_right = camera.get_right ();
    const my_math::vec3 camera_up = camera.get_up ();
    const my_math::vec3 camera_plane_corner = camera.get_plane_corner ();
    const double px_radius = camera_plane_size.x / (2.0 * camera_size.x);

    const double rel_px_x_pos = px_radius + (x * 2.0 * px_radius);
    const double rel_px_y_pos = px_radius + (y * 2.0 * px_radius);

    const my_math::vec3 px_pos = camera_plane_corner.add (camera_right.mul (rel_px_x_pos)).sub (camera_up.mul (rel_px_y_pos));
    return px_pos;
}

std::vector <std::vector <my_math::vec3>> calculate_screen_vector_pixel_cords_3D (const Camera3D& camera) noexcept
{
    const my_math::vec2 camera_size = camera.get_size ();
    const int camera_x = static_cast <int> (camera_size.x);
    const int camera_y = static_cast <int> (camera_size.y);
    std::vector <std::vector <my_math::vec3>> cords
    (
        static_cast <size_t> (camera_x),
        std::vector <my_math::vec3> (static_cast <size_t> (camera_y), my_math::vec3 {})
    );

    for (int y = 0; y < camera_y; y ++)
    {
        for (int x = 0; x < camera_x; x ++)
        {
            cords [x][y] = calculate_pixel_cords_3D (camera, x, y);
        }
    }

    return cords;
}




Photon cast_photon (const Camera3D& camera, const std::vector <std::vector <my_math::vec3>>& pixel_cords, const int x, const int y) noexcept
{
    const my_math::vec3 camera_origin = camera.get_origin ();
    const my_math::vec3 photon_target = pixel_cords [x][y];
    const my_math::vec3 photon_dir = photon_target.sub (camera_origin).normalized ();
    Photon new_photon = {camera_origin, photon_dir};
    return new_photon;
}

my_math::vec3 trace_photon (const std::vector <Object*>& scene, Photon& current_photon, const int max_bounces) noexcept
{
    bool is_hit;

    while (current_photon.bounces < max_bounces)
    {
        is_hit = false;

        for (const auto& obj : scene)
        {
            if (obj -> intersect (current_photon))
            {
                is_hit = true;
            }
        }

        if (!is_hit)
        {
            return my_math::vec3 {};
        }

        if (current_photon.info.emitter != nullptr)
        {
            const my_math::vec3 radiance = current_photon.info.emitter -> color.mul (current_photon.info.emitter -> power);
            return current_photon.spectrum * radiance;
        }

        if (!(current_photon.info.material -> scatter (current_photon)))
        {
            break;
        }
    }

    return my_math::vec3 {};
}

my_math::vec3 trace_pixel
(
    const Camera3D& camera,
    const std::vector <std::vector <my_math::vec3>>& pixel_cords,
    const std::vector <Object*>& scene,
    const int x,
    const int y,
    const int max_bounces

) noexcept
{
    Photon new_photon = cast_photon (camera, pixel_cords, x, y);
    const my_math::vec3 pixel_color = trace_photon (scene, new_photon, max_bounces);
    return pixel_color;
}

void render_frame
(
    const int max_samples,
    const Camera3D& camera,
    const std::vector <Object*>& scene,
    const int max_bounces,
    std::vector <std::vector <my_math::vec3>>& render_buffer,
    const std::vector <std::vector <my_math::vec3>>& pixel_cords

) noexcept
{
    const my_math::vec2 camera_size = camera.get_size ();
    const int x_size = static_cast <int> (camera_size.x);
    const int y_size = static_cast <int> (camera_size.y);

    for (int y = 0; y < y_size; y ++)
    {
        for (int x = 0; x < x_size; x ++)
        {
            my_math::vec3 pixel_color = {};

            for (int samples_done = 0; samples_done < max_samples; samples_done ++)
            {
                pixel_color.add_rw (trace_pixel (camera, pixel_cords, scene, x, y, max_bounces));
            }

            pixel_color.div_rw (max_samples);
            render_buffer [x][y] = pixel_color;
        }
    }
}


sf::RenderWindow init (const Camera3D& camera) noexcept
{
    const my_math::vec2 camera_size = camera.get_size ();

    const unsigned int width = static_cast <unsigned int> (camera_size.x);
    const unsigned int height = static_cast <unsigned int> (camera_size.y);

    sf::RenderWindow window = {sf::VideoMode (sf::Vector2u {width, height}), "PhotonRender Image Output"};
    return window;
}

void was_window_closed (sf::RenderWindow& window, const std::optional <sf::Event>& event) noexcept
{
    if (event -> is <sf::Event::Closed> ())
    {
        window.close ();
    }
}

void close_window_esc (sf::RenderWindow& window, const std::optional <sf::Event>& event) noexcept
{
    if (const auto* keyPressed = event -> getIf <sf::Event::KeyPressed> ())
    {
        if (keyPressed -> code == sf::Keyboard::Key::Escape)
        {
            window.close ();
        }
    }
}
