#include "Body.h"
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

Body::Body()
{
    //ctor
    _position = sf::Vector2f{0.0f, 0.0f};
    _velocity = sf::Vector2f{0.0f, 0.0f};
    _acceleration = sf::Vector2f{0.0f, 0.0f};
    _mass = {1.0f};
    _radio = {1.0f};
    _radScale = 1.0f;
    _color = sf::Color::White;
    _constGrav = 0.0;
}

Body::Body(float mass, sf::Vector2f pos, int scrWidth ,int scrHeight)
{
    //ctor
    _mass = mass;
    /*Tomar la masa como escala para el radio del objeto mass = pi*r^2.
     10 para escalar */
     _radScale = 10;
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
    _constGrav = randFloatNumber(0.1, 1);
}

Body::~Body()
{
    //dtor
}

float Body::getNormalForce()
{
    //Devuelve la fuerza normal del objeto
    return randFloatNumber(0.1, 0.9);
}

/**
 * @brief Dibuja el objeto y su estela en la ventana indicada.
 *
 * Crea un círculo para representar el objeto principal y dibuja un círculo
 * translúcido en cada posición almacenada en `_trail`. El radio de los
 * círculos de la estela aumenta progresivamente y vuelve a cero al alcanzar
 * aproximadamente el radio del objeto.
 *
 * Para mantener acotada la estela, elimina la posición más antigua cuando
 * contiene más de 50 puntos.
 *
 * @param window Ventana de SFML en la que se dibujarán el objeto y la estela.
 */
void Body::show(sf::RenderWindow& window)
{
    // Crea el círculo que representa al objeto principal.
    sf::CircleShape body(_radio);
    body.setPosition(_position);
    body.setFillColor(_color);
    // Ajusta el origen al centro para que la posición corresponda al centro
    // del objeto, en lugar de a la esquina superior izquierda.
    body.setOrigin(sf::Vector2f(_radio, _radio));
    // Radio inicial de los círculos que forman la estela.
    float trail_rad = 0;
    // Limita la estela a 50 posiciones, eliminando la más antigua.
    if (_trail.size() > 50)
        _trail.erase(_trail.begin());
    // Dibuja un círculo translúcido en cada posición guardada.
    for (auto& pos : _trail)
    {
        // Crea el círculo de la estela y establece su color.
        sf::CircleShape trail_circle(trail_rad / _trail.size());
        sf::Color trail_color = {_red, _green, _blue, 20};
        // Define el tamaño actual y centra el círculo en su posición.
        trail_circle.setRadius(trail_rad);
        trail_circle.setOrigin(sf::Vector2f(trail_rad, trail_rad));
        // Reinicia el radio al aproximarse al radio del objeto principal.
        if (static_cast<int>(trail_rad) == static_cast<int>(_radio))
        {
            trail_rad = 0;
        }
        // Incrementa el radio para el siguiente círculo de la estela.
        trail_rad += _radio / _trail.size();
        trail_circle.setPosition(pos);
        trail_circle.setFillColor(trail_color);
        // Dibuja este punto de la estela.
        window.draw(trail_circle);
    }
    // Dibuja el objeto principal encima de la estela.
    sf::RectangleShape linea(sf::Vector2f(_radio, 3));
    linea.setFillColor(sf::Color::White);
    linea.setPosition(_position);
    linea.setOrigin(sf::Vector2f(0, 1.5));
    linea.setRotation(sf::degrees(_angle));
    /*Uso setRotation para no ir acumulando el valor del angulo que
    ya esta incrementado en update(). rotate() lo acumularía más*/
    body.setRotation(sf::degrees(_angle));
    window.draw(body);
    window.draw(linea);
}

void Body::update()
{
    _velocity += _acceleration;
    _position += _velocity;
    _angleAcceleration =  90.0f;
    _angleVelocity += _angleAcceleration;
    //Restringit la velocidad de rotación.
    _angleVelocity = std::max(-3.0f, std::min(_angleVelocity, 3.0f));
    _angle += _angleVelocity;
    //Limpiar la aceleración para que no se acumule
    _acceleration = _acceleration * 0.0f;
     sf::Vector2f pos_ant = sf::Vector2f{0.0f, 0.0f};
    _trail.push_back(_position);
}

void Body::applyForce(sf::Vector2f force)
{
     //2nda ley de Newton f = m * a
     sf::Vector2f tempAcceleration = {0.0f, 0.0f};
     tempAcceleration = force / _mass;
    _acceleration += tempAcceleration;
}

void Body::attract(Body &body)
{
    /* Devuelve la fuerza (vector2) que atrae al objeto.
    Fg = (ConstGravit * m1 * m2 / dist^2) * vecDist.
    Se calcular esta fuerza en dos pasos:
    1. Se crea el vector que será aplicado pero inicialmente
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
    force = _position - body.getPosition();
    distance = force.length();
    //La distancia se capa para que el objeto no gire sin control.
    distance = std::max(2.0f, std::min(distance, 5.0f));
    //2 -> Valor de la fuerza
    strength = (_constGrav * _mass * body.getMass())/(distance * distance);
    //Configurar la magnitud de la fuerza siempre que no sea 0
    force = force.normalized() * strength;
    body.applyForce(force);
}

void Body::checkEdeges()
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
bool Body::contactEdge()
{
    return _position.y >= _scrHeight - 2.f * _radio;
}


