#include "Animation.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Game.h"
#include <iostream>
#include <string>

// Ensure Animation class is declared in Animation.h before this implementation
Animation::Animation(int frameStart, int frameEnd, float frameTime){
    this->frameStart = frameStart;
    this->frameEnd = frameEnd;
    this->frameTime = frameTime;
}
