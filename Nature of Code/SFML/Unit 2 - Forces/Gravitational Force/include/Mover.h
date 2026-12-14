#ifndef MOVER_H
#define MOVER_H
#include <SFML/Graphics.hpp>
#include <vector>

class Mover
{
    public:
        Mover();
        Mover(float mass, sf::Vector2f pos,int scrWidth,int scrHeight);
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
        sf::Vector2f getPosition(){return _position;}
        float getRadio(){return _radio;}
        float getRadScale(){return _radScale;}
    private:
        float _radio;
        sf::Vector2f _position;
        sf::Vector2f _velocity;
        sf::Vector2f _acceleration;
        float _mass;
        float _radScale;
        int _scrWidth;
        int _scrHeight;
        std::vector<sf::Vector2f> _trail;
        int _red, _blue, _green;
        sf::Color _color;
};

#endif // MOVER_H
