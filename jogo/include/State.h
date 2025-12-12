#ifndef STATE_H
#define STATE_H

#include <SDL2/SDL.h>
#include "GameObject.h"

#include "Music.h"
#include "GameState.h"

#include <vector>
#include <memory>
#include <iostream>
#include <string>


class State : public GameState {
private:
    GameObject bg;
    GameObject* tiles;
    Music music;
    std::weak_ptr<GameObject> player;

    void CheckCollisions();

public:
    State();
    ~State();

    void LoadAssets() override;
    void Update(float dt) override;
    void Render() override;
    void Start() override;
    void Pause() override;
    void Resume() override;

    std::weak_ptr<GameObject> GetPlayer() override;

    // Remova: AddObject, GetObjectPtr (herdados de GameState)
};

#endif