/* *
 * Simulación de tres objetos en un lienzo de 1200 × 800.
 *
 * En cada fotograma, aplica gravedad proporcional a la masa de cada objeto
 * para que todos caigan con la misma aceleración. Mientras el mouse está
 * presionado, también aplica una fuerza de viento hacia la derecha. Los
 * objetos actualizan su movimiento, comprueban los límites del lienzo y se
 * dibujan sobre un fondo gris oscuro.
 *
 * Requiere la biblioteca SFML y una clase `Mover` que implemente los métodos
 * `applyForce()`, `checkEdges()`, `update()` y `show()`.
 */

#include <SFML/Graphics.hpp>
#include "Mover.h"
#include <random>
#include <cmath>

float rFloatNumber(float low, float high)
{
    static thread_local std::mt19937 randEngine(std::random_device{}());
    static thread_local std::uniform_real_distribution<float> dist(low, high);
    return dist(randEngine);
}

sf::Vector2f copyVector(const sf::Vector2f& v)
{
    return v;
}

int main()
{
   constexpr unsigned int width = 1200;
   constexpr unsigned int height = 800;

   sf::RenderWindow window(sf::VideoMode({width, height}),"Gravity Push");
   window.setFramerateLimit(60);

   Mover *movers = new Mover[3];
   for(int i = 0; i < 3; i++)
   {
       movers[i] = Mover(rFloatNumber(2, 10), width, height);
   }
   //Mover mover(5.0, width, height);
   sf::Vector2f gravity = sf::Vector2f{0.0f, 0.0f};
   sf::Vector2f wind = sf::Vector2f{0.0f, 0.0f};

   float normalForce = rFloatNumber(1.0, 2.0);
   float fricCoef = rFloatNumber(0.1, 1.0);

   while(window.isOpen())
   {
      while(const std::optional event = window.pollEvent())
      {
          if(event->is<sf::Event::Closed>())
          {
              window.close();
          }
          if(event->is<sf::Event::MouseButtonPressed>())
          {
              if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
              {
                  (sf::Mouse::getPosition(window).x < width / 2) ? wind.x = 1.0 : wind.x = -1.0;
                  for(int i = 0; i < 3; i++)
                  {
                     movers[i].applyForce(wind);
                  }
              }
          }
      }

      window.clear(sf::Color{51, 51, 51});
      gravity.y = 0.1f;
      for(int i = 0; i < 3; i++)
      {
          //Escalar la gravedad de acuerdo a la masa del objeto. Si sueltas 2 objetos deben caer igual.
         sf::Vector2f tempGravity = sf::Vector2f{0.0f, 0.0f};
         tempGravity = gravity * movers[i].getMass();
         movers[i].applyForce(tempGravity);
         movers[i].applyForce(wind);
         /* Perder velocidad al rebotar f = -1 * coeFic * fuerNormal * vel
         La fricción es un vector, en dirección opuesta al velocidad, sobre
         la que actuan un coeficiente y una fuerza normal de cada superficie
         que evita que los objetos se traspasen y que es perpendicular a la
         superficie de contacto del objeto. Para esta simulación la fuerza
         normal es aleatoria y propia del objeto */
        if (movers[i].contactEdge())
        {
            const float fricMag = fricCoef * normalForce;
         /* Se copia la velocidad para no cambiarla por accidente.
         Normalizo porque solo me interesa la dirección de la fricción.*/
            sf::Vector2f friction = movers[i].getVelocity();
            const float length = std::sqrt(
                friction.x * friction.x + friction.y * friction.y
            );

            if (length > 0.0f) {
                friction.x = -friction.x / length * fricMag;
                friction.y = -friction.y / length * fricMag;

                movers[i].applyForce(friction);
            }
    }
         //movers[i].bounceEdges();
         movers[i].update();
         movers[i].checkEdeges();
         movers[i].show(window);
      }

      window.display();
   }
   delete [] movers;
}
