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
        pos.x = focus->box.x;
        pos.y = focus->box.y;
        speed.x = 0;
        speed.y = 0;
        return;
    };
    

    InputManager& input = InputManager::GetInstance();

    if(input.IsKeyDown(100)){
        speed.x = dt;
        std::cout << pos.x; 
        std::cout << " ";
        std::cout << pos.y;
    }
    else if(input.IsKeyDown(97)){
        speed.x = -dt;
    }
    else{
        speed.x = 0;
    };

    

    if(input.IsKeyDown(119)){
        speed.y = -dt;
    }
    else if(input.IsKeyDown(115)){
        speed.y = dt;
    }
    else {
        speed.y = 0;
    };
    

    pos.x += speed.x;
    pos.y += speed.y;
};

