#include "Zombie.h"
#include "SpriteRenderer.h"
#include <iostream>
#include "Animator.h"
#include "Sound.h"

Zombie::Zombie(GameObject& associated) : Component(associated), hp(100) {
    
    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/Enemy.png", 3, 2);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking",Animation(0,3,10));
    animator->AddAnimation("dead",Animation(5,5,0));
    associated.AddComponent(animator);
    animator->SetAnimation("walking");

    sound.Open("Recursos/Dead.wav");

}

void Zombie::damage(int damage) {
    hp -= damage;
    if (hp <= 0 && !dead) {
        dead = true;
        associated.GetComponent<Animator>()->SetAnimation("dead");
        this->sound.Play(1);
    }
}

void Zombie::Update(float dt) {
    damage(1); //temporario
}

void Zombie::Render() {

}   