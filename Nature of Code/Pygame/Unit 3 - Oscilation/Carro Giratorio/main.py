"""Simular un auto que se mueva por pantalla al oprimir las teclas 
direccionales y cambie de dirección al hacer este moviemiento."""

import sys
import pygame
from math import pi

width: int = 1200
height: int = 800
FPS: int = 60
fps_clock = pygame.time.Clock()
bg_color: tuple(int) = (51, 51, 51)
carro_width: int = 100

window = pygame.display.set_mode((width, height))
pygame.display.set_caption("Carro Rotatorio")
posicion = pygame.Vector2(50, height / 2)
velocidad = pygame.Vector2(0, 0)
tam_faro: int = 10
direccion: str = 'der'
carro_surf =  pygame.Surface((carro_width, carro_width / 2), pygame.SRCALPHA)
carro_surf.fill((51, 255, 51))
#Farola
farola_surf =  pygame.Surface((tam_faro, tam_faro), pygame.SRCALPHA)
farola_surf.fill((51, 255, 51))
angulo: float = 0 

while True:
    window.fill(bg_color)
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit()
            sys.exit()
        if event.type == pygame.KEYDOWN and event.key ==pygame.K_RIGHT:
            if direccion == 'izq':
                angulo = 0
            direccion = 'der'
            velocidad.x += 5     
            posicion.x += velocidad.x             
        if event.type == pygame.KEYDOWN and event.key ==pygame.K_LEFT:
            if direccion == 'der':
                angulo = 180
            direccion = 'izq'
            velocidad.x -= 5     
            posicion.x -= velocidad.x
             
    centro:tuple = (posicion.x, posicion.y)       
    car_rotado = pygame.transform.rotate(carro_surf, angulo)
    window.blit(car_rotado, car_rotado.get_rect(center=centro)) 
    #Farolas
    if direccion == 'der':
        centro_far: tuple = (posicion.x + carro_width / 2, posicion.y + (tam_faro / 4))
    elif direccion == 'izq':
        centro_far: tuple = (posicion.x - carro_width / 2, posicion.y + (tam_faro / 4))
    far_rotada = pygame.transform.rotate(farola_surf, angulo)
    window.blit(far_rotada, far_rotada.get_rect(center=centro_far))             
    pygame.display.update()
    fps_clock.tick(FPS)

