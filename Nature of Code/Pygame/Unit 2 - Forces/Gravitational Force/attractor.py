""" Clase que representa un objeto estacionario con masa y posición que actua 
como cuerpo que atrae a otros objetos usando fuerza de atracción gravitatoria"""

from math import sqrt
import pygame
from mover import Mover

class Attractor():
    """ Clase que representa un objeto estacionario con masa y posición que actua 
    como cuerpo que atrae a otros objetos usando fuerza de atracción gravitatoria.
    Fg = (ConstGravit * m1 * m2 / dist^2) * vecDist"""
    def __init__(self, mass: int, grav_const, win_width: int, win_height: int):
        self.__position = pygame.Vector2(win_width // 2, win_height // 2)
        self.__mass = mass
        self.__grav_const = grav_const
        self.__radio = sqrt(mass) * 10 
    def attract(self, mover: Mover):
        """Devuelve la fuerza (vector2) que atrae al objeto"""
        #Se halla la dirección de la fuerza que es un componente de la distancia
        force = pygame.Vector2(0, 0)
        force = self.__position - mover.get_position()
        #Se halla la distancia 
        distance = force.length()
        # Evita distancias demasiado pequeñas o grandes
        distance = max(5, min(distance, 15))  
        #print(distance)
        #Se calcula la fuerza de atracción
        strength = ((self.__grav_const * self.__mass * mover.get_mass())
                / (distance * distance)
        )
        #Configura la magnitud y mantiene la dirección - setMag()
        #Debe ser un vector dirección y con maginitud
        if force.length_squared() > 0:
            force = force.normalize() * strength
        return force
    def show(self, window):
        """Muestra el objeto en pantalla"""
        pygame.draw.circle(window, (244, 128, 55), self.__position, self.__radio)              