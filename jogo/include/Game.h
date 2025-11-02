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


class Game {
private:
    std::string title;
    int width;
    int height;
    int frameStart;
    float dt;
    void CalculateDeltaTime();
    State* state;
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
    Game();

public:
    float GetDeltaTime();
    SDL_Renderer* GetRenderer();
    static Game* GetInstance();
    int Run();    
    State* GetState();
};

#endif
