#include "Collider.h"

Collider::Collider(GameObject& associated, Vec2 scale, Vec2 offset) : Component(associated){
    this->scale = scale;
    this->offset = offset;
}

void Collider::Update(float dt){
    this->Box.w = this->associated.box.w * this->scale.x;
    this->Box.h = this->associated.box.h * this->scale.y;

    int boxCenterX = this->associated.box.x + this->associated.box.w / 2; //centro da caixa associated
    int boxCenterY = this->associated.box.y + this->associated.box.h / 2;

    this->Box.x = boxCenterX - this->Box.w / 2; 
    this->Box.y = boxCenterY - this->Box.h / 2;

    this->Box.angle = this->associated.box.angle;
}

void Collider::Render(){

}

void Collider::setScale(Vec2 scale){
    this->scale = scale;
}

void Collider::setOffset(Vec2 offset){
    this->offset = offset;
}

