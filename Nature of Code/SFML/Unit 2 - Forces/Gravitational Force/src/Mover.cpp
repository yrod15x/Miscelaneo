#include "Mover.h"
#include <cmath>
#include <random>
#include <iostream>

float randFloatNumber(float low, float high)
{
    static thread_local std::mt19937 randEngine(std::random_device{}());
    static thread_local std::uniform_real_distribution<float> dist(low, high);
    return dist(randEngine);
}

float randIntNumber(int low, int high)
{
    static thread_local std::mt19937 randEngine(std::random_device{}());
    static thread_local std::uniform_int_distribution<int> dist(low, high);
    return dist(randEngine);
}

Mover::Mover()
{
    //ctor
    _position = sf::Vector2f{0.0f, 0.0f};
    _velocity = sf::Vector2f{0.0f, 0.0f};
    _acceleration = sf::Vector2f{0.0f, 0.0f};
    _mass = {1.0f};
    _radio = {1.0f};
    _radScale = 1.0f;
    _color = sf::Color::White;
}

Mover::Mover(float mass, sf::Vector2f pos, int scrWidth ,int scrHeight)
{
    //ctor
    _mass = mass;
    /*Tomar la masa como escala para el radio del objeto mass = pi*r^2.
     10 para escalar */
     _radScale = randFloatNumber(10, 25);
    _radio = std::sqrt(_mass) * _radScale;
    _position = pos;
    _velocity = sf::Vector2f{0.0f, 0.0f};
    _acceleration = sf::Vector2f{0.0f, 0.0f};
    _scrWidth = scrWidth;
    _scrHeight = scrHeight;
    _red = randIntNumber(0, 255);
    _green = randIntNumber(0, 255);
    _blue = randIntNumber(0, 255);
    _color = sf::Color{_red, _green, _blue};
}

Mover::~Mover()
{
    //dtor
}

float Mover::getNormalForce()
{
    //Devuelve la fuerza normal del objeto
    return randFloatNumber(0.1, 0.9);
}

void Mover::show(sf::RenderWindow& window)
{
    sf::CircleShape mover(_radio);
    mover.setPosition(_position);
    mover.setFillColor(_color);
    mover.setOrigin(sf::Vector2f(_radio, _radio));
    /* radio estelar comienza pequeño, creece hasta el del
     objeto y luego disminuye */
    float trail_rad = 0;
    /*Ir borrando las primeras posiciones de al estela
    mientras se avanza */
    if(_trail.size() > 80) _trail.erase(_trail.begin());

    for(auto &pos:_trail)
    {
        sf::CircleShape trail_circle(trail_rad / _trail.size());
        sf::Color trail_color = {_red,_green,_blue, 20};
        trail_circle.setRadius(trail_rad);
        trail_circle.setOrigin(sf::Vector2f(trail_rad, trail_rad));
        if(static_cast<int>(trail_rad) == static_cast<int>(_radio))
        {
            trail_rad = 0;
        }
        trail_rad += _radio / _trail.size();      
        trail_circle.setPosition(pos);
        trail_circle.setFillColor(trail_color);
        window.draw(trail_circle);
    }

    window.draw(mover);
}

void Mover::update()
{
    _velocity += _acceleration;
    _position += _velocity;
    //Limpiar la aceleración para que no se acumule
    _acceleration = _acceleration * 0.0f;
    sf::Vector2f pos_ant = sf::Vector2f{0.0f, 0.0f};
    _trail.push_back(_position);
}

void Mover::applyForce(sf::Vector2f force)
{
     //2nda ley de Newton f = m * a
     sf::Vector2f tempAcceleration = {0.0f, 0.0f};
     tempAcceleration = force / _mass;
    _acceleration += tempAcceleration;
}

void Mover::checkEdeges()
{
    const float right = static_cast<float>(_scrWidth) - 2.f * _radio;
    const float bottom = static_cast<float>(_scrHeight) - 2.f * _radio;

    if (_position.x > right)
    {
        _position.x = right;
        _velocity.x = -std::abs(_velocity.x);
    }
    else if (_position.x < 0.f)
    {
        _position.x = 0.f;
        _velocity.x = std::abs(_velocity.x);
    }
    //Disminuye la velocidad al tocar el borde inferior
    if (_position.y > bottom)
    {
        _position.y = bottom;
        if (_velocity.y > 0.f) _velocity.y *= -0.9f;
    }
}
bool Mover::contactEdge()
{
    return _position.y >= _scrHeight - 2.f * _radio;
}


