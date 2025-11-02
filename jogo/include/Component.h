#ifndef COMPONENT_H
#define COMPONENT_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
class GameObject;

class Component {
public:
    Component(GameObject& associated);

    virtual ~Component();

    virtual void Update(float dt) = 0;
    virtual void Render() = 0;
    virtual void Start();

    virtual void NotifyCollision(GameObject& other);

protected:
    GameObject& associated;
};

#endif