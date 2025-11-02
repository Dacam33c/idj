#include "Animator.h"
#include <iostream>
#include "SpriteRenderer.h"
#include "GameObject.h"

#include <iostream>

Animator::Animator(GameObject& associated) : Component(associated){
    frameStart = 0;
    frameEnd = 0;
    frameTime = 0;
    currentFrame = 0;
    timeElapsed = 0;
}

void Animator::Update(float dt) {
    timeElapsed += dt;
    if(frameTime == 0) {
        return;
    }

    if(timeElapsed >= frameTime) {
        currentFrame++;
        timeElapsed -= frameTime;
        
    } 

    if(currentFrame > frameEnd) {
        currentFrame = frameStart;
    }

    if (auto sr = associated.GetComponent<SpriteRenderer>()) {
        sr->SetFrame(currentFrame);
    } else {
        std::cerr << "[Animator] warning: no SpriteRenderer on associated GameObject\n";
    }

}

void Animator::Render() {
}

void Animator::SetAnimation(const std::string& name) {

    auto it = this->animations.find(name);

    if (it != animations.end()) {
        const Animation& a = it->second;
        frameStart   = a.frameStart;
        frameEnd     = a.frameEnd;
        frameTime    = a.frameTime;
        currentFrame = frameStart;
        timeElapsed  = 0;

        if (auto sr = associated.GetComponent<SpriteRenderer>()) {
            sr->SetFrame(currentFrame);
        }
    }
}
void Animator::AddAnimation(const std::string& name, const Animation& anim) {
    animations.emplace(name, anim);
}

void Animator::NotifyCollision(GameObject& other) {
    //nada
}
