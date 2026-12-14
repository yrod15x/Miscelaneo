#ifndef MOVER_H
#define MOVER_H
#include <SFML/Graphics.hpp>

class Mover
{
    public:
        Mover();
        Mover(float mass, int scrWidth,int scrHeight);
        ~Mover();
        void update();
        void applyForce(sf::Vector2f force);
        void show(sf::RenderWindow &window);
        void checkEdeges(int scrWidth,int scrHeight);
        const float getMass(){return _mass;}
    private:
        float _radio;
        sf::Vector2f _position;
        sf::Vector2f _velocity;
        sf::Vector2f _acceleration;
        float _mass;
};

#endif // MOVER_H
