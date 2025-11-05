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
#include "SpriteRenderer.h"
#include "Bullet.h"
#include "Game.h"
class Character;

class Gun : public Component{
    public:
        Gun(GameObject& associated, Character* character);
        void Update(float dt) override;
        void Shoot(Vec2 target);
        void Render() override;
        ~Gun();
        void NotifyCollision(GameObject& other) override;

        private:
            Sound shotSound;
            Sound reloadSound;
            int cooldownState;
            Timer cdTimer;
            Character* character;
            float angle;
            float angleRad;
            
};

#endif