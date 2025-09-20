#include "Sound.h"
#include <iostream>
#include "Resources.h"

Sound::Sound(){
    chunk = nullptr;
}

Sound::Sound(const std::string& file) : Sound() {
    Open(file);
}

void Sound::Play(int times){
    this->channel = Mix_PlayChannel(-1, this->chunk, times - 1);
}

void Sound::Stop(){
    if(this->chunk != nullptr)
        Mix_HaltChannel(this->channel);
}

void Sound::Open(const std::string& file){

    this->chunk = Resources::GetSound(file);
    if(this->chunk == nullptr){
        std::cout << "erro load sound ";
    }

}

Sound::~Sound(){

}