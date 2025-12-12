#ifndef GAME_H
#define GAME_H

#include <state.h>
#include <string>
#include <stack>
#include <memory>

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include "Sprite.h"
#include "Music.h"
#include "State.h"
#include "GameState.h"

class Game {
private:
    std::string title;
    int width;
    int height;
    int frameStart;
    float dt;
    void CalculateDeltaTime();
    std::stack<std::unique_ptr<GameState>> gameStateStack;
    static Game* instance;
    SDL_Renderer* renderer;
    SDL_Window* window;

    Sprite sprite;
    Music music;

    int init_window(void);
    void input();
    void update();
    void render();
    void setup();
    void destroy_window();
    int init_audio(void);

    ~Game();
    Game(std::string title = "JoãoPedro_221017032", int width = 1200, int height = 900);

public:
    float GetDeltaTime();
    SDL_Renderer* GetRenderer();
    static Game* GetInstance();
    void Init();
    int Run();
    void Push(std::unique_ptr<GameState> gameState);
    GameState& GetCurrentState();
};

#endif
