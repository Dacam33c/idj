#include "State.h"
#include "Game.h"
#include "Collider.h"
#include "Collision.cpp"
#include "SpriteRenderer.h"
#include "Zombie.h"
#include "TileMap.h"
#include "Component.h"
#include "Inputmanager.h"
#include "Camera.h"
#include "Character.h"
#include "PlayerController.h"
#include "Sprite.h"
#include "WaveSpawner.h"
#include "AIController.h"



State::State()
{   
    quitRequested = false;
}

State::~State() {
    objectArray.clear();
}

void State::LoadAssets() {

    SpriteRenderer* bgSprite = new SpriteRenderer(bg, "recursos/Background.png",1,1);
    bgSprite->SetFollow();
    bg.AddComponent(bgSprite);
    AddObject(&bg);

    tiles = new GameObject();
    tiles->box.x = 0;
    tiles->box.y = 0;
    tiles->AddComponent(new TileMap(*tiles, "recursos/map.txt", new TileSet(64, 64,std::string("recursos/Tileset.png"))));
    AddObject(tiles);

    GameObject* player = new GameObject();
    player->box.x = 1280;
    player->box.y = 1280;
    Character* character = new Character(*player, "recursos/Player.png");
    player->AddComponent(character);
    Camera::Follow(player);
    
    character->player = character;
    std::weak_ptr<GameObject> playerPtr = AddObject(player);
    this->player = playerPtr;
    Character::player = character;


    PlayerController* playerController = new PlayerController(*player);
    player->AddComponent(playerController);


    GameObject* waveSpawnerObj = new GameObject();
    WaveSpawner* waveSpawner = new WaveSpawner(*waveSpawnerObj);
    waveSpawnerObj->AddComponent(waveSpawner);
    AddObject(waveSpawnerObj);

    
    music.Open("recursos/BGM.wav");
    music.Play();



    
}

void State::Update(float dt) {

    int spawnerCount = 0;
    for (auto &obj : objectArray) {
        if (obj->GetComponent<Character>() != nullptr) spawnerCount++;
    }

    Camera::Update(10);

    CheckCollisions();

    InputManager& inputManager = InputManager::GetInstance();
    inputManager.Update();

    if(inputManager.KeyPress(32)) {
        GameObject* zombie = new GameObject();
        zombie->box.x = inputManager.GetMouseX() + Camera::pos.x;
        zombie->box.y = inputManager.GetMouseY() + Camera::pos.y;
        zombie->AddComponent(new Zombie(*zombie));
        AddObject(zombie);
    }

    for (int i = 0; i < (int)objectArray.size(); i++) {
    auto obj = objectArray[i];

    std::cout << "[UPDATE] Atualizando objeto " << i;

    if (obj) {
        // Tenta identificar o tipo principal de componente
        if (obj->GetComponent<Character>() != nullptr)
            std::cout << " (Character)";
        else if (obj->GetComponent<Gun>() != nullptr)
            std::cout << " (Gun)";
        else if (obj->GetComponent<Zombie>() != nullptr)
            std::cout << " (Zombie)";
        else if (obj->GetComponent<WaveSpawner>() != nullptr)
            std::cout << " (WaveSpawner)";
        else if (obj->GetComponent<TileMap>() != nullptr)
            std::cout << " (TileMap)";
        else
            std::cout << " (Outro tipo)";
    }

    std::cout << "  ptr=" << obj.get() << std::endl;

    obj->Update(dt);
    
    std::cout << "updated\n";
}
    if (inputManager.QuitRequested() || inputManager.KeyPress(ESCAPE_KEY)) {
        quitRequested = true;
    }

    for (int i = 0; i < (int)objectArray.size(); i++) {
    auto obj = objectArray[i];

    if (obj->IsDead()) {
        std::cout << "[DELETE] Removendo objeto " << i;

        if (obj->GetComponent<Character>() != nullptr)
            std::cout << " (Character)";
        else if (obj->GetComponent<Gun>() != nullptr)
            std::cout << " (Gun)";
        else if (obj->GetComponent<Zombie>() != nullptr)
            std::cout << " (Zombie)";
        else if (obj->GetComponent<WaveSpawner>() != nullptr)
            std::cout << " (WaveSpawner)";
        else if (obj->GetComponent<TileMap>() != nullptr)
            std::cout << " (TileMap)";
        else
            std::cout << " (Outro tipo)";

        std::cout << "  ptr=" << obj.get() << std::endl;

        objectArray.erase(objectArray.begin() + i);
        i--;
    }
}
}

void State::Render() { 
    SDL_RenderClear(Game::GetInstance()->GetRenderer());

    for(int i = 0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Render();
    }

    SDL_RenderPresent(Game::GetInstance()->GetRenderer());
}


bool State::QuitRequested() {
    return quitRequested;
}

std::weak_ptr<GameObject> State::AddObject(GameObject* go) {
    std::shared_ptr<GameObject> ptr(go);
    objectArray.push_back(ptr);
    if(started) {
        go->Start();
    }
    return std::weak_ptr<GameObject>(ptr);


}

void State::Start() {
    if(!started) {
        LoadAssets();
        started = true;
        size_t initialSize = objectArray.size();
        for(size_t i = 0; i < initialSize; i++) {
            objectArray[i]->Start();
        }
    }
    
    
}

std::weak_ptr<GameObject> State::GetObjectPtr(GameObject* go) {
    for(int i = 0; i < (int)objectArray.size(); i++) {
        if(objectArray[i].get() == go) {
            return std::weak_ptr<GameObject>(objectArray[i]);
        }
    }
    return std::weak_ptr<GameObject>();
}

void State::CheckCollisions() {
    for (size_t i = 0; i < objectArray.size(); i++) {
        Collider* c1 = objectArray[i]->GetComponent<Collider>();
        if (c1 == nullptr) continue;
        if (objectArray[i]->IsDead()) continue;

        for (size_t j = i + 1; j < objectArray.size(); j++) {
            Collider* c2 = objectArray[j]->GetComponent<Collider>();
            if (c2 == nullptr) continue;
            if (objectArray[j]->IsDead()) continue;

            
            if (Collision::IsColliding(c1->Box, c2->Box, c1->Box.angle, c2->Box.angle)) {
                objectArray[i]->NotifyCollision(*objectArray[j]);
            }
        }
    }
}

std::weak_ptr<GameObject> State::GetPlayer() {
    return player;
}