/* Programa que simula la atracción gravitatoria de un cuerpo estacionario
sobre otro más pequeño en movimiento*/

#include <SFML/Graphics.hpp>
#include "Mover.h"
#include "Attractor.h"
int main()
{
    constexpr unsigned int width = 1400;
    constexpr unsigned int height = 1000;

    sf::RenderWindow window(sf::VideoMode({width, height}),
                            "Gravitaional Force");
    window.setFramerateLimit(60);

    Attractor star(100, 0.2, static_cast<float>(width),
                   static_cast<float>(height));
    Mover body(5, sf::Vector2f{250, 250}, width, height);
    sf::Vector2f gravForce = {0.0f, 0.0f};

    while(window.isOpen())
    {
        while(const std::optional event = window.pollEvent())
        {
            if(event->is<sf::Event::Closed>()) window.close();
        }
        window.clear(sf::Color({30, 30, 30}));
        star.show(window);
        gravForce = star.attract(body);
        body.applyForce(gravForce);
        body.update();
        body.show(window);
        window.display();
    }

}
