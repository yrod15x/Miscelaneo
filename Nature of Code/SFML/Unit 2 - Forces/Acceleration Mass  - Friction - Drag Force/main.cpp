/* *
 * Simulación de objetos sumergiendose en un liquido.
 *
 * En cada fotograma, aplica gravedad proporcional a la masa de cada
   objeto  * para que todos caigan con la misma aceleración.
   Los objetos actualizan su movimiento, comprueban los límites del lienzo y se
 * dibujan sobre un fondo gris oscuro. *
 * Requiere la biblioteca SFML y las clase `Mover` y Liquid que
    implemente los métodos applyForce()`, `checkEdges()`,
    `update()` y `show()`.
 */

#include <SFML/Graphics.hpp>
#include "Mover.h"
#include "Liquid.h"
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

   sf::RenderWindow window(sf::VideoMode({width, height}),"Drag Force");
   window.setFramerateLimit(60);

   Liquid water(sf::Vector2f{0.0f, height / 2}, width, height, 0.1);
   int balls = 6;
   Mover *movers = new Mover[balls];
   float xScale = 150.0f;
   sf::Vector2f pos{sf::Vector2f{xScale, 100.0f}};
   for(int i = 0; i < balls; i++)
   {
       movers[i] = Mover(rFloatNumber(2, 10), (pos),width, height);
       pos.x = (i + 2) * xScale;
   }
   //Mover mover(5.0, width, height);
   sf::Vector2f gravity = sf::Vector2f{0.0f, 0.0f};

   while(window.isOpen())
   {
      while(const std::optional event = window.pollEvent())
      {
          if(event->is<sf::Event::Closed>())
          {
              window.close();
          }
      }
      window.clear(sf::Color{51, 51, 51});
      gravity.y = 0.1f;
      water.show(window);
      for(int i = 0; i < balls; i++)
      {
          //Escalar la gravedad de acuerdo a la masa del objeto. Si sueltas 2 objetos deben caer igual.
         sf::Vector2f tempGravity = sf::Vector2f{0.0f, 0.0f};
         tempGravity = gravity * movers[i].getMass();
         movers[i].applyForce(tempGravity);
         /*  */
         if(water.contains(movers[i]))
         {
             sf::Vector2f dragForce = water.calculateDrag(movers[i]);
             movers[i].applyForce(dragForce);
         }
         movers[i].update();
         movers[i].checkEdeges();
         movers[i].show(window);
      }

      window.display();
   }
   delete [] movers;
}
