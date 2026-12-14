#include "Attractor.h"
#include "Mover.h"
#include <SFML/Graphics.hpp>
#include <cmath>

Attractor::Attractor()
{
    _mass = 1;
    _gravConst = 1;
    _position = sf::Vector2f({0.0f, 0.0f});
    _radio = 1;
}

Attractor::Attractor(float mass, float gravConst, float scrWidth,
                  float scrHeight)
{
    _mass = mass;
    _gravConst = gravConst;
    _radio = std::sqrt(_mass) * 10;
    _position = sf::Vector2f{(scrWidth / 2) - _radio,
    (scrHeight / 2) - _radio};
}

Attractor::~Attractor()
{
    //dtor
}

void Attractor::show(sf::RenderWindow &window)
{
    sf::CircleShape body(_radio);
    body.setPosition(_position);
    body.setFillColor(sf::Color::Yellow);
    window.draw(body);
}
sf::Vector2f Attractor::attract(Mover mover)
{
    /* Devuelve la fuerza (vector2) que atrae al objeto.
    Fg = (ConstGravit * m1 * m2 / dist^2) * vecDist.
    Se calcular esta fuerza en dos pasos:
    1. Se crea el vector que será devuelto pero inicialmente
       contendrá la dirección de la fuerza que es el vector
       normalizado.
    2. Se calcula la magnitud teniedo en cuenta las masas y la
        distancia de los dos objetos.
    => La distancia se debe capar para que el objeto no gire fuera
    de control.*/
    sf::Vector2f force = {0.0f, 0.0f};
    float distance = 0.0f;
    float strength = 0.0f;
    //1 -> Dirección y distancia
    force = _position - mover.getPosition();
    distance = force.length();
    //La distancia se capa para que el objeto no gire sin control.
    distance = std::max(5.0f, std::min(distance, 15.0f));
    //2 -> Valor de la fuerza
    strength = (_gravConst * _mass * mover.getMass())/(distance * distance);
    //Configurar la magnitud de la fuerza siempre que sea 0
    force = force.normalized() * strength;

    return force;
}
