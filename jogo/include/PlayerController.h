#ifndef PLAYERCONTROLLER_H
#define PLAYERCONTROLLER_H


#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Component.h"
#include "GameObject.h"

class PlayerController : public Component{
    public:
        PlayerController(GameObject& associated);
        void Update(float dt) override;
        void Render() override;
        void Start() override;

        void NotifyCollision(GameObject& other) override;
};

#endif