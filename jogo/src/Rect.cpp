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
    if ( this->x <= in_x && in_x <= this->x + this->w && this->y <= in_y && in_y <= this->y + this->h){
        return true;
    }
    return false;
}