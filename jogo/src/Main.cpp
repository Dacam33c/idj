#include "Game.h"
#include "State.h"
#include "GameState.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include <iostream>


int main(int argc, char* argv[]) {
    Game* game = Game::GetInstance();
    return game->Run();
    State* state = new State();
    game->Push(state);
    
}