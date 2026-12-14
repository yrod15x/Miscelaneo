""" Clase que representa un objeto móvil con masa, posición, velocidad y aceleración.
  Permite aplicar fuerzas, actualizar su movimiento, dibujarlo en pantalla y
  gestionar sus rebotes y contactos con los bordes del lienzo. """

from random import randint, uniform
from math import sqrt  
import pygame
 
class Body():
    """ Clase que representa un objeto móvil con masa, posición, velocidad y aceleración.
    Permite aplicar fuerzas, actualizar su movimiento, dibujarlo en pantalla y
    gestionar sus rebotes y contactos con los bordes del lienzo. """
    def __init__(self, mass: float, pos_x: int, pos_y: int,scr_width: int,
         scr_height: int, grav_const: float, color: tuple(int) = (255, 255, 255)):
        self.__color: tuple(int) = color
        self.__mass: float = mass
        self.__radio_scale = 10
        #Se usa raíz cuadrada para moderar el crecimiento y radioScale
        # para variar su tamaño.
        self.__radio =  sqrt(self.__mass) * self.__radio_scale
        self.__position: pygame.Vector2  = pygame.Vector2(pos_x, pos_y)
        self.__velocity: pygame.Vector2  = pygame.Vector2(0, 0)
        self.__acceleration: pygame.Vector2  = pygame.Vector2(0, 0)
        self.__scr_width = scr_width
        self.__scr_height = scr_height
        self.__trail: list[pygame.Vector2] = []
        self.__grav_const = grav_const
        self.__angle = 0
        self.__angle_velocity = 0
        self.__angle_acceleration = 0
    def show(self, window: pygame.Surface):
        """Muestra el objeto en pantalla, con una estela de su recorrido"""
        #Ir borrando posiciones a medida que se va avanzando
        if len(self.__trail) > 100:
            self.__trail.pop(0)
        #radio estelar comienza pequeño, creece hasta el del objeto y luego
        # disminuye      
        trail_rad = self.__radio / 2
        trail_color = (*self.__color, 50) 
        for pos in self.__trail:
            # Para activar el alpha se debe hacer una superfice transparente:          
            # 1. Se crea una superficie transparente del tamaño del círculo.  
            alpha_circle = pygame.Surface((trail_rad * 2, trail_rad * 2), pygame.SRCALPHA)
            # 2. Se dibuja el círculo centrado en esa superficie
            pygame.draw.circle(alpha_circle, trail_color, (trail_rad, trail_rad),
            trail_rad)            
            if trail_rad == self.__radio / self.__radio_scale:
                trail_rad = 0              
            trail_rad += self.__radio_scale / len(self.__trail)
            # 3. Coloca la superficie en la ventana. Se resta el radio
            # para que centro coincida con la posición deseada
            window.blit(alpha_circle, ( pos.x - trail_rad, pos.y - trail_rad))
        #Se hace rotar el circulo sobre su punto central y una linea guia para ver
        #la rotación
        circle_surf = pygame.Surface((self.__radio, self.__radio), pygame.SRCALPHA)
        centro = (self.__position.x, self.__position.y)
        rotated = pygame.transform.rotate(circle_surf, self.__angle)
        #pygame.draw.circle(window, self.__color, self.__position, self.__radio)
        extreme = pygame.Vector2(self.__radio, 0).rotate_rad(self.__angle)
        target = (int(self.__position.x + extreme.x), int(self.__position.y + extreme.y))
        pygame.draw.line(window, (0, 0, 0), self.__position, target)
        window.blit(rotated, rotated.get_rect(center=centro))        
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
        ant_pos: pygame.Vector2 = pygame.Vector2(self.__position.x, 
        self.__position.y)
        self.__trail.append(ant_pos)
        #Movimiento angular - rotación
        self.__angle_acceleration = self.__acceleration.x / 10.0        
        self.__angle_velocity += self.__angle_acceleration
        self.__angle_velocity = max(0.1, (min(self.__angle_velocity, -0.1))) 
        self.__angle += self.__angle_velocity  
        self.__acceleration *= 0
    def attract(self, body: Body):
        """Devuelve la fuerza (vector2) que atrae al objeto"""
        #Se halla la dirección de la fuerza que es un componente de la distancia
        force = pygame.Vector2(0, 0)
        force = self.__position - body.get_position()
        #Se halla la distancia 
        distance = force.length()
        # Evita distancias demasiado pequeñas o grandes
        distance = max(5, min(distance, 10))  
        #print(distance)
        #Se calcula la fuerza de atracción
        strength = ((self.__grav_const * self.__mass * body.get_mass())
                / (distance * distance)
        )
        #Configura la magnitud y mantiene la dirección - setMag()
        #Debe ser un vector dirección y con maginitud
        if force.length_squared() > 0:
            force = force.normalize() * strength
        body.apply_force(force)     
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
    def set_position(self, pos_x: float, pos_y: float):
        """Establece las coordenadas de la posición"""
        self.__position.x = pos_x
        self.__position.y = pos_y   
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
    def set_velocity(self, velocity: pygame.Vector2):
        self.__velocity = velocity                                      