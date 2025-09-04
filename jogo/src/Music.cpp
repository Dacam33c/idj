#include "Music.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include <string>
#include <iostream>

    Music::Music(){
        music = nullptr; 
    }

    Music::Music(std::string file){
        music = nullptr;
        Open(file);
    }

    Music::~Music(){
        Mix_FreeMusic(music);
    }

    void Music::Play(int times){
        Mix_PlayMusic(music, times);
    }

    void Music::Stop(int msToStop){
        Mix_FadeOutMusic(msToStop);
    }

    void Music::Open(std::string file){
        music = Mix_LoadMUS(file.c_str());
        if(!music){
            std::cout << "erro na musica";
        }
    }

    bool Music::IsOpen(){
        return(music != nullptr);
    }