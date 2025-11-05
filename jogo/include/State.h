#ifndef STATE_H
#define STATE_H

#include <SDL2/SDL.h>
#include "GameObject.h"

#include "Music.h"

#include <vector>
#include <memory>
#include <iostream>
#include <string>


class State {
private:
    GameObject bg;
    GameObject zombie;
    Music music;
    bool quitRequested;
    std::vector<GameObject*> ObjectArray;
    bool started = false;
    std::vector<std::shared_ptr<GameObject>> objectArray;
    std::weak_ptr<GameObject> player;
    GameObject* tiles;

    int playerDeath = 0;

public:
    State();
    ~State();

    void LoadAssets();
    void Update(float dt);
    void Render();

    bool QuitRequested();

    void Start();
    std::weak_ptr<GameObject> AddObject(GameObject* go);
    std::weak_ptr<GameObject> GetObjectPtr(GameObject* go);

    void CheckCollisions();

    std::weak_ptr<GameObject> GetPlayer();

};

#endif