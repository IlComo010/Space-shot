import pygame
import sys

# Inizializzazione
pygame.init()

# Finestra
WIDTH, HEIGHT = 800, 600
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Space Shooter")

# Clock
clock = pygame.time.Clock()
FPS = 60

# Game loop
running = True

while running:

    # Delta time
    dt = clock.tick(FPS) / 1000

    # 1. EVENTI
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # 2. INPUT
    keys = pygame.key.get_pressed()

    # 3. UPDATE
    # Aggiornamento posizione, collisioni, logica di gioco...

    # 4. DRAW
    screen.fill((0, 0, 0))

    # Disegno oggetti...

    pygame.display.flip()

# Chiusura
pygame.quit()
sys.exit()