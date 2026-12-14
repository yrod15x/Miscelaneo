""" Clase que representa un objeto móvil con masa, posición, velocidad y aceleración.
  Permite aplicar fuerzas, actualizar su movimiento, dibujarlo en pantalla y
  gestionar sus rebotes y contactos con los bordes del lienzo. """

from random import randint, uniform
from math import sqrt  
import pygame
 
class Mover():
    """ Clase que representa un objeto móvil con masa, posición, velocidad y aceleración.
    Permite aplicar fuerzas, actualizar su movimiento, dibujarlo en pantalla y
    gestionar sus rebotes y contactos con los bordes del lienzo. """
    def __init__(self, mass: float, pos_x: int, pos_y: int,
                scr_width: int, scr_height: int):
        self.__color: tuple(int) = (randint(1, 255), randint(1, 255), randint(1, 255))
        self.__mass: float = mass
        self.__radio_scale: int = randint(5, 13)
        #Se usa raíz cuadrada para moderar el crecimiento y radioScale
        # para variar su tamaño.
        self.__radio =  sqrt(self.__mass) * self.__radio_scale
        self.__position: pygame.Vector2  = pygame.Vector2(pos_x, pos_y)
        self.__velocity: pygame.Vector2  = pygame.Vector2(0, 0)
        self.__acceleration: pygame.Vector2  = pygame.Vector2(0, 0)
        self.__scr_width = scr_width
        self.__scr_height = scr_height
    def show(self, window: pygame.Surface):
        """Muestra el objeto en pantalla"""
        pygame.draw.circle(window, self.__color, self.__position, self.__radio)
    def apply_force(self, force: pygame.Vector2):
        """Aplica la segunda ley de Newton: A = F / M.
          Se crea un vector temporal para dividir la fuerza por la masa sin
          modificar el vector force original. """
        temp_force: pygame.Vector2 = pygame.Vector2(0, 0)
        temp_force = force / self.__mass
        self.__acceleration += temp_force
    def update(self):
        """Mueve el objeto por pantalla"""
        self.__velocity += self.__acceleration
        self.__position += self.__velocity
        self.__acceleration *= 0
    def check_edges(self):
        """El objeto no salga de los bordes, cambia la dirección de la velocidad"""
        if self.__position.x < self.__radio:
            self.__position.x = self.__radio
            self.__velocity.x *= -1
        elif self.__position.x > self.__scr_width - self.__radio:
            self.__position.x = self.__scr_width - self.__radio
            self.__velocity.x *= -1
        if self.__position.y < self.__radio:
            self.__position.y = self.__radio
            self.__velocity.y *= -1
        elif self.__position.y > self.__scr_height - self.__radio:
            self.__position.y = self.__scr_height - self.__radio
            self.__velocity.y *= -1
    def contact_edge(self):
        """Verifica si el objeto toca el borde de abajo"""
        return self.__position.y > self.__scr_height - self.__radio - 1
    def bounce_edges(self):
        """Hace perder velocidad al objeto al rebotar. Colisión de elasticidad"""
        #Porcentaje de perdidad
        coef_elastico = uniform(-1.0, 0.1)
        if self.__position.y > self.__scr_height - self.__radio:
            self.__position.y =  self.__scr_height - self.__radio
            self.__velocity.y *= coef_elastico
    def get_position(self):
        """Devuelve el vector de posición"""
        return self.__position
    def get_velocity(self):
        """Devuelve el vector de velocidad"""
        return self.__velocity
    def get_radio(self):
        """Devuelve el radio del objeto"""
        return self.__radio
    def get_radio_scale(self):
        """Devuelve la escala de radio del objeto"""
        return self.__radio_scale
    def get_mass(self):
        """Devuelve la masa del objeto"""
        return self.__mass                                  