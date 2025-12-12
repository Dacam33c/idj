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
    GetCurrentState().Update(dt);
}

void Game::render() {
    GetCurrentState().Render();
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

    frameStart = SDL_GetTicks();
    dt = 0;
}

void Game::Init() {
    // Cria e faz push do estado inicial
    std::unique_ptr<GameState> initialState(new State());
    Push(std::move(initialState));
    std::cout << "[Game] Init: State created and pushed\n";
    GetCurrentState().Start();
    std::cout << "[Game] Init: State started\n";
}

//loop
int Game::Run() {
    std::cout << "[Game] Run started\n";
    std::cout << "[Game] QuitRequested = " << GetCurrentState().QuitRequested() << "\n";
    
    if(GetCurrentState().QuitRequested()) {
        std::cout << "[Game] Quit already requested before loop\n";
        return 0;
    }

    while(!GetCurrentState().QuitRequested()) {
        CalculateDeltaTime();
        input();
        update();
        render();
    }
    std::cout << "[Game] Loop exited\n";
    return 0;
}

void Game::Push(std::unique_ptr<GameState> state) {
    gameStateStack.push(std::move(state));
    std::cout << "[Game] Push: stack size = " << gameStateStack.size() << "\n";
}

GameState& Game::GetCurrentState() {
    if (gameStateStack.empty()) {
        throw std::runtime_error("Game state stack is empty!");
    }
    return *gameStateStack.top();
}

SDL_Renderer* Game::GetRenderer() {
    return renderer;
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