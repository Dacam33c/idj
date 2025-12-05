#include "GameState.h"

GameState::GameState(){}

GameState::~GameState(){}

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

