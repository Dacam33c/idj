#ifndef VEC2_H
#define VEC2_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include <math.h>

class Vec2{
    public:
        float x;
        float y;

        Vec2(float posx, float posy);
        Vec2();

        Vec2 operator+(const Vec2& rhs) const {
            return Vec2(x + rhs.x, y + rhs.y);
        }

        Vec2 operator-(const Vec2& rhs) const {
            return Vec2(x - rhs.x, y - rhs.y);
        }

        Vec2 operator*(const float rhs) const {
            return Vec2(x * rhs, y * rhs);
        }
        
        Vec2 Rotate(float angle);
};


#endif