"""Programa que simula la atracción gravitatoria de varios cuerpos en movimiento mientras
va girando sobre su eje central.  Usa una línea como guía para mostrar la rotación."""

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
                      width, height, uniform(0.1, 1)) for i in range(10)]

while True:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit()
            sys.exit()
    window.fill(bg_color)    
    
    for i, body1 in enumerate(bodies):
        for j, body2 in enumerate(bodies):
            if i != j:
                body2.attract(body1) 
        body1.update()
        body1.show(window)
    
    pygame.display.update()
    fps_clock.tick(FPS)
