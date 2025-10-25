#include "Resources.h"
#include <iostream>
#include "Game.h"

std::unordered_map<std::string, SDL_Texture*> Resources::imageTable;
std::unordered_map<std::string, Mix_Music*> Resources::musicTable;
std::unordered_map<std::string, Mix_Chunk*> Resources::soundTable;

SDL_Texture* Resources::GetImage(const std::string& file){

    auto it = imageTable.find(file);

    if(it != imageTable.end()){
        return it->second;
    } 

    else{
        SDL_Texture* texture = IMG_LoadTexture(Game::GetInstance()->GetRenderer(), file.c_str());

        if(texture == nullptr){
            std::cout << "Erro load imagem";
            return nullptr;
        }

        imageTable[file] = texture;
        return texture;
    }
}

void Resources::ClearImages() {
    for(auto it = imageTable.begin(); it != imageTable.end(); ++it) {
        SDL_DestroyTexture(it->second);
    }
    imageTable.clear();
}

Mix_Music* Resources::GetMusic(const std::string& file) {
    auto it = musicTable.find(file);

    if(it != musicTable.end()){
        return it->second;
    } 

    else{
        Mix_Music* music = Mix_LoadMUS(file.c_str());

        if(music == nullptr){
            std::cout << "Erro load musica";
            return nullptr;
        }

        musicTable[file] = music;
        return music;
    }
}

void Resources::ClearMusics() {
    for(auto it = musicTable.begin(); it != musicTable.end(); ++it) {
        Mix_FreeMusic(it->second);
    }
    musicTable.clear();
}

Mix_Chunk* Resources::GetSound(const std::string& file) {
    auto it = soundTable.find(file);

    if(it != soundTable.end()){
        return it->second;
    } 

    else{
        Mix_Chunk* chunk = Mix_LoadWAV(file.c_str());

        if(chunk == nullptr){
            std::cout << "Erro load som2";
            return nullptr;
        }

        soundTable[file] = chunk;
        return chunk;
    }
}

void Resources::ClearSounds() {
    for(auto it = soundTable.begin(); it != soundTable.end(); ++it) {
        Mix_FreeChunk(it->second);
    }
    soundTable.clear();
}