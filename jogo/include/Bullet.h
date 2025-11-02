#ifndef BULLET_H
#define BULLET_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Component.h"
#include "GameObject.h"
#include "Vec2.h"
#include "SpriteRenderer.h"
#include "Sprite.h"
#include "Gun.h"
#include "Collider.h"
#include "Zombie.h"

class Bullet : public Component {
    private:

        Vec2 speed;
        float distLeft;
        int damage;
        float angle;


    public:

        Bullet(GameObject& associated, Vec2 speed, int damage, float distLeft, Vec2 pos, float angle);
        void Update(float dt) override;
        void Render() override;
        int GetDamage();
        void NotifyCollision(GameObject& other) override;
};




#endif