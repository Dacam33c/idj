#include "State.h"
#include <SDL2/SDL.h>
#include <iostream>
#include "Game.h"
#include "SpriteRenderer.h"
#include "Zombie.h"

State::State() {
    quitRequested = false;
}

State::~State() {
    objectArray.clear();
}

void State::LoadAssets() {

    bg.AddComponent(new SpriteRenderer(bg, "recursos/Background.png",1,1));
    AddObject(&bg);

    zombie.AddComponent(new Zombie(zombie));
    AddObject(&zombie);
    zombie.box.x = 600;
    zombie.box.y = 450;

    music.Open("recursos/BGM.wav");
    music.Play();
}

void State::Update(float dt) {
    for(int i = 0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Update(dt);
    }
    if (SDL_QuitRequested()) {
        quitRequested = true;
    }

    for(int i = 0; i < (int)objectArray.size(); i++) {
        if(objectArray[i]->IsDead()) {
            objectArray.erase(objectArray.begin() + i);
            i--;
        }
    }
}

void State::Render() {        
    SDL_RenderClear(Game::GetInstance()->GetRenderer());

    for(int i = 0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Render();
    }

    SDL_RenderPresent(Game::GetInstance()->GetRenderer());
}


bool State::QuitRequested() {
    return quitRequested;
}

void State::AddObject(GameObject* go) {
    objectArray.emplace_back(go);
}