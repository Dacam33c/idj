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