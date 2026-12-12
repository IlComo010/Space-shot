import pygame
import sys
from settings import WIDTH, HEIGHT

# Inizializzazione
pygame.init()

# Finestra
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Space Shooter")

# Clock
clock = pygame.time.Clock()
FPS = 60

# Game loop
running = True

#loading assets etc.
player = pygame.image.load('assets/player/spaceship.png')
rect_player = player.get_rect(center=((WIDTH/2),(HEIGHT/2 + (1/3)*HEIGHT)))
player_speed = 100
player_direction = pygame.Vector2(0,0)

projectile = pygame.image.load('assets/player/projectile.png')
rect_projectile = projectile.get_rect(center=(((WIDTH/2)+8),(HEIGHT/2 + (1/3)*HEIGHT + 5)))
projectile_direction = pygame.Vector2(0,0)
projectile_speed = 900

#rects

projectiles_wall = pygame.Rect(0,0,WIDTH,1)

#timer x shoot distance
can_shoot = True
frames_left_to_shoot = 20

#per animare lo shooting
shooting =  False

def follow_player(rect = pygame.Rect, player = pygame.Rect):
    rect.center = player.canter



while running:

    # Delta time
    dt = clock.tick(FPS) / 1000

    # 1. EVENTI
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
            print('FINISH!')



    # 2. INPUT
    keys = pygame.key.get_pressed()

    if keys[pygame.K_z] and can_shoot:
        shooting = True
        print('Shoot!!!')
        can_shoot = False
    

    # 3. UPDATE
    # Aggiornamento posizione, collisioni, logica di gioco...

    #===#
    #Movimento player navicella

    player_direction.x = 0

    if keys[pygame.K_LEFT]:
        player_direction.x += -1
    if keys[pygame.K_RIGHT]:
        player_direction.x += 1

    rect_player.center += player_direction * player_speed * dt

    #===#
    #===#
    #logica x QUANDO sparare

    if frames_left_to_shoot == 0:
        frames_left_to_shoot = 20
        can_shoot = True
    else:
        frames_left_to_shoot -= 1
    #===#
    #===#
    #Logica per riposizionare il proiettile post sparo e arrivo

    if shooting:
        projectile_direction.y = -1
        rect_projectile.center += projectile_direction * projectile_speed * dt
        #aggiungere una roba tipo... bo che se arriva in fondo torna sotto la navicella a center=(((WIDTH/2)+8),(HEIGHT/2 + (1/3)*HEIGHT + 5))
        if rect_projectile.colliderect(projectiles_wall):
            rect_projectile.centerx = rect_player.centerx
            rect_projectile.centery = HEIGHT/2 + (1/3) * HEIGHT + 5
            shooting = False
    else:
        rect_projectile.centerx = rect_player.centerx

    #===#


    # 4. DRAW
    screen.fill((0, 0, 30))
    screen.blit(projectile, rect_projectile)
    screen.blit(player, rect_player)

    pygame.display.flip()

# Chiusura
pygame.quit()
sys.exit()