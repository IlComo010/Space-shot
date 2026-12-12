import pygame

class Projectile:
    def __init__(self, x, y):
        self.img = pygame.image.load('assets/player/projectile.png')
        self.rect = self.img.get_rect(center=(x,y))
        self.speed = 900
        self.direction = pygame.Vector2(0,-1)