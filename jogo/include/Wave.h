#ifndef WAVE_H
#define WAVE_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Zombie.h"
#include "Timer.h"
#include "Component.h"
#include "GameObject.h"
#include <vector>


class Wave{
    public:
        Wave(int zombies, float cooldown, float pessoas);
        int zombies;
        float cooldown;
        int pessoas;
        
};


#endif