#ifndef ANIMATOR_H
#define ANIMATOR_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include <string>
#include <unordered_map>
#include "Component.h"
#include "Animation.h"


class Animator : public Component {
public:
    Animator(GameObject& associated);

    void Update(float dt) override;
    void Render() override;

    void SetAnimation(const std::string& name);
    void AddAnimation(const std::string& name, const Animation& anim);
    void NotifyCollision(GameObject& other) override;

private:
    std::unordered_map<std::string, Animation> animations;
    std::string currentAnimation;

    int frameStart;
    int frameEnd;
    float frameTime;
    int currentFrame;
    float timeElapsed;
};

#endif