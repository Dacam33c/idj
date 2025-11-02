#ifndef RECT_H
#define RECT_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Vec2.h"

class Rect{
    public:
        float x;
        float y;
        float w;
        float h;
        float angle;

        Vec2 GetCenter();

        Rect(float posx, float posy, float height, float width);
        Rect(float posx, float posy, float height, float width, float angle);
        Rect();
        bool Contains(float in_x, float in_y);
};



#endif