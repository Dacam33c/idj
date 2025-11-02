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

void Collider::Render() {
#ifdef DEBUG
	Vec2 center( Box.GetCenter() );
	SDL_Point points[5];

	Vec2 point = (Vec2(Box.x, Box.y) - center).Rotate( associated.box.angle/(180/M_PI) )
					+ center - Camera::pos;
	points[0] = {(int)point.x, (int)point.y};
	points[4] = {(int)point.x, (int)point.y};
	
	point = (Vec2(Box.x + Box.w, Box.y) - center).Rotate( associated.box.angle/(180/M_PI) )
					+ center - Camera::pos;
	points[1] = {(int)point.x, (int)point.y};
	
	point = (Vec2(Box.x + Box.w, Box.y + Box.h) - center).Rotate( associated.box.angle/(180/M_PI) )
					+ center - Camera::pos;
	points[2] = {(int)point.x, (int)point.y};
	
	point = (Vec2(Box.x, Box.y + Box.h) - center).Rotate( associated.box.angle/(180/M_PI) )
					+ center - Camera::pos;
	points[3] = {(int)point.x, (int)point.y};

	SDL_SetRenderDrawColor(Game::GetInstance()->GetRenderer(), 255, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderDrawLines(Game::GetInstance()->GetRenderer(), points, 5);
#endif // DEBUG
}

void Collider::setScale(Vec2 scale){
    this->scale = scale;
}

void Collider::setOffset(Vec2 offset){
    this->offset = offset;
}

void Collider::NotifyCollision(GameObject& other){

}