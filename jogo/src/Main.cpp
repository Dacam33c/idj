#include "Game.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include <iostream>

int init_window(void){
    if (SDL_Init(SDL_INIT_EVERYTHING) !=0){
        std::cout << "erro";
        return 0;
    }
    SDL_Window* window = SDL_CreateWindow(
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
    

    SDL_Renderer* renderer = SDL_CreateRenderer(window,-1,0);
    if(!renderer){
        std::cout << "erro3";
        return 0;
    }
    return 1;
}

void input(){

}

void update(){

}

void render(){

}

void setup(){

}

int main(int argc, char** argv) {
    int runing = init_window();

    setup();

    while(runing){
        input();
        update();
        render();
    }
    
    return 0;
}