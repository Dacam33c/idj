#ifndef ZOMBIE_H
#define ZOMBIE_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include "GameObject.h"
#include "Component.h"
#include "Sound.h"
#include "Collider.h"

class Zombie : public Component {
    public:
        Zombie(GameObject& associated);

        void Update(float dt) override;
        void Render() override;
        void damage(int damage);
        bool isDead();
        static int counter;

        private:
        int hp;
        Sound sound;
        bool dead = false;
        float deadTime = 0;

        void NotifyCollision(GameObject& other) override;

};


#endif