#include "Liquid.h"
#include "Mover.h"
#include <cmath>

Liquid::Liquid()
{
    //ctor
    _position = sf::Vector2f{0.0f, 0.0f};
    _wdth = 0.0;
    _hght = 0.0;
    _dragCoef = 0.0;
}

Liquid::~Liquid()
{
    //dtor
}

Liquid::Liquid(sf::Vector2f position, float wdth, float hght,
               float dragCoef)
{
    _position = position;
    _wdth = wdth;
    _hght = hght;
    _dragCoef = dragCoef;
}

bool Liquid::contains(Mover mover)
{
    sf::Vector2f movPos = mover.getPosition();
    return ((movPos.x > _position.x && movPos.x <= _position.x + _wdth) &&
    (movPos.y > _position.y && movPos.y <= _position.y + _hght));
}

void Liquid::show(sf::RenderWindow &window)
{
    sf::RectangleShape rect{sf::Vector2f{_wdth, _hght}};
    rect.setPosition(_position);
    rect.setFillColor(sf::Color{170, 212, 219});

    window.draw(rect);
}

sf::Vector2f Liquid::calculateDrag(Mover mover)
{
    /*dragForce = rapidez^2 * coefDrag * areaFrontal *velocidad(normalizada).
    La formula se parte en dos:
    ->(rapidez^2 * coefDrag) * (velocidad(normalizada) * -1)
    ->rapidez es la magnitud de la velocidad */
    float speed = mover.getVelocity().length();
    float dradMag = _dragCoef * (speed * speed) *
    (std::sqrt(mover.getRadio()/mover.getRadScale()));
    sf::Vector2f dragForce = mover.getVelocity();
    dragForce *= -1.0f;
    dragForce = dradMag * dragForce.normalized();
    if(dragForce.length() > 100)
    {
        dragForce = dragForce.normalized() * 100.0f;
    }
    return dragForce;
}
