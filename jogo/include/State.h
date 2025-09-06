#ifndef STATE_H
#define STATE_H


#include "Sprite.h"
#include "Music.h"
#include "GameObject.h"
#include "Sprite.h"
#include "Music.h"

class State {
private:
    Sprite bg;
    Music music;
    bool quitRequested;
    std::vector<GameObject*> ObjectArray;

public:
    State();
    ~State();

    void LoadAssets();
    void Update(float dt);
    void Render();

    bool QuitRequested();
};

#endif