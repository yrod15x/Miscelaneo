/* Programa que simula la atracción gravitatoria de varios cuerpos
en movimiento mientras giran sobre su eje central. Usa una línea
para mostrar la rotación. */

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
                            "N-Body Attraction");
    window.setFramerateLimit(30);
    Body *bodies = new Body[10];
    Body temp;

    for(int i = 0; i < 10; i++)
    {
        temp = Body(20,
        sf::Vector2f({randNumber(400.0f, width - 400),
                     randNumber(100.0f, height - 200)}),
        width, height);
        bodies[i] = temp;
    }

    while(window.isOpen())
    {
        while(const std::optional event = window.pollEvent())
        {
            if(event->is<sf::Event::Closed>()) window.close();
        }
        window.clear(sf::Color({30, 30, 30}));


    for(int i = 0; i < 10; i++)
    {
        for(int j = 0; j < 10; j++)
        {
            if(i != j) bodies[j].attract(bodies[i]);
        }
        bodies[i].update();
        bodies[i].show(window);
    }

        window.display();
    }
    delete[] bodies;

}
