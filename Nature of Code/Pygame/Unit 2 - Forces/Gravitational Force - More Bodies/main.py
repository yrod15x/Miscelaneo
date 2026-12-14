"""Programa que simula la atracción gravitatoria de un cuerpo estacionario
sobre otros más pequeños en movimiento"""

import sys
import pygame
from random import randint
from mover import Mover
from attractor import Attractor

pygame.init()

FPS = 60
fps_clock = pygame.time.Clock()
bg_color = (50, 50, 50)
width, height = 1600, 1200

window = pygame.display.set_mode((width, height))
pygame.display.set_caption("Gravitational Attraction")
bodies: list[Mover] = [] 
for i in range(9):
    bodies.append(Mover(randint(2, 10), randint(150, width - 150), 
    randint(150, height - 150), width, height))
star: Attractor = Attractor(100, 0.1, width, height)

while True:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit()
            sys.exit()
    window.fill(bg_color)
    star.show(window)
    for body in bodies:
        force_grav = star.attract(body)
        body.apply_force(force_grav)
        body.update()        
        body.show(window)
    pygame.display.update()
    fps_clock.tick(FPS)
