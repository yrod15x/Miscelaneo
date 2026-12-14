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

Mover::Mover()
{
    //ctor
    _position = sf::Vector2f{0.0f, 0.0f};
    _velocity = sf::Vector2f{0.0f, 0.0f};
    _acceleration = sf::Vector2f{0.0f, 0.0f};
    _mass = {1.0f};
    _radio = {1.0f};
}

Mover::Mover(float mass, int scrWidth ,int scrHeight)
{
    //ctor
    _mass = mass;
    /*Tomar la masa como escala para el radio del objeto mass = pi*r^2.
     10 para escalar */
    _radio = std::sqrt(_mass) * 10;
    _position = sf::Vector2f{randFloatNumber(_radio, scrWidth - _radio),
     static_cast<float>(scrHeight / 2)};
    _velocity = sf::Vector2f{0.0f, 0.0f};
    _acceleration = sf::Vector2f{0.0f, 0.0f};
    _scrWidth = scrWidth;
    _scrHeight = scrHeight;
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
    mover.setFillColor(sf::Color{23, 200, 5});
    window.draw(mover);
}

void Mover::update()
{
    _velocity += _acceleration;
    _position += _velocity;
    //Limpiar la aceleración para que no se acumule
    _acceleration = _acceleration * 0.0f;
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


