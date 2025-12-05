#include "AIController.h"

AIController::AIController(GameObject& associated) : Component(associated){
    state = RESTING;
    restTimer.restart();

};

void AIController::Update(float dt){
    if(Character::player == nullptr){
        return;
    }

    if(associated.GetComponent<Character>()->IsDead()){
        return;
    }

    if(restTimer.Get() < 500){
        restTimer.Update(dt);
    }
    else if(state != MOVING){
        state = MOVING;
        associated.GetComponent<Animator>()->SetAnimation("walking");
        destination = Game::GetInstance()->GetCurrentState().GetPlayer().lock()->box.GetCenter();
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
            destination = Game::GetInstance()->GetCurrentState().GetPlayer().lock()->box.GetCenter();

            Character *c = associated.GetComponent<Character>();
            auto gunObj = c->GetGun().lock();
            auto gun = gunObj->GetComponent<Gun>();
            gun->Shoot(destination);

            restTimer.restart();
            state = RESTING;
        }

    }
    

}

void AIController::Render(){

}

void AIController::NotifyCollision(GameObject& other){

}