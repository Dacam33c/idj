#include "Game.h"
#include <iostream>
using namespace std;

// Inicialização do Singleton
Game* Game::instance = nullptr;

// Construtor privado
Game::Game(int w, int h) {
    title = "jogo zumbi";
    width = w;
    height = h;

    window = nullptr;
    state = nullptr;
    renderer = nullptr;

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER);
}

// Destrutor
Game::~Game() {}

// Loop principal do jogo
void Game::Run() {
    cout << "Rodando jogo..." << endl;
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
Game* Game::GetInstance(int w, int h) {
    if (instance == nullptr) {
        instance = new Game(w, h);
    }
    return instance;
}


int main(int argv, char** args) {
    cout << "teste";
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER);
    return 0;
 }