#include "Zombie.h"
#include "SpriteRenderer.h"
#include <iostream>
#include "Animator.h"
#include "Sound.h"
#include "inputManager.h"
#include "Camera.h"

Zombie::Zombie(GameObject& associated) : Component(associated), hp(100) {
    
    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/Enemy.png", 3, 2);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking",Animation(0,3,10));
    animator->AddAnimation("dead",Animation(5,5,0));
    associated.AddComponent(animator);
    animator->SetAnimation("walking");

    Collider* collider = new Collider(associated, Vec2(1.05,1.05), Vec2(0,0));
    associated.AddComponent(collider);
}

void Zombie::damage(int damage) {
    hp -= damage;
    sound.Open("Recursos/Hit0.wav");
    this->sound.Play(1);


    if (hp <= 0 && !dead) {
        dead = true;
        associated.GetComponent<Animator>()->SetAnimation("dead");
        sound.Open("Recursos/Dead.wav");
        this->sound.Play(1);
    }
}

void Zombie::Update(float dt) {
    InputManager& inputManager = InputManager::GetInstance();
    if(!dead){
        if(inputManager.MouseRelease(LEFT_MOUSE_BUTTON)) {
            if(associated.box.Contains((float)inputManager.GetMouseX() + Camera::pos.x, (float)inputManager.GetMouseY() + Camera::pos.y))
            damage(30);
        }
    }

    if(dead){
        deadTime += dt;

        associated.RemoveComponent

        if(deadTime >= 1000.0f){
            associated.RequestDelete();
        }
    }
}

void Zombie::Render() {

}   

bool Zombie::isDead() {
    return dead;
}

void Zombie::NotifyCollision(GameObject& other){
    if(other.GetComponent<Bullet>() != nullptr){
        
        if(!isDead()){
            other.RequestDelete();
        }

        damage(other.GetComponent<Bullet>()->GetDamage());
        
    }
}