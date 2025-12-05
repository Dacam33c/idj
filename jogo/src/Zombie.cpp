#include "Zombie.h"
#include "SpriteRenderer.h"
#include <iostream>
#include "Animator.h"
#include "Sound.h"
#include "inputManager.h"
#include "Camera.h"
#include "Gun.h"

int Zombie::counter = 0;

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

    counter += 1;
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
        counter -= 1;
    }
}

void Zombie::Update(float dt) {
    if(dead){
        deadTime += dt;

        associated.RemoveComponent(associated.GetComponent<Collider>());

        if(deadTime >= 1000.0f){
            associated.RequestDelete();
        }
        return;
    }

    if(Character::player == nullptr){
        return;
    }
    else{
        Vec2 playerPos = Game::GetInstance()->GetCurrentState().GetPlayer().lock()->box.GetCenter();

        int speedx = 0;

        if(associated.box.x < playerPos.x){
            speedx += 1;
        }
        if(associated.box.x > playerPos.x){
            speedx -= 1;
        }
        if(associated.box.y > playerPos.y){
            associated.box.y -= 1;
        }
        if(associated.box.y < playerPos.y){
            associated.box.y += 1;
        }

        associated.box.x += speedx;

        if(speedx < 0){
            associated.GetComponent<SpriteRenderer>()->setFlip(1);
        }
        else{
            associated.GetComponent<SpriteRenderer>()->setFlip(0);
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
        other.RequestDelete();
        damage(other.GetComponent<Bullet>()->GetDamage());
    }
    if(other.GetComponent<Character>() != nullptr){
        other.GetComponent<Character>()->NotifyCollision(associated);
    }

}