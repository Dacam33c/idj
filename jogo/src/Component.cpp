#include "Component.h"
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include <string>
#include <iostream>
#include "GameObject.h"

Component::Component(GameObject& associated) : associated(associated) {

}

Component::~Component() {}

void Component::Update(float dt) {}

void Component::Render() {
    
}

void Component::Start() {
    
}