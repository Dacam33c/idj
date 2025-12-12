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
#include <iostream>

State::State() : GameState() {
    std::cout << "[State] Constructor called\n";
    quitRequested = false;
    popRequested = false;
    started = false;
}

State::~State() {
    std::cout << "[State] Destructor called\n";
}

void State::LoadAssets() {
    std::cout << "[State] LoadAssets start\n";
    
    try {
        SpriteRenderer* bgSprite = new SpriteRenderer(bg, "recursos/Background.png",1,1);
        bgSprite->SetFollow();
        bg.AddComponent(bgSprite);
        AddObject(&bg);
        std::cout << "[State] BG added\n";

        tiles = new GameObject();
        tiles->box.x = 0;
        tiles->box.y = 0;
        tiles->AddComponent(new TileMap(*tiles, "recursos/map.txt", new TileSet(64, 64,std::string("recursos/Tileset.png"))));
        AddObject(tiles);
        std::cout << "[State] Tiles added\n";

        GameObject* player = new GameObject();
        player->box.x = 1280;
        player->box.y = 1280;
        Character* character = new Character(*player, "recursos/Player.png");
        player->AddComponent(character);
        std::cout << "[State] Character created\n";
        
        Camera::Follow(player);
        
        character->player = character;
        std::weak_ptr<GameObject> playerPtr = AddObject(player);
        this->player = playerPtr;
        Character::player = character;
        std::cout << "[State] Player added\n";

        PlayerController* playerController = new PlayerController(*player);
        player->AddComponent(playerController);
        std::cout << "[State] PlayerController added\n";

        GameObject* waveSpawnerObj = new GameObject();
        WaveSpawner* waveSpawner = new WaveSpawner(*waveSpawnerObj);
        waveSpawnerObj->AddComponent(waveSpawner);
        AddObject(waveSpawnerObj);
        std::cout << "[State] WaveSpawner added\n";

        music.Open("recursos/BGM.wav");
        music.Play();
        std::cout << "[State] LoadAssets done\n";
    } catch (const std::exception& e) {
        std::cerr << "[State] Exception in LoadAssets: " << e.what() << "\n";
    } catch (...) {
        std::cerr << "[State] Unknown exception in LoadAssets\n";
    }
}

void State::Start() {
    std::cout << "[State] Start called, started=" << started << "\n";
    if (!started) {
        LoadAssets();
        started = true;
        std::cout << "[State] Calling StartArray, objectArray.size=" << objectArray.size() << "\n";
        StartArray();
        std::cout << "[State] StartArray done\n";
    }
}

void State::Update(float dt) {
    std::cout << "[State] Update dt=" << dt << " quitRequested=" << quitRequested << "\n";
    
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

    GameState::Update(dt);

    if (inputManager.QuitRequested() || inputManager.KeyPress(ESCAPE_KEY)) {
        std::cout << "[State] Quit requested\n";
        quitRequested = true;
    }
}

void State::Render() { 
    SDL_RenderClear(Game::GetInstance()->GetRenderer());
    GameState::Render();
    SDL_RenderPresent(Game::GetInstance()->GetRenderer());
}

void State::CheckCollisions() {
    for (size_t i = 0; i < objectArray.size(); i++) {
        if (objectArray[i]->IsDead()) continue;
        Collider* c1 = objectArray[i]->GetComponent<Collider>();
        if (c1 == nullptr) continue;

        for (size_t j = i + 1; j < objectArray.size(); j++) {
            if (objectArray[j]->IsDead()) continue;
            Collider* c2 = objectArray[j]->GetComponent<Collider>();
            if (c2 == nullptr) continue;

            if (Collision::IsColliding(c1->Box, c2->Box, c1->Box.angle, c2->Box.angle)) {
                objectArray[i]->NotifyCollision(*objectArray[j]);
                objectArray[j]->NotifyCollision(*objectArray[i]);
            }
        }
    }
}

std::weak_ptr<GameObject> State::GetPlayer() {
    return player;
}

void State::Pause() {}
void State::Resume() {}