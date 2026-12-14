"""Programa en Pygame que simula un objeto tipo batón girando alrededor del centro 
de la pantalla."""

import sys
import pygame
from math import cos, sin, radians

pygame.init()

width: int = 1200
height: int = 800
FPS: int = 60
fps_clock = pygame.time.Clock() 
bg_color = (51, 51, 51)

window = pygame.display.set_mode((width, height))
pygame.display.set_caption("Rotating Baton")

# Para rotar hay que representar el objeto (rectángulo)
# como una imagén y esa
#superficie es la que se rota
long_mango: int = 320 
mango = pygame.Surface((30, long_mango), pygame.SRCALPHA)
mango.fill((0, 255, 10))
centro = (width // 2, height // 2)
angulo: float = 0
radio = 40

while True:
    window.fill(bg_color)
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit()
            sys.exit()     
    #MANGO
    #Crea una versión rotada tomando el rectángulo original
    #Dibuja el rectángulo rotado con punto desde el centro del original  
    rotado = pygame.transform.rotate(mango, angulo)    
    window.blit(rotado, rotado.get_rect(center=centro))

    # BORLA: se coloca en el extremo del mango
    # El mango mide 320 píxeles y gira alrededor de su centro,
    # así que cada extremo queda a 160 píxeles del centro.
    # Porque el mango empieza apuntando hacia arriba, no hacia la derecha.
    #  El seno y el coseno dan las componentes de un vector según el ángulo,
    #  pero aquí el ángulo se mide desde la vertical
    pos_x_bor1 = centro[0] - (long_mango // 2) * sin(radians(angulo))
    pos_y_bor1 = centro[1] - (long_mango // 2) * cos(radians(angulo))
    pygame.draw.circle(window, (0, 255, 10), (pos_x_bor1, pos_y_bor1), radio)

    pos_x_bor2 = centro[0] + (long_mango // 2) * sin(radians(angulo))
    pos_y_bor2 = centro[1] + (long_mango // 2) * cos(radians(angulo))
    pygame.draw.circle(window, (0, 255, 10), (pos_x_bor2, pos_y_bor2), radio)

    angulo += 1

    fps_clock.tick(FPS)        
    pygame.display.update()


