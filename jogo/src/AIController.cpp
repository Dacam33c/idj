#include "AIController.h"

AIController::AIController(GameObject& associated) : Component(associated){
    state = RESTING;
    restTimer.restart();

};

void AIController::Update(float dt){

    if(restTimer.Get() < 500){
        restTimer.Update(dt);
    }
    else if(state != MOVING){
        state = MOVING;
        destination = Game::GetInstance()->GetState()->GetPlayer().lock()->box.GetCenter();
    }

    if(state == MOVING){
        
        if(associated.box.x < destination.x){
            associated.box.x += 3;
        }
        if(associated.box.x > destination.x){
            associated.box.x -= 3;
        }
        if(associated.box.y > destination.y){
            associated.box.y -= 3;
        }
        if(associated.box.y < destination.y){
            associated.box.y += 3;
        }

        if((destination.x - associated.box.x <= 3)  && (destination.y - associated.box.y < 3)){
            std::cout << "chegou no destino\n";
            destination = Game::GetInstance()->GetState()->GetPlayer().lock()->box.GetCenter();
            std::cout << "pegou alvo\n";

            Character *c = associated.GetComponent<Character>();
            auto gunObj = c->GetGun().lock();
            auto gun = gunObj->GetComponent<Gun>();
            gun->Shoot(destination);

            std::cout << "atirou\n";
            restTimer.restart();
            state = RESTING;
        }

    }
    

}

void AIController::Render(){

}

void AIController::NotifyCollision(GameObject& other){

}