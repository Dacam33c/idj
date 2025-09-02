#include "Music.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

Music::Music() {
    i = 0;
}

Music::~Music() {
    i = 1;
}