#include "Game.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include <iostream>


int main(int argc, char* argv[]) {
    Game* game = Game::GetInstance();
    return game->Run();
}