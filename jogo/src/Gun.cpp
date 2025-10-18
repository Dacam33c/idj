#include "Gun.h"
#include "SpriteRenderer.h"
#include <iostream> 
#include "Sound.h"
#include "Character.h"
#include "Animator.h"

//troquei de shared_ptr para ponteiro simples
Gun::Gun(GameObject& associated, Character* character) : Component(associated), character(character){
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