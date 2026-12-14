""" Simulación de objetos en un lienzo de 1200 × 800 en pygame.
 *
 * En cada fotograma, aplica gravedad proporcional a la masa de cada objeto
 * para que todos caigan con la misma aceleración y al rebotar con el suelo
 * vaya perdiendo velocidad. Mientras el mouse está  * presionado, también 
   aplica una fuerza de viento hacia la derecha. Los
 * objetos actualizan su movimiento, comprueban los límites del lienzo y se
 * dibujan sobre un fondo gris oscuro.
 *
 * Requiere la biblioteca mover.py y una clase `Mover` que implemente los métodos
 * `apply_force()`, `check_edges()`, `update()` y `show()`."""

import sys
from random import randint, uniform
import pygame
from mover import Mover

pygame.init()

FPS = 60
width: int = 1200
height: int = 800
fps_clock = pygame.time.Clock()

window = pygame.display.set_mode((width, height))
pygame.display.set_caption('Gravity Bouncing Objects')
bg_color = (255, 255, 255)

num_objects: int = randint(1, 5) 
masses: list[int] = [randint(1, 10) for i in range(num_objects)]
movers: list[Mover] = [Mover(masses[i], width, height) for i in range(num_objects)]
gravity: pygame.Vector2 = pygame.Vector2(0, 0.5)
wind: pygame.Vector2 = pygame.Vector2(0, 0)

while True:
    window.fill(bg_color)     
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit()
            sys.exit()
        if event.type == pygame.MOUSEBUTTONDOWN:
            #aplicar fuerza al presionar el mouse
            if pygame.mouse.get_pressed()[0]:
                if pygame.mouse.get_pos()[0] < width / 2:
                    wind.x = 1
                elif pygame.mouse.get_pos()[0] > width / 2:
                    wind.x = -1    
                     
    for index, mover in enumerate(movers):        
    #Escalar la gravedad a la masa del objeto.Soltar 2 objetos deben caer igual.
        temp_gravity: pygame.Vector2 = pygame.Vector2(0, 0) 
        temp_gravity = gravity * masses[index]
        mover.apply_force(temp_gravity)
        mover.apply_force(wind)        
        mover.check_edges()
        #Perder velocidad al rebotar f = -1 * coeFic * fuerSuper * velocidad
        # La fricción es un vector, en dirección opuesta al velocidad, sobre la que
        # actuan un coeficiente y una fuerza normal de cada superficie que evita que 
        # los objetos se traspasen y que es perpendicular a la superficie de contacto del
        # objeto. Para esta simulación la fuerza normal es aleatoria y propia del objeto        
        if mover.contact_edge():
            coef_friction = uniform(0.1, 0.8)
            #Se copia la velocidad para no cambiarla por accidente. Normalizo porque
            #solo me interesa la dirección de la fricción.
            friction: pygame.Vector2 = mover.get_velocity().copy()
            friction *= -1
            friction.normalize()
            friction *= (coef_friction * mover.get_normal_force())
            mover.apply_force(friction)
        mover.bounce_edges()
        mover.update()
        mover.show(window)    

    pygame.display.update()
    fps_clock.tick(FPS)
   