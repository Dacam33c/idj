#include "Camera.h"
#include "InputManager.h"
#include <iostream>

Vec2 Camera::pos;
Vec2 Camera::speed;
GameObject* Camera::focus;

void Camera::Follow(GameObject *newFocus){
    focus = newFocus;
};

void Camera::Unfollow(){
    focus = nullptr;
};

void Camera::Update(float dt){

    if(focus){
        pos.x = focus->box.x - 600;
        pos.y = focus->box.y - 450;
        speed.x = 0;
        speed.y = 0;
        return;
    };
    

    InputManager& input = InputManager::GetInstance();
    if(input.IsKeyDown(RIGHT_ARROW_KEY)){
        speed.x = dt;
    }
    else if(input.IsKeyDown(LEFT_ARROW_KEY)){
        speed.x = -dt;
    }
    else{
        speed.x = 0;
    };
    if(input.IsKeyDown(UP_ARROW_KEY)){
        speed.y = -dt;
    }
    
    else if(input.IsKeyDown(DOWN_ARROW_KEY)){
        speed.y = dt;
    }
    else {
        speed.y = 0;
    };
    

    pos.x += speed.x;
    pos.y += speed.y;
};

