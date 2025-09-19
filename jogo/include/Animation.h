#ifndef ANIMATION_H
#define ANIMATION_H
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

class Animation {
    public:
        int frameStart;
        int frameEnd;
        float frameTime;

        Animation(int frameStart, int frameEnd, float frameTime);
};




#endif