#ifndef COLLIDER_H
#define COLLIDER_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Component.h"
#include "GameObject.h"
#include "Vec2.h"
#include <string>
#include <memory>
#include <queue>
#include "Timer.h"
#include "Animator.h"
#include "Animation.h"
#include "Gun.h"
#include "Character.h"
#include "InputManager.h"
#include "Camera.h"
#include "Bullet.h"
#include "Game.h"
#include "Zombie.h"
#include "Collision.cpp"

class Collider : public Component{
    public:
        Collider(GameObject& associated, Vec2 scale, Vec2 offset);

        Rect Box;
        void Update(float dt) override;
        void Render() override;
        void setScale(Vec2 scale);
        void setOffset(Vec2 offset);

        void NotifyCollision(GameObject& other) override;

    private:
        Vec2 scale;
        Vec2 offset;
};

#endif