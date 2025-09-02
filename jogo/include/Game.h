#ifndef GAME_H
#define GAME_H

#include <string>
#include <state.h>

// Definições de uso do SDL
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"


class Game {
private:
    std::string title;
    int width;
    int height;

    State* state;
    static Game* instance;
    SDL_Renderer* renderer;
    SDL_Window* window;

    // Construtor privado → padrão Singleton
    Game(int w, int h);

public:
    ~Game();

    void Run();

    SDL_Renderer* GetRenderer();
    State* GetState();
    static Game* GetInstance(int w = 1024, int h = 600);
};

#endif
