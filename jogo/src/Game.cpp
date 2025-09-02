#include <Game.h>
#include <iostream>
using namespace std;

SDL_Renderer* renderer = nullptr;
SDL_Window* window = nullptr;
int runing = 0;
int last_frame_time = 0;
int fps = 30;
int ftt = 33;

// Inicialização do Singleton
Game* Game::instance = nullptr;

int init_window(void){
    if (SDL_Init(SDL_INIT_EVERYTHING) !=0){
        std::cout << "erro";
        return 0;
    }
    window = SDL_CreateWindow(
        "jogo",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,
        600,
        SDL_WINDOW_SHOWN
    );
    if (!window){
        std::cout << "erro2";
        return 0;
    }
    

    renderer = SDL_CreateRenderer(window,-1,0);
    if(!renderer){
        std::cout << "erro3";
        return 0;
    }
    return 1;
}

void input(){
    SDL_Event event;
    SDL_PollEvent(&event);

    switch (event.type){
        case SDL_QUIT:
            runing = 0;
            break;
        //case SDL_KEYDOWN:
    }
}

void update(){
    while(!SDL_TICKS_PASSED(SDL_GetTicks(),last_frame_time + ftt));
    last_frame_time = SDL_GetTicks();

}

void render(){
    SDL_SetRenderDrawColor(renderer, 0,0,0,255);
    SDL_RenderClear(renderer);

    SDL_RenderPresent(renderer);

}

void setup(){

}

void destroy_window(){
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}


// Construtor privado
Game::Game() {
    
}

// Destrutor
Game::~Game() {}

// Loop principal do jogo
int Game::Run() {
    runing = init_window();

    setup();

    while(runing){
        input();
        update();
        render();
    }

    destroy_window();

    return 0;
}

// Getter do renderer
SDL_Renderer* Game::GetRenderer() {
    return renderer;
}

// Getter do estado
State* Game::GetState() {
    return state;
}

// Singleton (retorna sempre a mesma instância de Game)
Game* Game::GetInstance() {
    if (instance == nullptr) {
        instance = new Game(w, h);
    }
    return instance;
}