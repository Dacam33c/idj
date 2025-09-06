#include "State.h"
#include <SDL2/SDL.h>
#include <iostream>
#include "Game.h"

State::State() {
    quitRequested = false;
}

State::~State() {

}

void State::LoadAssets() {
    bg.Open("recursos/Background.png");
    music.Open("recursos/BGM.wav");
    music.Play();
}

void State::Update(float dt) {

    if (SDL_QuitRequested()) {
        quitRequested = true;
    }
}

void State::Render() {
        SDL_RenderClear(Game::GetInstance()->GetRenderer());
        bg.Render(0, 0);
        SDL_RenderPresent(Game::GetInstance()->GetRenderer());
}

bool State::QuitRequested() {
    return quitRequested;
}