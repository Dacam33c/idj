#include "Character.h"
#include "SpriteRenderer.h"
#include <iostream>
#include "Animator.h"
#include "Sound.h"

Character::Character(GameObject& associated, std::string Sprite) : Component(associated){
    hp = 100;
    linearSpeed = 100;
    speed = Vec2(0,0);
    deathTimer = Timer();

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, Sprite, 3, 4);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking",Animation(0,6,10));
    animator->AddAnimation("dead",Animation(11,12,0));
    animator->AddAnimation("idle",Animation(7,10,0));
    associated.AddComponent(animator);
    animator->SetAnimation("idle");
}

Character::~Character(){
}