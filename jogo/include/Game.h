#ifndef GAME_H
#define GAME_H

#include <state.h>
#include <string>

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

    SDL_Renderer* GetRenderer();
    State* GetState();
    
    int init_window(void);
    void input();
    void update();
    void render();
    void setup();
    void destroy_window();
    int init_audio(void);
    int Run();
    ~Game();
    Game();

public:
    static Game* GetInstance();
    

    
};

#endif
