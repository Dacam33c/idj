#include "GameObject.h"
#include "Sprite.h"
#include <algorithm>
#include "Component.h"


GameObject::GameObject(){
    isDead = false;
}

GameObject::~GameObject() {
    for (size_t i = components.size(); i > 0; i-=1) {
        delete components[i - 1];
    }
    components.clear();
}

void GameObject::Update(float dt) {
    for(size_t i = 0; i < components.size();i++){
        components[i]->Update(dt);
    }
}

void GameObject::Render() {
    for(size_t i = 0; i < components.size();i++){
        components[i]->Render();
    }
}

bool GameObject::IsDead() {
    return isDead;
}

void GameObject::RequestDelete() {
    isDead = true;
}

void GameObject::AddComponent(Component* cpt) {
    components.push_back(cpt);
    if(started) {
        cpt->Start();
    }
}

void GameObject::RemoveComponent(Component* cpt) {
    auto it = std::find(components.begin(), components.end(), cpt);
    if (it != components.end()) {
        components.erase(it);  
    }
}

void GameObject::Start() {
    if(!started) {
        for(size_t i = 0; i < components.size();i++){
            components[i]->Start();
        }
        started = true;
    }
}

void GameObject::NotifyCollision(GameObject& other) {
    for(size_t i = 0; i < components.size(); i++) {
        components[i]->NotifyCollision(other);
    }
}