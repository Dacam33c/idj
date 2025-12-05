#ifndef GAME_H
#define GAME_H

#include <state.h>
#include <string>

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include "Sprite.h"
#include "Music.h"
#include "State.h"
#include "GameState.h"
#include <stack>
#include <memory>


class Game {
private:
    void CalculateDeltaTime();

    int frameStart;
    float dt;

    static Game* instance;
    GameState* storedGameState;
    GameState* pushGameState;
    SDL_Window* window;
    SDL_Renderer* renderer;
    std::stack<std::unique_ptr<GameState>> gameStateStack;
    
    int init_window(void);
    void input();
    void update();
    void render();
    void setup();
    void destroy_window();
    int init_audio(void);
    
   

public:

    ~Game();
    Game(std::string title = "Game Engine", int width = 1200, int height = 900);

    static Game* GetInstance();
    SDL_Renderer* GetRenderer();
    GameState& GetCurrentState();

    void Push(GameState* gameState);

    int Run();

    float GetDeltaTime();
};

#endif
