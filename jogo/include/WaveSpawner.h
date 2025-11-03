#ifndef VEC2_H
#define VEC2_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Zombie.h"
#include "Timer.h"
#include "Component.h"
#include "GameObject.h"
#include <vector>


class WaveSpawner : Component {
    public:
        WaveSpawner(GameObject& associated);
        void Update(float dt);
        void Render();

    private:
        int zombieCounter;


    

};


#endif