#ifndef TIMER_H
#define TIMER_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

class Timer {
    public:
        Timer();
        void Update(float dt);
        void restart();
        float Get();
  

    private:
        float time;
};


#endif