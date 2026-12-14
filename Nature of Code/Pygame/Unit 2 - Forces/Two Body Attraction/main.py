"""Programa que simula la atracción gravitatoria de dos cuerpos en movimiento"""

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

body_a: Body = Body(10, 600, 400, width, height, uniform(0.1, 1))
body_b: Body = Body(10, 1000, 800, width, height, uniform(0.1, 1))
body_a.set_velocity(pygame.Vector2(1, 0))
body_b.set_velocity(pygame.Vector2(-1, 0))

while True:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit()
            sys.exit()
    window.fill(bg_color)    
    
    body_a.show(window)
    body_a.update()
    body_b.show(window)
    body_b.update()
    body_a.attract(body_b)
    body_b.attract(body_a)

    pygame.display.update()
    fps_clock.tick(FPS)
