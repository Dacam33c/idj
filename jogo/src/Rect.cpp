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
}

Rect::Rect(float posx, float posy, float height, float width){
    x = posx;
    y = posy;
    h = height;
    w = width;
}