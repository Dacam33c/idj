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

        std::cout << "atirou" << std::endl;

        Character::Command comando(Character::Command::SHOOT, inputManager.GetMouseX(), inputManager.GetMouseY());

        std::cout << "atirou2" << std::endl;

        associated.GetComponent<Character>()->Issue(comando);

        std::cout << "atirou3" << std::endl;
        

     }

}

void PlayerController::Render(){
}

void PlayerController::Start(){
}

