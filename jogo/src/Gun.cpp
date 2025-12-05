#include "Gun.h"
#include <iostream> 
#include "Character.h"
#include "Inputmanager.h"
#include "Resources.h"
#include <math.h>
#include "Camera.h"

//troquei de shared_ptr para ponteiro simples
Gun::Gun(GameObject& associated, Character* character) : Component(associated), character(character){
    this->cooldownState = 0;
    this->cdTimer = Timer();

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/Gun.png",3,2);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("idle",Animation(0,0,10));
    animator->AddAnimation("reload",Animation(1,5,10));
    associated.AddComponent(animator);
    animator->SetAnimation("idle");

    shotSound.Open("Recursos/Range.wav");
    
    reloadSound.Open("Recursos/PumpAction.wav");
}

Gun::~Gun(){
    std::cout << "Gun destruído\n";
}

void Gun::Update(float dt){


    if(Character::player == nullptr){
        return;
    }

    float xcenter = character->GetBox().x + character->GetBox().w/2;
    float ycenter = character->GetBox().y + character->GetBox().h/2;

    associated.box.x = xcenter - associated.box.w/2;
    associated.box.y = ycenter - associated.box.h/2;

    angle = atan2(InputManager::GetInstance().GetMouseY() + Camera::pos.y - ycenter, InputManager::GetInstance().GetMouseX()+ Camera::pos.x - xcenter);
    
    if(character != Character::player){
        angle = atan2(character->player->GetBox().y - ycenter, character->player->GetBox().x - xcenter);
    }

        angleRad = angle * 180 /M_PI;

        int deltax = 75 * cos(angle);
        int deltay = 75 * sin(angle);
        
        associated.box.x += deltax;
        associated.box.y += deltay;

        std::cout << angleRad << "\n";
        if(std::abs(angleRad) > 90){
            associated.GetComponent<SpriteRenderer>()->setFlip(2);
        }
        else{
            associated.GetComponent<SpriteRenderer>()->setFlip(0);

        }

    if(cooldownState != 1){    
        associated.GetComponent<SpriteRenderer>()->setAngle(angleRad);

    }

    if(cooldownState != 0){
        cdTimer.Update(dt);
    }

    if(cdTimer.Get() > 100){
        associated.GetComponent<Animator>()->SetAnimation("idle");
        cooldownState = 0;
        cdTimer.restart();
    }
    else if(cdTimer.Get() >= 80){
        cooldownState = 3;
    }
    else if(cdTimer.Get() >= 10){
        cooldownState = 2;
    }
    else if(cdTimer.Get() > 0){
        cooldownState = 1;
    }
}

void Gun::Render(){

}

void Gun::Shoot(Vec2 target){

    if(character->IsDead()){
        this->associated.RequestDelete();
        return;
    }

    std::cout << "shoot\n";

    if(cooldownState != 0){
        return;
    }


    cooldownState = 1;
    cdTimer.restart();
    shotSound.Play(1);
    associated.GetComponent<Animator>()->SetAnimation("reload");

    

    GameObject* bulletGO = new GameObject();
    Bullet *bullet = new Bullet( *(bulletGO), Vec2(10 * cos(angle), 10 * sin(angle)), 30, 800, Vec2(associated.box.x + associated.box.w/2, associated.box.y + associated.box.h/2),angleRad);
    bulletGO->AddComponent(bullet);
    Game::GetInstance()->GetCurrentState().AddObject(bulletGO);
}

void Gun::NotifyCollision(GameObject& other){

}