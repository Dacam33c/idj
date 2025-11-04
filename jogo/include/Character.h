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
#include "Timer.h"
#include "Animator.h"
#include "Animation.h"
#include "Gun.h"
#include "Character.h"
#include "InputManager.h"
#include "Camera.h"
#include "Collider.h"

class Character : public Component{
    public:
        Character(GameObject& associated, std::string Sprite);
        ~Character();

        void Start() override;
        void Update(float dt) override;
        void Render() override;
        class Command{
            public:
                enum CommandType {MOVE, SHOOT};
                CommandType type;
                Vec2 pos;
                Command(CommandType type, float x, float y) {
                    this->type = type;
                    this->pos = Vec2(x,y);
                }
        };
        void Issue(Command task);

        static Character* player;

        bool IsDead();
        Rect GetBox(){ return associated.box; }

        void NotifyCollision(GameObject& other) override;

        std::weak_ptr<GameObject> GetGun();

        void Damage(int dmg);

    private:
        std::weak_ptr<GameObject> gun;
        std::queue<Command> taskQ;
        Vec2 speed;
        float linearSpeed;
        int hp;
        Timer deathTimer;
        Animator* animator;
        int state = 1;
        Timer dmgTimer;
};


#endif