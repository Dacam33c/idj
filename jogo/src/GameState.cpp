#include "GameState.h"
#include "GameObject.h"
#include "State.h"
#include "Character.h"
#include <algorithm>

GameState::GameState(){
    quitRequested = false;
    popRequested = false;
    started = false;
    std::cout << "[GameState] Constructor: quitRequested=" << quitRequested << "\n";
}

GameState::~GameState(){
    objectArray.clear();
}

void GameState::LoadAssets(){}

void GameState::Update(float dt){
    UpdateArray(dt);
}


void GameState::Render(){
    RenderArray();
}

void GameState::Pause(){}
void GameState::Resume(){}
void GameState::Start(){
    StartArray();
    started = true;
}

bool GameState::PopRequested(){
    return popRequested;
}

bool GameState::QuitRequested(){
    return quitRequested;
}

void GameState::StartArray(){
    std::cout << "[GameState] StartArray: " << objectArray.size() << " objects\n";
    for(size_t i = 0; i < objectArray.size(); i++){
        std::cout << "[GameState] Starting object " << i << "\n";
        objectArray[i]->Start();
        std::cout << "[GameState] Object " << i << " started\n";
    }
    std::cout << "[GameState] StartArray done\n";
}

void GameState::UpdateArray(float dt){
    for(auto& obj : objectArray){
        obj->Update(dt);
    }

    objectArray.erase(
        std::remove_if(
            objectArray.begin(),
            objectArray.end(),
            [](std::shared_ptr<GameObject> obj){ return obj->IsDead(); }
        ),
        objectArray.end()
    );
}

void GameState::RenderArray(){
    for(auto& obj : objectArray){
        obj->Render();
    }
}

std::weak_ptr<GameObject> GameState::AddObject(GameObject* go) {
    std::shared_ptr<GameObject> ptr(go);
    objectArray.push_back(ptr);
    if(started) {
        go->Start();
    }
    return std::weak_ptr<GameObject>(ptr);
}

std::weak_ptr<GameObject> GameState::GetObjectPtr(GameObject* go) {
    for(int i = 0; i < (int)objectArray.size(); i++) {
        if(objectArray[i].get() == go) {
            return std::weak_ptr<GameObject>(objectArray[i]);
        }
    }
    return std::weak_ptr<GameObject>();
}

std::weak_ptr<GameObject> GameState::GetPlayer() {
    return std::weak_ptr<GameObject>();
}