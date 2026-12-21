#pragma once
#include <photon.hpp>
#include <camera3D.hpp>
#include <geometry/object.hpp>
#include <vector>
#include <SFML/Graphics.hpp>


[[nodiscard]] my_math::vec3 calculate_pixel_cords_3D (const Camera3D& camera, const int x, const int y) noexcept;
[[nodiscard]] std::vector <std::vector <my_math::vec3>> calculate_screen_vector_pixel_cords_3D (const Camera3D& camera) noexcept;

[[nodiscard]] Photon cast_photon (const Camera3D& camera, const std::vector <std::vector <my_math::vec3>>& pixel_cords, const int x, const int y) noexcept;
[[nodiscard]] my_math::vec3 trace_photon (const std::vector <Object*>& scene, Photon& current_photon, const int max_bounces) noexcept;

my_math::vec3 trace_pixel
(
    const Camera3D& camera,
    const std::vector <std::vector <my_math::vec3>>& pixel_cords,
    const std::vector <Object*>& scene,
    const int x,
    const int y,
    const int max_bounces

) noexcept;

void render_frame
(
    const int max_samples,
    const Camera3D& camera,
    const std::vector <Object*>& scene,
    const int max_bounces,
    std::vector <std::vector <my_math::vec3>>& render_buffer,
    const std::vector <std::vector <my_math::vec3>>& pixel_cords

) noexcept;


[[nodiscard]] sf::RenderWindow init (const Camera3D& camera) noexcept;
void was_window_closed (sf::RenderWindow& window, const std::optional <sf::Event>& event) noexcept;
void close_window_esc (sf::RenderWindow& window, const std::optional <sf::Event>& event) noexcept;
