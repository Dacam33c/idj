#ifndef CHARACTER_H
#define CHARACTER_H


#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Component.h"
#include "GameObject.h"
#include "Vec2.h"
#include <string>
#include <memory>
#include <queue>

class Character : public Component{
    public:
        Character(GameObject& associated, std::string Sprite);
        ~Character();

        void Start() override;
        void Update(float dt) override;
        void Render() override;
        class command{};
        void Issue(command task);
        Character* player;

    private:
        std::weak_ptr<GameObject> gun;
        std::queue<command> taskQ;
        Vec2 speed;
        float linearSpeed;
        int hp;
        Timer deathTimer;
};

#endif