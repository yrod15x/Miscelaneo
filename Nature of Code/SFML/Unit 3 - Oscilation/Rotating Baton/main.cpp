/* Programa abre una ventana y dibuja una barra verde vertical
 con una borla en cada extremo. En cada cuadro, rota la barra
 y ambas borlas con el mismo ángulo.*/

#include <SFML/Graphics.hpp>

int main()
{
    constexpr unsigned int width = 1200;
    constexpr unsigned int height = 800;

    sf::RenderWindow window(sf::VideoMode({width, height}),
                             "Rotating Baton");
    window.setFramerateLimit(60);

    /* Para que las tres formas roten alrededor del centro de la barra,
     sus posiciones deben señalar el mismo pivote. La diferencia entre
     dónde queda cada borla y ese pivote se representa con su origen local.
     Por eso la borla de abajo necesita un origen distinto: está al otro
     lado del centro.
     -> setOrigin() mueve el punto de anclaje de la figura,
     sería el lugar de las bisagras en una puerta.
     -> setPosition() coloca ese anclaje en la ventana. Es dónde
     colocas esas bisagras respecto a la pared.
     La puerta gira alrededor de las bisagras.*/
    float posX = 20.0f;
    float posY = 300.0f;
    sf::RectangleShape baton(sf::Vector2f(posX, posY));
    baton.setFillColor(sf::Color::Green);
    sf::Vector2f position = sf::Vector2f(width / 2, height / 2 );
    baton.setPosition(position);
    baton.setOrigin(baton.getGeometricCenter());
    sf::Angle angulo = sf::degrees(1);

    float radio = 30.0f;
    sf::CircleShape borla1(radio);
    borla1.setFillColor(sf::Color::Green);
    borla1.setPosition(sf::Vector2f(position.x, position.y));
    borla1.setOrigin(sf::Vector2f(radio, (posY / 2) + (radio / 2)));

    sf::CircleShape borla2(radio);
    borla2.setFillColor(sf::Color::Green);
    borla2.setPosition(sf::Vector2f(position.x, position.y ));
    borla2.setOrigin(sf::Vector2f(radio, -(posY / 2) + (radio / 2)));

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        window.draw(baton);
        baton.rotate(angulo);
        window.draw(borla1);
        borla1.rotate(angulo);
        window.draw(borla2);
        borla2.rotate(angulo);
        window.display();
    }
}
