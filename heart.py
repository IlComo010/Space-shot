import pygame

class Heart:
    def __init__(self, x, y, img):
        self.img = img
        self.rect = img.get_rect(center=(x,y))