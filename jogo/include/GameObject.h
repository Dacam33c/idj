#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <vector>
#include "Rect.h"
#include "Sprite.h"
#include "Component.h"

class Collider;
class Component;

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

    void Start();

    void NotifyCollision(GameObject& other);

    Rect box;

template<typename T>
T* GetComponent(){
	long unsigned int index;
	for(index=0;index<components.size();index++){
		T* component = dynamic_cast<T*>(components[index]);
		if(component != nullptr){
			return component;
		}
	}
	return nullptr;
}

private:
    std::vector<Component*> components;
    bool isDead;
    bool started = false;
};

#endif