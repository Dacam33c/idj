#ifndef WAVESPAWNER_H
#define WAVESPAWNER_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Zombie.h"
#include "Timer.h"
#include "Component.h"
#include "GameObject.h"
#include <vector>
#include "Wave.h"
#include "Game.h"
#include "AIController.h"


class WaveSpawner : public Component {
    public:
        WaveSpawner(GameObject& associated);
        void Update(float dt);
        void Render();

    private:
        int zombieCounter;
        std::vector<Wave> waves;
        Timer zombieCooldownTimer;
        int enemyCounter = 0;
        int currentWave;
        void NotifyCollision(GameObject& other);
};

#endif