#include "Character.h"
#include "Game.h"
#include "SpriteRenderer.h" 
#include "Gun.h"
#include <iostream>

Character::Character(GameObject& associated, std::string Sprite) : Component(associated){
    hp = 100;
    linearSpeed = 100;
    speed = Vec2(0,0);
    deathTimer = Timer();

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, Sprite, 3, 4);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking",Animation(0,5,1));
    animator->AddAnimation("dead",Animation(10,11,1));
    animator->AddAnimation("idle",Animation(6,9,1));
    associated.AddComponent(animator);
    animator->SetAnimation("idle");


}


Character::~Character(){
    if(player == this){
        player = nullptr;
    }
}

void Character::Start(){
    GameObject* gunObj = new GameObject();
    gunObj->box.x = associated.box.x;
    gunObj->box.y = associated.box.y;
    gunObj->AddComponent(new Gun(*gunObj, this)); //mudança de shared_ptr para ponteiro simples
    this->gun = Game::GetInstance()->GetState()->AddObject(gunObj);
    
}

void Character::Update(float dt){
    if(!taskQ.empty()){
        Command currentTask = taskQ.front();
        
        if(currentTask.type == Command::MOVE){

            Vec2 direction = Vec2(currentTask.pos.x - associated.box.x, currentTask.pos.y -  associated.box.y);
            speed = direction;
            if(hp > 0){
                animator->SetAnimation("walking");
            }
        }
        else{
            if(currentTask.type == Command::SHOOT){
                std::cout << "exit update1"  << std::endl;
                gun.lock()->GetComponent<Gun>()->Shoot(currentTask.pos);
                std::cout << "exit update2"  << std::endl;
            }
        }

        taskQ.pop();

        if(hp <= 0){
            deathTimer.Update(dt);
            if(deathTimer.Get() > 3){
                associated.RequestDelete();
            }
        }

    }
    

}

bool Character::IsDead(){
    return hp <= 0;
}

void Character::Render(){
    
}

void Character::Issue(Command task){
    taskQ.push(task);
}

