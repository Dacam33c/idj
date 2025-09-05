#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <vector>
#include "Component.h"
#include "Rect.h"
#include "Sprite.h"

// Encaminhamentos (declarações adiantadas) dos tipos de Component específicos
class Collider;

class GameObject {
public:
    GameObject();
    ~GameObject();

    void Update(float dt);
    void Render();
    bool IsDead();
    void RequestDelete();

    void AddComponent(Component* cpt);
    void RemoveComponent(Component* cpt);

    // Métodos de acesso específicos para cada tipo
    Sprite* GetSprite();
    Collider* GetCollider();

    Rect box; // posição e tamanho do objeto

private:
    std::vector<Component*> components;
    bool isDead;
};

#endif