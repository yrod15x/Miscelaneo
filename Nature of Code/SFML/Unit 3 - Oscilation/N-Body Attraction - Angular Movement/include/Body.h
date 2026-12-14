#ifndef Body_H
#define Body_H
#include <SFML/Graphics.hpp>

class Body
{
    public:
        Body();
        Body(float mass, sf::Vector2f pos,int scrWidth,int scrHeight);
        ~Body();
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
        void attract(Body &body);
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
        float _constGrav;
        float _angle;
        float _angleVelocity;
        float _angleAcceleration;
};

#endif // Body_H
