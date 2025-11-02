#include "PlayerController.h"
#include "InputManager.h"
#include "Character.h"
#include <iostream>

PlayerController::PlayerController(GameObject& associated) : Component(associated){
}

void PlayerController::Update(float dt){
   InputManager& inputManager = InputManager::GetInstance();

   Character::Command comando(Character::Command::MOVE, 0 , 0);

     if(inputManager.IsKeyDown(119)){//w
         comando.pos.y -= 10;
     }
     if(inputManager.IsKeyDown(97)){//a
         comando.pos.x -= 10;        
     }
     if(inputManager.IsKeyDown(115)){//s
         comando.pos.y += 10;
     }
     if(inputManager.IsKeyDown(100)){//d
         comando.pos.x += 10;        
     }

   associated.GetComponent<Character>()->Issue(comando);

     if(inputManager.MousePress(1)){

        Character::Command comando(Character::Command::SHOOT, inputManager.GetMouseX(), inputManager.GetMouseY());
        associated.GetComponent<Character>()->Issue(comando);

     }

}

void PlayerController::Render(){
}

void PlayerController::Start(){
}

void PlayerController::NotifyCollision(GameObject& other){
    // Implement collision handling logic here
}
