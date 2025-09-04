#include "Sprite.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include "Game.h"
#include <iostream>


    Sprite::Sprite(){
        texture= nullptr;
    }

    Sprite::Sprite(const std::string& file){
        texture=nullptr;
    }

    Sprite::~Sprite(){
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    void Sprite::Open(const std::string& file) {
        if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

        texture = IMG_LoadTexture(Game::GetInstance()->GetRenderer(), "recursos/Background.png");
        if (!texture) {
            std::cout << "Erro textura";
        }

        if (SDL_QueryTexture(texture, nullptr, nullptr, &width, &height) != 0) {
            std::cout << "Erro textura 2";

            SDL_DestroyTexture(texture);
            texture = nullptr;
            return;
    }
    SetClip(0, 0, width, height);
}
    void Sprite::SetClip(int x, int y, int w, int h){
        clipRect = {0, 0, width, height};
    }

    void Sprite::Render(int x, int y) {
        if (texture == nullptr) {
            std::cout << "erro render";
           return;
        }

        SDL_Rect dstRect;
        dstRect.x = x;
        dstRect.y = y;
        dstRect.w = clipRect.w;
        dstRect.h = clipRect.h;

        SDL_RenderCopy(Game::GetInstance()->GetRenderer(),texture,&clipRect,&dstRect);
}

    void Sprite::Render(int x, int y, int w, int h){

    }

    int Sprite::GetWidth() const {
    return width;
    }

    int Sprite::GetHeight() const{
        return height;
    }

    bool Sprite::IsOpen() const{
        return(texture != nullptr);
    }