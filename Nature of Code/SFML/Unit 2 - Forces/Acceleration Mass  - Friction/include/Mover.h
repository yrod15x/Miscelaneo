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
        void checkEdeges();
        const float getMass(){return _mass;}
        float getNormalForce();
        bool contactEdge();
        void bounceEdges();
        sf::Vector2f getVelocity(){return _velocity;}
    private:
        float _radio;
        sf::Vector2f _position;
        sf::Vector2f _velocity;
        sf::Vector2f _acceleration;
        float _mass;
        int _scrWidth;
        int _scrHeight;
};

#endif // MOVER_H
