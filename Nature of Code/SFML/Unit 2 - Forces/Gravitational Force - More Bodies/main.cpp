/* Programa que simula la atracción gravitatoria de un cuerpo estacionario
sobre otros más pequeños en movimiento*/

#include <SFML/Graphics.hpp>
#include "Mover.h"
#include "Attractor.h"
#include <vector>
#include <random>

float randNumber(float low, float high)
{
    static thread_local std::mt19937 randEngine(std::random_device{}());
    static thread_local std::uniform_real_distribution<float> dist(low, high);
    return dist(randEngine);
}

int main()
{
    constexpr unsigned int width = 1400;
    constexpr unsigned int height = 1000;

    sf::RenderWindow window(sf::VideoMode({width, height}),
                            "Gravitaional Force");
    window.setFramerateLimit(60);

    Attractor star(200, 0.01, static_cast<float>(width),
                   static_cast<float>(height));
    std::vector<Mover> bodies;
    for(int i = 0; i < 9; i++)
    {
        bodies.push_back(Mover(randNumber(1.0, 3.0),
                         sf::Vector2f{randNumber(350.0, width - 350.0),
                         randNumber(350.0, height - 350.0)},
                         width, height));
    }
    sf::Vector2f gravForce = {0.0f, 0.0f};

    while(window.isOpen())
    {
        while(const std::optional event = window.pollEvent())
        {
            if(event->is<sf::Event::Closed>()) window.close();
        }
        window.clear(sf::Color({30, 30, 30}));
        star.show(window);
        for(auto &body:bodies)
        {
            gravForce = star.attract(body);
            body.applyForce(gravForce);
            body.update();
            body.show(window);
        }

        window.display();
    }

}
