#include "PlayerController.h"
#include "InputManager.h"
#include "Character.h"
#include <iostream>

PlayerController::PlayerController(GameObject& associated) : Component(associated){
}

void PlayerController::Update(float dt){
    InputManager& inputManager = InputManager::GetInstance();
     if(inputManager.KeyPress(119)){//w

     }
     if(inputManager.KeyPress(97)){//a
        
     }
     if(inputManager.KeyPress(115)){//s
        
     }
     if(inputManager.KeyPress(100)){//d
        
     }
     if(inputManager.MousePress(1)){



        Character::Command comando(Character::Command::SHOOT, inputManager.GetMouseX(), inputManager.GetMouseY());

        associated.GetComponent<Character>()->Issue(comando);

     }

}

void PlayerController::Render(){
}

void PlayerController::Start(){
}

