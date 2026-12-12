import pygame

class Enemy:
    def __init__(self, x, y, img):
        self.img = img
        self.rect = self.img.get_rect(center=(x,y))
        self.speed = 50
        self.direction = pygame.Vector2(0,1)
        self.t_charge = 120