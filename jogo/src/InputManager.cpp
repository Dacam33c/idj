#include "InputManager.h"
#include <iostream>

// Singleton
InputManager& InputManager::GetInstance() {
    static InputManager instance;
    return instance;
}

InputManager::InputManager() {
    for (int i = 0; i < 6; i++) {
        mouseState[i] = false;
        mouseUpdate[i] = 0;
    }

    quitRequested = false;

    updateCounter = 0;

    mouseX = 0;
    mouseY = 0;

    for (int i = 0; i < 416; i++) {
        keyState[i] = false;
        keyUpdate[i] = 0;
    }
}

InputManager::~InputManager() {
}

void InputManager::Update(){
    updateCounter++;

    SDL_GetMouseState(&mouseX, &mouseY);

    quitRequested = false;

    SDL_Event evento;
    while(SDL_PollEvent(&evento)) {
        switch(evento.type) {
            case SDL_KEYDOWN:
                if(evento.key.repeat != 1){
                    if(evento.key.keysym.sym <= 0x7F){
                        std::cout << "tecla: " << evento.key.keysym.sym << "\n";
                        keyState[evento.key.keysym.sym] = true;
                        keyUpdate[evento.key.keysym.sym] = updateCounter;
                    }
                    else{
                        std::cout << "tecla: " << evento.key.keysym.sym << "\n";
                        keyState[evento.key.keysym.sym - 0x3FFFFF81] = true;
                        keyUpdate[evento.key.keysym.sym - 0x3FFFFF81] = updateCounter;
                    }
                }
                break;
            case SDL_KEYUP:
                if(evento.key.keysym.sym <= 0x7F){
                    keyState[evento.key.keysym.sym] = false;
                    keyUpdate[evento.key.keysym.sym] = updateCounter;
                }
                else{
                    keyState[evento.key.keysym.sym - 0x3FFFFF81] = false;
                    keyUpdate[evento.key.keysym.sym - 0x3FFFFF81] = updateCounter;
                }
                break;
            case SDL_MOUSEBUTTONDOWN:
                mouseState[evento.button.button] = true;
                mouseUpdate[evento.button.button] = updateCounter;
                break;
            case SDL_MOUSEBUTTONUP:
                mouseState[evento.button.button] = false;
                mouseUpdate[evento.button.button] = updateCounter;
                break;
            case SDL_QUIT:
                quitRequested = true;
                break;
        }
    }

}

bool InputManager::KeyPress(int key) {
    return(keyUpdate[key] == updateCounter && keyState[key]);
}

bool InputManager::MousePress(int button) {
    return(mouseUpdate[button] == updateCounter && mouseState[button]);
}

bool InputManager::KeyRelease(int key) {
    return(keyUpdate[key] == updateCounter && !keyState[key]);
}

bool InputManager::MouseRelease(int button) {
    return(mouseUpdate[button] == updateCounter && !mouseState[button]);
}

bool InputManager::IsKeyDown(int key) {
    if(key > 0x7F){
        key -= 0x3FFFFF81;
    }
    return keyState[key];
}

bool InputManager::IsMouseDown(int button) {
    return mouseState[button];
}

int InputManager::GetMouseX() {
    return mouseX;
}

int InputManager::GetMouseY() {
    return mouseY;
}

bool InputManager::QuitRequested() {
    return quitRequested;
}