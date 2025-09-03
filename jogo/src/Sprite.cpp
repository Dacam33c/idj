#include "Sprite.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

    Sprite::Sprite(){
        texture= nullptr;
    }

    Sprite::Sprite(const std::string& file){
        texture=nullptr;
    }

    Sprite::~Sprite(){
        SDL_DestroyTexture(texture);
    }

    void Sprite::Open(const std::string& file){

    }

    void Sprite::SetClip(int x, int y, int w, int h){

    }

    void Sprite::Render(int x, int y){

    }

    void Sprite::Render(int x, int y, int w, int h){

    }

    int Sprite::GetWidth() const{

    }

    int Sprite::GetHeight() const{

    }

    bool Sprite::IsOpen() const{

    }