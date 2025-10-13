#ifndef GUN_H
#define GUN_H


#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Component.h"
#include "GameObject.h"
#include <string>
#include <memory>
#include "Vec2.h"
#include "Timer.h"
#include "Sound.h"

class Gun : public Component{
    public:
        Gun(GameObject& associated, std::weak_ptr<GameObject> character);
        void Update(float dt) override;
        void Shoot(Vec2 target);
        void Render() override;

        private:
            Sound shotSound;
            Sound reloadSound;
            int cooldownState;
            Timer cdTimer;
            std::weak_ptr<GameObject> character;
            float angle;
};

#endif