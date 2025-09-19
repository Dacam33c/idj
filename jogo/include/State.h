#ifndef STATE_H
#define STATE_H


#include "Sprite.h"
#include "Music.h"
#include "GameObject.h"
#include "Sprite.h"
#include "Music.h"
#include <vector>
#include <memory>

class State {
private:
    GameObject bg;
    GameObject zombie;
    Music music;
    bool quitRequested;
    std::vector<GameObject*> ObjectArray;
    std::vector<std::unique_ptr<GameObject>> objectArray;

    GameObject* tiles;

public:
    State();
    ~State();

    void LoadAssets();
    void Update(float dt);
    void Render();
    void AddObject(GameObject* go);

    bool QuitRequested();
};

#endif