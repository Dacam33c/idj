#include "Character.h"
#include "Game.h"
#include "SpriteRenderer.h" 
#include "Gun.h"
#include <iostream>

Character* Character::player = nullptr;

Character::Character(GameObject& associated, std::string Sprite) : Component(associated){
    hp = 100;
    linearSpeed = 100;
    speed = Vec2(0,0);
    deathTimer = Timer();

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, Sprite, 3, 4);
    associated.AddComponent(spriteRenderer);

    animator = new Animator(associated);
    animator->AddAnimation("walking",Animation(0,5,8));
    animator->AddAnimation("dead",Animation(10,11,3));
    animator->AddAnimation("idle",Animation(6,9,10));
    associated.AddComponent(animator);

    animator->SetAnimation("idle");

    Collider* collider = new Collider(associated, Vec2(0.8,0.8), Vec2(0,0));
    associated.AddComponent(collider);

    dmgTimer.restart();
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

    gunObj->AddComponent(new Gun(*gunObj, this));
    this->gun = Game::GetInstance()->GetState()->AddObject(gunObj);



}

void Character::Update(float dt){
    dmgTimer.Update(dt);
    int mexeu = 0;
    while(!taskQ.empty()){
        Command currentTask = taskQ.front();
        
        if(currentTask.type == Command::MOVE){

            Vec2 direction = Vec2(currentTask.pos.x , currentTask.pos.y);
            speed = direction;


            if(hp > 0){
                
                associated.box.x += speed.x;
                associated.box.y += speed.y;
            }
            
        }
        else{
            if(currentTask.type == Command::SHOOT){
                gun.lock()->GetComponent<Gun>()->Shoot(currentTask.pos);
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


    if(speed.x == 0 && speed.y == 0 && hp > 0){
        if(state != 0){
            state = 0;
            animator->SetAnimation("idle");
        }
    }
    else{
        if(hp > 0){
            if(state != 1){
                state = 1;
                animator->SetAnimation("walking");
            }
        }
    }

    if(associated.box.x > InputManager::GetInstance().GetMouseX() + Camera::pos.x){
        associated.GetComponent<SpriteRenderer>()->setFlip(1);
    }
    else{
        associated.GetComponent<SpriteRenderer>()->setFlip(0);
    }

}

void Character::Damage(int dmg){
    std::cout << "dmg:" << dmg << "\n";
    if(!IsDead()){
        hp -= dmg;
    }
    if(hp <= 0){
        animator->SetAnimation("dead");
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

void Character::NotifyCollision(GameObject& other){
    if(other.GetComponent<Zombie>() != nullptr && this == player && dmgTimer.Get() > 100){
        dmgTimer.restart();
        Damage(20);
    }
    if(other.GetComponent<Bullet>() != nullptr && dmgTimer.Get() > 100){
        dmgTimer.restart();
        Damage(other.GetComponent<Bullet>()->GetDamage());
        other.RequestDelete();
    }

}

std::weak_ptr<GameObject> Character::GetGun(){
    return this->gun;
}