#include "funcs.hpp"
#include <iostream>


[[nodiscard]] my_math::vec3 calculate_pixel_cords (const camera3D& camera, const int x, const int y) noexcept
{
    my_math::vec2 camera_size = camera.get_size ();
    my_math::vec2 camera_plane = camera.get_plane_size ();
    my_math::vec3 camera_right = camera.get_right ();
    my_math::vec3 camera_up = camera.get_up ();
    my_math::vec3 camera_plane_corner = camera.get_plane_left_up_corner ();

    float norm_px_x = static_cast <float> (x) / camera_size.x;
    float norm_px_y = static_cast <float> (y) / camera_size.y;

    float rel_px_x_pos = (norm_px_x * camera_plane.x) + (camera_plane.x / (2.0f * camera_size.x));
    float rel_px_y_pos = (norm_px_y * camera_plane.y) + (camera_plane.y / (2.0f * camera_size.y));

    my_math::vec3 px_pos = camera_plane_corner.add (camera_right.mul (rel_px_x_pos)).sub (camera_up.mul (rel_px_y_pos));
    return px_pos;
}




[[nodiscard]] Photon cast_photon (const camera3D& camera, const int x, const int y) noexcept
{
    my_math::vec3 camera_origin = camera.get_origin ();
    my_math::vec3 photon_target = calculate_pixel_cords (camera, x, y);
    my_math::vec3 phtoton_direction = photon_target.sub (camera_origin).normalized ();

    return Photon {camera_origin, phtoton_direction};
}

[[nodiscard]] my_math::vec3 trace_photon (const std::vector <Object*>& scene, Photon& current_photon, const int max_bounces) noexcept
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
            my_math::vec3 radiance = current_photon.info.emitter -> color.mul (current_photon.info.emitter -> power);
            return current_photon.spectrum * radiance;
        }

        if (!(current_photon.info.material -> scatter(current_photon)))
        {
            break;
        }
    }

    return my_math::vec3 {};
}

[[nodiscard]] my_math::vec3 trace_pixel (const camera3D& camera, const int x, const int y, const std::vector <Object*>& scene, const int max_bounces) noexcept
{
    Photon new_photon = cast_photon (camera, x, y);
    my_math::vec3 color = trace_photon (scene, new_photon, max_bounces);
    return color;
}

void render_frame (const int max_samples, const camera3D& camera, const std::vector <Object*>& scene, const int max_bounces, std::vector <my_math::vec3>& frame_buffer) noexcept
{
    my_math::vec2 camera_size = camera.get_size ();
    int pixel_count = camera_size.x * camera_size.y;

    for (int y = 0; y < camera_size.y; y ++)
    {
        for (int x = 0; x < camera_size.x; x ++)
        {
            my_math::vec3 pixel_color = {};

            for (int samples_done = 0; samples_done < max_samples; samples_done ++)
            {
                pixel_color.add_rw (trace_pixel (camera, x, y, scene, max_bounces));
            }

            pixel_color.div_rw (max_samples);
            frame_buffer [static_cast <std::vector <my_math::vec3>::size_type> ((y * camera_size.x) + x)] = pixel_color;

            if (((y % 100) == 0) && (x == 0))
            {
                float percent = static_cast <float> ((y * camera_size.x) + x) / static_cast <float> (pixel_count) * 100.0f;
                std::cout << "Completed: " << percent << " %\n";
            }
        }
    }

    std::cout << "Completed: 100%\n";
}




[[nodiscard]] sf::RenderWindow SFML_window_init (const camera3D &camera) noexcept
{
    my_math::vec2 size = camera.get_size ();

    int width = static_cast <unsigned int> (size.x);
    int height = static_cast <unsigned int> (size.y);

    sf::RenderWindow window (sf::VideoMode (sf::Vector2u {static_cast <unsigned int> (width), static_cast <unsigned int> (height)}), "Path Tracing CPU");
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
        if (keyPressed -> code == sf::Keyboard::Key::Escape) {
            window.close ();
        }
    }
}
