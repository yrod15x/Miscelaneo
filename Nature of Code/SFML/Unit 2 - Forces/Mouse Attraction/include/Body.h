#ifndef Body_H
#define Body_H
#include <SFML/Graphics.hpp>
#include <vector>

class Body
{
    public:
        Body();
        Body(float mass, sf::Vector2f pos,int scrWidth,int scrHeight,
             std::vector<int> color);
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
        void setPosition(float posX, float posY);
        void setConstGrav(float constGrav){_constGrav = constGrav;}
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
        std::vector<int> _rgbColors;
        sf::Color _color;
        float _constGrav;
};

#endif // Body_H
