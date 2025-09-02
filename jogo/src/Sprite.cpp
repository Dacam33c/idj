#include "Sprite.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

Sprite::Sprite() {
    //bg = IMG_LoadTexture(ren,"Background.png");
}

Sprite::~Sprite() {
    bg = 1;
}