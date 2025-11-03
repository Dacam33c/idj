#include "WaveSpawner.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Camera.h"


WaveSpawner::WaveSpawner(GameObject& associated) : Component(associated){

    Wave wave(5,100);
    waves.push_back(wave);

    Wave wave2(5,100);
    waves.push_back(wave2);

    Wave wave3(5,100);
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

        GameObject* zombie = new GameObject();
        zombie->AddComponent(new Zombie(*zombie));
        zombie->box.x = spawnx;
        zombie->box.y = spawny;
        Game::GetInstance()->GetState()->AddObject(zombie);

        zombieCooldownTimer.restart();
        zombieCounter +=1;
    }

    if(zombieCounter >= waves[currentWave].zombies && Zombie::counter == 0){
        zombieCounter = 0;
        currentWave +=1;
    }

};

void WaveSpawner::Render(){

};

void WaveSpawner::NotifyCollision(GameObject& other){

};