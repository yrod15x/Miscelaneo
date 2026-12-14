#ifndef ATTRACTOR_H
#define ATTRACTOR_H
#include <SFML/Graphics.hpp>
#include "Mover.h"

class Attractor
{
    public:
        Attractor();
        Attractor(float mass, float gravConst, float scrWidth,
                  float scrHeight);
        ~Attractor();
        void show(sf::RenderWindow &window);
        sf::Vector2f attract(Mover mover);
    private:
        sf::Vector2f _position;
        float _mass;
        float _gravConst;
        float _radio;
};

#endif // ATTRACTOR_H
