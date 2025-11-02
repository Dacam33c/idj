#include "Rect.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include <string>
#include <iostream>

Rect::Rect(){
    x = 0;
    y = 0;
    h = 0;
    w = 0;
    angle = 0;
}

Rect::Rect(float posx, float posy, float height, float width){
    x = posx;
    y = posy;
    h = height;
    w = width;
}

Rect::Rect(float posx, float posy, float height, float width, float angle){
    x = posx;
    y = posy;
    h = height;
    w = width;
    this->angle = angle;
}


bool Rect::Contains(float in_x, float in_y){
    if(in_x >= x && in_x <= x + w && in_y >= y && in_y <= y + h){
        return true;
    }
    return false;
}

Vec2 Rect::GetCenter(){
    return Vec2(x + w / 2, y + h / 2);
}