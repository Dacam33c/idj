#include "Character.h"
#include "SpriteRenderer.h"
#include <iostream>
#include "Animator.h"
#include "Sound.h"
#include "Gun.h"

Character::Character(GameObject& associated, std::string Sprite) : Component(associated){
    hp = 100;
    linearSpeed = 100;
    speed = Vec2(0,0);
    deathTimer = Timer();

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, Sprite, 3, 4);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking",Animation(0,5,10));
    animator->AddAnimation("dead",Animation(10,11,0));
    animator->AddAnimation("idle",Animation(6,9,0));
    associated.AddComponent(animator);
    animator->SetAnimation("idle");
}

Character::~Character(){
    if(player == this){
        player = nullptr;
    }
}

void Character::Start(){
    std::shared_ptr<GameObject> gun = std::make_shared<GameObject>();

    
}