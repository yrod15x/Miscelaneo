/* Programa que simula la atracción gravitatoria de varios cuerpos
hacia la posición del mouse*/

#include <SFML/Graphics.hpp>
#include "Body.h"
#include <vector>
#include <random>

float randNumber(float low, float high)
{
    static thread_local std::mt19937 randEngine(std::random_device{}());
    static thread_local std::uniform_real_distribution<float> dist(low, high);
    return dist(randEngine);
}

int intNumber(int low, int high)
{
    static thread_local std::mt19937 randEngine(std::random_device{}());
    static thread_local std::uniform_int_distribution<int> dist(low, high);
    return dist(randEngine);
}

int main()
{
    constexpr unsigned int width = 1400;
    constexpr unsigned int height = 1000;

    sf::RenderWindow window(sf::VideoMode({width, height}),
                            "Mouse Attraction");
    window.setFramerateLimit(60);
    int numOfBodies = 5;
    Body *bodies = new Body[numOfBodies];
    Body temp;
    std::vector<int> mouseCol{30, 30, 30};

    Body mouse(50, sf::Vector2f{0.0f, 0.0f}, width, height,
               mouseCol);
    mouse.setConstGrav(2.5);
    for(int i = 0; i < numOfBodies; i++)
    {
        std::vector<int> color{intNumber(0, 255),
                    intNumber(0, 255), intNumber(0, 255)};
        temp = Body(10,
        sf::Vector2f({randNumber(400.0f, width - 400),
                     randNumber(100.0f, height - 200)}),
        width, height, color);
        bodies[i] = temp;
    }

    while(window.isOpen())
    {
        while(const std::optional event = window.pollEvent())
        {
            if(event->is<sf::Event::Closed>()) window.close();
        }
        window.clear(sf::Color({mouseCol[0], mouseCol[1], mouseCol[2]}));

    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    mouse.setPosition(static_cast<float>(mousePos.x),
                      static_cast<float>(mousePos.y));
    mouse.show(window);
    for(int i = 0; i < numOfBodies; i++)
    {
        mouse.attract(bodies[i]);
        bodies[i].update();
        bodies[i].show(window);
    }

        window.display();
    }
    delete[] bodies;

}
