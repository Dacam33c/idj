#ifndef VEC2_H
#define VEC2_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

class Vec2{
    public:
        float x;
        float y;

        Vec2(float posx, float posy);
        Vec2();
};


#endif