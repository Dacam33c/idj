#include "State.h"
#include <SDL2/SDL.h>
#include <iostream>

State::State() {
    quitRequested = false;

    // Cria Sprite e Music mas não carrega nada ainda
    //bg = new Sprite();
    //music = new Music();

    LoadAssets();     // Carrega os arquivos
}

State::~State() {
    bg = 0;
    music = 0;
}

void State::LoadAssets() {
    // Aqui carrega os assets reais (ajuste o caminho conforme sua pasta)
    //bg->Open("Recursos/img/Background.png");
    //music->Open("Recursos/audio/BGM.wav");

    //music->Play(); // Música começa a tocar assim que o jogo inicia
}

void State::Update(float dt) {
    // Verifica se o usuário pediu pra fechar (X da janela ou ALT+F4)
    if (SDL_QuitRequested()) {
        quitRequested = true;
    }
}

void State::Render() {
    // Renderiza o fundo na posição (0,0)
    //bg->Render(0, 0);
}

bool State::QuitRequested() {
    return quitRequested;
}