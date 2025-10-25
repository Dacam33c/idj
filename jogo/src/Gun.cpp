#include "Gun.h"
#include <iostream> 
#include "Character.h"
#include "Inputmanager.h"
#include "Resources.h"
#include <math.h>

//troquei de shared_ptr para ponteiro simples
Gun::Gun(GameObject& associated, Character* character) : Component(associated), character(character){
    this->cooldownState = 0;
    this->cdTimer = Timer();

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/Gun.png",3,2);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("idle",Animation(0,1,10));
    animator->AddAnimation("reload",Animation(1,5,10));
    associated.AddComponent(animator);
    animator->SetAnimation("idle");

    shotSound.Open("Recursos/Range.wav");
    
    reloadSound.Open("Recursos/PumpAction.wav");
}

void Gun::Update(float dt){
    if(character->IsDead()){
        this->associated.RequestDelete();
        return;
    }

    if(cooldownState != 1){
        float xcenter = character->GetBox().x + character->GetBox().w/2;
        float ycenter = character->GetBox().y + character->GetBox().h/2;
        associated.box.x = xcenter - associated.box.w/2;
        associated.box.y = ycenter - associated.box.h/2;
        angle = atan2(InputManager::GetInstance().GetMouseY() - ycenter, InputManager::GetInstance().GetMouseX() - xcenter);
        angleRad = angle * 180 /M_PI;
        int deltax = 75 * cos(angle);
        int deltay = 75 * sin(angle);
        associated.box.x += deltax;
        associated.box.y += deltay;

        
        associated.GetComponent<SpriteRenderer>()->setAngle(angleRad);

    }

    if(cooldownState != 0){
        cdTimer.Update(dt);
    }

    if(cdTimer.Get() > 2){
        cooldownState = 0;
    }
    else if(cdTimer.Get() >= 1.5){
        cooldownState = 3;
    }
    else if(cdTimer.Get() >= 1){
        cooldownState = 2;
    }
    else if(cdTimer.Get() > 0){
        cooldownState = 1;
    }


    if(cooldownState == 0){
        associated.GetComponent<Animator>()->SetAnimation("idle");
    }
    else if(cooldownState == 1){
        associated.GetComponent<Animator>()->SetAnimation("idle");
    }
    else if(cooldownState == 2){
        associated.GetComponent<Animator>()->SetAnimation("reload");
        
    }
    else if(cooldownState == 3){
        associated.GetComponent<Animator>()->SetAnimation("idle");
    }


       
}

void Gun::Render(){

}

void Gun::Shoot(Vec2 target){

    std::cout << "exit update3" << std::endl;

    if(cooldownState != 0){
        return;
    }
    cdTimer.restart();

    //shotSound.Play(1);
}