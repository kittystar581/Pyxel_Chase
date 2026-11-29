import pygame
from pygame import *
from random import randint as rand
from os.path import abspath as path
pygame.init()
clock = pygame.time.Clock()
clock.tick(30)
win = pygame.display.set_mode((800, 800))
def hit(a, b):
    if a.x<b.x+64 and a.x+64>b.x and a.y<b.y+64 and a.y+64>b.y:
        return True
    else:
        return False
class Object:
    def __init__(self,x,y,texture):
        self.x=x
        self.y=y
        self.texture=texture
    def draw(self):
        win.blit(self.texture,(self.x,self.y))
player = Object(x=400,y=400,texture=pygame.image.load(path("texture/player.png")))
coin = Object(x=rand(0,736),y=rand(0,736),texture=pygame.image.load(path("texture/coin.png")))
run = True
while run:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            run = False
    keys = pygame.key.get_pressed()
    if keys[K_w]:
        player.y-=1.25
    if keys[K_s]:
        player.y+=1.25
    if keys[K_a]:
        player.x-=1.25
    if keys[K_d]:
        player.x+=1.25
    if player.x<0:
        player.x=0
    if player.x>736:
        player.x=736
    if player.y<0:
        player.y=0
    if player.y>736:
        player.y=736
    if hit(player,coin):
        coin.y=rand(0,736)
        coin.x=rand(0,736)
    win.fill((0,150,225))
    player.draw()
    coin.draw()
    pygame.display.flip()
pygame.quit()
