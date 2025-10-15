#include "Gun.h"
#include "SpriteRenderer.h"
#include <iostream> 
#include "Sound.h"
#include "Character.h"
#include "Animator.h"

Gun::Gun(GameObject& associated, std::weak_ptr<GameObject> character) : Component(associated), character(character){
    this->angle = angle;
    this->cooldownState = 0;
    this->cdTimer = Timer();

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/Gun.png",3,2);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("idle",Animation(0,1,10));
    animator->AddAnimation("reload",Animation(1,5,10));
    associated.AddComponent(animator);
    animator->SetAnimation("idle");

    shotSound.Open("Recursos/Range.wav");
    reloadSound.Open("Recursos/PumpAction.wav");
}