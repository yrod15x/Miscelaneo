"""Clase que representa una fluido dentro del canvas con su
 coeficiente de densidad."""

from math import sqrt
import pygame
from mover import Mover

class Liquid():
    """Clase que representa una fluido dentro del canvas con su
    coeficiente de densidad."""
    def __init__(self, position: pygame.Vector2, wdth: int, hght: int,
                coef_drag: float, color: tuple(int)):
        self.__position = position
        self.__wdth = wdth
        self.__hght = hght
        self.__coef_drag = coef_drag
        self.__color = color
    def show(self, window: pygame.Surface):
        """Muestra el objeto en pantalla"""
        pygame.draw.rect(window, self.__color, (self.__position.x, 
        self.__position.y, self.__wdth, self.__hght))
    def contains(self, mover: Mover):
        """Determina si un objeto esta dentro de los límites del fluido"""
        mover_pos = mover.get_position()
        return (
            mover_pos.x + mover.get_radio() > self.__position.x
            and mover_pos.x - mover.get_radio() < self.__position.x + self.__wdth
            and mover_pos.y + mover.get_radio() > self.__position.y
            and mover_pos.y - mover.get_radio() < self.__position.y + self.__hght
            ) 
    def calculate_drag_force(self, mover):
        """dragF = rapidez^2 * coefDrag * areaFrontal * vel(normalizada).
        la rapidez es la magnitud de la velocidad
        La formula se parte en dos: 
        (rapidez^2 * coefDrag) * (velocidad(normalizada) * -1)"""
        speed = mover.get_velocity().length()
        drag_mag = self.__coef_drag * (speed**2)         
        #Para normalizar y no cambiar la velocidad original.  
        drag_force = mover.get_velocity()
        drag_force = drag_mag * drag_force.normalize()
        #Limito el vector de la fuerza de arrastre para que el objeto no rebote en 
        #la superfice a mayor coeficiente de arrastre del líquido 
        if drag_force.length() > 100:
            drag_force.scale_to_length(100)
        return -drag_force