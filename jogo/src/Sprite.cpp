#include "Sprite.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include "Game.h"
#include <iostream>
#include <string>
#include "Resources.h"
#include "Camera.h"
#include "Vec2.h"

    Sprite::Sprite(){
        texture= nullptr; 
        frameCountH = 0;
        frameCountW = 0;
        cameraFollower = false;
    }

    Sprite::Sprite(const std::string file){
        texture=nullptr;
        frameCountH = 0;
        frameCountW = 0;
        Open(file);
        cameraFollower = false;

    }

    Sprite::Sprite(const std::string file, int frameCountW = 1, int frameCountH = 1){
        texture=nullptr;
        this->frameCountW = frameCountW;
        this->frameCountH = frameCountH;
        Open(file);
        SetClip(0,0,width/frameCountW,height/frameCountH);
        cameraFollower = false;

    }

    Sprite::~Sprite(){

    }

    void Sprite::Open(std::string file) {

        texture = Resources::GetImage(file);

        if (!texture) {
            std::cout << "Erro textura";
        }

        if (SDL_QueryTexture(texture, nullptr, nullptr, &width, &height) != 0) {
            std::cout << "Erro textura 2";

            texture = nullptr;
            return;
    }
    SetClip(0, 0, width, height);
}

    void Sprite::SetClip(int x, int y, int w, int h){
        clipRect = {x, y, w, h};
    }

    void Sprite::Render(int x, int y) {
        if (texture == nullptr) {
            std::cout << "erro render";
           return;
        }

        SDL_Rect Rect;


        if(cameraFollower){
            Rect.x = x;
            Rect.y = y;
        }else{
            Rect.x = x - Camera::pos.x;
            Rect.y = y - Camera::pos.y;
        }
        
        Rect.w = clipRect.w;
        Rect.h = clipRect.h;

        if(angle == 0){
            SDL_RenderCopy(Game::GetInstance()->GetRenderer(),texture,&clipRect,&Rect);
        }
        else{
            SDL_RenderCopyEx(Game::GetInstance()->GetRenderer(),texture,&clipRect,&Rect,angle,nullptr,SDL_FLIP_NONE);
        }

}

    void Sprite::Render(int x, int y, int w, int h){
        if (texture == nullptr) {
            std::cout << "erro render";
           return;
        }

        SDL_Rect Rect;


        if(cameraFollower){
            Rect.x = x;
            Rect.y = y;
        }else{
            Rect.x = x - Camera::pos.x;
            Rect.y = y - Camera::pos.y;
        }
        Rect.w = w;
        Rect.h = h;


        if(angle == 0){
            SDL_RenderCopy(Game::GetInstance()->GetRenderer(),texture,&clipRect,&Rect);
        }
        else{
            SDL_RenderCopyEx(Game::GetInstance()->GetRenderer(),texture,&clipRect,&Rect,angle,nullptr,SDL_FLIP_NONE);
        }

        if(flip == 1){
            SDL_RenderCopyEx(Game::GetInstance()->GetRenderer(),texture,&clipRect,&Rect,angle,nullptr, (SDL_RendererFlip) flip);
        }
        else if(flip == 2){
            SDL_RenderCopyEx(Game::GetInstance()->GetRenderer(),texture,&clipRect,&Rect,angle,nullptr, SDL_FLIP_VERTICAL);
        }

    }

    void Sprite::SetFrame(int frame){
        if(frameCountW == 0 || frameCountH == 0){
            std::cout << "set frame error";
            return;
        } 
        if(frameCountW > 0 && frameCountH > 0){
            int frameX = frame % frameCountW;
            int frameY = frame / frameCountW;
            clipRect.x = frameX * (width / frameCountW);
            clipRect.y = frameY * (height / frameCountH);
            clipRect.w = width / frameCountW;
            clipRect.h = height / frameCountH;
        }
    }

    void Sprite::SetFrameCount(int frameCountW, int frameCountH){
        this->frameCountW = frameCountW;
        this->frameCountH = frameCountH;
        clipRect.w = width / frameCountW;
        clipRect.h = height / frameCountH;
    }

    int Sprite::GetWidth() const {
    if(frameCountW == 0) {
        return width; 
    }
    return width/frameCountW;
    }

    int Sprite::GetHeight() const{
    if(frameCountH == 0) {
        return height;
    }
        return height/frameCountH;
    }

    bool Sprite::IsOpen() const{
        return(texture != nullptr);
    }