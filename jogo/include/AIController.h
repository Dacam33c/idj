#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Component.h"
#include "GameObject.h"
#include "Timer.h"
#include "Vec2.h"
#include "Game.h"
#include "State.h"
#include "Rect.h"
#include "Gun.h"
#include "Character.h"


class AIController : public Component{
    public:
        AIController(GameObject& associated);
        void Update(float dt);
        void Render();

    private:
        static int npcCounter;
        enum AIState {MOVING, RESTING};
        AIState state;
        Timer restTimer;
        Vec2 destination;
        void NotifyCollision(GameObject& other) override;
};


#endif