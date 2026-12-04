#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <cmath>
#include <algorithm>
#include "constants.h"
#include "ray.h"
#include "filter.h"

int main()
{
    initialize_objects();
    
    sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "My window");


    window.clear(sf::Color::Black);

    const std::size_t pixel_count = static_cast<std::size_t>(WIDTH) * HEIGHT;

    std::vector<std::vector<float>> color_sum(pixel_count, std::vector{0.0f, 0.0f, 0.0f});

    std::vector<unsigned int> sample_count(pixel_count, 0);

    std::vector<std::uint8_t> pixels(pixel_count * 4, 0);

    for (std::size_t i = 0; i < pixel_count; i++) {
        pixels[i * 4 + 3] = 255;
    }

    sf::Texture texture({WIDTH, HEIGHT});
    sf::Sprite sprite(texture);

    //int filter_iter = 0;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        /*/sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }/*/


        for (int i = 0; i < RAY_COUNT; i++) {

            Ray ray;
            ray.simulate_ray();

            int x = static_cast<int>(std::floor(ray.render_cords[0]));
            int y = static_cast<int>(std::floor(ray.render_cords[1]));

            if (x < 0 || x >= static_cast<int>(WIDTH) ||
                y < 0 || y >= static_cast<int>(HEIGHT)) {
                continue;
            }

            int index = static_cast<int>(y) * WIDTH + x;

            color_sum[index][0] += ray.color[0];
            color_sum[index][1] += ray.color[1];
            color_sum[index][2] += ray.color[2];

            sample_count[index]++;

            float n = static_cast<float>(sample_count[index]);

            int pixel_index = index * 4;

            pixels[pixel_index] = static_cast<int>(std::clamp(color_sum[index][0] / n, 0.0f, 255.0f));
            pixels[pixel_index + 1] = static_cast<int>(std::clamp(color_sum[index][1] / n, 0.0f, 255.0f));
            pixels[pixel_index + 2] = static_cast<int>(std::clamp(color_sum[index][2] / n, 0.0f, 255.0f));
        }

        /*/filter_iter++;
        if (filter_iter >= FILTER_FREQUENCY){
            filter(color_sum);
            filter_iter = 0;

            for (int i = 0; i < (int)color_sum.size(); i++){
                int pixel_index = 4*i;
                float n = static_cast<float>(sample_count[i]);

                pixels[pixel_index] = static_cast<int>(std::clamp(color_sum[i][0] / n, 0.0f, 255.0f));
                pixels[pixel_index + 1] = static_cast<int>(std::clamp(color_sum[i][1] / n, 0.0f, 255.0f));
                pixels[pixel_index + 2] = static_cast<int>(std::clamp(color_sum[i][2] / n, 0.0f, 255.0f));
            }
        }/*/

        texture.update(pixels.data());

        window.clear(sf::Color::Black);
        window.draw(sprite);
        window.display();
    }
}