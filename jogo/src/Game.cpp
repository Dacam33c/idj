#include <Game.h>
#include <iostream>
using namespace std;
#include "Inputmanager.h"
#include "Resources.h"

SDL_Renderer* renderer = nullptr;
SDL_Window* window = nullptr;
int last_frame_time = 0;
int fps = 30;
int ftt = 33;

//Singleton
Game* Game::instance = nullptr;

int Game::init_audio(void){
    if (Mix_Init(0) !=0){
        std::cout << "erro audio init";
        return 0;
    }
    if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY,MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024) != 0){
        cout << "erro open audio init";
        return 0;
    }
    Mix_AllocateChannels(32);
    return 1;
}

int Game::init_window(void){
    if (SDL_Init(SDL_INIT_EVERYTHING) !=0){
        std::cout << "erro init window 0";
        return 0;
    }
    window = SDL_CreateWindow(
        "JoãoPedro_221017032",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1200,
        900,
        SDL_WINDOW_SHOWN
    );
    if (!window){
        std::cout << "erro init window";
        return 0;
    }
    

    renderer = SDL_CreateRenderer(window,-1,0);
    if(!renderer){
        std::cout << "erro create renderer";
        return 0;
    }
    return 1;
}

void Game::input(){
    SDL_Event event;
    SDL_PollEvent(&event);

    //switch (event.type){
    //    //case SDL_KEYDOWN:
    //}
}


void Game::update(){
    while(!SDL_TICKS_PASSED(SDL_GetTicks(),last_frame_time + ftt)){};
    last_frame_time = SDL_GetTicks();
    GameState& state = *gameStateStack.top();
    state.Update(dt);
}

void Game::render() {
    GameState& state = *gameStateStack.top();
    state.Render();
}

void Game::setup(){

}
//DESTRUIR NA ORDEM OPOSTA QUE CRIOU
void Game::destroy_window(){
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    Mix_CloseAudio();
    Mix_Quit();

}

Game::Game(string title, int width, int height){
    init_window();
    init_audio();

    storedGameState = nullptr;
}

Game::~Game() {
    if(storedGameState) {
        delete storedGameState;
    }
    storedGameState = nullptr;
    while(!gameStateStack.empty()) {
        gameStateStack.pop();
    }
    renderer = nullptr;
    window = nullptr;

    destroy_window();
}

//loop
int Game::Run() {
    gameStateStack.push(std::unique_ptr<GameState>(storedGameState));
    if(gameStateStack.empty()) return 0;
    storedGameState = nullptr;
    
    InputManager& inputManager = InputManager::GetInstance();
    CalculateDeltaTime();

    while(!gameStateStack.empty() && !inputManager.QuitRequested()) {
        if(gameStateStack.top()->QuitRequested()) {
            gameStateStack.pop();
            if(!gameStateStack.empty()) {
                gameStateStack.top()->Resume();
            }
        }
        CalculateDeltaTime();
        inputManager.Update();
        update();
        render();
    }
    Resources::ClearImages();
    Resources::ClearMusics();
    Resources::ClearSounds();

    destroy_window();

    return 0;
}

void Game::Push(GameState* state) {
    storedGameState = state;
}

SDL_Renderer* Game::GetRenderer() {
    return renderer;
}

GameState& Game::GetCurrentState() {
    return *storedGameState;
}

// Singleton
Game* Game::GetInstance() {
    if (instance == nullptr) {
        instance = new Game();
    }
    return instance;
}

void Game::CalculateDeltaTime() {
    dt = (SDL_GetTicks() - frameStart) / 10.0f;
    frameStart = SDL_GetTicks();
}

float Game::GetDeltaTime() {
    return dt;
    
}