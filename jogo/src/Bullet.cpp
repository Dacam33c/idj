#include "Bullet.h"
#include <iostream>
#include <thread>
#include <chrono>

Bullet::Bullet(GameObject& associated, Vec2 speed, int damage, float distLeft, Vec2 pos, float angle) : Component(associated){
    this->speed = speed;
    this->distLeft = distLeft;
    this->damage = damage;
    associated.box.x = pos.x;
    associated.box.y = pos.y;
    this->angle = angle;
    associated.box.angle = angle;

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/Bullet.png",1,1);

    associated.AddComponent(spriteRenderer);

    associated.GetComponent<SpriteRenderer>()->setAngle(angle + 1.5708 * 180 / M_PI);

    Collider* collider = new Collider(associated, Vec2(0.5,0.5), Vec2(0,0));
    associated.AddComponent(collider);
    
}

void Bullet::Update(float dt){

    //std::this_thread::sleep_for(std::chrono::milliseconds(1000));   

    associated.box.x += speed.x * dt;
    associated.box.y += speed.y * dt;

    distLeft -= speed.y * dt;
    distLeft -= speed.x * dt;
    associated.box.angle = angle;

    if(distLeft <= 0){
        associated.RequestDelete();
        associated.RemoveComponent(associated.GetComponent<Collider>());
    }

    if(associated.IsDead()){
        associated.RemoveComponent(associated.GetComponent<Collider>());
    }
}

void Bullet::Render(){

}

int Bullet::GetDamage(){
    return damage;
}

void Bullet::NotifyCollision(GameObject& other){
    if(other.GetComponent<Bullet>() != nullptr){
        return;
    }
    if((other.GetComponent<Zombie>() != nullptr)){

        associated.RequestDelete();
        other.GetComponent<Zombie>()->damage(damage);
        std::cout << "teste: (" <<  other.GetComponent<Zombie>()->isDead() << ")\n ";
    }
    if(other.GetComponent<Character>() != nullptr){
        other.GetComponent<Character>()->NotifyCollision(associated);
    }

}