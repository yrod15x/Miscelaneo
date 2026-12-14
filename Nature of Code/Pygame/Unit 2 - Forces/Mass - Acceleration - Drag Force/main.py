""" Simulación de objetos en un lienzo de 1200 × 800 en pygame.
Los objetos caeran en un liquido y se irán sumergiendo.
En cada fotograma, aplica gravedad proporcional a la masa de cada objeto
para que todos caigan con la misma aceleración y la fuerza de arrastre del
liquido. Los objetos actualizan su movimiento,  Requiere la biblioteca 
mover.py con la clase `Mover` que implemente los métodos
`apply_force()`, `check_edges()`, `update()` y `show()`."""

import sys
from random import randint
import pygame
from mover import Mover
from liquid import Liquid

pygame.init()

FPS: int = 60
clock =  pygame.time.Clock()
height, width = 800, 1200

window = pygame.display.set_mode((width, height))
pygame.display.set_caption("Mass - Drag Force")
bg_color: tuple(int) = (51, 51, 51)

movers: Mover[Mover] = []
x_scale: int = 150
for i in range(7):
    movers.append(Mover(randint(15, 40), (i + 1) * x_scale, 200, width, height))
liquid: Liquid = Liquid(pygame.Vector2(0, height / 2), width, height, 1, (0, 120, 120))
gravity = pygame.Vector2(0, 1) 

while True:
    window.fill(bg_color)
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit()
            sys.exit()

    liquid.show(window)
    for mover in movers:
        if liquid.contains(mover):
            drag_force = liquid.calculate_drag_force(mover)
            mover.apply_force(drag_force)
        temp_gravity: pygame.Vector2 = pygame.Vector2(0, 0)      
        temp_gravity = gravity * mover.get_mass()
        mover.apply_force(temp_gravity)    
        mover.update()    
        mover.show(window)
        mover.check_edges()

    clock.tick(FPS)        
    pygame.display.update()        

