#ifndef LIQUID_H
#define LIQUID_H
#include <SFML/Graphics.hpp>
#include "Mover.h"

class Liquid
{
    public:
        Liquid();
        Liquid(sf::Vector2f position, float wdth, float hght,
               float dragCoef);
        ~Liquid();
        void show(sf::RenderWindow &window);
        sf::Vector2f calculateDrag(Mover mover);
        bool contains(Mover mover);
    private:
        sf::Vector2f _position;
        float _wdth, _hght;
        float _dragCoef;
};

#endif // LIQUID_H
