#include "State.h"
#include <SDL2/SDL.h>
#include <iostream>
#include <string>
#include "Game.h"
#include "SpriteRenderer.h"
#include "Zombie.h"
#include "TileMap.h"
#include "Component.h"
#include "Inputmanager.h"

State::State()
{   
    quitRequested = false;
}

State::~State() {
    objectArray.clear();
}

void State::LoadAssets() {
    tiles = new GameObject();
    tiles->box.x = 0;
    tiles->box.y = 0;
    tiles->AddComponent(new TileMap(*tiles, "recursos/map.txt", new TileSet(64, 64,std::string("recursos/Tileset.png"))));

    AddObject(tiles);

    bg.AddComponent(new SpriteRenderer(bg, "recursos/Background.png",1,1));
    //AddObject(&bg);

    zombie.AddComponent(new Zombie(zombie));
    AddObject(&zombie);
    zombie.box.x = 600;
    zombie.box.y = 450;

    music.Open("recursos/BGM.wav");
    music.Play();
}

void State::Update(float dt) {
    InputManager& inputManager = InputManager::GetInstance();
    for(int i = 0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Update(dt);
    }
    if (inputManager.QuitRequested() || inputManager.KeyPress(ESCAPE_KEY)) {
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