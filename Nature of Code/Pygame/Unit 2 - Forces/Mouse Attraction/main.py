"""Programa que simula la atracción gravitatoria de varios cuerpos en movimiento
hacia la posición del mouse"""

import sys
import pygame
from random import randint, uniform
from body import Body

pygame.init()

FPS = 60
fps_clock = pygame.time.Clock()
bg_color = (50, 50, 50)
width, height = 1600, 1200

window = pygame.display.set_mode((width, height))
pygame.display.set_caption("Gravitational Attraction")

bodies: list[Body] = [Body(10, randint(200, width - 200), randint(50, height - 50),
                      width, height, uniform(0.1, 1), 
                      (randint(1, 255), randint(1, 255), randint(1, 255)))
                      for i in range(5)]                     
mouse: Body = Body(20, 0, 0, width, height, 5.0, bg_color)                      

while True:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit()
            sys.exit()
    window.fill(bg_color)
    pos_x, pos_y = pygame.mouse.get_pos()     
    mouse.set_position(pos_x, pos_y)
    mouse.show(window)
    for _, body in enumerate(bodies):
        mouse.attract(body)
        body.update()
        body.show(window)
    
    pygame.display.update()
    fps_clock.tick(FPS)
