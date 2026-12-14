/* Programa que simula la atracción gravitatoria de un cuerpo estacionario
sobre otros más pequeños en movimiento*/

#include <SFML/Graphics.hpp>
#include "Body.h"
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
                            "Two Body Attraction");
    window.setFramerateLimit(60);

    Body bodyA(10, sf::Vector2f({700.0f, 200.0f}), width, height);
    Body bodyB(10, sf::Vector2f({700.0f, 700.0f}), width, height);

    while(window.isOpen())
    {
        while(const std::optional event = window.pollEvent())
        {
            if(event->is<sf::Event::Closed>()) window.close();
        }
        window.clear(sf::Color({30, 30, 30}));


        bodyA.attract(bodyB);
        bodyB.attract(bodyA);

        bodyA.update();
        bodyA.show(window);

        bodyB.update();
        bodyB.show(window);

        window.display();
    }

}
