#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include "constants.h"
#include "ray.h"

int main()
{
    initialize_objects();
    
    sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "My window");

    while (window.isOpen())
    {
        /*/while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }/*/
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        //window.clear(sf::Color::Black);

        for (int i = 0; i < RAY_COUNT; i++){
            Ray ray;
            ray.random_ray();
            sf::CircleShape circle(RADIUS);

            circle.setPosition({ray.render_cords[0] - RADIUS, ray.render_cords[1] - RADIUS});

            circle.setFillColor(sf::Color(ray.color[0], ray.color[1], ray.color[2]));

            window.draw(circle);
            }


        window.display();
    }
}