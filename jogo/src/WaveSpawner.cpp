#include "WaveSpawner.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Camera.h"


WaveSpawner::WaveSpawner(GameObject& associated) : Component(associated){

    Wave wave(1,100,1);
    waves.push_back(wave);

    Wave wave2(5,100,1);
    waves.push_back(wave2);

    Wave wave3(5,100,2);
    waves.push_back(wave3);

    currentWave = 0;
    zombieCounter = 0;

    srand(time(NULL));

};

void WaveSpawner::Update(float dt){
    if(currentWave >= waves.size()){
        return;
    }

    zombieCooldownTimer.Update(dt);

    if(zombieCooldownTimer.Get() > waves[currentWave].cooldown && zombieCounter < waves[currentWave].zombies){

        int camx = Camera::pos.x;
        int camy = Camera::pos.y;

        int side = std::rand()%4;

        int spawnx;
        int spawny;

        switch(side){
            case 0:
                spawnx = camx + 1250;
                spawny = std::rand()%900 + camy;
                break;
            case 1:
                spawnx = camx - 100;
                spawny = std::rand()%900 + camy;
                break;
            case 2:
                spawny = camy + 950;
                spawnx =  std::rand()%1200 + camx;
                break;
            case 3:
                spawny = camy - 100;
                spawnx =  std::rand()%1200 + camx;
                break;
            default:
                break;
        }

        if(enemyCounter < waves[currentWave].pessoas){
            GameObject* enemy = new GameObject();
            enemy->box.x = spawnx;
            enemy->box.y = spawny;
            Character* enemyChar = new Character(*enemy, "recursos/NPC.png");
            enemy->AddComponent(enemyChar);
            AIController* aiControl = new AIController(*enemy);
            enemy->AddComponent(aiControl);
            Game::GetInstance()->GetCurrentState().AddObject(enemy);
            enemyCounter += 1;
            return;
        }

        GameObject* zombie = new GameObject();
        zombie->AddComponent(new Zombie(*zombie));
        zombie->box.x = spawnx;
        zombie->box.y = spawny;
        Game::GetInstance()->GetCurrentState().AddObject(zombie);
        
        zombieCooldownTimer.restart();
        zombieCounter +=1;
    }

    if(zombieCounter >= waves[currentWave].zombies && Zombie::counter == 0){
        zombieCounter = 0;
        currentWave +=1;
        enemyCounter = 0;
    }

};

void WaveSpawner::Render(){

};

void WaveSpawner::NotifyCollision(GameObject& other){

};