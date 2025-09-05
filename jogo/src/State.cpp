#include "State.h"
#include <SDL2/SDL.h>
#include <iostream>

State::State() {
    quitRequested = false;

    LoadAssets(); 
}

State::~State() {
    bg = 0;
    music = 0;
}

void State::LoadAssets() {

}

void State::Update(float dt) {

    if (SDL_QuitRequested()) {
        quitRequested = true;
    }
}

void State::Render() {

}

bool State::QuitRequested() {
    return quitRequested;
}