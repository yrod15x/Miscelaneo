"""Programa que simula la atracción gravitatoria de un cuerpo estacionario
sobre otro más pequeño en movimiento"""

import sys
import pygame
from mover import Mover
from attractor import Attractor

pygame.init()

FPS = 60
fps_clock = pygame.time.Clock()
bg_color = (50, 50, 50)
width, height = 1200, 800

window = pygame.display.set_mode((width, height))
pygame.display.set_caption("Gravitational Attraction")
body: Mover = Mover(20, 250, 200, width, height)
star: Attractor = Attractor(100, 0.1, width, height)

while True:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit()
            sys.exit()
    window.fill(bg_color)
    force_grav = star.attract(body)
    body.apply_force(force_grav)
    body.update()
    star.show(window)
    body.show(window)
    pygame.display.update()
    fps_clock.tick(FPS)
