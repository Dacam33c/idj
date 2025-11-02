#include "Vec2.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include <string>
#include <iostream>


Vec2::Vec2(){
    x = 0;
    y = 0;
}

Vec2::Vec2(float posx, float posy){
    x = posx;
    y = posy;
}

Vec2 Vec2::Rotate(float angle){
    float rad = angle;
    float cosA = cos(rad);
    float sinA = sin(rad);
    return Vec2(x * cosA - y * sinA, x * sinA + y * cosA);
}