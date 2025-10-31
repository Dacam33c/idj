#include "Bullet.h"
#include <iostream>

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

    Collider* collider = new Collider(associated, Vec2(0.1,0.1), Vec2(0,0));
    associated.AddComponent(collider);
    
}

void Bullet::Update(float dt){
    

    associated.box.x += speed.x * dt;
    associated.box.y += speed.y * dt;

    distLeft -= speed.y * dt;
    distLeft -= speed.x * dt;
    associated.box.angle = angle;

    if(distLeft <= 0){
        associated.RequestDelete();
    }
}

void Bullet::Render(){

}

int Bullet::GetDamage(){
    return damage;
}