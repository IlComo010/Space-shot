import pygame
import sys
from settings import WIDTH, HEIGHT
from projectile import Projectile
from e_projectile import EProjectile
from enemy import Enemy
from heart import Heart
import random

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
game_state = 'game'

#font etc.

font = pygame.font.Font(None, 48)

testo_surface = font.render("GAME OVER", True, (255, 255, 255))
testo_rect = testo_surface.get_rect(center=(WIDTH/2, HEIGHT/2))


#loading assets etc.
player = pygame.image.load('assets/player/spaceship.png')
rect_player = player.get_rect(center=((WIDTH/2),(HEIGHT/2 + (1/3)*HEIGHT)))
player_speed = 100
player_direction = pygame.Vector2(0,0)

projectiles = []
projectile_img = pygame.image.load('assets/player/projectile.png')

heart_img = pygame.image.load('assets/ui/heart.png')
life = [Heart(16,16,heart_img),Heart(32,16,heart_img),Heart(48,16,heart_img)]

enemies = []
enemy_img = pygame.image.load('assets/enemies/enemy.png')

e_projectiles = []
e_projectile_img = pygame.image.load('assets/enemies/enemy_projectile.png')
t_ricarica_e_projectile = 120 # tempo di ricarica dei nemici x sparare se sono sulla linea di tiro

bg = pygame.image.load('assets/bgs/base_bg.png')
bg_rect = bg.get_rect(topleft=(0,0))

#rects

projectiles_wall = pygame.Rect(0,0,WIDTH,1)
nd_projectiles_wall = pygame.Rect(0,HEIGHT+16,WIDTH,1)

shooting_line = pygame.Rect(0,64,WIDTH,1)

#timer x shoot distance
can_shoot = True
frames_left_to_shoot = 20

#per animare lo shooting
shooting =  False


while running:

    # Delta time
    dt = clock.tick(FPS) / 1000

    # 1. EVENTI
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
            print('FINISH!')

    keys = pygame.key.get_pressed()
    
    if game_state == 'game':
        # 2. INPUT

        if keys[pygame.K_z] and can_shoot:
            shooting = True
            print('Shoot!!!')
            can_shoot = False
            frames_left_to_shoot = 20
            projectiles.append(Projectile(rect_player.centerx, rect_player.centery, projectile_img))
            print('creato un projectile')
        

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

        rect_player.clamp_ip(bg_rect)

        #===#
        #===#
        #logica x QUANDO sparare

        if frames_left_to_shoot == 0:
            can_shoot = True
        else:
            frames_left_to_shoot -= 1
        #===#
        #===#
        #Logica per riposizionare il proiettile post sparo e arrivo

        if projectiles != []: 
            for shoot in projectiles:
                shoot.rect.centery += shoot.speed * shoot.direction.y * dt

            #aggiungere una roba tipo... bo che se arriva in fondo torna sotto la navicella a center=(((WIDTH/2)+8),(HEIGHT/2 + (1/3)*HEIGHT + 5))
                if shoot.rect.colliderect(projectiles_wall):
                    projectiles.pop(0)
                    shooting = False

        #===#

        #===#
        #Nemici spawn

        #Idea: io conto i nemici a schermo se 2 allora un cazz e se 0 ne spawno 2

        if len(enemies) <= 1:
            enemies.append(Enemy(random.randint(16,WIDTH-16), -32, enemy_img))
            print('enemy spawnato')

        #parte per far fare al nemico bloccare quando arriva sulla linea di tiro

        
        
        for enemy in enemies:
            if enemy.rect.colliderect(shooting_line):
                enemy.direction = pygame.Vector2(0,0)
                print('ALT sulla linea di tiro')
                enemy.t_charge -= 1
                #i nemici iniziano a sparare ogni x volte
                if enemy.t_charge == 0:
                    #nemico spara
                    e_projectiles.append(EProjectile(enemy.rect.centerx -8, enemy.rect.centery,e_projectile_img))
                    e_projectiles.append(EProjectile(enemy.rect.centerx + 8, enemy.rect.centery,e_projectile_img))
                    print('Proiettili spawnati')
                    enemy.t_charge = 120

            #spostare i nemici
                
            enemy.rect.centery += enemy.speed * enemy.direction.y * dt

        #muovere gli e_projectiles

        for shoot in e_projectiles:
            shoot.rect.centery += shoot.speed * shoot.direction.y * dt

            if shoot.rect.colliderect(nd_projectiles_wall):
                e_projectiles.remove(shoot)



        #check collisioni proiettili e nemici se accade si distruggono proiettili e nemici
        for enemy in enemies:
            for shoot in projectiles:
                if shoot.rect.colliderect(enemy.rect):
                    enemies.remove(enemy)
                    projectiles.remove(shoot)

        #subire danni

        for shoot in e_projectiles:
            if shoot.rect.colliderect(rect_player):
                life.pop()
                e_projectiles.remove(shoot)

        if life == []:
            game_state = 'game_over'


        # 4. DRAW
        screen.blit(bg,bg_rect)

        for shoot in projectiles:
            screen.blit(shoot.img, shoot.rect)
        
        screen.blit(player, rect_player)

        for enemy in enemies:
            screen.blit(enemy.img, enemy.rect)

        for shoot in e_projectiles:
            screen.blit(shoot.img, shoot.rect)

        for heart in life:
            screen.blit(heart.img, heart.rect)

        pygame.display.flip()
    elif game_state == 'game_over':

        if keys[pygame.K_z]:
            game_state = 'game'
            life = [Heart(16,16,heart_img),Heart(32,16,heart_img),Heart(48,16,heart_img)]
        
        #draw
        screen.fill((0,0,0))
        screen.blit(testo_surface, testo_rect)
        pygame.display.flip()

# Chiusura
pygame.quit()
sys.exit()