#ifndef ZOMBIE_H
#define ZOMBIE_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include "GameObject.h"
#include "Component.h"

class Zombie : public Component {
    public:
        Zombie(GameObject& associated);

        void Update(float dt) override;
        void Render() override;
        void damage(int damage);

        private:
        int hp;

};


#endif